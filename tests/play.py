#!/usr/bin/env python3
"""Calls the door over a socket, the way a BBS does, and plays it.

    tests/play.py anetrace                   plain ANSI, HD in every cell size,
                                             a screen mode without HD, hang-ups
    tests/play.py --race build-test/anetrace     the autopilot drives a Time Trial
                                             (needs a build with ANR_TESTING)

HD is tested by answering the way SyncTERM 2.0 does.  Anything before the
program is run as a prefix: tests/play.py arch -x86_64 ./anetrace"""
import atexit, os, re, select, shutil, socket, subprocess, sys, tempfile, time

APC, ST = b"\x1b_SyncTERM:", b"\x1b\\"
REV, VER = (b"1;333", b"RGTERM v1.17 (Linux)") if os.environ.get("PLAY_AS") == "rgterm" else (b"1;332", b"SyncTERM 1.10a") if os.environ.get("PLAY_AS") == "1.10" else (b"2;0", b"SyncTERM 2.0")      # who answers


class Call:
    def __init__(self, cmd, hd=None, env=None):
        self.dir = tempfile.mkdtemp(prefix="anr-play-")
        self.cwd = self.dir
        if hd:                                        # and from a long path: OpenDoors has room for 59 characters
            self.cwd = os.path.join(self.dir, "a-folder-with-a-long-name-" * 3)
            os.mkdir(self.cwd)
        self.hd, self.raw, self.new, self.held, self.files, self.pastes = hd, b"", b"", b"", set(), 0
        self.loaded = set()
        lis = socket.create_server(("127.0.0.1", 0))
        self.s = socket.create_connection(lis.getsockname())
        door, _ = lis.accept()
        lis.close()
        with open(os.path.join(self.cwd, "door32.sys"), "w") as f:
            f.write("2\n%d\n38400\nTEST\n1\nTester\nTester\n100\n120\n1\n1\n" % door.fileno())
        self.p = subprocess.Popen(cmd + ["-D", "door32.sys"], cwd=self.cwd, pass_fds=(door.fileno(),),
                                  env=dict(os.environ, **(env or {})))
        door.close()

    def answer(self, d):
        """what SyncTERM 2.0 (or, without hd, a plain ANSI terminal) replies"""
        self.held += d
        out = b""
        while True:
            m = re.search(rb"\x1b\[([<>=?]?)([0-9;]*)([a-zA-Z])|\x1b_(.*?)\x1b\\", self.held, re.S)
            a = self.held.find(b"\x1b_")
            if a >= 0 and (not m or a < m.start()):
                self.held = self.held[a:]             # an APC still arriving
                break
            if not m:
                self.held = self.held[-40:]
                break
            pre, arg, end, apc = m.groups()
            self.held = self.held[m.end():]
            if end == b"n" and arg == b"6":
                out += b"\x1b[1;1R"
            elif not self.hd:
                continue
            elif end == b"c" and pre == b"":
                out += b"\x1b[=67;84;101;114;109;%sc" % REV
            elif end == b"c" and pre == b"<":
                out += b"\x1b[<0;1;2;3;4;6;7c"
            elif end == b"n" and pre == b"=" and arg == b"3":
                out += b"\x1b[=3;%d;%dn" % (self.hd[1], self.hd[0])
            elif end == b"t" and arg == b"16":
                if VER != b"SyncTERM 1.10a":               # it has no answer to this one
                    out += b"\x1b[6;%d;%dt" % (self.hd[1], self.hd[0])
            elif apc and apc.startswith(b"SyncTERM:"):
                part = apc.split(b";")
                if apc == b"SyncTERM:VER":
                    out += APC + b"VER;" + VER + ST
                elif apc == b"SyncTERM:Q;JXL":
                    out += b"\x1b[=1;1-n"
                elif part[0] == b"SyncTERM:C" and part[1] == b"L":
                    have = [n for n in self.files if n == part[2]]
                    out += APC + b"C;L\n" + b"".join(n + b"\tx\n" for n in have) + ST
                elif part[0] == b"SyncTERM:C" and part[1] == b"S":
                    self.files.add(part[2])
                elif part[0] == b"SyncTERM:C" and part[1] in (b"LoadJXL", b"LoadPBM"):
                    self.loaded.add(part[-1])
                elif part[0] == b"SyncTERM:P":
                    self.pastes += 1
        if out:
            self.s.sendall(out)

    def until(self, want, secs, what):
        """read until want (a regex on the text, or a function) is there"""
        end = time.time() + secs
        while time.time() < end:
            if select.select([self.s], [], [], 0.1)[0]:
                try:
                    d = self.s.recv(65536)
                except OSError:
                    d = b""
                if not d:
                    self.fail("%s: the door hung up" % what)
                self.raw += d
                self.new += d
                self.answer(d)
            if want() if callable(want) else re.search(want, self.text()):
                print("  ok:", what, flush=True)
                return
        self.fail("%s: not within %d seconds" % (what, secs))

    def text(self):
        t = re.sub(rb"\x1b_.*?\x1b\\", b"", self.new, flags=re.S)
        return re.sub(r"\s+", " ", re.sub(rb"\x1b\[[0-9;?=<>]*[A-Za-z]", b" ", t).decode("cp437"))

    def row(self, row, col, n):
        """n characters of the screen, from everything sent so far"""
        scr, y, x = {}, 1, 1
        for m in re.finditer(rb"\x1b_.*?\x1b\\|\x1b\[([0-9;?=<>]*)([A-Za-z])|[^\x1b]", self.raw, re.S):
            arg, end = m.groups()
            if end == b"H":
                p = (arg.split(b";") + [b""])[:2]
                y, x = int(p[0] or 1), int(p[1] or 1)
            elif end == b"C":
                x += int(arg or 1)
            elif end == b"J":
                scr = {}
            elif end is None and len(m.group()) == 1 and m.group() >= b" ":
                scr[y, x] = m.group().decode("cp437")
                x += 1
                if x > 80:
                    y, x = y + 1, 1
        return "".join(scr.get((row, col + i), " ") for i in range(n))

    def key(self, k):
        self.new = b""
        self.s.sendall(k)

    def fail(self, why):
        print("FAILED:", why, "| program:", self.p.poll(), "\n last text:", self.text()[-1500:], flush=True)
        self.p.kill()
        sys.exit(1)

    def hang_up(self):
        self.s.close()
        try:
            rc = self.p.wait(20)
        except subprocess.TimeoutExpired:
            self.fail("still running 20 seconds after the caller hung up")
        if rc < 0:
            self.fail("killed by signal %d after the caller hung up" % -rc)
        print("  ok: ends after a hang-up, exit code", rc, flush=True)
        shutil.rmtree(self.dir, ignore_errors=True)

    def race(self, mode=b"1"):
        self.until("arage", 30, "title and menu")
        self.key(b"R")
        self.until("Grand Prix", 10, "race menu")
        self.key(mode)
        time.sleep(0.5)
        self.key(b"\r")


