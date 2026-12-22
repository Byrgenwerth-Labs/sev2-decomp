#pragma once

#include "Entity/Damage/Sniper2_EntityDamage.h"

class Asura_Vector_3;
// vtable: 0x019DE254
class Sniper2_EntityDamage_ApplyDirectional : public Sniper2_EntityDamage {
    friend class Sniper2_EntityDamage_Messages;
public:
    // match: 0x01534AA0
    void GetPointOfImpact(Asura_Vector_3 &xPointOfImpact) const { xPointOfImpact = m_xPointOfImpact; }
    // match: 0x01534B00
    void GetDirection(Asura_Vector_3 &xDirection) const { xDirection = m_xDirection; }
    // match: 0x01534B60
    void GetNormal(Asura_Vector_3 &xNormal) const { xNormal = m_xNormal; }
    // match: 0x01534BC0
    unsigned int GetCollisionTypeHash() const { return m_uCollisionTypeHash; }
protected:
    /* 0x0020 */ Asura_Vector_3 m_xPointOfImpact;
    /* 0x002C */ Asura_Vector_3 m_xDirection;
    /* 0x0038 */ Asura_Vector_3 m_xNormal;
    /* 0x0044 */ unsigned int m_uCollisionTypeHash;
    // match: 0x01530C20
    Sniper2_EntityDamage_ApplyDirectional() {}
    Sniper2_EntityDamage_ApplyDirectional(const Sniper2_EntityDamage_ApplyDirectional &);






























    // match: 0x01540270
    Sniper2_EntityDamage_ApplyDirectional(const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const float fInitialDamage, const unsigned int uFromGuid, const float fTimeStamp, const Asura_Vector_3 &xPointOfImpact, const Asura_Vector_3 &xDirection, const Asura_Vector_3 &xNormal, const unsigned int uCollisionTypeHash, const unsigned int uParentGuid, unsigned int uDamageTicket) : Sniper2_EntityDamage(uTypeHash, uWeaponBPHash, fInitialDamage, uFromGuid, fTimeStamp, uParentGuid, uDamageTicket), m_xPointOfImpact(xPointOfImpact), m_xDirection(xDirection), m_xNormal(xNormal), m_uCollisionTypeHash(uCollisionTypeHash) {
    }









    // match: 0x016058F0
    Sniper2_EntityDamage_ApplyDirectional &operator=(const Sniper2_EntityDamage_ApplyDirectional &xOther)
    {
        m_xPointOfImpact = xOther.m_xPointOfImpact;
        m_xNormal = xOther.m_xNormal;
        m_xDirection = xOther.m_xDirection;
        m_uCollisionTypeHash = xOther.m_uCollisionTypeHash;

        Sniper2_EntityDamage::operator=(xOther);
        return *this;
    }
public:
    typedef Sniper2_EntityDamage PARENT;
};

// vtable: 0x019DE250
class Sniper2_EntityDamage_ApplyToEntity : public Sniper2_EntityDamage_ApplyDirectional {
    friend class Sniper2_Message_EntityDamage_ApplyToEntity;
public:
    // match: 0x01530BC0
    Sniper2_EntityDamage_ApplyToEntity() {}










































    // match: 0x01540110
    Sniper2_EntityDamage_ApplyToEntity(const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const float fInitialDamage, const unsigned int uFromGuid, const float fTimeStamp, const Asura_Vector_3 &xPointOfImpact, const Asura_Vector_3 &xDirection, const Asura_Vector_3 &xNormal, const unsigned int uHitGuid, const float fHealth, const float fAmount, const unsigned int uSurface, const unsigned int uCollisionTypeHash, const float fImpulseStrength, bool bSilentDamage, const int iBoneID, const unsigned int uNewDestroyedSkinElements, const unsigned int uGibbedSkinElements, const unsigned int uParentGuid, const int iAttachmentID, bool bScoped, bool bHeadshot, int iPFXAttachBoneID, unsigned int uDamageTicket) : Sniper2_EntityDamage_ApplyDirectional(uTypeHash, uWeaponBPHash, fInitialDamage, uFromGuid, fTimeStamp, xPointOfImpact, xDirection, xNormal, uCollisionTypeHash, uParentGuid, uDamageTicket), m_uHitGuid(uHitGuid), m_fHealth(fHealth), m_fAmount(fAmount), m_uSurfaceHash(uSurface), m_fImpulseStrength(fImpulseStrength), m_iBoneID(iBoneID), m_iPFXAttachBoneID(iPFXAttachBoneID), m_uNewDestroyedSkinElementFlags(uNewDestroyedSkinElements), m_uGibbedSkinElementFlags(uGibbedSkinElements), m_iAttachmentID(iAttachmentID), m_bSilent(bSilentDamage), m_bScoped(bScoped), m_bHeadshot(bHeadshot) {
        if (m_iPFXAttachBoneID < 0)
        {
            m_iPFXAttachBoneID = m_iBoneID;
        }
    }
    Sniper2_EntityDamage_ApplyToEntity(const Sniper2_EntityDamage_ApplyToEntity &);














