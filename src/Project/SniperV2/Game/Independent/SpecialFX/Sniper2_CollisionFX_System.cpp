#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Decals/Asura_Decal_Manager.h"
#include "Decals/Asura_Decal_System.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Container/Sniper2_ServerEntity_Container.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Interface/Asura_CommandConsole.h"
#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"

// data: 0x019FF274
const float fSNIPER2_CFX_MINSPEEDFORCFX = 0.01f;
// data: 0x01A38674
static float dvs_fSniper2_MinObjectSizeForDecals = 0.25f;






















// match: 0x01691C30
Asura_CollisionFX_System *Asura_CollisionFX_System::Project_CreateCFXSystem()
{

    if (!Asura_CommandConsole::VarExists(L"Sniper2.CFX.MinObjectSizeForDecals")) {

        Asura_CommandConsole::AddVar(L"Sniper2.CFX.MinObjectSizeForDecals", &dvs_fSniper2_MinObjectSizeForDecals, 0.0f, 100.0f);
    }

    return new Sniper2_CollisionFX_System;
}















// match: 0x01691F90
Sniper2_CFX_Effect::Sniper2_CFX_Effect(const unsigned int uPFXHash, const unsigned int uSEHash, const int iAttachID, const bool bExplosion, const Asura_DecalSet_Properties *pxDecalSetProperties, const unsigned int uFlags, const float fVolumeScale)
    : Asura_CFX_Effect_PFX_SE_Decal(uPFXHash, uSEHash, pxDecalSetProperties, uFlags, fVolumeScale), m_xExtraPFX(0u, NULL), m_xExtraSounds(0u, NULL), m_iHitAttachementID(iAttachID), m_bExplosion(bExplosion) {
}

// match: 0x016920D0
Sniper2_CFX_Effect::~Sniper2_CFX_Effect()
{
}
// match: 0x01692150
void Sniper2_CFX_Effect::AddExtraPFX(Asura_Collection_Vector<unsigned int> *const pxPFXHashVector)
{
    m_xExtraPFX.Clear();

    if (pxPFXHashVector != NULL) {

        const unsigned int uSize = pxPFXHashVector->GetSize();
        if (uSize > 0u) {

            m_xExtraPFX.Reserve(uSize);

            for (unsigned int u = 0u; u < uSize; ++u) {

                const unsigned int uPFXID = (*pxPFXHashVector)[u];
                if (uPFXID == 0u) { continue; }

                m_xExtraPFX.PushBack(Asura_CFX_PFX_Handle(uPFXID, 15u));
            }
        }
    }
}
// match: 0x01692240
void Sniper2_CFX_Effect::AddExtraSounds(Asura_Collection_Vector<unsigned int> *const pxSoundEventHashVector)
{
    m_xExtraSounds.Clear();

    if (pxSoundEventHashVector != NULL) {

        const unsigned int uSize = pxSoundEventHashVector->GetSize();
        if (uSize > 0u) {

            m_xExtraSounds.Reserve(uSize);

            for (unsigned int u = 0u; u < uSize; ++u) {

                const unsigned int uSoundEventID = (*pxSoundEventHashVector)[u];
                if (uSoundEventID == 0u) { continue; }

                m_xExtraSounds.PushBack(Asura_CFX_SE_Handle(uSoundEventID, GetVolumeScale()));
            }
        }
    }
}
// match: 0x016923B0
void Sniper2_CFX_Effect::Start(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    PARENT::Start(xCollInfo);


































































    for (unsigned int u = 0u; u < m_xExtraPFX.GetSize(); ++u) {

        m_xExtraPFX[u].Start(*this, xCollInfo);
    }


    for (unsigned int u = 0u; u < m_xExtraSounds.GetSize(); ++u) {

        m_xExtraSounds[u].Start(*this, xCollInfo);
    }
}
// match: 0x016924C0
void Sniper2_CFX_Effect::Update(const Asura_Physics_CollisionFX_Report &xCollInfo)
{
    PARENT::Update(xCollInfo);


    for (unsigned int u = 0u; u < m_xExtraPFX.GetSize(); ++u) {

        m_xExtraPFX[u].Update(*this, xCollInfo);
    }


    for (unsigned int u = 0u; u < m_xExtraSounds.GetSize(); ++u) {

        m_xExtraSounds[u].Update(*this, xCollInfo);
    }
}
// match: 0x016925D0
void Sniper2_CFX_Effect::Stop(bool bImmediate)
{
    PARENT::Stop(bImmediate);

    for (unsigned int u = 0u; u < m_xExtraPFX.GetSize(); ++u) {

        m_xExtraPFX[u].Stop(bImmediate);
    }

    for (unsigned int u = 0u; u < m_xExtraSounds.GetSize(); ++u) {

        m_xExtraSounds[u].Stop(bImmediate);
    }
}
// match: 0x016926D0
void Sniper2_CFX_Effect::ReleaseHandles()
{
    PARENT::ReleaseHandles();


    for (unsigned int u = 0u; u < m_xExtraSounds.GetSize(); ++u) {

        m_xExtraSounds[u].ReleaseHandle();
    }
}
// match: 0x01692770
void Sniper2_CFX_Effect::StartClient(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xNormal)
{
    PARENT::StartClient(xPosition, xNormal);

    for (unsigned int u = 0u; u < m_xExtraPFX.GetSize(); ++u) {

        m_xExtraPFX[u].Start(*this, xPosition, xNormal, ASURA_GUID_UNREGISTERED);
    }

    for (unsigned int u = 0u; u < m_xExtraSounds.GetSize(); ++u) {

        m_xExtraSounds[u].Start(*this, xPosition);
    }
}
// match: 0x01692890
void Sniper2_CFX_Effect::UpdateClient(const Asura_Vector_3 *pxPosition, const Asura_Vector_3 *pxNormal, const float *pfVolumeScale)
{
    PARENT::UpdateClient(pxPosition, pxNormal, pfVolumeScale);

    for (unsigned int u = 0u; u < m_xExtraPFX.GetSize(); ++u) {

        m_xExtraPFX[u].Update(*this);
    }

    for (unsigned int u = 0u; u < m_xExtraSounds.GetSize(); ++u) {

        m_xExtraSounds[u].Update(*this, *pxPosition);
    }
}
// match: 0x016929A0
void Sniper2_CFX_Effect::StopClient()
{
    PARENT::StopClient();

    for (unsigned int u = 0u; u < m_xExtraPFX.GetSize(); ++u) {

        m_xExtraPFX[u].Stop(false);
    }

    for (unsigned int u = 0u; u < m_xExtraSounds.GetSize(); ++u) {

        m_xExtraSounds[u].Stop(false);
    }
}




