"""Exercise the installed SDK examples as a BBS or a local user."""
from pathlib import Path
import subprocess
import sys
import tempfile
import time

from remote import clean_env, launch, receive, until


def hello(directory, program, case):
    if case == "remote":
        with launch(directory, [program], user="Ada") as peer:
            greeting = (b"Hello world! This is a very simple OpenDoors program.\n\r"
                        b"Press any key to return to the BBS!\n\r")
            actual = receive(peer, len(greeting))
            if actual != greeting:
                raise AssertionError(actual)
            peer.sendall(b"x")
    else:
        env = clean_env()
        env.pop("OPENDOORS_LOCAL_DISPLAY", None)
        args = ["--help"] if case == "help" else ["--local", "--silent"]
        child = subprocess.run([program, *args], input=b"x", cwd=directory, env=env,
                               timeout=5, capture_output=True, check=True)
        expected = b"--local" if case == "help" else b"Press any key"
        if expected not in child.stdout:
            raise AssertionError(child)


def binary(directory, program, case):
    errors = {"oversize": b"frame length", "mode_change": b"Telnet BINARY",
              "timeout": b"timed out"}
    args = [program]
    if case == "mode_change":
        args.extend(["--drop", "door32.sys", "--telnet-binary", "both"])
    with launch(directory, args, telnet=case == "mode_change", timeout=14,
                expected=int(case in errors), error_text=errors.get(case, b"")) as peer:
        greeting = until(peer, b"ODBIN1")
        if case == "mode_change":
            peer.sendall(b"\xff\xfb\x05")
            until(peer, b"\xff\xfe\x05")
            peer.sendall(b"\xff\xfa\x05\x00\xff\xf0\0\x01X")
            return
        if greeting != b"ODBIN1":
            raise AssertionError(greeting)
        if case == "oversize":
            peer.sendall(b"\x10\x01")
            return
        if case == "timeout":
            peer.sendall(b"\0")
            return
        payload = {"empty": b"", "maximum": bytes(range(256)) * 16,
                   "split": b"\x00\xff\r\x00\x1b[A\x80\r\n"}[case]
        frame = len(payload).to_bytes(2, "big") + payload
        if case == "split":
            for b in frame:
                peer.sendall(bytes([b]))
                time.sleep(0.005)
        else:
            peer.sendall(frame)
        if receive(peer, len(frame)) != frame:
            raise AssertionError("echo differs from original frame")


def ski(directory, program, case):
    path = directory / "ski-rust.tsv"
    menu = b"[H] to view High Scores, [E] to Exit:"
    if case == "corrupt":
        for data in (b"SKI2\n11\ttruncated", b"SKI1\n11\tAda\n"):
            path.write_bytes(data)
            with launch(directory, [program], expected=10) as peer:
                until(peer, menu)
                peer.sendall(b"H")
                until(peer, b"Unable to access high score file!")
                peer.sendall(b"\r\r" + b"q" * 30)
                until(peer, b"Unable to access high score file!")
                peer.sendall(b"\rE")
            assert path.read_bytes() == data
        return
    ansi = case == "ansi"
    with launch(directory, [program], ansi=ansi, user="Ada", expected=10) as peer:
        start = until(peer, menu)
        assert b"Grand Slalom" in start and b"key to ski left" in start
        assert (b"\x1b[" in start) == ansi, start
        peer.sendall(b"\r")
        skier = b"\xfe" if ansi else b"o"
        first = until(peer, skier)
        assert first.endswith((b"\xdf" + b"\xdb" * 15 if ansi else b"\\" + b" " * 15) + skier)
        peer.sendall(b"w")
        if case == "load":
            for _ in range(45):
                peer.sendall(b"x" * 4)
                time.sleep(.01)
            peer.settimeout(.2)
        second = until(peer, skier)
        if ansi:
            assert b"\x1b[16D" in second and b"\xb2" in second
        else:
            assert second.split(b"\r\n")[-1].index(skier) == 17, second
        if case == "load":
            for _ in range(3):
                until(peer, skier)
        peer.settimeout(5)
        peer.sendall(b"q" * 20)
        finish = until(peer, b"return to menu:")
        assert b"Game Over" in finish and b"Congratulations!" in finish
        peer.sendall(b"\rH")
        board = until(peer, b"to continue:")
        assert b"Record Date" in board and b"Ada" in board and b" at " in board
        peer.sendall(b"\rE")
        until(peer, b"Goodbye from SKIGAME!")
    data = path.read_bytes()
    header, row, end = data.split(b"\n")
    points, name, played = row.split(b"\t")
    assert header == b"SKI2" and not end and name == b"Ada", data
    assert int(points) > 0 and 0 < int(played) <= 0xffffffff, data
    with launch(directory, [program], ansi=ansi, user="Bob", expected=10) as peer:
        until(peer, menu)
        peer.sendall(b"\r" + b"W" * 30)
        until(peer, b"Your Score is: 0")
        until(peer, b"return to menu:")
        peer.sendall(b"\rE")
    assert path.read_bytes().startswith(data) and b"\tBob\t" in path.read_bytes()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        program, case = sys.argv[1:]
        test = {"ski": ski, "hello": hello, "binary": binary}[Path(program).stem]
        test(Path(work).resolve(), program, case)