    // match: 0x016057D0
    Sniper2_EntityDamage_ApplyToEntity &operator=(const Sniper2_EntityDamage_ApplyToEntity &xOther)
    {
        m_uHitGuid = xOther.m_uHitGuid;
        m_fHealth = xOther.m_fHealth;
        m_fAmount = xOther.m_fAmount;
        m_uSurfaceHash = xOther.m_uSurfaceHash;
        m_fImpulseStrength = xOther.m_fImpulseStrength;
        m_iBoneID = xOther.m_iBoneID;
        m_iPFXAttachBoneID = xOther.m_iPFXAttachBoneID;
        m_uNewDestroyedSkinElementFlags = xOther.m_uNewDestroyedSkinElementFlags;
        m_uGibbedSkinElementFlags = xOther.m_uGibbedSkinElementFlags;
        m_iAttachmentID = xOther.m_iAttachmentID;
        m_bSilent = xOther.m_bSilent;
        m_bScoped = xOther.m_bScoped;
        m_bHeadshot = xOther.m_bHeadshot;
        Sniper2_EntityDamage_ApplyDirectional::operator=(xOther);
        return *this;
    }
    unsigned int GetHitGuid() const;
    // match: 0x01530DC0
    float GetHealth() const { return m_fHealth; }
    float GetAmount() const;
    // match: 0x01534C00
    unsigned int GetSurfaceHash() const { return m_uSurfaceHash; }
    // match: 0x01562710
    float GetImpulseStrength() const { return m_fImpulseStrength; }
    // match: 0x01562750
    int GetBoneID() const { return m_iBoneID; }
    int GetPFXAttachBoneID() const;
    unsigned int GetNewDestroyedSkinElementFlags() const;
    unsigned int GetGibbedSkinElementFlags() const;
    // match: 0x01534C40
    int GetAttachmentID() const { return m_iAttachmentID; }
    // match: 0x01562FC0
    bool GetIsSilent() const { return m_bSilent; }
    // match: 0x01563000
    bool GetScoped() const { return m_bScoped; }
    // match: 0x015629B0
    bool GetHeadshot() const { return m_bHeadshot; }
    void SetToDestroyAndGibBodyPart(unsigned int);
protected:
    /* 0x0048 */ unsigned int m_uHitGuid;
    /* 0x004C */ float m_fHealth;
    /* 0x0050 */ float m_fAmount;
    /* 0x0054 */ unsigned int m_uSurfaceHash;
    /* 0x0058 */ float m_fImpulseStrength;
    /* 0x005C */ int m_iBoneID;
    /* 0x0060 */ int m_iPFXAttachBoneID;
    /* 0x0064 */ unsigned int m_uNewDestroyedSkinElementFlags;
    /* 0x0068 */ unsigned int m_uGibbedSkinElementFlags;
    /* 0x006C */ int m_iAttachmentID;
    /* 0x0070 */ bool m_bSilent;
    /* 0x0071 */ bool m_bScoped;
    /* 0x0072 */ bool m_bHeadshot;
public:
    typedef Sniper2_EntityDamage_ApplyDirectional PARENT;
};










// vtable: 0x019E7788
class Sniper2_EntityDamage_ApplyToEnvironment : public Sniper2_EntityDamage_ApplyDirectional {
    friend class Sniper2_Message_EntityDamage_ApplyToEnvironment;
public:
    // match: 0x01606740
    Sniper2_EntityDamage_ApplyToEnvironment() {}










