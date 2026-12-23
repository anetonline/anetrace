# C++ SDK release checklist

This is an unpublished part of the hosted SDK. The [native release
process](../RELEASING.md) controls versions, authorization and publication.
There is no separate C++ binary or package version.

## Check the candidate

- [ ] Start from the intended revision with matching headers and libraries.
      Review the [plan](../docs/development/cpp-implementation-plan.md),
      [guide](../docs/guides/cpp.md) and any C contract changes. Run
      `python3 cpp/tools/check_contract.py` and check the native public
      symbol list. Keep legacy C/C++ consumers and DOS staging intact.
- [ ] Run `python3 cpp/tools/verify.py` with installed tools and no downloads.
      On MSVC add `--static-mt`. Run `--sanitize` with a supported Clang
      toolchain. Record target, architecture, compiler, standard library,
      configuration, linkage, warnings and results in [verification](VERIFICATION.md).
- [ ] Review native CI execution on FreeBSD, Linux GCC and Clang, macOS
      Apple Clang, and Windows MSVC and MinGW console builds. Record
      cross-linking separately. Resolve skipped, timed-out and failing
      cases. Review the native selector and platform jobs, inventory,
      strict unit ownership and coverage checks. Leave all coverage gates
      in force.
- [ ] Build both manuals in strict mode and check the application guide
      against a clean install. Review startup and shutdown limitations,
      text encodings, partial sends, data compatibility and recovery.

## Check the actual archives before distribution

- [ ] Extract each hosted SDK into a fresh directory. Compare
      `include/opendoors.hpp` and every header under `include/opendoors/`
      with the candidate. Check the native headers, CMake exports, import
      libraries, runtime files and license. Do not add the C++ tree to
      the DOS distribution.
- [ ] Build the [standalone project](README.md) against that prefix with
      testing enabled. Use separate build directories for Static, Shared
      and applicable StaticMT variants. Supply the matching native Vote
      via `-DOPENDOORS_C_VOTE=/path/to/ex_vote`. Put the extracted runtime
      first on the loader path. Run `ctest --test-dir BUILD -C Release
      --output-on-failure` for each variant. Check the loaded library
      path, installed package consumer, local Hello, inherited remote
      sessions, shared Vote records, SKI2 and ODBIN1 fixtures.
- [ ] Verify distribution instructions include applicable license and
      notices, matching runtime dependencies and a way to relink static
      applications with a replacement library. Rebuild applications when
      changing inline definitions or moving to another native ABI.
- [ ] Record archive identities and outstanding gaps before requesting
      release approval. The offline harness creates disposable archives
      and publishes nothing.
