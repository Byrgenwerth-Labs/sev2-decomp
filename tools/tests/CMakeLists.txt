# Unit tests (sev2_test): tests/test_<name>.exe from <name>.c, run by CTest from the repository root.

# The x86 fixture (fixture/): an object, and an exe with its PDB linked from it, made by the x86 tools beside the
# x64 cl that builds the tools (bin/Hostx64/x86). Without them the tests that read the fixture are skipped.
get_filename_component(SEV2_MSVC_BIN "${CMAKE_C_COMPILER}" DIRECTORY)
get_filename_component(SEV2_X86_BIN "${SEV2_MSVC_BIN}/../x86" ABSOLUTE)
set(FX "${CMAKE_CURRENT_BINARY_DIR}/fixture")
set(FX_SRC "${CMAKE_CURRENT_SOURCE_DIR}/fixture")
if(EXISTS "${SEV2_X86_BIN}/cl.exe" AND EXISTS "${SEV2_X86_BIN}/link.exe" AND EXISTS "${SEV2_X86_BIN}/lib.exe")
    add_custom_command(OUTPUT ${FX}/fixture32.obj ${FX}/fixture32.exe ${FX}/fixture32.pdb
        COMMAND ${CMAKE_COMMAND} -E make_directory ${FX}
        COMMAND ${SEV2_X86_BIN}/lib.exe /nologo /machine:x86 /def:${FX_SRC}/fixture.def /out:${FX}/fixture_imp.lib
        COMMAND ${SEV2_X86_BIN}/cl.exe /nologo /c /X /Zl /GS- /O1 /Gy /Fo${FX}/fixture32.obj ${FX_SRC}/fixture32.c
        COMMAND ${SEV2_X86_BIN}/link.exe /nologo /machine:x86 /nodefaultlib /entry:fixture_entry /subsystem:console
                /dynamicbase /debug /incremental:no /pdb:${FX}/fixture32.pdb /out:${FX}/fixture32.exe
                ${FX}/fixture32.obj ${FX}/fixture_imp.lib
        DEPENDS ${FX_SRC}/fixture32.c ${FX_SRC}/fixture.def
        COMMENT "x86 test fixture" VERBATIM)
    add_custom_target(fixture32 ALL DEPENDS ${FX}/fixture32.exe)
    set(FIXTURE_DIR ${FX})
else()
    message(STATUS "no x86 MSVC tools in ${SEV2_X86_BIN}: the fixture tests will be skipped")
    set(FIXTURE_DIR "")
endif()

sev2_test(hash hash.c)
sev2_test(json json.c)
sev2_test(tsv tsv.c)
sev2_test(str str.c)
sev2_test(fs fs.c ARGS "${CMAKE_CURRENT_BINARY_DIR}/tmp/fs")
sev2_test(proc proc.c)
sev2_test(coff coff.c ARGS ${FIXTURE_DIR})
sev2_test(pe pe.c ARGS ${FIXTURE_DIR})
# the target exe and PDB of config/local.json; skipped where they are not configured
sev2_test(target target.c)
