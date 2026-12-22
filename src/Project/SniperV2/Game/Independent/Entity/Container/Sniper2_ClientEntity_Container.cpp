#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "Core/Asura_Maths.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Game.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Sniper2_Container_Mesh.h"
#include "Entity/Damage/Sniper2_EntityDamage_Apply.h"
#include "Entity/Damage/Sniper2_EntityDamage_Message_ApplyToEntity.h"
#include "Entity/Sniper2_Messages.h"
#include "Inventory/Items/Weapons/Sniper2_RangedWeapon_ClientEffectsHandler.h"
#include "Physics/Asura_Physics_Object.h"
#include "SpecialFX/Sniper2_CollisionFX_System.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"































// match: 0x01600370
Sniper2_ClientEntity_Container::Sniper2_ClientEntity_Container()
    : Asura_Entity(AsuraEntityClass_Container, ASURA_GUID_UNREGISTERED), m_iBottleIndex(-1), m_bIgnoreForSurfaceReorientation(true), m_bIgnoreForMoves(true), m_bIgnoreForCover(true) {
}
// match: 0x01600490
Sniper2_ClientEntity_Container::~Sniper2_ClientEntity_Container()
{
}



// match: 0x01600550
bool Sniper2_ClientEntity_Container::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {

        case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY:
        case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_EXIT_TO_ENTITY_COMPRESSED: {

            Sniper2_EntityDamage_ApplyExit_ToEntity xDamage;
            Sniper2_Message_EntityDamage_ApplyExit_ToEntity::Receive(xDamage, pxMessage->GetData());
            ApplyExitEffect(xDamage);

            return true;
        }

        case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENTITY:
        case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENTITY_COMPRESSED: {
            Sniper2_EntityDamage_ApplyToEntity xDamage;
            Sniper2_Message_EntityDamage_ApplyToEntity::Receive(xDamage, pxMessage->GetData());
            Asura_Vector_3 xImpactPosition;
            Asura_Vector_3 xImpactDirection;
            Asura_Vector_3 xImpactNormal;

            xDamage.GetPointOfImpact(xImpactPosition);
            xDamage.GetDirection(xImpactDirection);
            xDamage.GetNormal(xImpactNormal);








            Sniper2_CollisionFX_System::RegisterEntityEffectFromLOSTest(xImpactPosition, xImpactDirection, xImpactNormal, xDamage.GetCollisionTypeHash(), xDamage.GetAttackerGuid(), GetGuid(), xDamage.GetSurfaceHash(), xDamage.GetAttachmentID());
            return true;
        }

        default:
            break;
    }

    return PARENT::HandleMessage(pxMessage);
}
// match: 0x016008A0
void Sniper2_ClientEntity_Container::ApplyExitEffect(const Sniper2_EntityDamage_ApplyExit_ToEntity &xExitEffect)
{
    Asura_Vector_3 xImpactPosition;
    Asura_Vector_3 xImpactDirection;
    Asura_Vector_3 xImpactNormal;

    xExitEffect.GetPointOfImpact(xImpactPosition);
    xExitEffect.GetDirection(xImpactDirection);
    xExitEffect.GetNormal(xImpactNormal);







    Sniper2_CollisionFX_System::RegisterEntityEffectFromLOSTest(xImpactPosition, xImpactDirection, xImpactNormal, xExitEffect.GetCollisionTypeHash(), xExitEffect.GetAttackerGuid(), GetGuid(), xExitEffect.GetSurfaceHash(), -1);
}

// match: 0x01600A20
void Sniper2_ClientEntity_Container::ProcessProjectCreateMessageData(unsigned int uNumBytes, const void *pData)
{
    const int *piData = static_cast<const int *>(pData);
    m_iBottleIndex = *piData;

    const char *pcData = static_cast<const char *>(pData) + sizeof(int);
    const bool bIgnoreForSurfaceReorientation = (*pcData & 1) != 0;

    SetIgnoredForSurfaceReorientation(bIgnoreForSurfaceReorientation);

    pcData++;
    m_bIgnoreForMoves = *pcData != 0;
    pcData++;
    m_bIgnoreForCover = *pcData != 0;
}





// match: 0x01600B00
void Sniper2_ClientEntity_Container::PostChangeInitialisation()
{

    UpdateIgnoredForSurfaceReorientation();


    if (m_iBottleIndex >= 0 && Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetBottleFound(m_iBottleIndex)) {

        SetInvisibleFlag(true);
    }
}



// match: 0x01600BA0
void Sniper2_ClientEntity_Container::SetIgnoredForSurfaceReorientation(bool bIgnore)
{
    m_bIgnoreForSurfaceReorientation = bIgnore;

    UpdateIgnoredForSurfaceReorientation();
}