    // match: 0x015C7F00
    Sniper2_EntityDamage_ApplyToEnvironment(const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const float fInitialDamage, const unsigned int uFromGuid, const float fTimeStamp, const Asura_Vector_3 &xPointOfImpact, const Asura_Vector_3 &xDirection, const Asura_Vector_3 &xNormal, const unsigned int uMaterialResponseHash, const unsigned short usPolyFlags, const unsigned int uCollisionTypeHash, const unsigned int uParentGuid, const unsigned int uShakeHash) : Sniper2_EntityDamage_ApplyDirectional(uTypeHash, uWeaponBPHash, fInitialDamage, uFromGuid, fTimeStamp, xPointOfImpact, xDirection, xNormal, uCollisionTypeHash, uParentGuid, 0), m_uMaterialResponseHash(uMaterialResponseHash), m_usPolyFlags(usPolyFlags), m_uShakeHash(uShakeHash) {
    }
    Sniper2_EntityDamage_ApplyToEnvironment(const Sniper2_EntityDamage_ApplyToEnvironment &);







    // match: 0x01606CE0
    Sniper2_EntityDamage_ApplyToEnvironment &operator=(const Sniper2_EntityDamage_ApplyToEnvironment &xOther)
    {
        m_uMaterialResponseHash = xOther.m_uMaterialResponseHash;
        m_usPolyFlags = xOther.m_usPolyFlags;
        m_uCollisionTypeHash = xOther.m_uCollisionTypeHash;
        m_uShakeHash = xOther.m_uShakeHash;

        PARENT::operator=(xOther);
        return *this;
    }

    // match: 0x01678680
    unsigned int GetMaterialResponseHash() const { return m_uMaterialResponseHash; }
    unsigned short GetPolyFlags() const;
    // match: 0x016786C0
    unsigned int GetShakeHash() const { return m_uShakeHash; }
protected:
    /* 0x0048 */ unsigned int m_uMaterialResponseHash;
    /* 0x004C */ unsigned short m_usPolyFlags;
    /* 0x0050 */ unsigned int m_uShakeHash;
public:
    typedef Sniper2_EntityDamage_ApplyDirectional PARENT;
};
// vtable: 0x019DE258
class Sniper2_EntityDamage_ApplyExit_ToEntity : public Sniper2_EntityDamage_ApplyDirectional {
    friend class Sniper2_Message_EntityDamage_ApplyExit_ToEntity;
public:
    // match: 0x01530EC0
    Sniper2_EntityDamage_ApplyExit_ToEntity() {}
    // match: 0x016D4840
    Sniper2_EntityDamage_ApplyExit_ToEntity(const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const unsigned int uHitGuid, const unsigned int uSurfaceHash, const unsigned int uFromGuid, const float fTimeStamp, const Asura_Vector_3 &xPointOfImpact, const Asura_Vector_3 &xDirection, const Asura_Vector_3 &xNormal, const unsigned int uCollisionType, const unsigned int uParentGuid, unsigned int uDamageTicket)
        : Sniper2_EntityDamage_ApplyDirectional(uTypeHash, uWeaponBPHash, 0.0f, uFromGuid, fTimeStamp, xPointOfImpact, xDirection, xNormal, uCollisionType, uParentGuid, uDamageTicket), m_uHitGuid(uHitGuid), m_uSurfaceHash(uSurfaceHash)
    {
    }
    Sniper2_EntityDamage_ApplyExit_ToEntity(const Sniper2_EntityDamage_ApplyExit_ToEntity &);







































    // match: 0x01605FB0
    Sniper2_EntityDamage_ApplyExit_ToEntity &operator=(const Sniper2_EntityDamage_ApplyExit_ToEntity &xOther)
    {
        m_uHitGuid = xOther.m_uHitGuid;
        m_uSurfaceHash = xOther.m_uSurfaceHash;

        Sniper2_EntityDamage_ApplyDirectional::operator=(xOther);
        return *this;
    }
    unsigned int GetHitGuid() const;
    // match: 0x01534E30
    unsigned int GetSurfaceHash() const { return m_uSurfaceHash; }
protected:
    /* 0x0048 */ unsigned int m_uHitGuid;
    /* 0x004C */ unsigned int m_uSurfaceHash;
public:
    typedef Sniper2_EntityDamage_ApplyDirectional PARENT;
};
