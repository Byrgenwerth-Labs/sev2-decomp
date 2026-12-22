#pragma once
#include "Entity/Asura_Entity_Classification.h"
// pdbx: 0x15A78, 44 bytes
class ApplyForceMsg_ImpulseData {
public:


























    // match: 0x00D894E0
    float GetFarRange() const { return m_fFarRange; }
    // match: 0x0160AF30
    float GetNearRange() const { return m_fNearRange; }
    // match: 0x00F25860
    float GetDamageAtNearRange() const { return m_fDamageAtNearRange; }
    float GetDamageAtFarRange() const;
    // match: 0x0160AF70
    float GetImpulseAtNearRange() const { return m_fImpulseAtNearRange; }
    float GetImpulseAtFarRange() const;
    unsigned int GetPlayPFXHash() const;
    unsigned int GetPlaySoundHash() const;
    // match: 0x0160AFB0
    unsigned int GetExtraInfoBPHash() const { return m_uExtraInfoBPHash; }
    bool GetIgnoreMass() const { return m_bIgnoreMass; } // match: 0x00ED0750
    void SetDamageAtNearRange(float);
    void SetDamageAtFarRange(float);
    void SetImpulseAtNearRange(float);
    void SetImpulseAtFarRange(float);
    float CalculateImpulsePower(float fLength) const;
    float CalculateDamagePower(float fLength) const;
    bool FillFromBlueprint(const unsigned int uExtraInfoBPHash);
    // match: 0x00D893F0
    ApplyForceMsg_ImpulseData() : m_fDamageAtNearRange(0.0f), m_fDamageAtFarRange(0.0f), m_fNearRange(0.0f), m_fFarRange(0.0f), m_fImpulseAtNearRange(0.0f), m_fImpulseAtFarRange(0.0f), m_uDamageTypeBPHash(0), m_uPlayPFXHash(0), m_uPlaySoundHash(0), m_uExtraInfoBPHash(0), m_bIgnoreMass(false) {
    }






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
