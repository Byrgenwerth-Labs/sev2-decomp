#pragma once

#include "Entity/Damage/Sniper2_EntityDamage.h"

class ApplyForceMsg_ImpulseData;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Physics_RigidBodyInstance;
class Asura_Vector_3;
class Sniper2_PhysicsQueryResult;
class Sniper2_ServerEntity_Container;
class Sniper2_ServerEntity_PhysicalObject;

// pdbx: 0xF514, 36 bytes, vtable 0x019DD824
class Sniper2_EntityDamage_Request : public Sniper2_EntityDamage {
    friend class Sniper2_EntityDamage_Messages;
public:
    unsigned int GetFromMarkerPointHash() const;
protected:
    /* 0x0020 */ unsigned int m_uFromMarkerPointHash;
    Sniper2_EntityDamage_Request();
    Sniper2_EntityDamage_Request(const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const float fInitialDamage, const unsigned int uFromGuid, const unsigned int uFromMarkerPointHash, const float fTimeStamp, const unsigned int uParentGuid, unsigned int uDamageTicket);
    Sniper2_EntityDamage_Request(const Sniper2_EntityDamage_Request &);
    Sniper2_EntityDamage_Request &operator=(const Sniper2_EntityDamage_Request &xOther);
public:
    typedef Sniper2_EntityDamage PARENT;
};

// pdbx: 0xF529, 108 bytes, vtable 0x019DD820
class Sniper2_EntityDamage_RequestVictim : public Sniper2_EntityDamage_Request {
public:
    Sniper2_EntityDamage_RequestVictim();
    Sniper2_EntityDamage_RequestVictim(const Sniper2_EntityDamage_RequestVictim &);
    Sniper2_EntityDamage_RequestVictim &operator=(const Sniper2_EntityDamage_RequestVictim &xOther);
    bool Apply();
    unsigned int GetEntityToDamage() const;
    void GetPointOfImpact(Asura_Vector_3 &xPointOfImpact) const;
    void GetDirection(Asura_Vector_3 &xDirection) const;
    void GetNormal(Asura_Vector_3 &xNormal) const;
    float GetImpulseStrength() const;
    unsigned int GetSurfaceHash() const;
    unsigned int GetCollisionType() const;
    int GetBoneID() const;
    int GetPFXBoneIDOverride() const;
    int GetAttachmentID() const;
    bool GetIsSilent() const;
    bool GetDoNotFlinch() const;
    bool GetBulletCamDeath() const;
    bool GetScoped() const;
    bool GetHeadshot() const;
    bool GetGutshot() const;
    void SetDoNotFlinch(bool);
    int GetPFXAttachBoneID() const;
    static float GetDamageResistanceForEntity(unsigned int uVictim, unsigned int uDamageType);
    static float GetDamageResistanceFromBP(unsigned int uResistance, unsigned int uDamageType);
protected:
    /* 0x0024 */ unsigned int m_uEntityToDamage;
    /* 0x0028 */ Asura_Vector_3 m_xPointOfImpact;
    /* 0x0034 */ Asura_Vector_3 m_xDirection;
    /* 0x0040 */ Asura_Vector_3 m_xNormal;
    /* 0x004C */ float m_fImpulseStrength;
    /* 0x0050 */ unsigned int m_uSurfaceHash;
    /* 0x0054 */ unsigned int m_uCollisionType;
    /* 0x0058 */ int m_iBoneID;
    /* 0x005C */ int m_iPFXBoneIDOverride;
    /* 0x0060 */ int m_iAttachmentID;
    /* 0x0064 */ bool m_bSilent;
    /* 0x0065 */ bool m_bDoNotFlinch;
    /* 0x0066 */ bool m_bBulletCamDeath;
    /* 0x0067 */ bool m_bScoped;
    /* 0x0068 */ bool m_bHeadshot;
    /* 0x0069 */ bool m_bGutshot;
public:
    typedef Sniper2_EntityDamage_Request PARENT;
    friend class Sniper2_EntityDamage_Messages;
















































































