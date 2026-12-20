#pragma once

struct DlcInstalled_t {
    enum { k_iCallback = 1005 };
    unsigned int m_nAppID;
};

// guess: ASURA_PC_STEAMWORKS_AUTH_LEVEL: read by 14 modules; narrowest common header (228 readers)
// pdbx: 0x9CF2, 4 bytes
enum ASURA_PC_STEAMWORKS_AUTH_LEVEL {
    ASURA_PC_STEAMWORKS_NO_AUTHENTICATE = 0,
    ASURA_PC_STEAMWORKS_AUTHENTICATE = 1,
    ASURA_PC_STEAMWORKS_AUTHENTICATE_AND_VAC = 2,
};

// guess: EAccountType: read by 228 modules; narrowest common header (228 readers)
// pdbx: 0x9962, 4 bytes
enum EAccountType {
    k_EAccountTypeInvalid = 0,
    k_EAccountTypeIndividual = 1,
    k_EAccountTypeMultiseat = 2,
    k_EAccountTypeGameServer = 3,
    k_EAccountTypeAnonGameServer = 4,
    k_EAccountTypePending = 5,
    k_EAccountTypeContentServer = 6,
    k_EAccountTypeClan = 7,
    k_EAccountTypeChat = 8,
    k_EAccountTypeConsoleUser = 9,
    k_EAccountTypeAnonUser = 10,
    k_EAccountTypeMax = 11,
};

// guess: EUniverse: read by 228 modules; narrowest common header (228 readers)
// pdbx: 0x9960, 4 bytes
enum EUniverse {
    k_EUniverseInvalid = 0,
    k_EUniversePublic = 1,
    k_EUniverseBeta = 2,
    k_EUniverseInternal = 3,
    k_EUniverseDev = 4,
    k_EUniverseRC = 5,
    k_EUniverseMax = 6,
};
