"""Check the native release archive against the committed source tree."""

import subprocess
import sys
import tarfile
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


class SourceRelease(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.work = Path(temp.name)
        self.version = subprocess.check_output(
            ["git", "show", "HEAD:VERSION"], cwd=ROOT, text=True).strip()

    def stage(self, destination, *args):
        return subprocess.run(
            [sys.executable, ROOT / "tools/stage_release.py", "source",
             "--destination", self.work / destination, *args],
            cwd=self.work, capture_output=True, text=True)

    def test_native_payload(self):
        result = self.stage("dist")
        self.assertEqual(result.returncode, 0, result.stderr)
        root = f"OpenDoors-{self.version}"
        with tarfile.open(self.work / "dist" / f"{root}-src.tar.gz") as archive:
            revision = subprocess.check_output(
                ["git", "rev-parse", "HEAD"], cwd=ROOT, text=True).strip()
            self.assertEqual(archive.pax_headers.get("comment"), revision)
            files = {entry.name for entry in archive if entry.isfile()}
            self.assertTrue(all(name.startswith(root + "/") for name in files))
            names = {name[len(root) + 1:] for name in files}
            for path in (
                "VERSION", "LICENSE", "README.md", "CMakeLists.txt", "GNUmakefile",
                "cmake/opendoors.pc.in", "include/OpenDoor.h", "include/ODStat.h",
                "include/opendoors.hpp", "include/opendoors/detail/console.hpp",
                "src/ODCore.c", "src/ODRes.rc", "src/Toolbar.bmp", "src/ODSwap.asm",
                "examples/data/door.cfg", "tests/acceptance/public-contract.json",
                "cpp/CMakeLists.txt", "cpp/examples/hello.cpp", "cpp/tests/consumer.cpp",
                "dos/CMakeLists.txt", "tools/turboc/TCBUILD.BAT", "licenses/DOS32A.txt",
                "tools/local-display/CMakeLists.txt", "third_party/st_console/LICENSE",
                "third_party/st_console/src/text/unicode_text/LICENSE.UNICODE",
                "third_party/trio/README", "third_party/trio/trio.c",
            ):
                self.assertIn(path, names)
            self.assertTrue(archive.getmember(f"{root}/tools/turboc/stage").mode & 0o111)
            self.assertEqual(archive.extractfile(f"{root}/src/ODCore.c").read(),
                             subprocess.check_output(["git", "show", "HEAD:src/ODCore.c"],
                                                     cwd=ROOT))
            excluded = {"go", "go.mod", "sources.go", "python", "rust", "unit",
                        "historic", "docs", ".github", ".git", "build", "site"}
            self.assertFalse(excluded & {path.split("/")[0] for path in names})

    def test_reproducible_candidate_and_rehearsal(self):
        for suffix in ("-rc1", "-dry-run"):
            version = self.version + suffix
            name = f"OpenDoors-{version}-src.tar.gz"
            for dest in ("first", "second"):
                result = self.stage(dest, "--asset-version", version)
                self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual((self.work / "first" / name).read_bytes(),
                             (self.work / "second" / name).read_bytes())
            with tarfile.open(self.work / "first" / name) as archive:
                self.assertEqual(archive.extractfile(f"OpenDoors-{version}/VERSION")
                                 .read().decode().strip(), self.version)

    def test_reject_wrong_version(self):
        for version in ("999.0.0", self.version + "-rc0"):
            result = self.stage("dist", "--asset-version", version)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("invalid source archive version", result.stderr)
        self.assertFalse(list(self.work.rglob("*.tar.gz")))


if __name__ == "__main__":
    unittest.main()
