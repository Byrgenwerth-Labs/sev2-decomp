#pragma once

class Asura_NetMsg;
class Sniper2_ServerEntity_GhostImage;

// pdbx: 0x14D4A, 36 bytes
class Sniper2_Message_GhostImage_ClientUpdate {
public:
    /* 0x0000 */ bool m_bIsVisible;
    /* 0x0004 */ unsigned int m_uOwnerGuid;
    /* 0x0008 */ Asura_Quat m_xOrientation;
    /* 0x0018 */ Asura_Vector_3 m_xPosition;
    void FillGhostImage(Sniper2_ServerEntity_GhostImage *pxGhostImage);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x016461C0
    static unsigned char GetNumFields() { return 4; }
};
