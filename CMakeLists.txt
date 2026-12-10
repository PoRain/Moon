cmake_minimum_required(VERSION 3.25)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(CMAKE_C_COMPILER "/usr/bin/gcc" CACHE FILEPATH "c compiler" FORCE)
    set(CMAKE_CXX_COMPILER "/usr/bin/g++" CACHE FILEPATH "c++ compiler" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(moon VERSION 0.1.0 LANGUAGES CXX C)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(MOON_BUILD_EXAMPLES "Build examples" ON)
option(MOON_BUILD_TESTS "Build tests" ON)
option(MOON_BUILD_TOOLS "Build tools" ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "build type" FORCE)
endif()

set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo MinSizeRel)
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")

cmake_host_system_information(RESULT CPU_NUMS QUERY NUMBER_OF_LOGICAL_CORES)
message(STATUS "CPU NUMS on current server is: ${CPU_NMUMS}")
math(EXPR JOBS "${CPU_NUMS} + ${CPU_NUMS} / 2")
set(CMAKE_BUILD_PARALLEL_LEVEL ${JOBS} CACHE STRING "并行编译线程数")
message(STATUS "Compiler default work jobs: ${CMAKE_BUILD_PARALLEL_LEVEL}")

include(cmake/moonOptions.cmake)
include(cmake/moonDependencies.cmake)
include(cmake/functions.cmake)

add_subdirectory(cmake/boost-context)
add_subdirectory(moon)
if(MOON_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
if(MOON_BUILD_TOOLS)
    add_subdirectory(tools)
endif()

set(MOON_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/moon")

configure_package_config_file(
    cmake/moonConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/moonConfig.cmake"
    INSTALL_DESTINATION "${MOON_INSTALL_CMAKEDIR}"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/moonConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/moonConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/moonConfigVersion.cmake"
    DESTINATION "${MOON_INSTALL_CMAKEDIR}"
)

install(
    EXPORT moonTargets
    FILE moonTargets.cmake
    NAMESPACE moon::
    DESTINATION "${MOON_INSTALL_CMAKEDIR}"
)