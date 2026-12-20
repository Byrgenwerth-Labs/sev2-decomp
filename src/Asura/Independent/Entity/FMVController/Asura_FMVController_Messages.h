#pragma once

class Asura_ServerEntity_FMVController;

// guess: Asura_Message_FMVController_ClientCreate: out-of-line functions in Asura_FMVController_Messages.cpp (1)
// pdbx: 0x1E433, 56 bytes
class Asura_Message_FMVController_ClientCreate {
    friend class Asura_ClientEntity_FMVController;
public:
    void FillFMVController(Asura_ServerEntity_FMVController *pxServer);
private:
    static const unsigned int s_FMVNameLength = 48;
    /* 0x0000 */ char m_szFMVName[s_FMVNameLength];
    /* 0x0030 */ unsigned int m_uFlags;
    /* 0x0034 */ float m_fPlayedTime;
};
