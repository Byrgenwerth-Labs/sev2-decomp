#pragma once

// guess: Asura_DebugOverlay_Modes: named after this header
// pdbx: 0x8375, 4 bytes
enum Asura_DebugOverlay_Modes {
    ASURA_DO_RESERVED = -1,
    ASURA_DO_NONE = 0,
    ASURA_DO_GLOBAL = 1,
    ASURA_DO_BOTANICALS = 2,
    ASURA_DO_FSFX_LIST = 3,
    ASURA_DO_STATIC_IRRADIANCE = 4,
    ASURA_DO_INPUT = 5,
    ASURA_DO_CONTROLMAPS = 6,
    ASURA_DO_MAX_ASURA_MODES = 7,
    ASURA_DO_START_PROJECT_MODES = 7,
};
