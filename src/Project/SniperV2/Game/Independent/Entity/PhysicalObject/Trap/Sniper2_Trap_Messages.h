#pragma once

class Asura_Quat;
class Asura_Vector_3;














// pdbx: 0x13109, 32 bytes
class Sniper2_Message_CreateTrap {
public:
    // match: 0x016BE310
    // Sniper2_Message_CreateTrap::SetPosition
    void SetPosition(const Asura_Vector_3 &xPos) { m_xPosition = xPos; }
    // match: 0x015D3380
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x016BE370
    void SetOrientation(const Asura_Quat &xOri) { m_xOrientation = xOri; }
    // match: 0x015D33C0
    const Asura_Quat &GetOrientation() const { return m_xOrientation; }
    // match: 0x016BE3D0
    void SetTrapHash(const unsigned int uHash) { m_uHash = uHash; }
    // match: 0x016BEFE0
    unsigned int GetTrapHash() const { return m_uHash; }
protected:
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Quat m_xOrientation;
    /* 0x001C */ unsigned int m_uHash;
};
// pdbx: 0x1311A, 60 bytes
class Sniper2_Message_CreateTripMine : public Sniper2_Message_CreateTrap {
public:
    // match: 0x016C18F0
    void SetWireEndPosition(const Asura_Vector_3 &xPos) { m_xWireEndPosition = xPos; }
    // match: 0x015D4CE0
    const Asura_Vector_3 &GetWireEndPosition() const { return m_xWireEndPosition; }
    // match: 0x016C1950
    void SetWireEndOrientation(const Asura_Quat &xOri) { m_xWireEndOrientation = xOri; }
    // match: 0x015D4D20
    const Asura_Quat &GetWireEndOrientation() const { return m_xWireEndOrientation; }
protected:
    /* 0x0020 */ Asura_Vector_3 m_xWireEndPosition;
    /* 0x002C */ Asura_Quat m_xWireEndOrientation;
};
// pdbx: 0x13122, 1 bytes
class Sniper2_Message_DestructTrap {
public:
    // match: 0x015D3720
    void SetShouldClientMakeExplosion(bool bExplode) { m_bExplode = bExplode; }
    // match: 0x015CE7B0
    bool GetShouldClientMakeExplosion() const { return m_bExplode; }
protected:
    /* 0x0000 */ bool m_bExplode;
};
