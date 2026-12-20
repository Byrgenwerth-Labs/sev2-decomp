#pragma once

// guess: Axon_Msg_Set_Paused: read by 10 modules; narrowest common header (23 readers)
// pdbx: 0x4613, 8 bytes
struct Axon_Msg_Set_Paused {
    enum {
        CURRENT_VERSION = 0,
    };
    /* 0x0000 */ unsigned int m_uVersion;
    /* 0x0004 */ bool m_bPause;
};
