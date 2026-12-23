#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "OpenDoors::Shared" for configuration "Release"
set_property(TARGET OpenDoors::Shared APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(OpenDoors::Shared PROPERTIES
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libODoors.so.6.3.0"
  IMPORTED_SONAME_RELEASE "libODoors.so.6.3"
  )

list(APPEND _cmake_import_check_targets OpenDoors::Shared )
list(APPEND _cmake_import_check_files_for_OpenDoors::Shared "${_IMPORT_PREFIX}/lib/libODoors.so.6.3.0" )

# Import target "OpenDoors::Static" for configuration "Release"
set_property(TARGET OpenDoors::Static APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(OpenDoors::Static PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "C"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libODoors.a"
  )

list(APPEND _cmake_import_check_targets OpenDoors::Static )
list(APPEND _cmake_import_check_files_for_OpenDoors::Static "${_IMPORT_PREFIX}/lib/libODoors.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
