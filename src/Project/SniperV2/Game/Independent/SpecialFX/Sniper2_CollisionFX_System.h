#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "SpecialFX/Asura_CFX_Effect.h"
#include "SpecialFX/Asura_CollisionFX_System.h"

class Asura_DecalSet_Properties;
class Asura_Physics_CollisionFX_Report;
class Asura_Vector_3;

// vtable: 0x019FF354
class Sniper2_CollisionFX_System : public Asura_CollisionFX_System {
public:
    typedef Asura_CollisionFX_System PARENT;
    // guess: Project_CreateCFXSystem (a member of the base) constructs the protected class
    friend class Asura_CollisionFX_System;
    static void RegisterAnimationEventCollision(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, unsigned int uCFXHash, unsigned int uMaterialHash, bool bUseDirectSound, unsigned int uSourceGuid);
    static void RegisterEffectFromLOSTest(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, unsigned int uCFXHash, unsigned int uMaterialHash, unsigned int uSourceGuid, int iAttachID);
    static void RegisterEntityEffectFromLOSTest(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, unsigned int uCFXHash, unsigned int uSourceGuid, unsigned int uVictimGuid, unsigned int uSurfaceHash, int iAttachID);
    static unsigned int GetSurfaceTypeHashFromEnvironmentFace(unsigned int uFaceID);
    static unsigned int GetSurfaceTypeHashFromMaterialHash(unsigned int uMaterialHash);
    static unsigned int GetSurfaceTypeHashFromEntity(unsigned int uGuid);
    static bool IsActorEntity(unsigned int uGuid);
protected:






































































































    // match: 0x01691D20
    Sniper2_CollisionFX_System() {}
    virtual ~Sniper2_CollisionFX_System() {} // match: 0x01691F30
    virtual void InitialiseThis();
    virtual Asura_CFX_Effect *CreateEffect(const Asura_Physics_CollisionFX_Report &xCollInfo, int iType);
    static Asura_CFX_Effect *CreateEffect_Internal(unsigned int uInitialCollisionEffectHash, unsigned int uSurfaceTypeHash, int iType, int iAttachID, bool bUseDirectSound);
    static void RegisterPresetCFX(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, unsigned int uCFXHash, unsigned int uSurfaceHash, unsigned int uSource, unsigned int uVictim, int iType, int iAttachID, bool bUseDirectSound);
private:
    static unsigned int GetCollisionEffectHashFromEntity(unsigned int uGuid);
    static unsigned int GetCollisionEffectHashFromDamageType(unsigned int);
    static unsigned int GetCollisionEffectHashFromSurfaceType(unsigned int uCollisionEffectHash, unsigned int uSurfaceTypeHash);
};

// guess: Sniper2_CFX_Effect: out-of-line functions in Sniper2_CollisionFX_System.cpp (11)
// vtable: 0x019FF3D4
class Sniper2_CFX_Effect : public Asura_CFX_Effect_PFX_SE_Decal {
public:
    typedef Asura_CFX_Effect_PFX_SE_Decal PARENT;
    Sniper2_CFX_Effect(unsigned int uPFXHash, unsigned int uSEHash, int iAttachID, bool bExplosion, const Asura_DecalSet_Properties *pxDecalSetProperties, unsigned int uFlags, float fVolumeScale);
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