args = sys.argv[1:]
auto = args[:1] == ["--race"]
cmd = args[1:] if auto else args
if not cmd:
    sys.exit(__doc__)
home = tempfile.mkdtemp(prefix="anr-home-")              # the door keeps its players beside the program
atexit.register(shutil.rmtree, home, ignore_errors=True)
cmd[-1] = shutil.copy2(cmd[-1], home)
print(subprocess.run(cmd + ["--version"], check=True, capture_output=True, text=True).stdout.strip(), flush=True)

if auto:
    print("autopilot, Time Trial on Neon Loop")
    c = Call(cmd, env={"ANR_AUTOPILOT": "1"})
    c.race(b"2")
    c.until(r"Race time +\d+:\d+", 300, "three laps, and the results")
    c.hang_up()
    def races():
        d = os.path.join(home, "data", "players")
        return [int(re.search(r"^races=(\d+)", open(os.path.join(d, f)).read(), re.M).group(1)) for f in os.listdir(d) if f.endswith(".txt")]
    n = races()[0]
    print("hanging up just past the finish")
    c = Call(cmd, env={"ANR_AUTOPILOT": "1"})
    c.race(b"2")
    c.until(lambda: time.sleep(0.1) or "3/3" in c.row(1, 1, 80), 300, "the last lap")
    c.until(lambda: time.sleep(8) or True, 20, "on the last lap")      # the time of the one before has gone by then
    at = len(c.text())
    c.until(lambda: time.sleep(0.02) or "Lap time" in c.text()[at:], 120, "the line")
    c.hang_up()
    if races()[0] != n + 1:
        sys.exit("FAILED: a finished race was lost: %s" % races())
    print("  ok: the race counts")
