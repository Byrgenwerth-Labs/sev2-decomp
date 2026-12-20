#pragma once

class Asura_Quat;
class Asura_Vector_3;

// pdbx: 0x13109, 32 bytes
class Sniper2_Message_CreateTrap {
public:
    void SetPosition(const Asura_Vector_3 &xPos);
    const Asura_Vector_3 &GetPosition() const;
    void SetOrientation(const Asura_Quat &xOri);
    const Asura_Quat &GetOrientation() const;
    void SetTrapHash(const unsigned int uHash);
    unsigned int GetTrapHash() const;
protected:
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Quat m_xOrientation;
    /* 0x001C */ unsigned int m_uHash;
};

// pdbx: 0x1311A, 60 bytes
class Sniper2_Message_CreateTripMine : public Sniper2_Message_CreateTrap {
public:
    void SetWireEndPosition(const Asura_Vector_3 &xPos);
    const Asura_Vector_3 &GetWireEndPosition() const;
    void SetWireEndOrientation(const Asura_Quat &xOri);
    const Asura_Quat &GetWireEndOrientation() const;
protected:
    /* 0x0020 */ Asura_Vector_3 m_xWireEndPosition;
    /* 0x002C */ Asura_Quat m_xWireEndOrientation;
};

// pdbx: 0x13122, 1 bytes
class Sniper2_Message_DestructTrap {
public:
    void SetShouldClientMakeExplosion(bool bExplode);
    // match: 0x015CE7B0
    bool GetShouldClientMakeExplosion() const { return m_bExplode; }
protected:
    /* 0x0000 */ bool m_bExplode;
};
