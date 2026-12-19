# The project's tools, in C17: the core library sev2core (core/), one folder per tool (<tool>/CMakeLists.txt
# calling sev2_tool), the unit tests (tests/). From tools/, with cmake on the PATH:
#     cmake --workflow --preset tools          configure, build, test (Release)
#     cmake --workflow --preset tools-build    configure and build only
# The executables land in <repo>/build/tools/ (preset tools-debug: build/tools/debug/), the CMake tree in
# <repo>/build/tools-cmake/.
cmake_minimum_required(VERSION 3.25)
project(sev2tools LANGUAGES C)

if(NOT MSVC)
    message(FATAL_ERROR "sev2tools: built with MSVC (Visual Studio 2026) only")
endif()
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "sev2tools: build the tools as x64 (preset tools)")
endif()

get_filename_component(SEV2_REPO "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(SEV2_TOOLS_OUT "${SEV2_REPO}/build/tools" CACHE PATH "where the tool executables go")
# $<0:> keeps the multi-config generator from adding a per-configuration folder.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${SEV2_TOOLS_OUT}$<0:>")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_subdirectory(third_party)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Our code: /W4 clean, warnings are errors.
set(SEV2_C_FLAGS /W4 /WX /utf-8 /Zc:preprocessor)
set(SEV2_C_DEFS WIN32_LEAN_AND_MEAN NOMINMAX _CRT_SECURE_NO_WARNINGS UNICODE _UNICODE)

file(GLOB SEV2CORE_SOURCES CONFIGURE_DEPENDS core/src/*.c)
add_library(sev2core STATIC ${SEV2CORE_SOURCES})
target_include_directories(sev2core PUBLIC core/include)
target_compile_options(sev2core PRIVATE ${SEV2_C_FLAGS})
target_compile_definitions(sev2core PUBLIC ${SEV2_C_DEFS})
target_link_libraries(sev2core PUBLIC sev2_capstone version)

enable_testing()

# sev2_tool(<name>): <name>.exe from every .c file of the calling folder, linked with sev2core.
function(sev2_tool name)
    file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.c")
    add_executable(${name} ${sources})
    target_compile_options(${name} PRIVATE ${SEV2_C_FLAGS})
    target_link_libraries(${name} PRIVATE sev2core)
endfunction()

# sev2_test(<name> <source> [ARGS ...]): tests/test_<name>.exe, a CTest test run from the repository root.
function(sev2_test name source)
    cmake_parse_arguments(PARSE_ARGV 2 T "" "" "ARGS")
    add_executable(test_${name} ${source})
    set_target_properties(test_${name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${SEV2_TOOLS_OUT}/tests$<0:>")
    target_compile_options(test_${name} PRIVATE ${SEV2_C_FLAGS})
    target_include_directories(test_${name} PRIVATE "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/tests")
    target_link_libraries(test_${name} PRIVATE sev2core)
    add_test(NAME ${name} COMMAND test_${name} ${T_ARGS} WORKING_DIRECTORY "${SEV2_REPO}")
    # exit code 77: the test had nothing to run on (an optional input is missing)
    set_tests_properties(${name} PROPERTIES SKIP_RETURN_CODE 77 TIMEOUT 300)
endfunction()

# Every folder with a CMakeLists.txt other than core, tests and third_party is a tool.
file(GLOB SEV2_TOOL_LISTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*/CMakeLists.txt")
foreach(list ${SEV2_TOOL_LISTS})
    get_filename_component(dir "${list}" DIRECTORY)
    get_filename_component(name "${dir}" NAME)
    if(NOT name MATCHES "^(core|tests|third_party)$")
        add_subdirectory(${name})
    endif()
endforeach()

add_subdirectory(tests)
