"""Pass the C++ Ski binary twice, or use Rust Ski as the second binary."""
from pathlib import Path
import sys
import tempfile
import time

from remote import launch, until


def check(root, services, first, second):
    menu = b"[E] to Exit:"
    scores = root / "ski-rust.tsv"
    with launch(root, [first], node=1, user="Ada", expected=10) as one, \
            launch(root, [second], node=2, user="Renée", expected=10) as two:
        for peer in (one, two):
            until(peer, menu)
            peer.sendall(b"\r")
            # Let both players earn a nonzero score before leaving the course.
            until(peer, b"\xfe")
            until(peer, b"\xfe")
        with launch(root, [services, "ski_holder"], node=3) as holder:
            until(holder, b"held")
            for peer in (one, two):
                peer.sendall(b"q" * 30)
            for peer in (one, two):
                until(peer, b"Your Score is:")
            # The score file must remain absent while the third node holds it.
            time.sleep(.3)
            if scores.exists():
                raise AssertionError("score file appeared under lock")
            holder.sendall(b"r")
            until(holder, b"free")
        for peer in (one, two):
            until(peer, b"return to menu:")
            peer.sendall(b"\rE")
    lines = scores.read_text(encoding="utf8").splitlines()
    if lines[0] != "SKI2" or sorted(line.split("\t")[1] for line in lines[1:]) != ["Ada", "Renée"]:
        raise AssertionError(lines)
    for program in (first, second):
        with launch(root, [program], encoding="UTF-8", expected=10) as peer:
            until(peer, menu)
            peer.sendall(b"H")
            table = until(peer, b"to continue:")
            if b"Ada" not in table or "Renée".encode() not in table:
                raise AssertionError(table)
            peer.sendall(b"\rE")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        check(Path(work).resolve(), *sys.argv[1:])
