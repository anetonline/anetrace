
####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was OpenDoorsConfig.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

macro(check_required_components _NAME)
  foreach(comp ${${_NAME}_FIND_COMPONENTS})
    if(NOT ${_NAME}_${comp}_FOUND)
      if(${_NAME}_FIND_REQUIRED_${comp})
        set(${_NAME}_FOUND FALSE)
      endif()
    endif()
  endforeach()
endmacro()

####################################################################################

include(CMakeFindDependencyMacro)

if(ON AND NOT WIN32)
    find_dependency(Threads)
endif()

include("${CMAKE_CURRENT_LIST_DIR}/OpenDoorsTargets.cmake")

set(OpenDoors_Shared_FOUND FALSE)
if(TARGET OpenDoors::Shared)
    set(OpenDoors_Shared_FOUND TRUE)
endif()

set(OpenDoors_Static_FOUND FALSE)
if(TARGET OpenDoors::Static)
    set(OpenDoors_Static_FOUND TRUE)
endif()

set(OpenDoors_StaticMT_FOUND FALSE)
if(TARGET OpenDoors::StaticMT)
    set(OpenDoors_StaticMT_FOUND TRUE)
endif()

set(OpenDoors_SharedConsole_FOUND FALSE)
if(TARGET OpenDoors::SharedConsole)
    set(OpenDoors_SharedConsole_FOUND TRUE)
endif()

set(OpenDoors_StaticConsole_FOUND FALSE)
if(TARGET OpenDoors::StaticConsole)
    set(OpenDoors_StaticConsole_FOUND TRUE)
endif()

set(OpenDoors_StaticMTConsole_FOUND FALSE)
if(TARGET OpenDoors::StaticMTConsole)
    set(OpenDoors_StaticMTConsole_FOUND TRUE)
endif()

foreach(_OpenDoors_component IN LISTS OpenDoors_FIND_COMPONENTS)
    if(NOT OpenDoors_${_OpenDoors_component}_FOUND)
        set(OpenDoors_NOT_FOUND_MESSAGE
            "The installed OpenDoors package does not provide the requested ${_OpenDoors_component} component")
    endif()
endforeach()

check_required_components(OpenDoors)
