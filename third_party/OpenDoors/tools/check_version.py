#!/usr/bin/env python3
"""Check that every OpenDoors version representation agrees with VERSION."""

import argparse
import re
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def read(path):
    return (ROOT / path).read_text(encoding="utf-8")


def require(pattern, path, description):
    if re.search(pattern, read(path), re.MULTILINE) is None:
        raise SystemExit(f"{path}: missing or incorrect {description}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--tag", help="also validate a release tag")
    args = parser.parse_args()

    version = read("VERSION").strip()
    match = re.fullmatch(r"(\d+)\.(\d+)\.(\d+)", version)
    if match is None:
        raise SystemExit("VERSION must contain major.minor.patch")

    major, minor, patch = (int(value) for value in match.groups())
    if any(value > 15 for value in (major, minor, patch)):
        raise SystemExit("OD_VERSION only supports single hexadecimal digits")

    compact = f"{major}.{minor}{patch}"
    abi = f"{major}{minor}"
    encoded = f"0x{major:X}{minor:X}{patch:X}"

    require(rf"^#define OD_VERSION\s+{re.escape(encoded)}$", "include/OpenDoor.h",
            "OD_VERSION")
    require(rf'^#define OD_DLL_NAME\s+"ODOORS{abi}"$', "src/ODGen.h",
            "OD_DLL_NAME")
    require(rf"OpenDoors {re.escape(compact)}", "src/ODGen.h",
            "compact version text")
    require(rf"OpenDoors {re.escape(compact)}", "src/ODRes.rc",
            "resource version text")
    require(rf"^OpenDoors {re.escape(compact)}\b", "release/FILE_ID.DIZ",
            "FILE_ID.DIZ version")

    require(rf"^# OpenDoors {re.escape(version)}$", "release/RELEASE_NOTES.md",
            "release notes heading")

    # Native source archives omit the binding trees and their toolchains.
    if (ROOT / "go").is_dir():
        require(rf"^module github\.com/RealDeuce/OpenDoors/v{major}$", "go.mod",
                "Go module path")
    if (ROOT / "python").is_dir():
        require(rf'^version = "{re.escape(version)}"$', "python/Cargo.toml",
                "Python package version")
    if (ROOT / "rust").is_dir():
        require(rf'^version = "{re.escape(version)}"$', "rust/opendoors-sys/Cargo.toml",
                "raw crate version")
        require(rf'^version = "{re.escape(version)}"$', "rust/opendoors/Cargo.toml",
                "safe crate version")
        for platform in ("unix", "windows"):
            require(rf"^pub const OD_VERSION: u32 = {int(encoded, 16)};$",
                    f"rust/opendoors-sys/src/{platform}.rs", "generated OD_VERSION")

    for definition in ("OpenDoor.def", "OpenDoor64.def", "OpenDoorMinGW.def"):
        path = f"src/{definition}"
        require(rf"^LIBRARY ODOORS{abi}$", path, "DLL ABI name")
        require(rf"^VERSION {major}\.{minor}$", path, "DLL version")

    if args.tag is not None:
        tag_pattern = rf"v{re.escape(version)}(?:-rc[1-9][0-9]*)?"
        if re.fullmatch(tag_pattern, args.tag) is None:
            raise SystemExit(
                f"tag {args.tag!r} does not match {version} or an rc tag")

    print(
        f"OpenDoors {version}: display {compact}, OD_VERSION {encoded}, "
        f"ABI ODOORS{abi}")


if __name__ == "__main__":
    main()
