"""Run exactly one OpenDoors session with disposable launcher records."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile


def local_encoding(program, directory, env):
    env.pop("OPENDOORS_LOCAL_DISPLAY", None)
    env["BBSDEV_DRP"] = str(directory / "must-be-ignored.drp")
    for lc_all, ctype, lang, requested, expected in [
        ("C.UTF-8", "C", "C", "default", "utf8"),
        ("C", "C.UTF-8", "C.UTF-8", "default", "cp437"),
        ("", "en_US.utf8", "C", "default", "utf8"),
        ("", "C", "C.UTF-8", "default", "cp437"),
        ("", "", "en_CA.UtF-8@modifier", "default", "utf8"),
        ("", "", "UTF8", "default", "utf8"),
        ("", "", "C@UTF-8", "default", "cp437"),
        ("", "", "xx.NOTUTF-8", "default", "cp437"),
        ("", "", "", "default", "cp437"),
        ("C.UTF-8", "", "", "cp437", "cp437"),
        ("C", "", "", "utf8", "utf8"),
    ]:
        env.update(LC_ALL=lc_all, LC_CTYPE=ctype, LANG=lang)
        child = subprocess.run([program, "local_encoding", requested], cwd=directory,
                               env=env, input=b"", capture_output=True, timeout=12, check=True)
        if ("[é─]".encode(expected) not in child.stdout or
                expected.encode() not in child.stdout):
            raise RuntimeError(f"{lc_all=}, {ctype=}, {lang=}, {requested=}: "
                               f"expected {expected}, got {child.stdout!r}")


def run(program, case, directory):
    env = dict(os.environ, OPENDOORS_LOCAL_DISPLAY="off")
    for key in ("BBSDEV_DRP", "DOORDROP_INI", "OPENDOORS_TELNET_BINARY", "TASK", "SBBSNNUM"):
        env.pop(key, None)
    if case == "local_encoding":
        return local_encoding(program, directory, env)
    if case == "fatal":
        env["BBSDEV_DRP"] = "invalid-relative-path"
    if case == "config":
        env["BBSDEV_DRP"] = "ignored-relative-path"
    elif case in ("gap", "cleanup", "double_failure"):
        fields = ["0"] * 31
        for index, value in {0: "COM0:STDIO", 2: "8N1", 3: "3", 4: "N",
                             9: "Fixture Caller", 10: "Café", 11: "555-1212",
                             12: "555-1213", 13: "unused", 14: "42", 18: "60",
                             19: "GR", 20: "30", 23: "plain protocol",
                             24: "01-02-24", 25: "17"}.items():
            fields[index] = value
        (directory / "door.sys").write_bytes(("\n".join(fields) + "\n").encode("cp437"))
    elif case == "door32":
        record = directory / "door32.sys"
        original = b"0\n0\n0\nBBS\n17\nFixture Caller\nFixture Alias\n42\n60\n1\n3\n"
        record.write_bytes(original)
    elif case == "doordrop":
        record = directory / "Node.ini"
        original = ("[file]\nFILE_TIME=2026-10-31T12:00:00\nFILE_UTF8=1\n"
                    "[system]\nSYS_SOFTWARE=Host\nSYS_NAME=Café\nSYS_OP=Jörg\nSYS_NODE_NUM=3\n"
                    "[comm]\nCOMM_TYPE=local\n[user]\nUSER_REALNAME=Renée\nUSER_ALIAS=猫\n"
                    "USER_KEY=Case-42\n[terminal]\nTERM_TYPE=ansi\n[x-sbbs]\nX_SBBS_LEVEL=42\n").encode()
        record.write_bytes(original)
        env["DOORDROP_INI"] = str(record)
    elif case in ("bbsdev", "deadline"):
        record = directory / "BBSDEV.DRP"
        original = ("1.0\nlocal\n\nRenée\n🔑:42\n100\n33\nY\nN\n1.332\n\nIBM437\nen-US\n"
                    "BBS 1.0\nThe Café\nJörg\n65535\n7\nN\n").encode()
        if case == "deadline":
            original = original.replace(b"1.332\n\n", b"1.332\n2099-01-01T00:00:00Z\n")
        record.write_bytes(original)
        env["BBSDEV_DRP"] = str(record)
    if case == "stdio":
        env.pop("OPENDOORS_LOCAL_DISPLAY", None)
    child = subprocess.run([program, case], cwd=directory, env=env, timeout=12,
                           input=b"q" if case == "stdio" else b"", capture_output=True)
    if case == "fatal":
        passed = child.returncode == 1 and b"BBSDEV.DRP" in child.stderr
    else:
        passed = child.returncode == 0 and b"completed" in child.stdout
    if case in ("door32", "bbsdev", "doordrop", "deadline") and record.read_bytes() != original:
        raise RuntimeError("read-only launcher record changed")
    if case == "gap" and (directory / "door.sys").read_bytes().splitlines()[18] != b"55":
        raise RuntimeError("startup time deduction was not restored")
    if not passed:
        raise RuntimeError(f"{case} returned {child.returncode}\n"
                           f"stdout {child.stdout!r}\nstderr {child.stderr!r}")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        run(sys.argv[1], sys.argv[2], Path(work))
