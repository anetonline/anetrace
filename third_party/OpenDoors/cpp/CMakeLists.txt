cmake_minimum_required(VERSION 3.20)
project(OpenDoorsCpp LANGUAGES CXX)
include(CTest)

set(OPENDOORS_VARIANT Static CACHE STRING "Installed SDK library")
set_property(CACHE OPENDOORS_VARIANT PROPERTY STRINGS Static Shared StaticMT)
set(component ${OPENDOORS_VARIANT})
if(WIN32)
    string(APPEND component Console)
endif()
if(MSVC AND OPENDOORS_VARIANT STREQUAL "StaticMT")
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
find_package(OpenDoors 6.4 CONFIG REQUIRED COMPONENTS ${component})

function(door_program name)
    add_executable(${name} ${ARGN})
    target_link_libraries(${name} PRIVATE OpenDoors::${component})
    target_compile_features(${name} PRIVATE cxx_std_20)
    set_target_properties(${name} PROPERTIES CXX_EXTENSIONS OFF)
    if(MSVC)
        target_compile_options(${name} PRIVATE /W4 /utf-8 /permissive- /Zc:__cplusplus)
    else()
        target_compile_options(${name} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

door_program(hello examples/hello.cpp)
door_program(binary examples/binary.cpp)
door_program(vote examples/vote.cpp)
door_program(ski examples/ski.cpp)

if(BUILD_TESTING)
    door_program(consumer tests/consumer.cpp tests/other.cpp)
    target_link_libraries(consumer PRIVATE ${CMAKE_DL_LIBS})
    if(OPENDOORS_VARIANT STREQUAL "Shared")
        add_test(NAME consumer COMMAND consumer "$<TARGET_FILE:OpenDoors::Shared>")
    else()
        add_test(NAME consumer COMMAND consumer)
    endif()
    door_program(codec tests/codec.cpp)
    add_test(NAME codec COMMAND codec)

    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    find_package(Threads REQUIRED)
    function(door_tests script target)
        foreach(scenario IN LISTS ARGN)
            add_test(NAME ${target}.${scenario}
                COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/${script}.py"
                        "$<TARGET_FILE:${target}>" "${scenario}")
            set_tests_properties(${target}.${scenario} PROPERTIES TIMEOUT 20)
        endforeach()
    endfunction()
    door_program(lifecycle tests/lifecycle.cpp tests/reopen.cpp)
    target_link_libraries(lifecycle PRIVATE Threads::Threads)
    door_tests(session lifecycle finish hangup scope unwind run race automatic fatal handoff destroy)
    # Compile against real declarations but supply deterministic native calls
    # in this executable alone, including failed initialization and shutdown.
    add_executable(native_failure tests/native_failure.cpp)
    target_compile_features(native_failure PRIVATE cxx_std_20)
    target_include_directories(native_failure PRIVATE
        "$<TARGET_PROPERTY:OpenDoors::${component},INTERFACE_INCLUDE_DIRECTORIES>")
    target_compile_definitions(native_failure PRIVATE OD_WIN32_STATIC OD_WINDOWS_CONSOLE)
    target_link_libraries(native_failure PRIVATE Threads::Threads)
    door_tests(session native_failure startup shutdown both stale disconnect carrier_error lost partial interrupted log_open bitmap callbacks interleaved window_late window_callback)

    door_program(caller tests/caller.cpp)
    door_tests(session caller config door32 gap bbsdev doordrop deadline cleanup double_failure)

    door_program(capabilities tests/capabilities.cpp)
    door_tests(session capabilities extended startup)
    door_tests(remote capabilities interactive)

    door_program(display tests/display.cpp)
    door_tests(session display local_screen)
    if(UNIX)
        door_tests(session display local_encoding)
    endif()
    door_tests(remote display screen cp437 utf8 plain file)

    door_program(input tests/input.cpp)
    door_tests(session input local_input input_exit idle)
    if(UNIX)
        door_tests(session input stdio)
    endif()
    door_tests(remote input keys lines deadline fragmented lossy lost)

    door_tests(examples binary empty maximum split oversize timeout mode_change)
    door_tests(examples hello help remote)
    if(UNIX)
        door_tests(examples hello local)
    endif()

    door_program(transport tests/transport.cpp)
    door_tests(session transport suppression)
    door_tests(remote transport raw none rx tx both)

    door_program(services tests/services.cpp)
    door_tests(session services notify warning reserve)
    door_tests(remote services menu contention)

    door_program(slalom tests/slalom.cpp)
    add_test(NAME slalom COMMAND slalom)
    door_tests(examples ski ansi plain load corrupt)

    add_test(NAME ski.scores
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/scores.py"
                "$<TARGET_FILE:services>" "$<TARGET_FILE:ski>" "$<TARGET_FILE:ski>")
    set_tests_properties(ski.scores PROPERTIES TIMEOUT 35)

    door_program(records tests/records.cpp)
    add_test(NAME records COMMAND records)
    door_tests(vote vote append errors contention last_answer)
    set(OPENDOORS_C_VOTE "" CACHE FILEPATH "Optional C Vote interoperability test executable")
    if(OPENDOORS_C_VOTE)
        add_test(NAME vote.interop
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/vote.py"
                    "$<TARGET_FILE:vote>" interop "${OPENDOORS_C_VOTE}")
        set_tests_properties(vote.interop PROPERTIES TIMEOUT 35)
        foreach(scenario IN ITEMS same_question different_questions creator)
            foreach(first IN ITEMS native binding)
                set(first_vote "${OPENDOORS_C_VOTE}")
                if(first STREQUAL "binding")
                    set(first_vote "$<TARGET_FILE:vote>")
                endif()
                add_test(NAME vote.${scenario}.${first}
                    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/vote.py"
                        "${first_vote}" ${scenario} "${OPENDOORS_C_VOTE}")
                set_tests_properties(vote.${scenario}.${first} PROPERTIES TIMEOUT 35)
            endforeach()
        endforeach()
    endif()
endif()