else:
    print("plain ANSI")
    c = Call(cmd)
    c.race()
    c.until(r"LAP 1/3", 30, "on the track")
    c.until(lambda: len(c.new) > 30000, 60, "racing")
    c.key(b"\x1b[AwW8")
    c.until(lambda: len(c.new) > 8000, 30, "Up and W")
    if c.row(23, 50, 5) != "10/10":
        c.fail("Up or W fired the blaster: ammo " + c.row(23, 50, 5))
    c.key(b"f")
    c.until(lambda: c.row(23, 50, 5) == " 9/10", 10, "F fires")
    if b"\x1b_" in c.raw:
        c.fail("sent SyncTERM codes to a plain terminal")
    c.hang_up()
    art = set()
    for cell in () if VER == b"SyncTERM 1.10a" else ((8, 16), (9, 16), (8, 14), (8, 8)):      # there HD is only for who picks it
        print("HD, %dx%d characters" % cell)
        c = Call(cmd, hd=cell)
        c.race()
        n = c.pastes
        c.until(lambda: c.pastes >= n + 200, 60, "200 sprites pasted")
        if len(c.files) != 2 or not c.loaded <= c.files or len(c.loaded) != 2:
            c.fail("the art and its mask weren't stored once and loaded: %s" % c.files)
        if re.search(rb"SyncTERM:P;Paste(?:(?!MBUF)[^\x1b])*\x1b", c.raw):
            c.fail("a sprite pasted without the mask: SyncTERM ignores a JXL's alpha")
        art |= {f for f in c.files if f.endswith(b".jxl")}
        c.hang_up()
    if len(art) != (0 if VER == b"SyncTERM 1.10a" else 4):
        sys.exit("FAILED: not one sheet for each size: %s" % art)
    print("the same player on two nodes")
    def kept():
        d = os.path.join(home, "data", "players")
        return {f: open(os.path.join(d, f)).read() for f in os.listdir(d) if f.endswith(".txt")}
    a = Call(cmd)
    a.until("arage", 30, "the first call")
    b = Call(cmd)
    b.until("arage", 30, "the second call")
    b.key(b"O")
    b.until("Your terminal", 10, "changes an option")
    b.key(b"d")
    time.sleep(1)
    b.key(b"q")
    b.until("arage", 10, "and keeps it")
    now = kept()
    a.key(b"O")
    a.until("You came in again", 10, "the first one is told")
    a.hang_up()
    if kept() != now:
        sys.exit("FAILED: the old session wrote over the new one")
    print("  ok: the old session wrote nothing")
    b.hang_up()
    print("a screen mode without HD")
    c = Call(cmd, hd=(16, 16))
    c.until("arage", 30, "title and menu")
    c.key(b"V")
    c.until("For HD set SyncTERM's Screen Mode", 10, "V says why there is no HD")
    c.key(b"O")
    c.until("For HD set SyncTERM's Screen Mode", 10, "and so does Options")
    if c.pastes or c.files:
        c.fail("sent HD art anyway")
    c.hang_up()
print("all passed")