    // match: 0x015275B0
    Sniper2_EntityDamage_RequestVictim(const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const float fInitialDamage, const unsigned int uFromGuid, const unsigned int uFromMarkerPointHash, const float fTimeStamp, const unsigned int uEntityToDamage, const Asura_Vector_3 &xPointOfImpact, const Asura_Vector_3 &xDirection, const Asura_Vector_3 &xNormal, const unsigned int uSurfaceHash, const unsigned int uCollisionType, const bool bSilentDamage, const float fImpulseStrength, const int iBoneID, const unsigned int uParentGuid, const int iAttachmentID, const bool bDoNotFlinch, const int iPFXBoneIDOverride, const bool bBulletCamDeath, const bool bScoped, const bool bHeadshot, const bool bGutshot, unsigned int uDamageTicket)
        : Sniper2_EntityDamage_Request(uTypeHash, uWeaponBPHash, fInitialDamage, uFromGuid, uFromMarkerPointHash, fTimeStamp, uParentGuid, uDamageTicket), m_uEntityToDamage(uEntityToDamage), m_xPointOfImpact(xPointOfImpact), m_xDirection(xDirection), m_xNormal(xNormal)
    {
        m_fImpulseStrength = fImpulseStrength; m_uSurfaceHash = uSurfaceHash; m_uCollisionType = uCollisionType; m_iBoneID = iBoneID; m_iPFXBoneIDOverride = iPFXBoneIDOverride; m_iAttachmentID = iAttachmentID; m_bSilent = bSilentDamage; m_bDoNotFlinch = bDoNotFlinch; m_bBulletCamDeath = bBulletCamDeath; m_bScoped = bScoped; m_bHeadshot = bHeadshot; m_bGutshot = bGutshot; ASURA_ASSERT(Asura_Maths::Abs(xDirection.MagnitudeSquared() - 1.0f) < 1e-4f, "Direction should be normalised");
    }
};

// pdbx: 0xF542, 48 bytes, vtable 0x019E7790
class Sniper2_EntityDamage_RequestSpatial : public Sniper2_EntityDamage_Request {
public:
    float GetMaxImpulseStrength() const;
    unsigned int GetIgnoreGuid() const;
    unsigned int GetCollisionTypeHash() const;
protected:
    /* 0x0024 */ float m_fMaxImpulseStrength;
    /* 0x0028 */ unsigned int m_uIgnoreGuid;
    /* 0x002C */ unsigned int m_uCollisionTypeHash;
    Sniper2_EntityDamage_RequestSpatial();
    Sniper2_EntityDamage_RequestSpatial(const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const unsigned int uFromGuid, const unsigned int uFromMarkerPointHash, const float fTimeStamp, const float fInitialDamage, const float fMaxImpulseStrength, const unsigned int uIgnoreGuid, const unsigned int uCollisionTypeHash, const unsigned int uParentGuid, unsigned int uDamageTicket);
    Sniper2_EntityDamage_RequestSpatial(const Sniper2_EntityDamage_RequestSpatial &);
    Sniper2_EntityDamage_RequestSpatial &operator=(const Sniper2_EntityDamage_RequestSpatial &xOther);
    bool LOSTest(Sniper2_ServerEntity_PhysicalObject &xFrom, const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xDirection, const float fMaxRange, const float fParametric, const bool bIgnoreEntities) const;
    bool ApplyToEntity(Sniper2_ServerEntity_PhysicalObject &xFrom, const Asura_LOS_InputData &xLOSInput, const Asura_LOS_OutputData &xLOSOutput, const float fParametric) const;
    bool ApplyToEnvironment(const Asura_LOS_InputData &xLOSInput, const Asura_LOS_OutputData &xLOSOutput) const;
public:
    typedef Sniper2_EntityDamage_Request PARENT;
    friend class Sniper2_EntityDamage_Messages;
















































































};

