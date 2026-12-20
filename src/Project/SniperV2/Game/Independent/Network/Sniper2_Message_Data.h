#pragma once

// guess: Sniper2_Message_ActionQuery: read by 3 modules; narrowest common header (5 readers)
// pdbx: 0x141DF, 1 bytes
struct Sniper2_Message_ActionQuery {
    /* 0x0000 */ unsigned char m_ucAction;
};

// guess: Sniper2_Message_ActionResponse: read by 3 modules; narrowest common header (5 readers)
// pdbx: 0x141E1, 2 bytes
struct Sniper2_Message_ActionResponse {
    /* 0x0000 */ unsigned char m_ucAction;
    /* 0x0001 */ bool m_bOK;
};

// guess: Sniper2_Message_KillScore: read by 3 modules; narrowest common header (5 readers)
// pdbx: 0x13085, 16 bytes
struct Sniper2_Message_KillScore {
    /* 0x0000 */ unsigned int m_uShotTicket;
    /* 0x0004 */ float m_fScore;
    /* 0x0008 */ unsigned int m_uKills;
    /* 0x000C */ bool m_bIsScoped;
};
