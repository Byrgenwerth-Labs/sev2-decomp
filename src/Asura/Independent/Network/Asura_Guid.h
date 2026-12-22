#pragma once

#define ASURA_GUID_UNREGISTERED 999
const unsigned int ASURA_GUID_SERVER = 0u;
const unsigned int ASURA_GUID_PLAYER = 3u;
const unsigned int ASURA_GUID_CLIENT_START = 1000u;
const unsigned int ASURA_GUID_CLIENT_END = 99999u;
const unsigned int ASURA_GUID_FIRSTPLAYER = 1000u;
const unsigned int ASURA_GUID_CLIENT = 1u;
const unsigned int ASURA_GUID_MY_CLIENT_ENTITIES = 2u;
const unsigned int ASURA_GUID_ALL_PLAYERS = 5u;
const unsigned int ASURA_GUID_ALL_CLIENTMACHINES = 8u;
const unsigned int ASURA_GUID_OTHER_PLAYERS_CLIENTMACHINES = 10u;
// guess: the PDB names it (100000, above ASURA_GUID_CLIENT_END); its header is inferred
const unsigned int ASURA_GUID_TOOLSCREATEDENTITY_START = 100000u;
#define ASURA_GUID_GAMECREATEDENTITY_START 10000000u // guess: a macro














































































struct Asura_Guid_Wrapper {
    unsigned int m_uGuid;



    // match: 0x00C83470
    Asura_Guid_Wrapper(const unsigned int uGuid) : m_uGuid(uGuid) {}
    Asura_Guid_Wrapper();
    // match: 0x00C84A20
    operator unsigned int() const { return m_uGuid; }
    bool IsSet() const;
    void Clear();
};

// addr: 0x01BCE6EC
extern const Asura_Guid_Wrapper xASURA_GUID_WRAPPER_UNSET;