// match: 0x01692A90
void Sniper2_CollisionFX_System::InitialiseThis()
{
    Asura_Container_System::SetReportEnvironmentCollisionFX(true);
    Asura_Container_System::SetReportObjectCollisionFX(true);
    SetEnableSlidingCollisions(true);
    SetThresholdMinSpeed(fSNIPER2_CFX_MINSPEEDFORCFX);

    PARENT::InitialiseThis();
}





// match: 0x01692C20
Asura_CFX_Effect *Sniper2_CollisionFX_System::CreateEffect(const Asura_Physics_CollisionFX_Report &xCollInfo, int iType)
{
    unsigned int uEntity1 = xCollInfo.GetObject1EntityGuid();
    unsigned int uEntity2 = xCollInfo.GetObject2EntityGuid();



    if (iType == SNIPER2_CFX_TYPE_PHYSICS_IMPACT && IsActorEntity(uEntity1)) {

        if (2.5f > xCollInfo.GetRelVelocity().Magnitude()) {

            return NULL;
        }
    }

    if (xCollInfo.IsEnvironmentCollision()) {

        unsigned int uInitialCollisionEffectHash = GetCollisionEffectHashFromEntity(uEntity1);
        unsigned int uSurfaceTypeHash = GetSurfaceTypeHashFromEnvironmentFace(xCollInfo.GetEnvironmentFaceID());

        const Asura_Blueprint *pxInitialCFXBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA3D05343, uInitialCollisionEffectHash);
        if (pxInitialCFXBP != NULL) {

            float fMinRelativeV = pxInitialCFXBP->GetParameterAsFloat(0x90776DFB, -1.0f);
            if (fMinRelativeV > xCollInfo.GetRelVelocity().Magnitude()) {

                return NULL;
            }
        }

        return CreateEffect_Internal(uInitialCollisionEffectHash, uSurfaceTypeHash, iType, 0, false);
    }



    Asura_AVector3 xVel1;
    Asura_AVector3 xVel2;
    const Asura_Physics_RigidBodyInstance *pxRBI1 = Asura_Physics_RigidBodyInstance::GetInstancePointer(xCollInfo.GetObject1PhysicsHandle());
    if (pxRBI1 != NULL) {

        Asura_AVector3 xAngVel;
        pxRBI1->GetVelocitiesOfBody(xVel1, xAngVel);

    } else {

        xVel1.Zero();
    }
    const Asura_Physics_RigidBodyInstance *pxRBI2 = Asura_Physics_RigidBodyInstance::GetInstancePointer(xCollInfo.GetObject2PhysicsHandle());
    if (pxRBI2 != NULL) {

        Asura_AVector3 xAngVel;
        pxRBI2->GetVelocitiesOfBody(xVel2, xAngVel);

    } else {

        xVel2.Zero();
    }
    if (xVel2.MagnitudeSquared() > xVel1.MagnitudeSquared()) {

        uEntity1 = xCollInfo.GetObject2EntityGuid();
        uEntity2 = xCollInfo.GetObject1EntityGuid();
    }

    unsigned int uInitialCollisionEffectHash = GetCollisionEffectHashFromEntity(uEntity1);
    unsigned int uSurfaceTypeHash = GetSurfaceTypeHashFromEntity(uEntity2);

    const Asura_Blueprint *pxInitialCFXBP = Asura_Blueprint_System::GetBlueprintByHashID(0xA3D05343, uInitialCollisionEffectHash);
    if (pxInitialCFXBP != NULL) {

        float fMinRelativeV = pxInitialCFXBP->GetParameterAsFloat(0x90776DFB, -1.0f);
        if (fMinRelativeV > xCollInfo.GetRelVelocity().Magnitude()) {

            return NULL;
        }
    }
    return CreateEffect_Internal(uInitialCollisionEffectHash, uSurfaceTypeHash, iType, 0, false);
}





