cmake_minimum_required(VERSION 3.20)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(OpenDoorsAcceptance LANGUAGES C CXX)
    include(CTest)
    set(OPENDOORS_VARIANT "Shared" CACHE STRING
        "Installed OpenDoors target to test")
    find_package(OpenDoors 6.4 CONFIG REQUIRED COMPONENTS ${OPENDOORS_VARIANT})
    set(OPENDOORS_ACCEPTANCE_LIBRARY "OpenDoors::${OPENDOORS_VARIANT}")
elseif(NOT DEFINED OPENDOORS_ACCEPTANCE_LIBRARY)
    if(TARGET OpenDoors::Static)
        set(OPENDOORS_ACCEPTANCE_LIBRARY OpenDoors::Static)
    else()
        set(OPENDOORS_ACCEPTANCE_LIBRARY OpenDoors::Shared)
    endif()
endif()

option(OPENDOORS_ACCEPTANCE_EXTENDED
    "Run transport-driven interactive acceptance scenarios" OFF)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

function(opendoors_acceptance_library_path name)
    if(WIN32)
        if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.22)
            set_tests_properties("${name}" PROPERTIES
                ENVIRONMENT_MODIFICATION
                    "PATH=path_list_prepend:$<TARGET_FILE_DIR:${OPENDOORS_ACCEPTANCE_LIBRARY}>")
        else()
            set_tests_properties("${name}" PROPERTIES
                ENVIRONMENT
                    "PATH=$<TARGET_FILE_DIR:${OPENDOORS_ACCEPTANCE_LIBRARY}>")
        endif()
    endif()
endfunction()

