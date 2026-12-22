#include "Actor/Sniper2_Turret_AnimationHandler.h"
#include "Animation/Asura_Animation_BlendError_LogEntry.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ClientEntity_Turret.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_MaterialFlags.h"
// data: 0x01A39C90
static float dbg_fAimGroupBlendRate = 5.0f;
#include "Core/Asura_TextureFlags.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/MetaElements/Asura_MetaTag_ReferenceList.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Mesh/Asura_Mesh.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Actor/Sniper2_Actor_AnimationHandler.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Animation/Sniper2_AnimationBlend.h"
#include "Animation/Sniper2_AnimFlags.h"
#include "Core/Sniper2_Enums.h"
#include "Entity/Sniper2_Messages.h"
#include "Inventory/Items/Sniper2_InventoryItem_Trap.h"
#include "Inventory/Sniper2_Inventory_ItemTypes.h"
#include "Inventory/Sniper2_InventoryItem_Messages.h"






















// match: 0x017489C0
// Sniper2_Turret_AnimationHandler::Sniper2_Turret_AnimationHandler
Sniper2_Turret_AnimationHandler::Sniper2_Turret_AnimationHandler(Sniper2_ClientEntity_Turret &xOwner)
    : m_xOwnerTurret(xOwner), m_iRagdollHandle(-1), m_fMoveAngle(0.0f), m_fSpeedParametric(0.0f), m_fDUParam(0.5f), m_fRLParam(0.5f), m_fLastFadeParametric(1.0f), m_fDefaultDirectionBlendTweenTime(0.2f), m_uSkinHash(0), m_uWeaponMountHash(0), m_uWeaponDismountHash(0), m_uWeaponMountedIdleHash(0), m_uWeaponUnmountedIdleHash(0), m_uWeaponDUHash(0), m_uWeaponRLHash(0), m_uRLAimGroupHash(0), m_uDUAimGroupHash(0), m_uWeaponDUAACAHash(0), m_uWeaponRLAACAHash(0), m_pxAnimation(NULL), m_xSmoothedMoveDirection(Asura_Vector_3(0.0f, 0.0f, 1.0f))
{
    Initialise();
}








// match: 0x01748BF0
// Sniper2_Turret_AnimationHandler::~Sniper2_Turret_AnimationHandler
Sniper2_Turret_AnimationHandler::~Sniper2_Turret_AnimationHandler()
{
}

// match: 0x01748C50
// Sniper2_Turret_AnimationHandler::Initialise
void Sniper2_Turret_AnimationHandler::Initialise()
{
    m_uSkinHash = m_xOwnerTurret.GetSkinInstance().GetSkinHashID();


    Asura_Animation *pxAnimation = new Asura_Animation(m_uSkinHash);

    if (pxAnimation != NULL)
    {
        Asura_Skin_Instance &xShapeInstance = m_xOwnerTurret.GetSkinInstance();
        xShapeInstance.SetAnimationPointer(pxAnimation);
    }


    Asura_Blueprint *pxTurretBP = Asura_Blueprint_System::GetBlueprintByHashID(m_xOwnerTurret.GetBlueprintTypeHashID(), m_xOwnerTurret.GetBlueprintHashID());
    if (pxTurretBP != NULL)
    {

        m_uWeaponMountHash = pxTurretBP->GetParameterAsHash(0x06343C19, 0);
        m_uWeaponDismountHash = pxTurretBP->GetParameterAsHash(0x10D5604B, 0);
        m_uWeaponMountedIdleHash = pxTurretBP->GetParameterAsHash(0xD1B39D3B, 0);
        m_uWeaponUnmountedIdleHash = pxTurretBP->GetParameterAsHash(0x885D8E54, 0);
        m_uWeaponDUHash = pxTurretBP->GetParameterAsHash(0x63A89502, 0);
        m_uWeaponRLHash = pxTurretBP->GetParameterAsHash(0xFACBAC28, 0);
    }
    else
    {
        ASURA_ASSERT(false, "Invalid turret blueprint");
    }

}
// match: 0x01748F10
void Sniper2_Turret_AnimationHandler::Shutdown()
{
    m_pxAnimation = NULL;




}
// match: 0x01748F60
void Sniper2_Turret_AnimationHandler::PlayMountAnim()
{
    const unsigned int uFlags = 7;
    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_AnimatedTween(0.2f, 0.2f, false);
    PlayAnimation(uFlags, 0x8000, m_uWeaponMountHash, pxBlend);
}
// match: 0x01749050
void Sniper2_Turret_AnimationHandler::PlayDismountAnim()
{
    const unsigned int uFlags = 7;
    Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_AnimatedTween(0.2f, 0.2f, false);
    PlayAnimation(uFlags, 0x8000, m_uWeaponDismountHash, pxBlend);
}


