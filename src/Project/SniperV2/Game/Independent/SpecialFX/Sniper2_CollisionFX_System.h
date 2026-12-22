#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "SpecialFX/Asura_CFX_Effect.h"
#include "SpecialFX/Asura_CollisionFX_System.h"

class Asura_DecalSet_Properties;
class Asura_Physics_CollisionFX_Report;
class Asura_Vector_3;

// guess: SNIPER2_CFX_TYPE in this header: the project's values of the base's iType
enum SNIPER2_CFX_TYPE {
    SNIPER2_CFX_TYPE_PHYSICS_IMPACT = 0,
    SNIPER2_CFX_TYPE_PHYSICS_SLIDE = 1,
    SNIPER2_CFX_TYPE_PROJECTILE_IMPACT = 2,
    SNIPER2_CFX_TYPE_ANIMATION_EVENT = 3,
    SNIPER2_CFX_TYPE_LOS = 4,
};

// vtable: 0x019FF354
class Sniper2_CollisionFX_System : public Asura_CollisionFX_System {
public:
    typedef Asura_CollisionFX_System PARENT;
    // guess: Project_CreateCFXSystem (a member of the base) constructs the protected class
    friend class Asura_CollisionFX_System;
    static void RegisterAnimationEventCollision(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, const unsigned int uCFXHash, const unsigned int uMaterialHash, const bool bUseDirectSound, const unsigned int uSourceGuid);
    static void RegisterEffectFromLOSTest(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, const unsigned int uCFXHash, const unsigned int uMaterialHash, const unsigned int uSourceGuid, const int iAttachID);
    static void RegisterEntityEffectFromLOSTest(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, const unsigned int uCFXHash, const unsigned int uSourceGuid, const unsigned int uVictimGuid, const unsigned int uSurfaceHash, const int iAttachID);
    static unsigned int GetSurfaceTypeHashFromEnvironmentFace(const unsigned int uFaceID);
    static unsigned int GetSurfaceTypeHashFromMaterialHash(const unsigned int uMaterialHash);
    static unsigned int GetSurfaceTypeHashFromEntity(const unsigned int uGuid);
    static bool IsActorEntity(const unsigned int uGuid);
protected:




























































































    // match: 0x01691D20
    Sniper2_CollisionFX_System() {}
    // match: 0x01691F30
    virtual ~Sniper2_CollisionFX_System() {}
    virtual void InitialiseThis();
    virtual Asura_CFX_Effect *CreateEffect(const Asura_Physics_CollisionFX_Report &xCollInfo, int iType);
    static Asura_CFX_Effect *CreateEffect_Internal(unsigned int uInitialCollisionEffectHash, unsigned int uSurfaceTypeHash, int iType, const int iAttachID, bool bUseDirectSound);
    static void RegisterPresetCFX(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, const unsigned int uCFXHash, const unsigned int uSurfaceHash, const unsigned int uSource, const unsigned int uVictim, const int iType, const int iAttachID, const bool bUseDirectSound);
private:
    static unsigned int GetCollisionEffectHashFromEntity(const unsigned int uGuid);
    static unsigned int GetCollisionEffectHashFromDamageType(const unsigned int);
    static unsigned int GetCollisionEffectHashFromSurfaceType(const unsigned int uCollisionEffectHash, const unsigned int uSurfaceTypeHash);
};


// vtable: 0x019FF3D4
class Sniper2_CFX_Effect : public Asura_CFX_Effect_PFX_SE_Decal {
public:
    typedef Asura_CFX_Effect_PFX_SE_Decal PARENT;
    Sniper2_CFX_Effect(const unsigned int uPFXHash, const unsigned int uSEHash, const int iAttachID, const bool bExplosion, const Asura_DecalSet_Properties *pxDecalSetProperties, const unsigned int uFlags, const float fVolumeScale);
    virtual ~Sniper2_CFX_Effect();
    void AddExtraPFX(Asura_Collection_Vector<unsigned int> *const pxPFXHashVector);
    void AddExtraSounds(Asura_Collection_Vector<unsigned int> *const pxSoundEventHashVector);
    virtual void Start(const Asura_Physics_CollisionFX_Report &xCollInfo);
    virtual void Update(const Asura_Physics_CollisionFX_Report &xCollInfo);
    virtual void Stop(bool bImmediate);
    virtual void ReleaseHandles();
    virtual void StartClient(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal);
    virtual void UpdateClient(const Asura_Vector_3 *pxPosition, const Asura_Vector_3 *pxNormal, const float *pfVolumeScale);
    virtual void StopClient();
protected:
    /* 0x0074 */ Asura_Collection_Vector<Asura_CFX_PFX_Handle> m_xExtraPFX;
    /* 0x0084 */ Asura_Collection_Vector<Asura_CFX_SE_Handle> m_xExtraSounds;
    /* 0x0094 */ int m_iHitAttachementID;
    /* 0x0098 */ bool m_bExplosion;
};
