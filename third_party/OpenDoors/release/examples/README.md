# OpenDoors examples

These examples consume an installed OpenDoors 6.4 SDK. Set
`CMAKE_PREFIX_PATH` to the extracted SDK and choose one of its exported
targets:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH=/path/to/opendoors \
  -DOPENDOORS_EXAMPLE_VARIANT=Shared
cmake --build build --config Release
```

For the Open Watcom Win32 SDK, follow the `README.TXT` in that ZIP to
compile and link C examples with `wcc386` and `wlink`.

`Shared` and `Static` are available in every CMake desktop SDK.
`StaticMT` is available in MSVC SDKs. When you select `StaticMT`, the
examples automatically use the static C runtime. Use `--config Release`
with the release SDK (`/MT`). A Debug build (`/MTd`) requires a matching
Debug SDK.

For your own CMake target, set the runtime on the executable as well.

```cmake
target_link_libraries(mydoor PRIVATE OpenDoors::StaticMT)
set_property(TARGET mydoor PROPERTY MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>")
```

The `ex_vote` target enables its multi-node sidecar locking and uses a fixed,
little-endian data format which can be shared across supported targets.

The `personalities` directory contains the standard DOS personality modules.
They use only `OpenDoor.h` and `ODStat.h`, and are intended as examples for
authors replacing or extending the DOS local status display. Compile them in
the same large memory model as the supplied DOS library.
