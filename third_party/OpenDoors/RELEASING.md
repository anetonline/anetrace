# Releasing OpenDoors

Use one reviewed commit for the native SDKs, examples, documentation and
any language packages you intend to ship. Run commands from the repository
root in a clean checkout. The examples use a POSIX shell, Git and GitHub CLI
with `origin` pointing at `RealDeuce/OpenDoors`.

**Rehearse on a branch. A tag can publish immediately.** The
[Release workflow](.github/workflows/release.yml) decides what to publish
from the selected ref, even when started manually.

| Ref | Result after all release checks pass |
| --- | --- |
| Branch selected with Run workflow | Downloadable Actions artifacts with `-dry-run` in the names |
| `v6.4.0-rc1` | Public GitHub prerelease with attested archives |
| `v6.4.0` | Public GitHub release with attested archives |

The versions above are examples. Ordinary branch pushes run CI separately.
Pushing either tag also publishes that Go module version immediately,
even if the GitHub release workflow later fails. Rust and Python registry
uploads are separate.

## 1. Prepare the release commit

- [ ] Compare the changes since the last final tag against the
  [compatibility rules](docs/guides/versioning.md). Increment the major
  version for source breaks, minor for ABI breaks and patch for compatible
  fixes or additions. Check structure layouts, calling conventions, DLL
  ordinals and existing binaries. The MinGW control block layout
  changed after `v6.3.0`. Use the [6.4 upgrade instructions](docs/guides/versioning.md#upgrading-from-63-to-64)
  and rebuild against the new headers and libraries.
- [ ] Set [VERSION](VERSION) to the dotted base version, including for an RC.
  For example, `6.4.0` means `OD_VERSION 0x640` in `include/OpenDoor.h` and
  `6.40` in `src/ODGen.h`, `src/ODRes.rc` and `release/FILE_ID.DIZ`.
  Each component must fit in one hexadecimal digit. For 6.4.x keep
  `ODOORS64`, the `6.4` shared library ABI and the version in all three
  `src/OpenDoor*.def` files. Review these names and export lists on ABI changes.
- [ ] Check the ABI baselines in `tests/acceptance/public_surface_test.c`
  and SDK rejection tests in `rust/tools/test_sdk.py` and `go/tools/test_build.py`.
  Investigate a layout failure before updating any expected values. Keep
  the baselines unchanged for patch releases. The workflows derive the
  DLL and dylib names from `VERSION`.
- [ ] Review the [changelog](CHANGELOG.md) and replace `In preparation`
  with the agreed release date before the final candidate. Update the
  README, reference pages and
  [release notes](release/RELEASE_NOTES.md). GitHub uses that file as the
  release body. Describe compatibility, new SDK requirements, platform limits,
  and which bindings are available in source or on a registry.
- [ ] Match both Rust crate versions in `rust/opendoors-sys/Cargo.toml`
  and `rust/opendoors/Cargo.toml` to `VERSION`. Check the safe crate's
  minimum raw dependency and refresh `rust/Cargo.lock`. After header changes
  regenerate with `python3 rust/tools/bindings.py` and review both platforms
  and the declaration inventory.
- [ ] Match [python/Cargo.toml](python/Cargo.toml) to `VERSION` and refresh
  [python/Cargo.lock](python/Cargo.lock). The Python source distribution
  bundles both Rust crates.
- [ ] Confirm the [root Go module](go.mod) and imports use the major
  version suffix `/v6`. The native tag supplies the Go version.
  Regenerate both MinGW resource objects after changes to the native
  resource script or artwork. Review the objects with the candidate sources.

## 2. Verify locally and review CI

Use fresh build directories, the [native prerequisites](README.md#cmake-builds)
and the tools in [docs/requirements.txt](docs/requirements.txt).
Stop on any failure. Follow the [unit workflow](unit/README.md) for affected
platforms. Release checks require strict coverage with no proposed waivers.

```sh
version=$(cat VERSION)
export PYTHONDONTWRITEBYTECODE=1
python3 tools/check_version.py
python3 tools/test_version.py
python3 tools/check_version.py --tag "v$version-rc1"
python3 tools/check_version.py --tag "v$version"
python3 tools/check_api_docs.py
python3 tools/check_public_contract.py
python3 tools/test_source_release.py
python3 tools/stage_release.py source --destination build/source-release
python3 unit/tools/inventory.py --check
python3 unit/tools/check.py
mkdocs build --strict
mkdocs build --strict -f mkdocs-release.yml -d build/release-docs
cmake -S . -B build/release-check -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_TESTING=ON -DOPENDOORS_WARNINGS_AS_ERRORS=ON \
  -DOPENDOORS_BUILD_LOCAL_DISPLAY=OFF
cmake --build build/release-check --config Release
ctest --test-dir build/release-check -C Release --output-on-failure
```

The source command archives the native paths from the current Git commit.
It ignores staged, unstaged and untracked changes. The default filename is
`OpenDoors-$version-src.tar.gz`. Pass `--asset-version "$version-rc1"` or
`--asset-version "$version-dry-run"` to reproduce the corresponding filename
and top-level directory. The embedded `VERSION` stays at the base version.
To check the source commit, use
`gzip -dc build/source-release/OpenDoors-$version-src.tar.gz | git get-tar-commit-id`.

Rehearse each binding included in the candidate with its own tools. Native
and DOS builds remain independent of these toolchains.

- **C++** — Run `python3 cpp/tools/verify.py` to test the installed
  headers with the static and shared libraries in a relocated SDK.
  Use `--static-mt` for the additional MSVC runtime variant.
- **Rust** — Follow [the Cargo checklist](rust/RELEASING.md) through archive
  inspection. Unset `OPENDOORS_PREFIX` and `OPENDOORS_LINK` first. Run
  `python3 rust/tools/verify.py --bindings all --extended` on a prepared
  maintainer host. Check bundled and installed builds against this commit.
- **Python** — Follow [the Python checklist](python/RELEASING.md#prepare-a-candidate) and run
  `python3 python/tools/verify.py --offline --dist build/python-dist`.
  Review the separate **Python bindings** run for the same SHA and
  [collect one source distribution and the approved wheels](python/RELEASING.md#collect-the-reviewed-files).
  Keep FreeBSD wheels for local use.
- **Go** — Follow [the Go checklist](go/RELEASING.md#prepare-a-candidate).
  Run `python3 go/tools/verify.py --rust --cross-windows` on a prepared
  maintainer host. Review [version selection and CI](go/RELEASING.md#check-version-selection-and-ci)
  for the same SHA before pushing any `v6.*` tag, including an RC.

## 3. Rehearse the exact commit on GitHub

Once the reviewed changes are on the release branch, confirm a clean
`git status --short` and compare the two SHAs below. Substitute the branch
name throughout if releasing from a maintenance branch.

```sh
sha=$(git rev-parse HEAD)
echo "$sha"
git ls-remote origin refs/heads/master
gh run list --commit "$sha"
```

Review build, regression, documentation and relevant binding jobs separately.
Some workflows filter by changed path. Run any missing checks for the
candidate and record platform gaps. Release itself runs the full acceptance
and strict unit suites alongside the packaging jobs.

```sh
gh workflow run release.yml --ref master
gh run list --workflow release.yml --event workflow_dispatch --commit "$sha"
```

Set `run` to the new run ID (for example, `run=123456789`).
Confirm the branch and SHA before accepting the result. If the branch moved,
repeat on the intended revision.

```sh
gh run view "$run" --json headBranch,headSha,event,url
gh run watch "$run" --exit-status
gh run download "$run" --name "OpenDoors-$version-dry-run-release-assets" \
  --dir "build/rehearsal-$run"
```

Expect **13 archives and SHA256SUMS** from the collection job. Check names and contents
against [the staging script](tools/stage_release.py) and the workflow.

| Count | Contents |
| ---: | --- |
| 2 | MSVC x86 and x64, including both static runtimes |
| 3 | MinGW i686, MinGW x86-64 and UCRT64 x86-64 |
| 1 | Open Watcom Win32 x86 for Windows 95 and NT 4.0 |
| 2 | macOS x86-64 and arm64 |
| 3 | DOS large model for Turbo C 2.01 and Open Watcom, plus Open Watcom DOS32 |
| 1 | Offline documentation, C examples, personalities and runtime data |
| 1 | Native C and C++ source, tests, examples, DOS build files and bundled dependencies |

Run `sha256sum -c SHA256SUMS` in the downloaded directory. Extract
`OpenDoors-$version-dry-run-src.tar.gz` outside the checkout. Repeat the
native CMake build and CTest commands there, install into a fresh prefix
and run the [C++ examples and tests](cpp/README.md) against that installation.
The release job also stages the Turbo C inputs from this tree.

Unpack in fresh directories. Check `VERSION`, notices and each SDK's
`BUILDINFO.txt` against the commit, toolchain and target. Open `docs/index.html`
offline from the companion bundle and build its examples using its README.
For the Open Watcom Win32 ZIP, follow its `README.TXT` to link the GUI
example. Check that the workflow built consumers from the extracted SDK
and passed both console and lifecycle tests in the win95 and nt40 Wine
profiles. The archive contains a single static library for both systems.

For a matching CMake SDK, set `prefix` to its absolute extracted root.
Test the [external consumer](tests/package_consumer/CMakeLists.txt) with
the matching compiler and put the SDK's DLL directory on `PATH` on Windows.

```sh
cmake -S tests/package_consumer -B build/consumer-static \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$prefix" -DOPENDOORS_VARIANT=Static
cmake --build build/consumer-static --config Release
ctest --test-dir build/consumer-static -C Release --output-on-failure
```

Repeat for `Shared` and MSVC `StaticMT` using separate build directories
and the runtime flags from the workflow. Check DOS16 examples and both
DOS32 calling conventions against the DOS job logs.

## 4. Publish a candidate, then the final release

**Obtain approval for both native and Go distribution for the exact tag
and SHA before pushing.** Review [Go publication](go/RELEASING.md#publish-when-authorized)
for each RC and the final tag. Check for an existing tag, draft or
published release. The workflow can replace
matching assets on a draft and publish it automatically. It refuses to
replace a published release.

Set `tag="v$version-rc1"` for the first RC or `tag="v$version"` for the
approved final release. Use the saved, rehearsed `sha`.
Confirm the tag is unused locally and on origin and review `gh release list`.

```sh
git tag --list "$tag"
git ls-remote --tags origin "refs/tags/$tag"
gh release list
```

Push only the approved tag. A successful run makes the release public.

```sh
test "$(git rev-parse HEAD)" = "$sha" &&
  python3 tools/check_version.py --tag "$tag" &&
  git tag -a "$tag" "$sha" -m "OpenDoors $tag" &&
  git push origin "refs/tags/$tag"
```

Find the **Release** push run for this tag and SHA. Set `run` to its ID.
Check the published notes, target, prerelease flag, assets and provenance.

```sh
gh run list --workflow release.yml --event push --commit "$sha" \
  --json databaseId,headBranch,headSha,status,url
```

With the new run ID, compare the public files to that run's combined artifact.
Use fresh directories for each attempt. Replace `$run` in the directory
names with a unique suffix when retrying the same run.

```sh
gh run watch "$run" --exit-status
gh release view "$tag" --json url,tagName,isDraft,isPrerelease,assets
(
  set -e
  gh run download "$run" --name "OpenDoors-${tag#v}-release-assets" \
    --dir "build/assets-$run"
  gh release download "$tag" --dir "build/published-$run"
  diff -qr "build/assets-$run" "build/published-$run"
  set -- "build/published-$run"/*
  test "$#" -eq 14
  for file do
    gh attestation verify "$file" --repo RealDeuce/OpenDoors \
      --source-ref "refs/tags/$tag" --source-digest "$sha"
    cmake -E sha256sum "$file"
  done
  cd "build/published-$run"
  sha256sum -c SHA256SUMS
)
```

Repeat the archive and consumer checks on the downloaded files. Record
all 14 successful asset verifications and SHA-256 hashes. If anything changes,
rehearse the new commit and use the next unused RC number. Once the RC
passes review and final publication is approved, set `tag="v$version"`
and repeat this section on the same commit. The final tag rebuilds every
archive. Verify that run and its public downloads independently.

## 5. Publish approved packages and test fresh installs

Use a clean checkout of the verified final tag. Check package names,
ownership, versions and redistribution terms before each upload. Keep
credentials outside the checkout, command arguments and logs.

- **crates.io** — Publish only from the staged workspace as described in
  [the Cargo publication steps](rust/RELEASING.md#publish-when-authorized).
  Dry-run and publish `opendoors-sys` first. Wait for the exact version to
  resolve, then dry-run and publish `opendoors`. Check docs.rs. In a fresh
  application outside the checkout with no SDK overrides, run `cargo add opendoors`,
  build and run Hello locally, then repeat with the executable alone.
- **PyPI** — Follow [the Python publication steps](python/RELEASING.md#publish-when-authorized)
  to upload the approved files. [Compare PyPI hashes and test fresh installs](python/RELEASING.md#verify-the-published-release)
  of the exact Python version on each wheel platform. Run Hello outside
  the checkout.
- **Go** — The shared tag already published the module.
  [Verify the published release](go/RELEASING.md#verify-the-published-release)
  from a fresh application outside the checkout.

Record the SHA, tags, run URLs, hashes, tested platforms, package versions,
installation results and remaining limitations. Update availability statements
and leave an empty Unreleased section ready for the next change.

## Recover from failures

- For a transient runner failure, wait until **all jobs in that run have
  reached a terminal state**, including queued macOS jobs. Inspect
  `gh run view "$run" --log-failed`. For a partial publication, inspect
  the tag, draft and assets first. If safe, use `gh run rerun "$run" --failed`
  and watch the retry to completion.
- For a source or packaging defect, fix and retest on a new commit. Never
  move a public tag or silently replace published artifacts. Issue a new RC
  or maintenance release and document which release it supersedes.
- After a registry timeout check which versions and files are visible before
  retrying. Resume at the first missing step. If a published package is
  defective, document the affected versions and publish a corrected version.
