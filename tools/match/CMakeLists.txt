# match.exe (main.c) over the library sev2match (every other .c here), which the tests link too.
file(GLOB SEV2MATCH_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.c")
list(REMOVE_ITEM SEV2MATCH_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/main.c")
add_library(sev2match STATIC ${SEV2MATCH_SOURCES})
target_include_directories(sev2match PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_options(sev2match PRIVATE ${SEV2_C_FLAGS})
target_link_libraries(sev2match PUBLIC sev2core sev2rules dbghelp)

add_executable(match main.c)
target_compile_options(match PRIVATE ${SEV2_C_FLAGS})
target_link_libraries(match PRIVATE sev2match)

# tests without the target: command lines, path rewrites, annotations, deps records (tools/tests/match_*.c)
sev2_test(match_cmdline "${CMAKE_CURRENT_SOURCE_DIR}/../tests/match_cmdline.c")
target_link_libraries(test_match_cmdline PRIVATE sev2match)
sev2_test(match_compare "${CMAKE_CURRENT_SOURCE_DIR}/../tests/match_compare.c")
target_link_libraries(test_match_compare PRIVATE sev2match)
sev2_test(match_deps "${CMAKE_CURRENT_SOURCE_DIR}/../tests/match_deps.c")
target_link_libraries(test_match_deps PRIVATE sev2match)