// pdbx: 0xF55D, 72 bytes, vtable 0x019E778C
class Sniper2_EntityDamage_RequestRadial : public Sniper2_EntityDamage_RequestSpatial {
    friend class Sniper2_Message_EntityDamage_RequestRadial; // guess: Sniper2_Message_EntityDamage_RequestRadial reads RequestRadial protected members in Pack and Unpack
public:
    Sniper2_EntityDamage_RequestRadial();
    Sniper2_EntityDamage_RequestRadial(const Asura_Vector_3 &xOrigin, const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const unsigned int uFromGuid, const unsigned int uFromMarkerPointHash, const float fTimeStamp, const float finitialDamage, const float fMaxImpulseStrength, const unsigned int uIgnoreGuid, const float fRadiusFor100PercentDamage, const float fRadiusFor0PercentDamage, const bool bPerformLOSTest, const unsigned int uCollisionTypeHash, unsigned int uParentGuid, const bool bSecondary, unsigned int uDamageTicket);
    Sniper2_EntityDamage_RequestRadial(const Sniper2_EntityDamage_RequestRadial &);
    Sniper2_EntityDamage_RequestRadial &operator=(const Sniper2_EntityDamage_RequestRadial &xOther);
    bool Apply() const;
    float GetRadiusFor100PercentDamage() const;
    float GetRadius0PercentDamage() const;
    const Asura_Vector_3 &GetOrigin() const;
    static void ApplyEngineRadialForce(const ApplyForceMsg_ImpulseData &xImpulseData, const Asura_Vector_3 &xSourcePosition, unsigned int uSourceGuid, unsigned int uIgnoreGuid);
protected:
    /* 0x0030 */ float m_fRadiusFor100PercentDamage;
    /* 0x0034 */ float m_fRadiusFor0PercentDamage;
    /* 0x0038 */ bool m_bPerformLOSTest;
    /* 0x003C */ Asura_Vector_3 m_xOrigin;
    bool ApplyToEntity(Sniper2_ServerEntity_PhysicalObject &xTo) const;
    bool ApplyToContainerEntity(const Sniper2_ServerEntity_Container &xTo, const Sniper2_PhysicsQueryResult &xResult) const;
public:
    typedef Sniper2_EntityDamage_RequestSpatial PARENT;
};

// guess: Sniper2_PhysicsQueryResult: out-of-line functions in Sniper2_EntityDamage_RequestVictim.cpp (2)
// pdbx: 0x15A82, 24 bytes
class Sniper2_PhysicsQueryResult {
public:
    Sniper2_PhysicsQueryResult();
    void Set(const Asura_Physics_RigidBodyInstance *const pxBody, unsigned int uContainerUID);
    /* 0x0000 */ unsigned int m_uEntityGuid;
    /* 0x0004 */ unsigned int m_uContainerUID;
    /* 0x0008 */ Asura_Vector_3 m_xCollMeshCentre;
    /* 0x0014 */ float m_fMaxRadius;
};

// guess: Sniper2_PhysicsQueryResultStorage: out-of-line functions in Sniper2_EntityDamage_RequestVictim.cpp (5)
// pdbx: 0x15A6D, 1540 bytes
class Sniper2_PhysicsQueryResultStorage {
public:
    Sniper2_PhysicsQueryResultStorage();
    void Reset();
    void AddResult(const Asura_Physics_RigidBodyInstance *const pxBody, unsigned int uContainerUID);
    unsigned int GetNumResults() const;
    const Sniper2_PhysicsQueryResult &GetResult(unsigned int uIndex);
private:
    /* 0x0000 */ Sniper2_PhysicsQueryResult m_axResult[64];
    /* 0x0600 */ unsigned int m_uNumResults;
};

// match: 0x015277F0
inline Sniper2_EntityDamage_Request::Sniper2_EntityDamage_Request(const unsigned int uTypeHash, const unsigned int uWeaponBPHash, const float fInitialDamage, const unsigned int uFromGuid, const unsigned int uFromMarkerPointHash, const float fTimeStamp, const unsigned int uParentGuid, unsigned int uDamageTicket)
    : Sniper2_EntityDamage(uTypeHash, uWeaponBPHash, fInitialDamage, uFromGuid, fTimeStamp, uParentGuid, uDamageTicket), m_uFromMarkerPointHash(uFromMarkerPointHash)
{
}

