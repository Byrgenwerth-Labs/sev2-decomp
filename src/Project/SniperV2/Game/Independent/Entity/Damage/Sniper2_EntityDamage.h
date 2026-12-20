#pragma once

// pdbx: 0xAF87, 32 bytes, vtable 0x019DD828
class Sniper2_EntityDamage {
public:
    Sniper2_EntityDamage();
    Sniper2_EntityDamage(unsigned int uTypeHash, unsigned int uWeaponBPHash, float fInitialDamage, unsigned int uAttackerGuid, float fTimeStamp, unsigned int uParentID, unsigned int uDamageTicket);
    virtual ~Sniper2_EntityDamage(); // vtable +0x00
    unsigned int GetDamageType() const;
    unsigned int GetWeaponBPHash() const;
    unsigned int GetAttackerGuid() const;
    unsigned int GetParentGuid() const;
    unsigned int GetDamageTicket() const;
    float GetInitialDamage() const;
    float GetTimeStamp() const;
    // match: 0x016059A0
    Sniper2_EntityDamage &operator=(const Sniper2_EntityDamage &xOther)
    {
        m_uTypeHash = xOther.m_uTypeHash;
        m_uWeaponBPHash = xOther.m_uWeaponBPHash;
        m_uAttackerGuid = xOther.m_uAttackerGuid;
        m_uParentGuid = xOther.m_uParentGuid;
        m_uDamageTicket = xOther.m_uDamageTicket;
        m_fInitialDamage = xOther.m_fInitialDamage;
        return *this;
    }
    /* 0x0004 */ unsigned int m_uTypeHash;
    /* 0x0008 */ unsigned int m_uWeaponBPHash;
    /* 0x000C */ unsigned int m_uAttackerGuid;
    /* 0x0010 */ unsigned int m_uParentGuid;
    /* 0x0014 */ unsigned int m_uDamageTicket;
    /* 0x0018 */ float m_fInitialDamage;
    /* 0x001C */ float m_fTimeStamp;
};





// match: 0x01527890
inline Sniper2_EntityDamage::Sniper2_EntityDamage(unsigned int uTypeHash, unsigned int uWeaponBPHash, float fInitialDamage, unsigned int uAttackerGuid, float fTimeStamp, unsigned int uParentID, unsigned int uDamageTicket)
    : m_uTypeHash(uTypeHash), m_uWeaponBPHash(uWeaponBPHash), m_uAttackerGuid(uAttackerGuid), m_uParentGuid(uParentID), m_uDamageTicket(uDamageTicket)
{
    m_fInitialDamage = fInitialDamage;
    m_fTimeStamp = fTimeStamp;
}

// match: 0x015279A0
inline Sniper2_EntityDamage::~Sniper2_EntityDamage()
{ }
