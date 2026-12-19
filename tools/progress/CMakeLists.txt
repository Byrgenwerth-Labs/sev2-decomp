# progress.exe from main.c; the folder's other sources are the library progresslib, which the tests link too.
file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.c")
list(REMOVE_ITEM sources "${CMAKE_CURRENT_SOURCE_DIR}/main.c")
add_library(progresslib STATIC ${sources})
target_compile_options(progresslib PRIVATE ${SEV2_C_FLAGS})
target_include_directories(progresslib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(progresslib PUBLIC sev2core)

add_executable(progress main.c)
target_compile_options(progress PRIVATE ${SEV2_C_FLAGS})
target_link_libraries(progress PRIVATE progresslib winhttp)