// match: 0x01693220
Asura_CFX_Effect *Sniper2_CollisionFX_System::CreateEffect_Internal(unsigned int uInitialCollisionEffectHash, unsigned int uSurfaceTypeHash, int iType, const int iAttachID, bool bUseDirectSound)
{



    const unsigned int uCollisionEffectHash = GetCollisionEffectHashFromSurfaceType(uInitialCollisionEffectHash, uSurfaceTypeHash);


    if (uCollisionEffectHash == 0u) {

        return NULL;
    }


    const Asura_Blueprint *const pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xA3D05343, uCollisionEffectHash);


    if (pxBlueprint == NULL) {

        return NULL;
    }

    Sniper2_CFX_Effect *pxNewEffect = NULL;

    unsigned int uSEHash = 0u;
    if (bUseDirectSound) {

        uSEHash = pxBlueprint->GetParameterAsHash(0x25827A94, 0u);
    }


    if (uSEHash == 0u) {

        uSEHash = pxBlueprint->GetParameterAsHash(0xA0D8F2BC, 0u);
    }


    unsigned int uPrimaryPFXHash = 0u;


    Asura_Collection_Vector<unsigned int> xPFXHashes;
    pxBlueprint->EnumerateParamsIntoCollection<unsigned int>(Asura_ConcatenateHashID(0x1B142, "."), 2u, xPFXHashes);

    if (xPFXHashes.GetSize() > 0u) {

        uPrimaryPFXHash = *xPFXHashes.GetFront();
        xPFXHashes.EraseIndex(0u);
    }

    bool bExplosion = pxBlueprint->GetParameterAsBool(0xE9EE427C, false);

    {






        const unsigned int uDecalSetHash = pxBlueprint->GetParameterAsHash(0x21446995, 0u);

        const Asura_DecalManager_DecalSet *const pxDecalSet = uDecalSetHash != 0u ? Asura_Decal_Manager::GetDecalSet(uDecalSetHash) : NULL;


        if (pxDecalSet != NULL) {

            if (pxDecalSet->GetNumDecals()) {

                const int iMaxDecalIndex = pxDecalSet->GetNumDecals() - 1;
                const int iDecalIndex = Asura_Random::GetInt(0, iMaxDecalIndex);
                Asura_DecalSet_Properties xProperties(uDecalSetHash, iDecalIndex, 1.0f, 0.0f, 0u);

                pxNewEffect = new Sniper2_CFX_Effect(uPrimaryPFXHash, uSEHash, iAttachID, bExplosion, &xProperties, 29u, 1.0f);

            } else {

                ASURA_ASSERTF(pxDecalSet->GetNumDecals(), "No Decals in Set %s", pxDecalSet->GetName());
            }
        }
    }



    if (pxNewEffect == NULL) {

        pxNewEffect = new Sniper2_CFX_Effect(uPrimaryPFXHash, uSEHash, iAttachID, bExplosion, NULL, 29u, 1.0f);
    }

    if (pxNewEffect != NULL) {

        pxNewEffect->AddExtraPFX(&xPFXHashes);


        if (iType == SNIPER2_CFX_TYPE_ANIMATION_EVENT) {

            pxNewEffect->SetFlags(224u);

        } else if (iType == SNIPER2_CFX_TYPE_LOS) {

            pxNewEffect->SetFlags(192u);
            pxNewEffect->SetMinMaxRepeatDelay(0.0f, 0.0f);

        } else {


            pxNewEffect->SetFlags(128u);
            pxNewEffect->SetMinMaxRepeatDelay(0.0f, 0.0f);
        }
    }
    return pxNewEffect;
}







