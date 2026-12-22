#pragma once

// vtable: 0x019DD828
class Sniper2_EntityDamage {
public:
    // match: 0x01530CB0
    Sniper2_EntityDamage() {}
    // match: 0x01534A60
    unsigned int GetAttackerGuid() const { return m_uAttackerGuid; }




















    // match: 0x01527890
    Sniper2_EntityDamage(unsigned int uTypeHash, unsigned int uWeaponBPHash, float fInitialDamage, unsigned int uAttackerGuid, float fTimeStamp, unsigned int uParentID, unsigned int uDamageTicket) : m_uTypeHash(uTypeHash), m_uWeaponBPHash(uWeaponBPHash), m_uAttackerGuid(uAttackerGuid), m_uParentGuid(uParentID), m_uDamageTicket(uDamageTicket), m_fInitialDamage(fInitialDamage), m_fTimeStamp(fTimeStamp) {}

    // match: 0x015279A0
    virtual ~Sniper2_EntityDamage() {} // vtable +0x00
    // match: 0x0153FF90
    unsigned int GetDamageType() const { return m_uTypeHash; }
    // match: 0x0153FFD0
    unsigned int GetWeaponBPHash() const { return m_uWeaponBPHash; }
    // match: 0x01540010
    unsigned int GetParentGuid() const { return m_uParentGuid; }
    // match: 0x01540050
    unsigned int GetDamageTicket() const { return m_uDamageTicket; }
    // match: 0x01540090
    float GetInitialDamage() const { return m_fInitialDamage; }
    // match: 0x015400D0
    float GetTimeStamp() const { return m_fTimeStamp; }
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
