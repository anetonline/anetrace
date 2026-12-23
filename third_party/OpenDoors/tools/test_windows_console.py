"""Package the Open Watcom Win32 SDK and test the extracted ZIP under Wine."""

import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CFLAGS = ["-bt=nt", "-bm", "-3r", "-zq", "-za99", "-dWIN32", "-dOD_WIN32_STATIC"]


def watcom(*command, cwd):
    env = os.environ.copy()
    # Watcom uses DISPLAY for compiler settings, not the X server.
    env.pop("DISPLAY", None)
    watcom_root = Path(env["WATCOM"])
    env["INCLUDE"] = os.pathsep.join(str(watcom_root / d) for d in ("h/nt", "h"))
    subprocess.run(command, cwd=cwd, env=env, check=True)


def package_sdk(work, name, toolchain):
    manifest = json.loads((ROOT / "unit/sources.json").read_text())
    objects = []
    for item in manifest["sources"]:
        # The optional st_console backend is outside the native Win32 SDK.
        if "windows" not in item["platforms"] or item["path"] == "src/ODDisplayConsole.c":
            continue
        source = ROOT / item["path"]
        obj = source.stem + ".obj"
        watcom("wcc386", *CFLAGS, "-dHAS_INTTYPES_H", "-dOPENDOORS_HAVE_VSNPRINTF=1",
               f"-i={ROOT / 'include'}", f"-i={ROOT / 'src'}", f"-fo={obj}",
               str(source), cwd=work)
        objects.append("+" + obj)
    # Strip build-machine paths and header dependency records from the SDK.
    watcom("wlib", "-q", "-b", "-n", "-c", "-t", "-zld", "ODWin32.lib",
           *objects, cwd=work)
    watcom("wrc", "-q", "-r", "-bt=nt", f"-fo={work / 'ODRes.res'}",
           "ODRes.rc", cwd=ROOT / "src")
    subprocess.run([
        sys.executable, str(ROOT / "tools/stage_release.py"), "win32",
        "--library", "ODWin32.lib", "--resources", "ODRes.res",
        "--destination", name, "--platform", "Windows 95 and Windows NT 4.0",
        "--architecture", "x86", "--toolchain", toolchain,
        "--runtime", "Win32 static, multithreaded (-bm), register (-3r), Winsock 1",
    ], cwd=work, check=True)
    return Path(shutil.make_archive(str(work / name), "zip", work, name))


def build_consumers(sdk):
    # All consumers use the shipped response file, headers and library.
    # Only the private console regression needs a source-tree header.
    for program, source, flags in (
        ("hello", "examples/ex_hello.c", []),
        ("life", ROOT / "tests/acceptance/lifecycle_test.c", ["-dOD_WINDOWS_CONSOLE"]),
        ("odcon", ROOT / "tests/windows_console_encoding_test.c", [f"-i={ROOT / 'src'}"]),
    ):
        watcom("wcc386", *CFLAGS, *flags, "-i=include", f"-fo={program}.obj",
               str(source), cwd=sdk)
        runtime = [] if program == "hello" else ["runtime", "console=4.0"]
        watcom("wlink", "system", "win95", "option", "quiet", *runtime,
               "name", program + ".exe", "file", program + ".obj", "@odoors.rsp",
               cwd=sdk)


def run_profile(sdk, prefix, profile):
    print(f"Testing Wine profile {profile}", flush=True)
    env = dict(os.environ, WINEPREFIX=str(prefix), WINEARCH="win32",
               WINEDLLOVERRIDES="mscoree,mshtml=", WINEDEBUG="-all")
    for exe in ("odcon.exe", "life.exe"):
        subprocess.run([
            "wine", "reg", "add", rf"HKCU\Software\Wine\AppDefaults\{exe}",
            "/v", "Version", "/d", profile, "/f",
        ], env=env, cwd=sdk, check=True, timeout=120)
    # AllocConsole replaces standard handles. Require a fresh completion
    # marker even when Wine returns zero after an application crash.
    log = sdk / "console.log"
    log.unlink(missing_ok=True)
    result = subprocess.run(["wine", "odcon.exe", profile], cwd=sdk,
                            env=env, timeout=60)
    output = log.read_text() if log.exists() else ""
    print(output, end="", flush=True)
    if result.returncode or f"PASS {profile} " not in output:
        raise RuntimeError(f"{profile} failed, Wine exit code {result.returncode}")
    subprocess.run(["wine", "life.exe"], cwd=sdk, env=env, timeout=60, check=True)
    print(f"PASS {profile} public lifecycle", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, default=ROOT / "build/win32-console")
    version = (ROOT / "VERSION").read_text().strip()
    parser.add_argument("--asset-version", default=version + "-dry-run")
    parser.add_argument("--toolchain", default="Open Watcom 2.0")
    args = parser.parse_args()
    pattern = re.escape(version) + r"(?:-dry-run|-rc[1-9][0-9]*)?"
    if not re.fullmatch(pattern, args.asset_version):
        parser.error("expected the current version, a release candidate or a dry run")
    name = f"OpenDoors-{args.asset_version}-windows-openwatcom-x86"
    build = args.build.resolve()
    build.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=build) as directory:
        work = Path(directory)
        archive = package_sdk(work, name, args.toolchain)
        sdk = work / "extracted" / name
        shutil.unpack_archive(archive, sdk.parent)
        for required in ("BUILDINFO.txt", "VERSION", "README.TXT", "include/ODStat.h",
                         "licenses/OpenDoors.txt", "lib/ODRes.res"):
            if not (sdk / required).stat().st_size:
                raise RuntimeError(f"empty SDK file: {required}")
        build_consumers(sdk)
        failed = False
        for profile in ("win95", "nt40"):
            try:
                run_profile(sdk, build / "wine", profile)
            except (RuntimeError, subprocess.SubprocessError) as error:
                print(error, file=sys.stderr)
                failed = True
        if failed:
            return 1
        print(archive.replace(build / archive.name))
    return 0


if __name__ == "__main__":
    sys.exit(main())
