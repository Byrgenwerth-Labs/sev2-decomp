#pragma once
// pdbx: 0x15A78, 44 bytes
class ApplyForceMsg_ImpulseData {
public:
    ApplyForceMsg_ImpulseData();
    float GetFarRange() const;
    // match: 0x0160AF30
    float GetNearRange() const { return m_fNearRange; }
    float GetDamageAtNearRange() const;
    float GetDamageAtFarRange() const;
    float GetImpulseAtNearRange() const { return m_fImpulseAtNearRange; }
    float GetImpulseAtFarRange() const;

    unsigned int GetPlayPFXHash() const;
    unsigned int GetPlaySoundHash() const;
    // match: 0x0160AFB0
    unsigned int GetExtraInfoBPHash() const { return m_uExtraInfoBPHash; }
    bool GetIgnoreMass() const;
    void SetDamageAtNearRange(float);
    void SetDamageAtFarRange(float);
    void SetImpulseAtNearRange(float);
    void SetImpulseAtFarRange(float);
    float CalculateImpulsePower(float fLength) const;
    float CalculateDamagePower(float fLength) const;
    bool FillFromBlueprint(const unsigned int uExtraInfoBPHash);












    // match: 0x015410A0
    unsigned int GetDamageTypeBPHash() const { return m_uDamageTypeBPHash; }
protected:
    /* 0x0000 */ float m_fDamageAtNearRange;
    /* 0x0004 */ float m_fDamageAtFarRange;
    /* 0x0008 */ float m_fNearRange;
    /* 0x000C */ float m_fFarRange;
    /* 0x0010 */ float m_fImpulseAtNearRange;
    /* 0x0014 */ float m_fImpulseAtFarRange;
    /* 0x0018 */ unsigned int m_uDamageTypeBPHash;
    /* 0x001C */ unsigned int m_uPlayPFXHash;
    /* 0x0020 */ unsigned int m_uPlaySoundHash;
    /* 0x0024 */ unsigned int m_uExtraInfoBPHash;
    /* 0x0028 */ bool m_bIgnoreMass;
};
// guess: Asura_Msg_ApplyForce_Radial_Extended: out-of-line functions in Asura_ApplyForce_Messages.cpp (1)
// pdbx: 0x1F1F8, 24 bytes
class Asura_Msg_ApplyForce_Radial_Extended {
public:
    /* 0x0000 */ Asura_Vector_3 m_xSourcePosition;
    /* 0x000C */ unsigned int m_uExtraInfoBPHash;
    /* 0x0010 */ unsigned int m_uIgnoreGuid;
    /* 0x0014 */ unsigned int m_uTargetGuid;
    void SetDefaults();
};
