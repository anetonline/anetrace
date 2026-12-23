set(test_prefix "${OPENDOORS_BINARY_DIR}/pkg-config-install")
file(REMOVE_RECURSE "${test_prefix}")

set(install_command
    "${CMAKE_COMMAND}" --install "${OPENDOORS_BINARY_DIR}"
    --prefix "${test_prefix}")
if(OPENDOORS_TEST_CONFIG)
    list(APPEND install_command --config "${OPENDOORS_TEST_CONFIG}")
endif()
execute_process(
    COMMAND ${install_command}
    RESULT_VARIABLE install_result
    OUTPUT_VARIABLE install_output
    ERROR_VARIABLE install_error)
if(NOT install_result EQUAL 0)
    message(FATAL_ERROR
        "Installing OpenDoors failed:\n${install_output}${install_error}")
endif()

set(pkg_config_dir
    "${test_prefix}/${OPENDOORS_INSTALL_LIBDIR}/pkgconfig")
set(expected_packages opendoors)
if(OPENDOORS_SHARED)
    list(APPEND expected_packages opendoors-shared)
endif()
if(OPENDOORS_STATIC)
    list(APPEND expected_packages opendoors-static)
endif()
if(OPENDOORS_STATIC_MT)
    list(APPEND expected_packages opendoors-static-mt)
endif()
foreach(package IN LISTS expected_packages)
    set(pkg_config_file "${pkg_config_dir}/${package}.pc")
    if(NOT EXISTS "${pkg_config_file}")
        message(FATAL_ERROR "The install did not generate ${pkg_config_file}")
    endif()

    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E env
            "PKG_CONFIG_PATH=${pkg_config_dir}"
            "PKG_CONFIG_LIBDIR=${pkg_config_dir}"
            "${OPENDOORS_PKG_CONFIG}" --modversion "${package}"
        RESULT_VARIABLE version_result
        OUTPUT_VARIABLE installed_version
        ERROR_VARIABLE version_error
        OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT version_result EQUAL 0)
        message(FATAL_ERROR
            "pkg-config rejected ${package}.pc: ${version_error}")
    endif()
    if(NOT installed_version STREQUAL OPENDOORS_VERSION)
        message(FATAL_ERROR
            "pkg-config reported version '${installed_version}' for ${package}, expected '${OPENDOORS_VERSION}'")
    endif()
endforeach()

foreach(link_package IN LISTS expected_packages)
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E env
            "PKG_CONFIG_PATH=${pkg_config_dir}"
            "PKG_CONFIG_LIBDIR=${pkg_config_dir}"
            "${OPENDOORS_PKG_CONFIG}" --cflags --libs "${link_package}"
        RESULT_VARIABLE flags_result
        OUTPUT_VARIABLE pkg_config_flags
        ERROR_VARIABLE flags_error
        OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT flags_result EQUAL 0)
        message(FATAL_ERROR "Cannot read ${link_package} flags: ${flags_error}")
    endif()
    separate_arguments(pkg_config_flags NATIVE_COMMAND "${pkg_config_flags}")

    set(consumer "${test_prefix}/${link_package}-smoke")
    execute_process(
        COMMAND "${OPENDOORS_C_COMPILER}" "${OPENDOORS_SOURCE}"
            -o "${consumer}" ${pkg_config_flags}
        RESULT_VARIABLE compile_result
        OUTPUT_VARIABLE compile_output
        ERROR_VARIABLE compile_error)
    if(NOT compile_result EQUAL 0)
        message(FATAL_ERROR
            "Compiling with ${link_package} failed:\n${compile_output}${compile_error}")
    endif()

    if(OPENDOORS_NATIVE_UNIX)
        if(link_package MATCHES "-static" OR NOT OPENDOORS_SHARED)
            set(expect_shared FALSE)
        else()
            set(expect_shared TRUE)
        endif()
        if(APPLE)
            set(inspect otool -L)
        elseif(OPENDOORS_READELF)
            set(inspect "${OPENDOORS_READELF}" -d)
        endif()
        if(inspect)
            execute_process(COMMAND ${inspect} "${consumer}"
                OUTPUT_VARIABLE deps COMMAND_ERROR_IS_FATAL ANY)
            if(deps MATCHES "libODoors[.]" AND NOT expect_shared)
                message(FATAL_ERROR "${link_package} linked shared OpenDoors:\n${deps}")
            elseif(NOT deps MATCHES "libODoors[.]" AND expect_shared)
                message(FATAL_ERROR "${link_package} did not link shared OpenDoors:\n${deps}")
            endif()
        endif()
        set(libdir "${test_prefix}/${OPENDOORS_INSTALL_LIBDIR}")
        if(NOT expect_shared)
            # Run with no SDK library directory on the loader path.
            set(libdir "")
        endif()
        execute_process(COMMAND "${CMAKE_COMMAND}" -E env
            "LD_LIBRARY_PATH=${libdir}" "DYLD_LIBRARY_PATH=${libdir}"
            "${consumer}" COMMAND_ERROR_IS_FATAL ANY)
    endif()
endforeach()
