"""A disposable BBS launcher with an inherited TCP connection."""
from contextlib import contextmanager
import os
from pathlib import Path
import socket
import subprocess
import sys
import tempfile


def clean_env():
    env = dict(os.environ, OPENDOORS_LOCAL_DISPLAY="off")
    for key in ("BBSDEV_DRP", "OPENDOORS_TELNET_BINARY", "TASK", "SBBSNNUM",
                "BBS", "RA", "DORINFO", "DOOR", "PCBOARD"):
        env.pop(key, None)
    return env


@contextmanager
def launch(directory, args, *, encoding="IBM437", ansi=True, user="Fixture Caller",
           node=7, telnet=False, expected=0, timeout=10, error_text=b""):
    env = clean_env()
    with socket.create_server(("127.0.0.1", 0)) as listener, \
            socket.create_connection(listener.getsockname()) as peer:
        stream, _ = listener.accept()
        with stream:
            if telnet:
                (directory / "door32.sys").write_text(
                    f"2\n{stream.fileno()}\n38400\nBBS\n17\n{user}\nAlias\n42\n60\n1\n{node}\n",
                    encoding="ascii")
            else:
                path = directory / f"node-{node}.drp"
                path.write_text(
                    f"1.0\nsocket\n{stream.fileno()}\n{user}\nID-{node}\n80\n25\n"
                    f"{'Y' if ansi else 'N'}\nN\n1.332\n\n{encoding}\nen-US\n"
                    f"Example BBS\nFixture\nOperator\n42\n{node}\nN\n", encoding="utf-8")
                env["BBSDEV_DRP"] = str(path)
            if os.name == "nt":
                stream.set_inheritable(True)
                handles = {"close_fds": False}
            else:
                handles = {"pass_fds": (stream.fileno(),)}
            child = subprocess.Popen(args, cwd=directory, env=env, stdin=subprocess.DEVNULL,
                                     stdout=subprocess.PIPE, stderr=subprocess.PIPE, **handles)
        peer.settimeout(timeout)
        peer.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        try:
            yield peer
            stdout, stderr = child.communicate(timeout=timeout)
        except BaseException:
            if child.poll() is None:
                child.kill()
            print(child.communicate(), file=sys.stderr)
            raise
        if child.returncode != expected or error_text not in stderr:
            raise RuntimeError(f"{args} exited {child.returncode}\n{stdout!r}\n{stderr!r}")


def receive(peer, size):
    result = bytearray()
    while len(result) < size:
        block = peer.recv(size - len(result))
        if not block:
            raise RuntimeError(f"unexpected EOF after {result[-120:]!r}")
        result.extend(block)
    return bytes(result)


def display(directory, program, case):
    utf8 = case == "utf8"
    with launch(directory, [program, case], ansi=case != "plain",
                encoding="UTF-8" if utf8 else "IBM437") as peer:
        if case in ("cp437", "utf8"):
            # print preserves controls across calls. println appends CR LF.
            text = "%`red`{}é─?\r\nLF\nCR\rX\r\nY\r\n"
            expected = text.encode("utf8" if utf8 else "cp437") + b"R\0T"
        elif case in ("plain", "file"):
            expected = b"plain" if case == "plain" else b"graphics"
        else:
            return
        actual = receive(peer, len(expected))
        if actual != expected:
            raise AssertionError((actual, expected))


def input_case(directory, program, case):
    charset = "IBM437" if case == "keys" else "UTF-8"
    with launch(directory, [program, case], encoding=charset) as peer:
        def exchange(prompt, data):
            actual = receive(peer, len(prompt))
            if actual != prompt:
                raise AssertionError((prompt, actual))
            peer.sendall(data)

        if case == "keys":
            peer.sendall(b"Z\x82\x1b[A\x1b[24~\x05\x00\x4bD")
            exchange(b"ready", b"ab\x08cde\rxy")
        elif case == "lines":
            peer.sendall(b"first\r\nsecond\r\n\r\nlast\none\r")
            until(peer, b"split")
            peer.sendall(b"\nK\r\rraw\r\n\n\r")
            until(peer, b"cleared")
            peer.sendall(b"\n")
        elif case == "deadline":
            exchange(b"esc", b"\x1b")
            exchange(b"next", b"M")
        elif case == "lost":
            exchange(b"close", b"")
            peer.close()
        else:
            for byte in (0xf0, 0x9f, 0x94):
                exchange(b"one", bytes([byte]))
            exchange(b"rest", b"\x91\xc3X\xffA\xc3")
            exchange(b"modes", b"\xa9\xff" + "🔑é\x05\x05é�".encode())
            exchange(b"partial", b"\xf0\x9f\x94")
            exchange(b"sync", b"\x91Z")
            exchange(b"line", "AéZ\r".encode())


def transport(directory, program, case):
    with launch(directory, [program, case], encoding="UTF-8", telnet=case != "raw") as peer:
        def check(expected):
            actual = receive(peer, len(expected))
            if expected != actual:
                raise AssertionError((expected[:80], actual[:80]))

        if case == "raw":
            data = b"\0\x1b[A\xff\xc3\x82\r\n\x13"
            check(b"start")
            peer.sendall(data)
            check(data)
            peer.sendall(b"\xc3")
            check(b"resume")
            peer.sendall(b"\xc3\xa9\0\xc3X!")
        else:
            check(b"\xff\xfd\x05")
            check(b"\r\xff\xff" if case in ("tx", "both") else b"\r\0\xff\xff")
            check(b"\xff" * 8192)
            peer.sendall(b"\r\x00\xff\xff\xff\xfb\x05")
            check(b"\xff\xfa\x05\x01\xff\xf0\xff\xfe\x05")
            peer.sendall(b"\xff\xfa\x05\x00\xfb\x00\xff\xf0\xff\xfc\x05\r\0")
            check(b"\r\0")


def until(peer, marker):
    result = bytearray()
    while marker not in result:
        result.extend(receive(peer, 1))
    return bytes(result)


def capabilities(directory, program, case):
    with launch(directory, [program, case], encoding="UTF-8") as peer:
        for marker, data in [(b"field", b"2\r"), (b"bytes", "é".encode()),
                             (b"latin", "αé\r".encode()),
                             (b"free", b"a!\r"), (b"popup", b"n"),
                             (b"editor", "héllo\x1a\x1a".encode()), (b"range", b"a42\r"),
                             (b"answer", b"\r\ny"), (b"key", b"z"), (b"event", b"\0")]:
            until(peer, marker + b"-start")
            peer.sendall(data)


def services(directory, program, case):
    if case == "menu":
        with launch(directory, [program, case], encoding="UTF-8") as peer:
            for marker, data in [(b"menu-start", b"b"), (b"page-start", b"\r"),
                                 (b"prefix", b"\xc3"), (b"suffix", b"\xa9")]:
                until(peer, marker)
                peer.sendall(data)
        log = (directory / "session.log").read_bytes()
        if log.count(b"Vote recorded 100%") != 1 or b"bad" in log:
            raise AssertionError(log)
        return
    with launch(directory, [program, "holder"], node=1) as holder:
        until(holder, b"held")
        with launch(directory, [program, "contender"], node=2) as contender:
            until(contender, b"cancelled")
            holder.sendall(b"r")
            until(holder, b"free")
            until(contender, b"acquired")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        program, case = sys.argv[1:]
        test = {"display": display, "input": input_case, "transport": transport,
                "services": services, "capabilities": capabilities}[Path(program).stem]
        test(Path(work).resolve(), program, case)