// match: 0x01749140
// Sniper2_Turret_AnimationHandler::PlayAnimation
unsigned int Sniper2_Turret_AnimationHandler::PlayAnimation(const unsigned int uAnimFlags, const unsigned int uPriority, unsigned int uAnimHashID, Asura_AnimationBlend *pxBlend) const
{
    if (m_pxAnimation == NULL)
    {
        ASURA_ASSERT(false, "Sniper2_Turret_AnimationHandler::PlayAnimation called but m_pxAnimation is NULL");
        return 0;
    }

    Asura_AnimationController_Animation *pxAnimation = NULL;

    const Asura_Hierarchy_Anim *pxHierarchyAnim = Asura_Animation_System::GetAnimByHash(uAnimHashID);
    if (pxHierarchyAnim != NULL)
    {
        const char *szAnimName = pxHierarchyAnim->GetName();




        pxAnimation = m_pxAnimation->CreateControllerAnimation(pxHierarchyAnim->GetHashID(), uAnimFlags, uPriority, uAnimHashID, pxBlend, NULL);
        if (pxAnimation != NULL)
        {
            pxAnimation->SetName(szAnimName);
        }
    }
    else
    {
        pxAnimation = m_pxAnimation->CreateControllerAnimation(uAnimFlags, uPriority, uAnimHashID, pxBlend, NULL);
    }




    if (pxAnimation != NULL)
    {
        if (pxAnimation->GetAnimation())
        {
            pxAnimation->Play();
            return pxAnimation->GetControllerHash();
        }
        else
        {
            m_pxAnimation->DestroyController(pxAnimation->GetControllerHash());
            return 0;
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Unable to create animation with hash ID 0x%08X", uAnimHashID);
        return 0;
    }
}
// match: 0x01749380
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Turret_AnimationHandler::Update() {
    if (m_pxAnimation == NULL)
    {
        Sniper2_InventoryWeapon_RangedWeapon *pxWeapon = m_xOwnerTurret.GetCurrentWeapon();
        Asura_Animation *pxAnim = (pxWeapon != NULL) ? pxWeapon->GetSkin() : NULL;
        if (pxAnim == NULL)
        {
            return;
        }
        else
        {
            m_pxAnimation = pxAnim;
        }
        m_pxAnimation->SetParentEntity(m_xOwnerTurret.GetGuid());
    }



    const unsigned int uGroupFlags = 0x10005;

    if (m_uRLAimGroupHash == 0)
    {
        Asura_AnimationBlend *pxRootRLAimGroupBlend = new Asura_AnimationBlend(1.0f);


        Asura_AnimationController_Group *pxRootRLAimGroup = m_pxAnimation->CreateControllerGroup(0xE777294C, uGroupFlags, 0x2800, pxRootRLAimGroupBlend, NULL);
        if (pxRootRLAimGroup != NULL)
        {
            m_uRLAimGroupHash = pxRootRLAimGroup->GetControllerHash();

            pxRootRLAimGroup->SetName("Aim Group Right To Left");
        }
    }


    if (m_uDUAimGroupHash == 0)
    {

        Asura_AnimationBlend *pxRootDUAimGroupBlend = new Asura_AnimationBlend(1.0f);


        Asura_AnimationController_Group *pxRootDUAimGroup = m_pxAnimation->CreateControllerGroup(0x8F745F1E, uGroupFlags, 0x2000, pxRootDUAimGroupBlend, NULL);
        if (pxRootDUAimGroup != NULL)
        {
            m_uDUAimGroupHash = pxRootDUAimGroup->GetControllerHash();

            pxRootDUAimGroup->SetName("Aim Group Down To Up");
        }
    }


    if (m_xOwnerTurret.IsOccupied())
    {
        Sniper2_ClientEntity_Actor *pxActor = Sniper2_ClientEntity_Actor::FindEntity(m_xOwnerTurret.GetOccupierGuid());
        if (pxActor != NULL && pxActor->GetOccupiedTurretGuid() == m_xOwnerTurret.GetGuid())
        {
            Asura_AVector3 xAimDir;
            pxActor->GetAimDirection(xAimDir);
            Asura_AMatrix3x3 xTurretOri(*m_xOwnerTurret.GetStandardOrientation());

            xAimDir = xTurretOri.ApplyTranspose(xAimDir);
            float fAngMax = m_xOwnerTurret.GetMaxHorizontalAngle();
            const float fAimY = Asura_Maths::ArcTangent(xAimDir.GetX(), xAimDir.GetZ());
            m_fRLParam = Asura_Maths::ClampToRange(-fAimY / fAngMax + 0.5f, 0.0f, 0.999f);
            fAngMax = m_xOwnerTurret.GetMaxVerticalAngle();
            const float fAimX = Asura_Maths::ArcSine(xAimDir.GetY());
            m_fDUParam = Asura_Maths::ClampToRange(-fAimX / fAngMax + 0.5f, 0.0f, 0.999f);

        }
        else
        {
            ASURA_ASSERT(pxActor, "Turret is occupied but could not get the occupier actor");
        }
    }
    else
    {
        m_fRLParam = Asura_Maths::Lerp(m_fRLParam, 0.5f, 0.1f);
        m_fDUParam = 0.5f;
    }

    if (m_uWeaponRLAACAHash == 0)
    {
        unsigned int uFlags = 13;
        Asura_AnimationController_Group *pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_uRLAimGroupHash);
        Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(0.2f, false);
        pxBlend->SetDeltasUseBlends(true);

        Asura_AnimationController_Animation *pxAACA = m_pxAnimation->CreateControllerAnimation(uFlags, 0x6000, m_uWeaponRLHash, pxBlend, pxGroup);
        if (pxAACA != NULL)
        {
            m_uWeaponRLAACAHash = pxAACA->GetControllerHash();
            pxAACA->Stop();
        }
        else
        {
            ASURA_ASSERTF(pxAACA != NULL, "Unable to create look anim with hash ID 0x%08x", m_uWeaponRLHash);
        }
    }
    else
    {
        UpdateAimAnim(m_uWeaponRLAACAHash, m_uRLAimGroupHash, m_fRLParam);
    }

    if (m_uWeaponDUAACAHash == 0)
    {
        unsigned int uFlags = 13;
        Asura_AnimationController_Group *pxGroup = m_pxAnimation->GetControllerGroupFromHash(m_uDUAimGroupHash);
        Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(0.2f, false);
        pxBlend->SetDeltasUseBlends(true);

        Asura_AnimationController_Animation *pxAACA = m_pxAnimation->CreateControllerAnimation(uFlags, 0x6000, m_uWeaponDUHash, pxBlend, pxGroup);
        if (pxAACA != NULL)
        {
            m_uWeaponDUAACAHash = pxAACA->GetControllerHash();
            pxAACA->Stop();
        }
        else
        {
            ASURA_ASSERTF(pxAACA != NULL, "Unable to create look anim with hash ID 0x%08x", m_uWeaponDUHash);
        }
    }
    else
    {
        UpdateAimAnim(m_uWeaponDUAACAHash, m_uDUAimGroupHash, m_fDUParam);
    }

    unsigned int uTargetAnimHash = 0;
    unsigned int uCurrentAnimHash = 0;

    if (m_xOwnerTurret.IsOccupied())
    {
        Sniper2_ClientEntity_Actor *pxOccupier = Sniper2_ClientEntity_Actor::FindEntity(m_xOwnerTurret.GetOccupierGuid());
        if ((pxOccupier != NULL && (pxOccupier->IsDismounting() || pxOccupier->GetOccupiedTurretGuid() == ASURA_GUID_UNREGISTERED)) || pxOccupier == NULL)
        {
            uTargetAnimHash = m_uWeaponUnmountedIdleHash;
        }
        else
        {
            uTargetAnimHash = m_uWeaponMountedIdleHash;
        }
    }
    else
    {
        uTargetAnimHash = m_uWeaponUnmountedIdleHash;
    }

    Asura_AnimationController_Animation *pxAACA = m_pxAnimation->GetControllerAnimationFromHash(m_uWeaponIdleAACAHash);
    uCurrentAnimHash = (pxAACA != NULL) ? pxAACA->GetAnimationHash() : 0;

    if (uTargetAnimHash != uCurrentAnimHash)
    {
        if (pxAACA != NULL)
        {
            pxAACA->SetControllerFlags(pxAACA->GetControllerFlags() & ~0x10000);
        }

        unsigned int uFlags = 0x1000D;
        Asura_AnimationController_Group *pxGroup = &m_pxAnimation->GetRootControllerGroup();
        Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(0.2f, false);
        pxBlend->SetDeltasUseBlends(true);
        pxAACA = m_pxAnimation->CreateControllerAnimation(uFlags, 0x14000, uTargetAnimHash, pxBlend, pxGroup);
        m_uWeaponIdleAACAHash = pxAACA->GetControllerHash();
    }
}