// match: 0x01607E80
inline Sniper2_EntityDamage_RequestVictim &Sniper2_EntityDamage_RequestVictim::operator=(const Sniper2_EntityDamage_RequestVictim &xOther)
{
    m_uEntityToDamage = xOther.m_uEntityToDamage;
    m_xPointOfImpact = xOther.m_xPointOfImpact;
    m_xDirection = xOther.m_xDirection;
    m_xNormal = xOther.m_xNormal;
    m_fImpulseStrength = xOther.m_fImpulseStrength;
    m_uSurfaceHash = xOther.m_uSurfaceHash;
    m_uCollisionType = xOther.m_uCollisionType;
    m_iBoneID = xOther.m_iBoneID;
    m_iPFXBoneIDOverride = xOther.m_iPFXBoneIDOverride;
    m_iAttachmentID = xOther.m_iAttachmentID;
    m_bSilent = xOther.m_bSilent;
    m_bDoNotFlinch = xOther.m_bDoNotFlinch;
    m_bBulletCamDeath = xOther.m_bBulletCamDeath;
    m_bScoped = xOther.m_bScoped;
    m_bHeadshot = xOther.m_bHeadshot;
    m_bGutshot = xOther.m_bGutshot;
    Sniper2_EntityDamage_Request::operator=(xOther);
    return *this;
}

// match: 0x016077A0
inline Sniper2_EntityDamage_Request &Sniper2_EntityDamage_Request::operator=(const Sniper2_EntityDamage_Request &xOther)
{
    m_uFromMarkerPointHash = xOther.m_uFromMarkerPointHash;

    Sniper2_EntityDamage::operator=(xOther);
    return *this;
}

// match: 0x016070F0
inline Sniper2_EntityDamage_RequestSpatial::Sniper2_EntityDamage_RequestSpatial() {}

// match: 0x01607710
inline Sniper2_EntityDamage_RequestSpatial &Sniper2_EntityDamage_RequestSpatial::operator=(const Sniper2_EntityDamage_RequestSpatial &xOther)
{
    m_fMaxImpulseStrength = xOther.m_fMaxImpulseStrength;
    m_uIgnoreGuid = xOther.m_uIgnoreGuid;
    m_uCollisionTypeHash = xOther.m_uCollisionTypeHash;

    Sniper2_EntityDamage_Request::operator=(xOther);
    return *this;
}

// match: 0x01607080
inline Sniper2_EntityDamage_RequestRadial::Sniper2_EntityDamage_RequestRadial() {}

// match: 0x01607670
inline Sniper2_EntityDamage_RequestRadial &Sniper2_EntityDamage_RequestRadial::operator=(const Sniper2_EntityDamage_RequestRadial &xOther)
{
    m_fRadiusFor100PercentDamage = xOther.m_fRadiusFor100PercentDamage;
    m_fRadiusFor0PercentDamage = xOther.m_fRadiusFor0PercentDamage;
    m_bPerformLOSTest = xOther.m_bPerformLOSTest;
    m_xOrigin = xOther.m_xOrigin;

    Sniper2_EntityDamage_RequestSpatial::operator=(xOther);
    return *this;
}

// match: 0x0160BB90
// Sniper2_EntityDamage_RequestSpatial::GetIgnoreGuid
inline unsigned int Sniper2_EntityDamage_RequestSpatial::GetIgnoreGuid() const { return m_uIgnoreGuid; }

// match: 0x0160AA30
// Sniper2_EntityDamage_RequestSpatial::GetCollisionTypeHash
inline unsigned int Sniper2_EntityDamage_RequestSpatial::GetCollisionTypeHash() const { return m_uCollisionTypeHash; }

// match: 0x0160BBD0
// Sniper2_EntityDamage_RequestRadial::GetOrigin
inline const Asura_Vector_3 &Sniper2_EntityDamage_RequestRadial::GetOrigin() const { return m_xOrigin; }
