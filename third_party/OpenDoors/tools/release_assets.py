"""Check the native release matrix before attestation and publication."""

import argparse
import hashlib
import json
from pathlib import Path
import subprocess


def archives(version):
    # Keep these suffixes in sync with the producers in release.yml.
    suffixes = {
        "src.tar.gz", "examples-and-docs.zip",
        "windows-msvc-x86.zip", "windows-msvc-x64.zip",
        "windows-mingw32-i686.zip", "windows-mingw64-x86_64.zip",
        "windows-ucrt64-x86_64.zip", "windows-openwatcom-x86.zip",
        "macos-x86_64-10.13.tar.gz", "macos-arm64-11.0.tar.gz",
        "dos-openwatcom-large.zip", "dos32-openwatcom.zip",
        "dos-turboc-2.01-large.zip",
    }
    return {f"OpenDoors-{version}-{suffix}" for suffix in suffixes}


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def check_names(names, expected, partial=False):
    actual = set(names)
    if len(actual) != len(names):
        raise ValueError("duplicate release asset names")
    if actual - expected:
        raise ValueError(f"unexpected release assets: {sorted(actual - expected)}")
    if not partial and expected - actual:
        raise ValueError(f"missing release assets: {sorted(expected - actual)}")


def local_files(directory, version, include_sums):
    expected = archives(version)
    if include_sums:
        expected.add("SHA256SUMS")
    check_names([p.name for p in directory.iterdir()], expected)
    files = {}
    for name in sorted(expected):
        path = directory / name
        if path.is_symlink() or not path.is_file() or not path.stat().st_size:
            raise ValueError(f"empty or invalid release asset: {name}")
        files[name] = digest(path)
    return files


def checksums(files):
    return "".join(f"{value}  {name}\n" for name, value in files.items()
                   if name != "SHA256SUMS").encode("ascii")


def collect(directory, version):
    files = local_files(directory, version, include_sums=False)
    (directory / "SHA256SUMS").write_bytes(checksums(files))


def gh(*args):
    return subprocess.check_output(["gh", *args], text=True)


def pages(endpoint):
    data = gh("api", "--paginate", "--slurp",
              "repos/{owner}/{repo}/releases" + endpoint + "?per_page=100")
    return [item for page in json.loads(data) for item in page]


def draft_id(tag):
    # A failed lookup must never be treated as permission to create a release.
    matches = [r for r in pages("") if r["tag_name"] == tag]
    if not matches:
        return None
    if len(matches) != 1 or matches[0]["draft"] is not True:
        raise ValueError(f"expected one unpublished draft for {tag}")
    return matches[0]["id"]


def publish(directory, tag):
    version = tag.removeprefix("v")
    files = local_files(directory, version, include_sums=True)
    if (directory / "SHA256SUMS").read_bytes() != checksums(files):
        raise ValueError("release archives changed after collection")

    options = ["--draft", "--title", f"OpenDoors {version}",
               "--notes-file", "release/RELEASE_NOTES.md",
               "--prerelease=" + ("true" if "-rc" in tag else "false")]
    existing = draft_id(tag)
    if existing is None:
        gh("release", "create", tag, "--verify-tag", *options)
    else:
        # A retry may have only a subset of the files. Do not remove or
        # overwrite anything if a maintainer needs to review extra assets.
        check_names([a["name"] for a in pages(f"/{existing}/assets")],
                    set(files), partial=True)
        gh("release", "edit", tag, *options)

    gh("release", "upload", tag, "--clobber", *(directory / name for name in files))
    current = draft_id(tag)
    if current is None or (existing is not None and current != existing):
        raise ValueError(f"draft changed during upload for {tag}")
    assets = pages(f"/{current}/assets")
    check_names([asset["name"] for asset in assets], set(files))
    for asset in assets:
        name = asset["name"]
        if asset["state"] != "uploaded" or asset["size"] != (directory / name).stat().st_size:
            raise ValueError(f"incomplete upload: {name}")
        if asset.get("digest") and asset["digest"] != "sha256:" + files[name]:
            raise ValueError(f"digest mismatch: {name}")
    gh("release", "edit", tag, "--draft=false")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument("--collect", metavar="VERSION")
    action.add_argument("--publish", metavar="TAG")
    args = parser.parse_args()
    if args.collect:
        collect(Path("dist"), args.collect)
    elif args.publish:
        publish(Path("dist"), args.publish)