// match: 0x0174A400
// Sniper2_Turret_AnimationHandler::UpdateAimAnim
void Sniper2_Turret_AnimationHandler::UpdateAimAnim(const unsigned int uControllerHash, const unsigned int uGroupHash, const float fTargetTimer)
{
    Asura_AnimationController_Animation *pxAACA = (m_pxAnimation != NULL) ? m_pxAnimation->GetControllerAnimationFromHash(uControllerHash) : NULL;
    if (pxAACA != NULL)
    {
        pxAACA->SetParametricTimer(fTargetTimer, true);
    }

    float fTimeSlice = Asura_Timers::GetGameTimeSlice();
    Asura_AnimationController_Group *pxGroup = (m_pxAnimation != NULL) ? m_pxAnimation->GetControllerGroupFromHash(uGroupHash) : NULL;
    Asura_AnimationBlend *pxBlend = (pxGroup != NULL) ? pxGroup->GetBlendToPreviousController() : NULL;
    Sniper2_ClientEntity_Actor *pxOccupier = Sniper2_ClientEntity_Actor::FindEntity(m_xOwnerTurret.GetOccupierGuid());
    if (pxBlend != NULL && pxOccupier != NULL)
    {
        float fWeight = pxBlend->GetBlendWeight();
        if (pxOccupier->IsMounting() && fWeight > 0.0f)
        {
            fWeight = Asura_Maths::Max(0.0f, fWeight - dbg_fAimGroupBlendRate * fTimeSlice);
        }
        else if (fWeight < 1.0f)
        {
            fWeight = Asura_Maths::Min(1.0f, dbg_fAimGroupBlendRate * fTimeSlice + fWeight);
        }
        pxBlend->SetWeight(fWeight);
    }
}