// match: 0x01693760
void Sniper2_CollisionFX_System::RegisterAnimationEventCollision(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, const unsigned int uCFXHash, const unsigned int uMaterialHash, const bool bUseDirectSound, const unsigned int uSourceGuid)
{
    unsigned int uSurfaceHash = GetSurfaceTypeHashFromMaterialHash(uMaterialHash);

    RegisterPresetCFX(xPosition, xForwardDirection, xNormal, uCFXHash, uSurfaceHash, uSourceGuid, 0u, SNIPER2_CFX_TYPE_ANIMATION_EVENT, bUseDirectSound, false);
}







// match: 0x016937F0
void Sniper2_CollisionFX_System::RegisterEffectFromLOSTest(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, const unsigned int uCFXHash, const unsigned int uMaterialHash, const unsigned int uSourceGuid, const int iAttachID)
{
    unsigned int uSurfaceHash = GetSurfaceTypeHashFromMaterialHash(uMaterialHash);

    RegisterPresetCFX(xPosition, xForwardDirection, xNormal, uCFXHash, uSurfaceHash, uSourceGuid, 0u, SNIPER2_CFX_TYPE_LOS, iAttachID, false);
}







// match: 0x01693880
void Sniper2_CollisionFX_System::RegisterEntityEffectFromLOSTest(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, const unsigned int uCFXHash, const unsigned int uSourceGuid, const unsigned int uVictimGuid, const unsigned int uSurfaceHash, const int iAttachID)
{
    RegisterPresetCFX(xPosition, xForwardDirection, xNormal, uCFXHash, uSurfaceHash, uSourceGuid, uVictimGuid, SNIPER2_CFX_TYPE_LOS, iAttachID, false);
}
// match: 0x01693900
unsigned int Sniper2_CollisionFX_System::GetSurfaceTypeHashFromEnvironmentFace(const unsigned int uFaceID)
{
    const unsigned int uMaterialHash = Asura_Physics_Environment::GetFaceMaterialResponse(uFaceID);

    return GetSurfaceTypeHashFromMaterialHash(uMaterialHash);
}
// match: 0x01693960
unsigned int Sniper2_CollisionFX_System::GetSurfaceTypeHashFromMaterialHash(const unsigned int uMaterialHash)
{

    const Asura_MaterialResponse *const pxMaterial = Asura_MaterialResponse_System::GetMaterialByHashID(uMaterialHash, true);

    if (pxMaterial != NULL) {

        return pxMaterial->GetSurfaceTypeHash();
    }

    return 0u;
}