function(opendoors_acceptance_test name source)
    add_executable("opendoors_acceptance_${name}" "${source}")
    target_link_libraries("opendoors_acceptance_${name}"
        PRIVATE "${OPENDOORS_ACCEPTANCE_LIBRARY}")
    target_include_directories("opendoors_acceptance_${name}"
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    set_target_properties("opendoors_acceptance_${name}" PROPERTIES
        C_STANDARD 90
        C_STANDARD_REQUIRED TRUE
        C_EXTENSIONS TRUE)
    add_test(NAME "acceptance.${name}"
        COMMAND "opendoors_acceptance_${name}" ${ARGN})
    set_tests_properties("acceptance.${name}" PROPERTIES TIMEOUT 20)
    opendoors_acceptance_library_path("acceptance.${name}")
endfunction()

opendoors_acceptance_test(public_surface public_surface_test.c)
opendoors_acceptance_test(lifecycle lifecycle_test.c)
foreach(operation IN ITEMS answer input popup chat)
    add_test(NAME "acceptance.lifecycle_${operation}"
        COMMAND opendoors_acceptance_lifecycle "${operation}")
    set_tests_properties("acceptance.lifecycle_${operation}" PROPERTIES TIMEOUT 10)
    opendoors_acceptance_library_path("acceptance.lifecycle_${operation}")
endforeach()
opendoors_acceptance_test(lifecycle_init_exit lifecycle_init_exit_test.c)
opendoors_acceptance_test(command_line command_line_test.c)
opendoors_acceptance_test(screen screen_test.c)
if(WIN32)
    target_link_libraries(opendoors_acceptance_screen PRIVATE ws2_32)
    opendoors_acceptance_test(spawn_socket spawn_transport_test.c)
    target_link_libraries(opendoors_acceptance_spawn_socket PRIVATE ws2_32)
    opendoors_acceptance_test(windows_chat windows_chat_test.c)
    set_target_properties(opendoors_acceptance_windows_chat PROPERTIES
        WIN32_EXECUTABLE TRUE)
    opendoors_acceptance_test(windows_screen windows_screen_test.c)
    set_target_properties(opendoors_acceptance_windows_screen PROPERTIES
        WIN32_EXECUTABLE TRUE)
    target_link_libraries(opendoors_acceptance_windows_screen PRIVATE ws2_32)
    add_test(NAME acceptance.windows_screen_wide
        COMMAND opendoors_acceptance_windows_screen wide)
    set_tests_properties(acceptance.windows_screen_wide PROPERTIES TIMEOUT 20)
    opendoors_acceptance_library_path(acceptance.windows_screen_wide)
    opendoors_acceptance_test(windows_thread_handoff
        windows_thread_handoff_test.c)
    set_target_properties(opendoors_acceptance_windows_thread_handoff
        PROPERTIES WIN32_EXECUTABLE TRUE)

    add_executable(opendoors_acceptance_windows_gui_parser_mismatch
        windows_gui_parser_mismatch_test.c)
    target_link_libraries(opendoors_acceptance_windows_gui_parser_mismatch
        PRIVATE "${OPENDOORS_ACCEPTANCE_LIBRARY}")
    set(_opendoors_windows_launcher)
    foreach(_opendoors_launcher_arg IN LISTS CMAKE_CROSSCOMPILING_EMULATOR)
        list(APPEND _opendoors_windows_launcher
            --launcher "${_opendoors_launcher_arg}")
    endforeach()
    add_test(NAME acceptance.windows_gui_parser_mismatch
        COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/expect_failure.py"
            ${_opendoors_windows_launcher}
            --expected "od_parse_cmd_line() requires a Windows GUI executable"
            "$<TARGET_FILE:opendoors_acceptance_windows_gui_parser_mismatch>")
    set_tests_properties(acceptance.windows_gui_parser_mismatch PROPERTIES
        TIMEOUT 20)
    opendoors_acceptance_library_path(
        acceptance.windows_gui_parser_mismatch)

    add_executable(opendoors_acceptance_windows_console_parser_mismatch
        WIN32 windows_console_parser_mismatch_test.c)
    target_link_libraries(opendoors_acceptance_windows_console_parser_mismatch
        PRIVATE "${OPENDOORS_ACCEPTANCE_LIBRARY}")
    add_test(NAME acceptance.windows_console_parser_mismatch
        COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/expect_failure.py"
            ${_opendoors_windows_launcher}
            --expected "od_parse_cmd_line_cons() requires a Windows console executable"
            "$<TARGET_FILE:opendoors_acceptance_windows_console_parser_mismatch>")
    set_tests_properties(acceptance.windows_console_parser_mismatch PROPERTIES
        TIMEOUT 20)
    opendoors_acceptance_library_path(
        acceptance.windows_console_parser_mismatch)

    set(_opendoors_static_console_library OpenDoors::StaticConsole)
    if(OPENDOORS_VARIANT STREQUAL "StaticMT")
        set(_opendoors_static_console_library OpenDoors::StaticMTConsole)
    endif()
    if(TARGET "${_opendoors_static_console_library}")
        add_executable(opendoors_acceptance_windows_console
            windows_console_test.c)
        target_link_libraries(opendoors_acceptance_windows_console
            PRIVATE "${_opendoors_static_console_library}")
        target_include_directories(opendoors_acceptance_windows_console
            PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
        set_target_properties(opendoors_acceptance_windows_console PROPERTIES
            C_STANDARD 90
            C_STANDARD_REQUIRED TRUE
            C_EXTENSIONS TRUE)
        add_test(NAME acceptance.windows_console
            COMMAND "${Python3_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/expect_success.py"
                ${_opendoors_windows_launcher}
                --marker "OPENDOORS_WINDOWS_CONSOLE_ACCEPTANCE_OK"
                "$<TARGET_FILE:opendoors_acceptance_windows_console>")
        add_test(NAME acceptance.windows_console_wide
            COMMAND "${Python3_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/expect_success.py"
                ${_opendoors_windows_launcher}
                --marker "OPENDOORS_WINDOWS_CONSOLE_ACCEPTANCE_OK"
                "$<TARGET_FILE:opendoors_acceptance_windows_console>" wide)
        add_executable(opendoors_acceptance_shell_child spawn_child.c)
        set_target_properties(opendoors_acceptance_shell_child PROPERTIES
            OUTPUT_NAME "OD Test Shell"
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/shell")
        add_test(NAME acceptance.windows_shell
            COMMAND "${Python3_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/expect_success.py"
                ${_opendoors_windows_launcher}
                --marker "OPENDOORS_WINDOWS_CONSOLE_ACCEPTANCE_OK"
                "$<TARGET_FILE:opendoors_acceptance_windows_console>" shell)
        set_tests_properties(acceptance.windows_shell PROPERTIES
            TIMEOUT 20
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:opendoors_acceptance_shell_child>")
        if(OPENDOORS_BUILD_LOCAL_DISPLAY AND NOT OPENDOORS_VARIANT STREQUAL "StaticMT")
            add_test(NAME acceptance.windows_console_wide_window
                COMMAND "${Python3_EXECUTABLE}"
                    "${CMAKE_CURRENT_SOURCE_DIR}/expect_success.py"
                    ${_opendoors_windows_launcher}
                    --marker "OPENDOORS_WINDOWS_CONSOLE_ACCEPTANCE_OK"
                    "$<TARGET_FILE:opendoors_acceptance_windows_console>" wide-window)
            set_tests_properties(acceptance.windows_console_wide_window PROPERTIES
                TIMEOUT 20 ENVIRONMENT "OPENDOORS_LOCAL_DISPLAY=window")
        endif()
        set_tests_properties(acceptance.windows_console
            acceptance.windows_console_wide PROPERTIES TIMEOUT 20)
    endif()

    if(TARGET OpenDoors::SharedConsole)
        add_executable(opendoors_acceptance_windows_console_shared
            windows_console_test.c)
        target_link_libraries(opendoors_acceptance_windows_console_shared
            PRIVATE OpenDoors::SharedConsole)
        target_include_directories(opendoors_acceptance_windows_console_shared
            PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
        set_target_properties(opendoors_acceptance_windows_console_shared
            PROPERTIES
                C_STANDARD 90
                C_STANDARD_REQUIRED TRUE
                C_EXTENSIONS TRUE)
        add_test(NAME acceptance.windows_console_shared
            COMMAND "${Python3_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/expect_success.py"
                ${_opendoors_windows_launcher}
                --marker "OPENDOORS_WINDOWS_CONSOLE_ACCEPTANCE_OK"
                "$<TARGET_FILE:opendoors_acceptance_windows_console_shared>")
        set_tests_properties(acceptance.windows_console_shared PROPERTIES
            TIMEOUT 20)
        opendoors_acceptance_library_path(
            acceptance.windows_console_shared)
    endif()
endif()
opendoors_acceptance_test(components components_test.c)
opendoors_acceptance_test(custom_drop_config custom_drop_config_test.c)
opendoors_acceptance_test(logging logging_test.c)
opendoors_acceptance_test(reservation reservation_test.c)

add_executable(opendoors_acceptance_dropfiles dropfiles_test.c)
target_link_libraries(opendoors_acceptance_dropfiles
    PRIVATE "${OPENDOORS_ACCEPTANCE_LIBRARY}")
target_include_directories(opendoors_acceptance_dropfiles
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
set_target_properties(opendoors_acceptance_dropfiles PROPERTIES
    C_STANDARD 90
    C_STANDARD_REQUIRED TRUE
    C_EXTENSIONS TRUE)
foreach(format IN ITEMS dorinfo chain sfdoors doorway gap wildcat callinfo
        tribbs door32 custom exitinfo qbbs275 ra1 ra2)
    add_test(NAME "acceptance.dropfiles.${format}"
        COMMAND opendoors_acceptance_dropfiles "${format}")
    set_tests_properties("acceptance.dropfiles.${format}" PROPERTIES
        TIMEOUT 20 RESOURCE_LOCK opendoors-dropfiles)
    opendoors_acceptance_library_path("acceptance.dropfiles.${format}")
endforeach()

if(UNIX)
    opendoors_acceptance_test(doordrop doordrop_test.c local)
    set_tests_properties(acceptance.doordrop PROPERTIES ENVIRONMENT "OPENDOORS_LOCAL_DISPLAY=off")
    # First letter selects file encoding, second selects wire encoding.
    # c = CP437, u = UTF-8, t suffix = Telnet framing.
    foreach(mode cc cu uc uu cct)
        add_test(NAME acceptance.doordrop.${mode}
            COMMAND opendoors_acceptance_doordrop ${mode})
        set_tests_properties(acceptance.doordrop.${mode} PROPERTIES TIMEOUT 10)
    endforeach()
    add_test(NAME acceptance.doordrop.invalid
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/expect_failure.py"
            --expected "Unable to read or validate DOORDROP.INI"
            $<TARGET_FILE:opendoors_acceptance_doordrop>)
    opendoors_acceptance_test(broken_pipe broken_pipe_test.c write default)
    foreach(operation write flush)
        foreach(policy default handler blocked pending ignored)
            if(operation STREQUAL "write" AND policy STREQUAL "default")
                set(pipe_test acceptance.broken_pipe)
            else()
                set(pipe_test acceptance.broken_pipe_${operation}_${policy})
                add_test(NAME ${pipe_test}
                    COMMAND opendoors_acceptance_broken_pipe ${operation} ${policy})
            endif()
            set_tests_properties(${pipe_test} PROPERTIES
                RESOURCE_LOCK opendoors-dropfiles TIMEOUT 5
                ENVIRONMENT "BBSDEV_DRP=${CMAKE_CURRENT_BINARY_DIR}/output.drp;OPENDOORS_LOCAL_DISPLAY=off")
        endforeach()
    endforeach()
    find_package(Threads REQUIRED)
    opendoors_acceptance_test(hangup_notify hangup_notify_test.c manual)
    target_link_libraries(opendoors_acceptance_hangup_notify PRIVATE Threads::Threads)
    add_test(NAME acceptance.hangup_notify_auto
        COMMAND opendoors_acceptance_hangup_notify automatic)
    add_test(NAME acceptance.hangup_notify_early
        COMMAND opendoors_acceptance_hangup_notify early)
    set_tests_properties(acceptance.hangup_notify acceptance.hangup_notify_auto
        acceptance.hangup_notify_early PROPERTIES
        RESOURCE_LOCK opendoors-dropfiles TIMEOUT 5
        ENVIRONMENT "BBSDEV_DRP=${CMAKE_CURRENT_BINARY_DIR}/notify.drp;OPENDOORS_LOCAL_DISPLAY=off")
    opendoors_acceptance_test(hangup_mask hangup_mask_test.c host)
    foreach(mode blocked observed unobserved repeated)
        add_test(NAME acceptance.hangup_mask_${mode}
            COMMAND opendoors_acceptance_hangup_mask ${mode})
        set_tests_properties(acceptance.hangup_mask_${mode} PROPERTIES
            RESOURCE_LOCK opendoors-dropfiles TIMEOUT 5
            ENVIRONMENT "BBSDEV_DRP=${CMAKE_CURRENT_BINARY_DIR}/hangup.drp;OPENDOORS_LOCAL_DISPLAY=off")
    endforeach()
    set_tests_properties(acceptance.hangup_mask PROPERTIES
        ENVIRONMENT "OPENDOORS_LOCAL_DISPLAY=off")
    opendoors_acceptance_test(spawn_telnet spawn_transport_test.c telnet)
    set_tests_properties(acceptance.spawn_telnet PROPERTIES
        RESOURCE_LOCK opendoors-dropfiles ENVIRONMENT "OPENDOORS_LOCAL_DISPLAY=off")
    foreach(transport IN ITEMS socket serial)
        add_test(NAME "acceptance.spawn_${transport}"
            COMMAND opendoors_acceptance_spawn_telnet ${transport})
        set_tests_properties("acceptance.spawn_${transport}" PROPERTIES
            TIMEOUT 20 RESOURCE_LOCK opendoors-dropfiles
            ENVIRONMENT "BBSDEV_DRP=${CMAKE_CURRENT_BINARY_DIR}/spawn.drp;OPENDOORS_LOCAL_DISPLAY=off")
    endforeach()
    foreach(mode automatic manual)
        opendoors_acceptance_test(stdio_eof_${mode} stdio_eof_test.c ${mode})
        set_tests_properties(acceptance.stdio_eof_${mode} PROPERTIES
            RESOURCE_LOCK opendoors-dropfiles TIMEOUT 5
            ENVIRONMENT "BBSDEV_DRP=${CMAKE_CURRENT_BINARY_DIR}/pipe.drp;OPENDOORS_LOCAL_DISPLAY=off")
    endforeach()
    opendoors_acceptance_test(utf8_input utf8_input_test.c)
    set_tests_properties(acceptance.utf8_input PROPERTIES
        ENVIRONMENT "BBSDEV_DRP=${CMAKE_CURRENT_BINARY_DIR}/utf8.drp;OPENDOORS_LOCAL_DISPLAY=off")
    opendoors_acceptance_test(telnet_binary telnet_binary_test.c)
    set_tests_properties(acceptance.telnet_binary PROPERTIES
        RESOURCE_LOCK opendoors-dropfiles
        ENVIRONMENT "OPENDOORS_LOCAL_DISPLAY=off;OPENDOORS_TELNET_BINARY=BOTH")

    add_test(NAME acceptance.dropfiles.bbsdev
        COMMAND opendoors_acceptance_dropfiles bbsdev)
    set_tests_properties(acceptance.dropfiles.bbsdev PROPERTIES
        TIMEOUT 20 RESOURCE_LOCK opendoors-dropfiles
        ENVIRONMENT "BBSDEV_DRP=${CMAKE_CURRENT_BINARY_DIR}/bbsdev.drp;OPENDOORS_LOCAL_DISPLAY=off")
endif()

add_executable(opendoors_acceptance_spawn_child spawn_child.c)
opendoors_acceptance_test(spawn spawn_test.c
    "$<TARGET_FILE:opendoors_acceptance_spawn_child>")

if(NOT CMAKE_CXX_COMPILER_LOADED)
    enable_language(CXX)
endif()
add_library(opendoors_acceptance_cpp_compile OBJECT cpp_surface_test.cpp)
target_link_libraries(opendoors_acceptance_cpp_compile
    PRIVATE "${OPENDOORS_ACCEPTANCE_LIBRARY}")

add_test(NAME acceptance.contract_manifest
    COMMAND "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../tools/check_public_contract.py")
set_tests_properties(acceptance.contract_manifest PROPERTIES
    ENVIRONMENT "PYTHONDONTWRITEBYTECODE=1")
add_test(NAME acceptance.symbols
    COMMAND "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/../../tools/check_public_symbols.py"
        "$<TARGET_FILE:${OPENDOORS_ACCEPTANCE_LIBRARY}>"
        --linker "${CMAKE_LINKER}"
        --platform "$<IF:$<BOOL:${WIN32}>,windows,unix>")

if(OPENDOORS_ACCEPTANCE_EXTENDED)
    add_executable(opendoors_acceptance_transport_door transport_door.c)
    target_link_libraries(opendoors_acceptance_transport_door
        PRIVATE "${OPENDOORS_ACCEPTANCE_LIBRARY}")
    if(WIN32)
        target_link_libraries(opendoors_acceptance_transport_door
            PRIVATE ws2_32)
    endif()
    target_include_directories(opendoors_acceptance_transport_door
        PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    set_target_properties(opendoors_acceptance_transport_door PROPERTIES
        C_STANDARD 90
        C_STANDARD_REQUIRED TRUE
        C_EXTENSIONS TRUE)
    set(_opendoors_socket_launcher)
    foreach(_opendoors_launcher_arg IN LISTS CMAKE_CROSSCOMPILING_EMULATOR)
        list(APPEND _opendoors_socket_launcher
            --launcher "${_opendoors_launcher_arg}")
    endforeach()
    if(WIN32)
        list(APPEND _opendoors_socket_launcher --tcp)
    endif()
    set(_opendoors_scenarios input interactive edit display emulation listing popup session send)
    if(UNIX)
        list(APPEND _opendoors_scenarios send-timeout)
    endif()
    foreach(_opendoors_scenario IN LISTS _opendoors_scenarios)
        add_test(NAME "acceptance.transport.${_opendoors_scenario}"
            COMMAND "${Python3_EXECUTABLE}"
                "${CMAKE_CURRENT_SOURCE_DIR}/socket_controller.py"
                ${_opendoors_socket_launcher}
                "${_opendoors_scenario}"
                "$<TARGET_FILE:opendoors_acceptance_transport_door>")
        set_tests_properties(
            "acceptance.transport.${_opendoors_scenario}" PROPERTIES
            TIMEOUT 40 LABELS "acceptance-extended")
        opendoors_acceptance_library_path(
            "acceptance.transport.${_opendoors_scenario}")
    endforeach()
endif()

if(OPENDOORS_BUILD_LOCAL_DISPLAY AND UNIX)
    add_executable(opendoors_acceptance_local_display_door unix_local_display_door.c)
    target_link_libraries(opendoors_acceptance_local_display_door
        PRIVATE "${OPENDOORS_ACCEPTANCE_LIBRARY}")
    add_test(NAME acceptance.unix_local_display
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/unix_local_display.py"
            "$<TARGET_FILE:opendoors_acceptance_local_display_door>")
    set_tests_properties(acceptance.unix_local_display PROPERTIES TIMEOUT 30)
endif()

if(OPENDOORS_BUILD_LOCAL_DISPLAY)
    opendoors_acceptance_test(local_bitmap local_bitmap_test.c)
    add_test(NAME acceptance.local_bitmap_remote
        COMMAND opendoors_acceptance_local_bitmap remote)
    opendoors_acceptance_library_path(acceptance.local_bitmap_remote)
    set(bitmap_tests acceptance.local_bitmap acceptance.local_bitmap_remote)
    set_tests_properties(${bitmap_tests} PROPERTIES
        TIMEOUT 20 SKIP_RETURN_CODE 77 LABELS "acceptance-extended")
    if(WIN32)
        target_link_libraries(opendoors_acceptance_local_bitmap PRIVATE user32 gdi32 ws2_32)
        set_tests_properties(${bitmap_tests} PROPERTIES
            ENVIRONMENT "OPENDOORS_LOCAL_DISPLAY=window")
    else()
        set_tests_properties(${bitmap_tests} PROPERTIES
            ENVIRONMENT "OPENDOORS_LOCAL_DISPLAY=x11")
    endif()
endif()
