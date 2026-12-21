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
sev2_test(srcdef srcdef.c)
sev2_test(fs fs.c ARGS "${CMAKE_CURRENT_BINARY_DIR}/tmp/fs")
sev2_test(proc proc.c)
sev2_test(pool pool.c)
sev2_test(coff coff.c ARGS ${FIXTURE_DIR})
sev2_test(pe pe.c ARGS ${FIXTURE_DIR})
# the target exe and PDB of config/local.json; skipped where they are not configured
sev2_test(target target.c)

# pdbx: the type printer, and the tables of the pdbx fixture (fixture/pdbx_fixture.cpp: C++ at -Od with /Zi, linked
# incrementally, so that it has an ILT and S_TRAMPOLINE records)
if(FIXTURE_DIR)
    add_custom_command(OUTPUT ${FX}/pdbx_fixture.exe ${FX}/pdbx_fixture.pdb
        COMMAND ${CMAKE_COMMAND} -E make_directory ${FX}
        COMMAND ${SEV2_X86_BIN}/cl.exe /nologo /c /Zi /Od /GS- /GR- /Zl /Fd${FX}/pdbx_fixture_c.pdb
                /Fo${FX}/pdbx_fixture.obj ${FX_SRC}/pdbx_fixture.cpp
        COMMAND ${SEV2_X86_BIN}/link.exe /nologo /machine:x86 /nodefaultlib /entry:fixture_entry /subsystem:console
                /debug /incremental /pdb:${FX}/pdbx_fixture.pdb /out:${FX}/pdbx_fixture.exe ${FX}/pdbx_fixture.obj
        DEPENDS ${FX_SRC}/pdbx_fixture.cpp ${FX_SRC}/pdbx_fixture.h
        COMMENT "x86 pdbx fixture" VERBATIM)
    add_custom_target(pdbx_fixture ALL DEPENDS ${FX}/pdbx_fixture.exe)
endif()
sev2_test(pdbx pdbx.c ARGS "${FIXTURE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/tmp/pdbx")
target_link_libraries(test_pdbx PRIVATE pdbxlib)

# rules: each check on small sources written to build/tmp/test_rules, with a few rows of fake PDB tables
sev2_test(rules rules.c ARGS "${SEV2_REPO}/build/tmp/test_rules")
target_link_libraries(test_rules PRIVATE sev2rules)

# progress: the pure parts of the upload (no network)
sev2_test(progress progress.c)
target_link_libraries(test_progress PRIVATE progresslib)
