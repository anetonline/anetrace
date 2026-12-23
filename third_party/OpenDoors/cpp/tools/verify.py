#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-2.0-or-later
"""Build a hosted SDK and test independent consumers of its relocated contents."""
import argparse
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]


def run(*args, env, timeout=300):
    print("+", *args, flush=True)
    subprocess.run(args, check=True, env=env, timeout=timeout)


def build(source, build_dir, env, *flags):
    run("cmake", "-S", source, "-B", build_dir, "-DCMAKE_BUILD_TYPE=Release",
        *flags, env=env)
    run("cmake", "--build", build_dir, "--config", "Release", "--parallel", "4", env=env)


def guide_example(work, sdk, env):
    guide = (ROOT / "docs/guides/cpp.md").read_text(encoding="utf-8")
    source = work / "hello"
    source.mkdir()
    for language, file in (("cpp", "hello.cpp"), ("cmake", "CMakeLists.txt")):
        code = guide.split("```" + language + "\n", 1)[1].split("\n```", 1)[0]
        (source / file).write_text(code + "\n", encoding="utf-8")
    directory = work / "guide"
    build(source, directory, env, f"-DOpenDoors_DIR={sdk / 'lib/cmake/OpenDoors'}")
    hello, = directory.rglob("hello.exe" if os.name == "nt" else "hello")
    run(sys.executable, ROOT / "cpp/tests/examples.py", hello, "remote", env=env)


def verify(work, options):
    print(platform.platform(), platform.machine(), flush=True)
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE="1", TMPDIR=str(work),
               TMP=str(work), TEMP=str(work))
    for name in ("OpenDoors_DIR", "OpenDoors_ROOT", "CMAKE_PREFIX_PATH"):
        env.pop(name, None)
    run(sys.executable, ROOT / "cpp/tools/check_contract.py", env=env)
    stage = work / "stage"
    native = work / "native"
    variants = ["Static", "Shared"]
    flags = []
    if options.static_mt:
        variants.append("StaticMT")
        flags.append("-DOPENDOORS_BUILD_MSVC_STATIC_MT=ON")
    # Installation must not depend on a working C++ compiler.
    build(ROOT, native, dict(env, CXX="no-cxx-for-the-c-sdk"), "-DBUILD_TESTING=OFF",
          "-DOPENDOORS_BUILD_EXAMPLES=ON", f"-DCMAKE_INSTALL_PREFIX={stage}",
          "-DCMAKE_INSTALL_LIBDIR=lib", *flags)
    run("cmake", "--install", native, "--config", "Release", env=env)
    vote, = (native / "bin").rglob("ex_vote.exe" if os.name == "nt" else "ex_vote")
    archive = shutil.make_archive(str(work / "sdk"), "zip" if os.name == "nt" else "gztar",
                                  root_dir=stage)
    shutil.rmtree(stage)
    sdk = work / "relocated sdk"
    shutil.unpack_archive(archive, sdk)
    for header in (ROOT / "include").rglob("*.hpp"):
        installed = sdk / header.relative_to(ROOT)
        if installed.read_bytes() != header.read_bytes():
            raise RuntimeError(f"incorrect SDK header {installed}")

    lib = sdk / "lib"
    symbol_flags = []
    if os.name == "nt":
        # The Visual Studio generator can find link.exe outside PATH.
        for line in (native / "CMakeCache.txt").read_text(encoding="utf-8").splitlines():
            if line.startswith("CMAKE_LINKER:FILEPATH=") and line.lower().endswith("link.exe"):
                symbol_flags = ["--linker", line.split("=", 1)[1]]
        env["PATH"] = str(sdk / "bin") + os.pathsep + env["PATH"]
        library = next((sdk / "bin").glob("ODoors*.dll"))
    elif sys.platform == "darwin":
        env["DYLD_LIBRARY_PATH"] = str(lib)
        library = lib / "libODoors.dylib"
    else:
        env["LD_LIBRARY_PATH"] = str(lib)
        library = lib / "libODoors.so"
    run(sys.executable, ROOT / "tools/check_public_symbols.py", "--platform",
        "windows" if os.name == "nt" else "unix", library, *symbol_flags, env=env)
    guide_example(work, sdk, env)
    # Copy only the consumers so neither project can include checkout headers.
    consumers = work / "external"
    shutil.copytree(ROOT / "cpp", consumers / "cpp", ignore=shutil.ignore_patterns(
        "build", "__pycache__", "tools"))
    shutil.copytree(ROOT / "tests/package_consumer", consumers / "legacy")
    shutil.copy2(ROOT / "tests/link_smoke.c", consumers)
    for variant in variants:
        for name in ("legacy", "cpp"):
            directory = work / f"{name}-{variant}"
            flags = [f"-DOpenDoors_DIR={lib / 'cmake/OpenDoors'}",
                     f"-DOPENDOORS_VARIANT={variant}"]
            if name == "cpp":
                flags.append(f"-DOPENDOORS_C_VOTE={vote}")
            if name == "cpp" and options.sanitize:
                flags.append("-DCMAKE_CXX_FLAGS=-fsanitize=address,undefined "
                             "-fno-sanitize-recover=all -fno-omit-frame-pointer")
            if name == "legacy" and variant == "StaticMT":
                flags.append("-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded")
            build(consumers / name, directory, env, *flags)
            if name == "cpp":
                # Compare the shared doors with native screen transcripts as
                # well as exercising the C++-specific CTest scenarios.
                hello, = directory.rglob("hello.exe" if os.name == "nt" else "hello")
                run(sys.executable, ROOT / "rust/tools/test_examples.py",
                    "--bin", hello.parent, "--c-vote", vote,
                    "Examples.test_binary", "Examples.test_c_screens",
                    "Examples.test_local_dates", "Examples.test_ski",
                    "Examples.test_vote", "Examples.test_vote_menu",
                    "Examples.test_vote_pages", env=env)
                run("ctest", "--test-dir", directory, "-C", "Release", "-V",
                    "-R", "^consumer$", "--no-tests=error", env=env)
            run("ctest", "--test-dir", directory, "-C", "Release", "--output-on-failure",
                "--no-tests=error", "-j", "4", env=env)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--static-mt", action="store_true", help="also test the MSVC static CRT")
    parser.add_argument("--sanitize", action="store_true", help="instrument C++ with ASan and UBSan")
    options = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="opendoors-cpp-") as directory:
        verify(Path(directory).resolve(), options)


if __name__ == "__main__":
    main()
