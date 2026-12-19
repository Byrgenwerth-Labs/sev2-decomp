# Vendored libraries (NOTICES.txt), built with their own warning level: /W4 /WX applies to our code only.

# capstone 5.0.7, x86 only
file(GLOB CS_X86_SOURCES capstone/arch/X86/*.c)
add_library(sev2_capstone STATIC capstone/cs.c capstone/Mapping.c capstone/MCInst.c capstone/MCInstrDesc.c
    capstone/MCRegisterInfo.c capstone/SStream.c capstone/utils.c ${CS_X86_SOURCES})
target_include_directories(sev2_capstone PUBLIC capstone/include PRIVATE capstone)
target_compile_definitions(sev2_capstone PUBLIC CAPSTONE_HAS_X86 PRIVATE CAPSTONE_USE_SYS_DYN_MEM _CRT_SECURE_NO_WARNINGS)
target_compile_options(sev2_capstone PRIVATE /W0 /utf-8)
