cmake_minimum_required(VERSION 3.21)
project(c_software_factory VERSION 0.1.0 LANGUAGES C)

option(CSF_BUILD_TESTS "Build the unit tests" ON)
option(CSF_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)
option(CSF_ENABLE_COVERAGE "Instrument for gcov (GCC only)" OFF)
option(CSF_ENABLE_ASAN "Enable AddressSanitizer" OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/CompilerOptions.cmake)

# Sources are globbed so that tools/new-module.ps1 only has to create files.
file(GLOB CSF_UTILS_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/utils/src/*.c)
add_library(csf_utils STATIC ${CSF_UTILS_SRC})
target_include_directories(csf_utils PUBLIC utils/include)
target_link_libraries(csf_utils PRIVATE csf_options)

file(GLOB CSF_PATTERNS_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/patterns/src/*.c)
add_library(csf_patterns STATIC ${CSF_PATTERNS_SRC})
target_include_directories(csf_patterns PUBLIC patterns/include)
target_link_libraries(csf_patterns PUBLIC csf_utils PRIVATE csf_options)

if(CSF_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
