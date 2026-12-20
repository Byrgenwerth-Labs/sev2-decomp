# pdbx.exe from main.c; the folder's other sources are the library pdbxlib, which the tests link too.
file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.c")
list(REMOVE_ITEM sources "${CMAKE_CURRENT_SOURCE_DIR}/main.c")
add_library(pdbxlib STATIC ${sources})
target_compile_options(pdbxlib PRIVATE ${SEV2_C_FLAGS})
target_include_directories(pdbxlib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(pdbxlib PUBLIC sev2core sev2rules sev2match dbghelp)

add_executable(pdbx main.c)
target_compile_options(pdbx PRIVATE ${SEV2_C_FLAGS})
target_link_libraries(pdbx PRIVATE pdbxlib)
