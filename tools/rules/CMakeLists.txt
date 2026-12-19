# rules.exe from main.c; the folder's other sources are the library sev2rules, which the tests and the gate link.
file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.c")
list(REMOVE_ITEM sources "${CMAKE_CURRENT_SOURCE_DIR}/main.c")
add_library(sev2rules STATIC ${sources})
target_compile_options(sev2rules PRIVATE ${SEV2_C_FLAGS})
target_include_directories(sev2rules PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(sev2rules PUBLIC sev2core)

add_executable(rules main.c)
target_compile_options(rules PRIVATE ${SEV2_C_FLAGS})
target_link_libraries(rules PRIVATE sev2rules)
