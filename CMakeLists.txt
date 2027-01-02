cmake_minimum_required(VERSION 3.20)
project(anetrace C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# OpenDoors is vendored as a plain copy of github.com/RealDeuce/OpenDoors
# (6.4.0 and later, without its Go, Rust and Python bindings).  It returns a
# telnet CR at once, so the held-CR patch this door used to carry is gone.
set(OPENDOORS_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/OpenDoors)

# ANetRACE is a console door on every platform.  On Windows it must link
# OpenDoors::StaticConsole: with plain OpenDoors::Static it links fine but
# OpenDoors refuses to start under a console host.
if(WIN32)
    set(OPENDOORS_LINK_TARGET OpenDoors::StaticConsole)
else()
    set(OPENDOORS_LINK_TARGET OpenDoors::Static)
endif()

add_executable(anetrace src/main.c src/seat.c src/files.c src/term.c src/pad.c src/gfx.c src/track.c src/race.c src/profile.c src/ibbs.c src/caps.c src/pal.c src/snd.c src/hd_data.c src/music_data.c)
target_compile_options(anetrace PRIVATE -Wall -Wextra)
if(ANR_TESTING)
    target_compile_definitions(anetrace PRIVATE ANR_TESTING)
endif()
if(WIN32)
    # The resource object only defines resources, so a static library would
    # drop it; add it directly so the local window's toolbar icons appear.
    target_sources(anetrace PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/OpenDoors/src/ODRes.rc)
    target_link_libraries(anetrace PRIVATE winhttp)
else()
    target_link_libraries(anetrace PRIVATE m)
endif()
target_link_libraries(anetrace PRIVATE ${OPENDOORS_LINK_TARGET})
