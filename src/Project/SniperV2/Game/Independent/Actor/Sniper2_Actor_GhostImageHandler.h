#pragma once

class Sniper2_ServerEntity_GhostImage;

// guess: Sniper2_Actor_GhostImageHandler: out-of-line functions in Sniper2_Actor_GhostImageHandler.cpp (3)
// pdbx: 0x12442, 8 bytes
class Sniper2_Actor_GhostImageHandler {
public:
    Sniper2_Actor_GhostImageHandler(unsigned int uOwnerGuid);
    ~Sniper2_Actor_GhostImageHandler();
    void Update();
private:
    /* 0x0000 */ unsigned int m_uOwnerGuid;
    /* 0x0004 */ Sniper2_ServerEntity_GhostImage *m_pxGhostImage;
};