// match: 0x01600C00
void Sniper2_ClientEntity_Container::UpdateIgnoredForSurfaceReorientation()
{
    if (m_pxInstance != NULL) {

        Sniper2_Container_Functor_SetSurfaceReorientationFlag xFunctor(m_bIgnoreForSurfaceReorientation);
        m_pxInstance->Traverse(xFunctor);
    }
}



// match: 0x01600E00
void Sniper2_Container_Functor_SetSurfaceReorientationFlag::Process(Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == AsuraContainerClass_Mesh) {

        ProcessMesh(static_cast<Asura_ClientContainerInstance_Mesh *>(pxEntry));
    }
}
// match: 0x01600E70
void Sniper2_Container_Functor_SetSurfaceReorientationFlag::ProcessMesh(Asura_ClientContainerInstance_Mesh *pxMeshInstance)
{
    Asura_Physics_Object *const pxPhysics = pxMeshInstance->GetPhysicsObject();
    if (pxPhysics != NULL) {

        unsigned int uFlags = pxPhysics->GetPolyFlagsToReturnForActorCollision();

        if (m_bIgnoreForSurfaceReorientation) {

            uFlags = uFlags | 128;

        } else {

            uFlags = uFlags & 0xFFFFFF7F;
        }

        pxPhysics->SetPolyFlagsToReturnForActorCollision(static_cast<unsigned short>(uFlags));

        pxPhysics->SetFlagsOfPolysToIgnore(pxPhysics->GetFlagsOfPolysToIgnore() | 512);



        pxPhysics->SetReportObjectCollisionFX(true);
        pxPhysics->SetReportEnvironmentCollisionFX(true);
    }

}
// match: 0x01600F60
const Asura_ClientContainerInstance_Mesh *Sniper2_ClientEntity_Container::FindFromUniqueID_Mesh(unsigned int uUniqueID) const
{


    const Asura_ClientContainerInstance_Mesh *pxResult = NULL;

    const Asura_ClientContainerInstance *const pxInstance = FindFromUniqueID(uUniqueID);

    if (pxInstance != NULL && pxInstance->GetClassification() == AsuraContainerClass_Mesh) {

        pxResult = static_cast<const Asura_ClientContainerInstance_Mesh *>(pxInstance);
    }

    return pxResult;
}


// match: 0x01600FF0
Asura_ClientContainerInstance_Mesh *Sniper2_ClientEntity_Container::FindFromUniqueID_Mesh(unsigned int uUniqueID)
{


    Asura_ClientContainerInstance_Mesh *pxResult = NULL;

    Asura_ClientContainerInstance *const pxInstance = FindFromUniqueID(uUniqueID);

    if (pxInstance != NULL && pxInstance->GetClassification() == AsuraContainerClass_Mesh) {

        pxResult = static_cast<Asura_ClientContainerInstance_Mesh *>(pxInstance);
    }

    return pxResult;
}


const float fCOS45 = Asura_Maths::Cosine(Asura_Maths::Deg90 * 0.5f);

// match: 0x01601080
void Sniper2_ClientEntity_Container::GetBulletImpactCamPreferredInitialDirection(Asura_Vector_3 &xPreferredDir, const Asura_Vector_3 &xImpactPos) const
{


    const Asura_Matrix_3x3 &xOri = GetCurrentOrientation();
    Asura_Vector_3 xFacingDir(xOri.e13, 0.0f, xOri.e33);
    if (xFacingDir.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f)) {

        xFacingDir.x = 0.0f;
        xFacingDir.z = 1.0f;
    }

    Asura_Vector_3 xFlatOffsetFromImpact = GetCurrentPosition() - xImpactPos;
    xFlatOffsetFromImpact.y = 0.0f;



    const float fDot = xFlatOffsetFromImpact * xFacingDir;
    const float fCrossVert = (xFlatOffsetFromImpact ^ xFacingDir).y;

    xPreferredDir.y = 0.0f;

    if (fDot > 0.0f) {


        xPreferredDir.z = -fCOS45;

    } else {


        xPreferredDir.z = fCOS45;
    }

    if (fCrossVert > 0.0f) {


        xPreferredDir.x = fCOS45;

    } else {


        xPreferredDir.x = -fCOS45;
    }

    Asura_Matrix_3x3 xFlatOri;
    Asura_Maths::OrientationFromDirection(xFlatOri, xFacingDir);

    xPreferredDir = xPreferredDir * xFlatOri;
}
// match: 0x01601330
void Sniper2_Container_RegisterProjectContainerTypeOverides()
{

    Asura_ContainerRegisterClientEntity<Sniper2_ClientEntity_Container> xRegisterSniper2ClientEntity(true);

    Asura_ContainerRegisterClientInstance<Sniper2_ClientContainerInstance_Mesh> xRegisterSniper2ClientMesh(true);


    Asura_ContainerRegisterContainer<Sniper2_Container_Mesh> xRegisterSniper2ContainerMesh(true);




}