// match: 0x016939D0
unsigned int Sniper2_CollisionFX_System::GetSurfaceTypeHashFromEntity(const unsigned int uGuid)
{
    Sniper2_ServerEntity_PhysicalObject *pxEntity = Sniper2_ServerEntity_PhysicalObject::FindEntity(uGuid);
    if (pxEntity != NULL) {

        return pxEntity->GetSurfaceTypeHash();
    }

    Sniper2_ServerEntity_Container *pxContainer = Sniper2_ServerEntity_Container::FindEntity(uGuid);
    if (pxContainer != NULL) {

        const Asura_Container_Blueprint *pxSurfaceContainer = pxContainer->FindBlueprint(0xAC705D67, false);
        if (pxSurfaceContainer != NULL) {

            return pxSurfaceContainer->GetBlueprintHash();
        }
    }

    return 0u;
}
// match: 0x01693A90
unsigned int Sniper2_CollisionFX_System::GetCollisionEffectHashFromEntity(const unsigned int uGuid)
{
    Sniper2_ServerEntity_PhysicalObject *pxEntity = Sniper2_ServerEntity_PhysicalObject::FindEntity(uGuid);
    if (pxEntity != NULL) {

        unsigned int uCFX = pxEntity->GetCFXHash();
        if (uCFX == 0u) {

            uCFX = pxEntity->GetSurfaceTypeHash();
        }
        return uCFX;
    }

    Sniper2_ServerEntity_Container *pxContainer = Sniper2_ServerEntity_Container::FindEntity(uGuid);
    if (pxContainer != NULL) {

        unsigned int uCFX = 0u;
        const Asura_Container_Blueprint *pxCFXContainer = pxContainer->FindBlueprint(0xA3D05343, false);
        if (pxCFXContainer != NULL) {

            uCFX = pxCFXContainer->GetBlueprintHash();
        }
        if (uCFX == 0u) {

            const Asura_Container_Blueprint *pxSurfaceContainer = pxContainer->FindBlueprint(0xAC705D67, false);
            if (pxSurfaceContainer != NULL) {

                uCFX = pxSurfaceContainer->GetBlueprintHash();
            }
        }
        return uCFX;
    }

    return 0u;
}


// match: 0x01693BC0
unsigned int Sniper2_CollisionFX_System::GetCollisionEffectHashFromSurfaceType(const unsigned int uCollisionEffectHash, const unsigned int uSurfaceTypeHash)
{

    if (uSurfaceTypeHash == 0u) {

        return uCollisionEffectHash;
    }



    const Asura_Blueprint *const pxSurfaceTypeBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xAC705D67, uSurfaceTypeHash);



    return pxSurfaceTypeBlueprint != NULL ? pxSurfaceTypeBlueprint->GetParameterAsHash(uCollisionEffectHash, uCollisionEffectHash) : uCollisionEffectHash;
}










// match: 0x01693C60
void Sniper2_CollisionFX_System::RegisterPresetCFX(const Asura_Vector_3 &xPosition, const Asura_Vector_3 &xForwardDirection, const Asura_Vector_3 &xNormal, const unsigned int uCFXHash, const unsigned int uSurfaceHash, const unsigned int uSource, const unsigned int uVictim, const int iType, const int iAttachID, const bool bUseDirectSound)
{
    Asura_Physics_CollisionFX_Report xReport;

    xReport.SetPosition(xPosition);
    xReport.SetNormal(xNormal);

    xReport.SetRelVelocity(xForwardDirection * 100.0f);
    xReport.SetObjectObjectCollision(uSource, -1, uVictim, -1);

    Asura_CFX_Effect *pxEffect = CreateEffect_Internal(uCFXHash, uSurfaceHash, iType, iAttachID, false);
    if (pxEffect != NULL) {

        Asura_CollisionFX_Entry xTestEntry(xReport.GetObject1EntityGuid(), xReport.GetObject2EntityGuid(), iType);
        Asura_CollisionFX_Entry *pxNewEntry = AddEntry(xTestEntry);
        if (pxNewEntry != NULL) {

            pxNewEntry->SetEffect(pxEffect);
            pxNewEntry->UpdateDestroyTime(pxEffect->GetDestroyDelay());
            pxEffect->Start(xReport);
        }

        if (pxNewEntry == NULL) {


            DeleteEffect(pxEffect);
        }
    }
}
// match: 0x016941B0
bool Sniper2_CollisionFX_System::IsActorEntity(const unsigned int uGuid)
{
    Sniper2_ServerEntity_PhysicalObject *pxEntity = Sniper2_ServerEntity_PhysicalObject::FindEntity(uGuid);
    if (pxEntity != NULL) {

        return pxEntity->GetClassification() == SNIPER2_ENTITYCLASS_ACTOR ? true : false;
    }

    return false;
}
