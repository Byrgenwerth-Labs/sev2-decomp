#include "Entity/Container/Asura_ContainerWrapper.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_Hierarchy.h"


















// match: 0x00F13390
void Asura_ContainerWrapper_ClientInstance::Destroy()
{
    if (m_pxContainerAttachment)
    {
        if (m_pxContainerAttachment->IsLinked())
        {
            m_pxContainerAttachment->UnlinkAttachment(true);
        }
        else
        {
            delete m_pxContainerAttachment;
        }
        m_pxContainerAttachment = NULL;
        m_bAttachedToMarkerPoint = false;
    }
}






// match: 0x00F13490
void Asura_ContainerWrapper_ClientInstance::CreateAndLinkToMarker(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, unsigned int uMarkerHash)
{
    ASURA_ASSERT(m_pxParent, "Null parent pointer");
    if (!m_pxParent) return;

    if (m_pxContainerAttachment) return;

    Asura_Animation *pxAnimation = m_pxParent->GetAnimation();
    ASURA_ASSERT(pxAnimation, "No animation to attach container to.");
    if (!pxAnimation) return;

    m_bAttachedToMarkerPoint = false;
    m_bReplaceSkin = false;
    m_bDisabled = false;

    bool bLinked = false;


    ASURA_ASSERT(uMarkerHash != ASURA_HASH_ID_UNSET, "No marker point specified");
    if (uMarkerHash != ASURA_HASH_ID_UNSET)
    {
        if (pxAnimation->GetMarkerLocationFromHash(uMarkerHash, NULL, NULL, false, -1))
        {
            m_pxContainerAttachment = new Asura_AnimationAttachment_ClientContainerInstance(uContainerHash, xInputState, GetGuid());
            bLinked = m_pxContainerAttachment->LinkAttachment(pxAnimation, uMarkerHash, false);
            if (bLinked)
            {
                m_bAttachedToMarkerPoint = true;
            }
            else
            {
                delete m_pxContainerAttachment;
                m_pxContainerAttachment = NULL;
            }
        }
        ASURA_ASSERTF(bLinked, "Failed to link to marker point (with hash 0x%08x)", uMarkerHash);
    }


    if (m_pxContainerAttachment && m_pxParent->IsInvisible())
    {
        m_pxContainerAttachment->OnParentVisibilityChanged(true);
    }
}







// match: 0x00F13940
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ContainerWrapper_ClientInstance::CreateAndLinkToBone(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, int iBone, bool bReplaceSkin)
{
    ASURA_ASSERT(m_pxParent, "Null parent pointer");
    if (!m_pxParent) return;

    if (m_pxContainerAttachment) return;

    Asura_Animation *pxAnimation = m_pxParent->GetAnimation();
    ASURA_ASSERT(pxAnimation, "No animation to attach container to.");
    if (!pxAnimation) return;

    m_bAttachedToMarkerPoint = false;
    m_bReplaceSkin = false;
    m_bDisabled = false;



    const int iNumBones = pxAnimation->GetSkin() ? pxAnimation->GetSkin()->NumberOfBones : 1;
    if ((iBone >= iNumBones) || (iBone < -1))
    {
        ASURA_ASSERTF(0, "Bone index %d is out-of-range. Number of bones in skin is %d.", iBone, iNumBones);
        iBone = 0;
    }

    m_pxContainerAttachment = new Asura_AnimationAttachment_BoneRelativeClientContainerInstance(uContainerHash, xInputState, GetGuid());
    const bool bLinked = m_pxContainerAttachment->LinkAttachment_BoneRelative(pxAnimation, Asura_Maths::ZeroVector3, Asura_Maths::IdentityQuat, iBone, false);
    ASURA_ASSERTF(bLinked, "Failed to link to bone %d.", iBone);

    if (!bLinked)
    {
        delete m_pxContainerAttachment;
        m_pxContainerAttachment = NULL;
    }


    if (m_pxContainerAttachment)
    {
        if (m_pxParent->IsInvisible())
        {
            m_pxContainerAttachment->OnParentVisibilityChanged(true);
        }

        if (bReplaceSkin)
        {


            m_pxParent->GetSkinInstance().AddFlags(0x2000000);
            m_bReplaceSkin = true;
        }
    }
}




// match: 0x00F13DD0
void Asura_ContainerWrapper_ClientInstance::ChangeState(const Asura_Container_InputState &xInputState)
{
    if (m_pxContainerAttachment)
    {
        Asura_AnimationAttachment_ContainerData *pxData = GetCommonData();
        if (pxData)
        {
            pxData->ChangeState(xInputState, m_pxContainerAttachment);
        }
    }
}




// match: 0x00F13E50
unsigned int Asura_ContainerWrapper_ClientInstance::GetInputStateHash(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < uASURA_MAX_NUM_CONTAINER_INPUTS, "Invalid container input state index");

    if (m_pxContainerAttachment && (uIndex < uASURA_MAX_NUM_CONTAINER_INPUTS))
    {
        const Asura_AnimationAttachment_ContainerData *pxData = GetCommonData();
        if (pxData)
        {
            return pxData->GetInputState().GetStateHash(uIndex);
        }
    }

    return 0;
}



// match: 0x00F13F40
void Asura_ContainerWrapper_ClientInstance::Update()
{
    if (m_bReplaceSkin && m_pxContainerAttachment && m_pxParent)
    {
        if (m_pxParent->GetParentGuid() != 999)
        {

            if (!m_pxParent->IsInvisible())
            {

                m_pxParent->GetSkinInstance().RemoveFlags(0x2000000);
            }


            SetModifyDontRenderFlag(true, false);

            if (m_bDisableWhenLinkedToParent)
            {
                SetDisabled(true);
            }
        }
        else
        {



            m_pxParent->GetSkinInstance().AddFlags(0x2000000);


            SetModifyDontRenderFlag(false, true);

            if (m_bDisableWhenLinkedToParent)
            {
                SetDisabled(false);
            }
        }
    }
}
// match: 0x00F14080
void Asura_ContainerWrapper_ClientInstance::RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled)
{
    Asura_AnimationAttachment_ContainerData *pxData = GetCommonData();
    if (pxData)
    {
        pxData->RegisterShadow(bShadowsDisabled, bCSMShadowsDisabled);
    }
}



// match: 0x00F14100
Asura_AnimationAttachment_ContainerData *Asura_ContainerWrapper_ClientInstance::GetCommonData() const
{
    if (m_pxContainerAttachment)
    {
        if (m_bAttachedToMarkerPoint)
        {

            Asura_AnimationAttachment_ClientContainerInstance *pxAttach = static_cast<Asura_AnimationAttachment_ClientContainerInstance *>(m_pxContainerAttachment);
            return &pxAttach->GetCommonData();
        }
        else
        {

            Asura_AnimationAttachment_BoneRelativeClientContainerInstance *pxAttach = static_cast<Asura_AnimationAttachment_BoneRelativeClientContainerInstance *>(m_pxContainerAttachment);
            return &pxAttach->GetCommonData();
        }
    }
    return NULL;
}




// match: 0x00F14220
void Asura_ContainerWrapper_ClientInstance::SetHideMeshes()
{
    ASURA_ASSERT(!m_bReplaceSkin, "Can't hide meshes when doing skin replacement.");
    if (!m_bReplaceSkin && m_pxContainerAttachment)
    {
        SetModifyDontRenderFlag(true, false);
    }
}





// match: 0x00F142F0
void Asura_ContainerWrapper_ClientInstance::SetModifyDontRenderFlag(bool bApplyFlag, bool bRemoveFlag)
{
    ASURA_ASSERT(!bApplyFlag || !bRemoveFlag, "Parameters are mutually exclusive");

    Asura_AnimationAttachment_ContainerData *const pxData = GetCommonData();
    if (pxData)
    {
        pxData->SetModifyDontRenderFlag(bApplyFlag, bRemoveFlag);
    }
}



// match: 0x00F14450
void Asura_ContainerWrapper_ClientInstance::SetDisabled(bool bDisabled)
{
    if (m_bDisabled != bDisabled)
    {
        m_bDisabled = bDisabled;
        Asura_AnimationAttachment_ContainerData *const pxData = GetCommonData();
        if (pxData && m_pxContainerAttachment)
        {
            pxData->SetDisabled(bDisabled, m_pxContainerAttachment);
        }
    }
}
// guess: Asura_Container_ClientFunctor_ChangeAnim: out-of-line functions in Asura_ContainerWrapper.cpp (6)
// pdbx: 0x1EA96, 20 bytes, vtable 0x01961B04
class Asura_Container_ClientFunctor_ChangeAnim : public Asura_Container_ClientFunctor_NonConst
{
public:







    // match: 0x00F146A0
    Asura_Container_ClientFunctor_ChangeAnim(unsigned int uOldSkinHash, unsigned int uNewSkinHash, unsigned int uNewAnimHash) : m_uOldSkinHash(uOldSkinHash), m_uNewSkinHash(uNewSkinHash), m_uNewAnimHash(uNewAnimHash) {}
    // match: 0x00F14730
    virtual ~Asura_Container_ClientFunctor_ChangeAnim() {}
    // match: 0x00F14790
    virtual void Process(Asura_ClientContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == AsuraContainerClass_Mesh)
        {
            ProcessMesh(static_cast<Asura_ClientContainerInstance_Mesh *>(pxEntry));
        }
    }
    // match: 0x00F14800
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
    {
        xFlags.Reset(AsuraContainerClass_Mesh);
    }
protected:
    // match: 0x00F14860
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *pxEntry)
    {
        const Asura_Container_Mesh &xMeshContainer = pxEntry->GetContainer();
        Asura_Animation *pxAnimation = pxEntry->GetAnimation();
        if (!pxAnimation) return;


        if (pxAnimation->GetSkinHashID(0) == m_uOldSkinHash)
        {
            if (m_uOldSkinHash != m_uNewSkinHash)
            {
                pxAnimation->SetSkin(m_uNewSkinHash, 0);


                const Asura_Hierarchy_Skin *pxNewSkin = pxAnimation->GetSkin();
                if (pxNewSkin)
                {
                    CreateAnimation(pxEntry, &xMeshContainer, pxAnimation, m_uNewAnimHash, 0.0f);
                }
                else
                {
                    ASURA_ASSERT(0, "Failed to create skin");
                }
            }
            else
            {
                Asura_AnimationController_Animation *pxPrimaryAnim = pxAnimation->GetControllerAnimationFromHash(pxEntry->GetAnimationControllerHash());
                if (!pxPrimaryAnim || (pxPrimaryAnim->GetAnimationHash() != m_uNewAnimHash))
                {
                    CreateAnimation(pxEntry, &xMeshContainer, pxAnimation, m_uNewAnimHash, 0.2f);
                }
            }
        }
    }





    // match: 0x00F14A30
    void CreateAnimation(Asura_ClientContainerInstance_Mesh *pxInstance, const Asura_Container_Mesh *const pxMeshContainer, Asura_Animation *pxAnimation, unsigned int uAnim, float fTweenTime)
    {
        if (pxAnimation && pxMeshContainer)
        {
            Asura_AnimationBlend *pxBlend = NULL;
            if (pxMeshContainer->ShouldTween())
            {
                if (pxMeshContainer->ShouldAnimateTween())
                {
                    pxBlend = new Asura_AnimationBlend_AnimatedTween(fTweenTime, false);
                }
                else
                {
                    pxBlend = new Asura_AnimationBlend_Tween(fTweenTime, false);
                }
            }
            else
            {
                pxBlend = new Asura_AnimationBlend_Tween(0.0f, false);
                pxBlend->SetWeight(1.0f);
            }
            Asura_AnimationController_Animation *pxController = pxAnimation->CreateControllerAnimation(pxMeshContainer->GetAnimFlags(), 0, uAnim, pxBlend, NULL);
            pxInstance->SetAnimationControllerHash(pxController ? pxController->GetControllerHash() : 0);
            if (pxController) pxController->Play();
        }
    }
protected:
    /* 0x0008 */ unsigned int m_uOldSkinHash;
    /* 0x000C */ unsigned int m_uNewSkinHash;
    /* 0x0010 */ unsigned int m_uNewAnimHash;
};






// match: 0x00F144F0
void Asura_ContainerWrapper_ClientInstance::ChangeAnim(unsigned int uOldSkinHash, unsigned int uNewAnimHash)
{
    ChangeSkinAndAnim(uOldSkinHash, uOldSkinHash, uNewAnimHash);
}




// match: 0x00F14550
void Asura_ContainerWrapper_ClientInstance::ChangeSkinAndAnim(unsigned int uOldSkinHash, unsigned int uNewSkinHash, unsigned int uNewAnimHash)
{
    if (!m_pxContainerAttachment) return;





    Asura_ClientContainerInstance *pxInstance = NULL;
    if (m_bAttachedToMarkerPoint)
    {
        pxInstance = static_cast<Asura_AnimationAttachment_ClientContainerInstance *>(m_pxContainerAttachment)->GetClientContainerInstance();
    }
    else
    {
        pxInstance = static_cast<Asura_AnimationAttachment_BoneRelativeClientContainerInstance *>(m_pxContainerAttachment)->GetClientContainerInstance();
    }


    if (pxInstance)
    {
        Asura_Container_ClientFunctor_ChangeAnim xFunctor(uOldSkinHash, uNewSkinHash, uNewAnimHash);
        pxInstance->Traverse(xFunctor);
    }
}
// guess: Asura_Container_ServerFunctor_FindMesh: out-of-line functions in Asura_ContainerWrapper.cpp (8)
// pdbx: 0x1EAAA, 16 bytes, vtable 0x01961B9C
class Asura_Container_ServerFunctor_FindMesh : public Asura_Container_ServerFunctor
{
public:

    // match: 0x00F150F0
    Asura_Container_ServerFunctor_FindMesh() : m_pxBestMesh(NULL), m_uBestDepth(0xFFFFFFFF) {}
    virtual ~Asura_Container_ServerFunctor_FindMesh() {} // match: 0x00F15170
    // match: 0x00F151D0
    virtual void Process(const Asura_ServerContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == AsuraContainerClass_Mesh)
        {
            ProcessMesh(static_cast<const Asura_ServerContainerInstance_Mesh *>(pxEntry));
        }
    }
    // match: 0x00F15240
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
    {
        xFlags.Reset(AsuraContainerClass_Mesh);
    }
    // match: 0x00F152A0
    unsigned int GetSkinHash() const
    {
        return m_pxBestMesh ? m_pxBestMesh->GetSkinHash() : 0;
    }
    // match: 0x00F15320
    unsigned int GetAnimHash() const
    {
        return m_pxBestMesh ? m_pxBestMesh->GetAnimHash() : 0;
    }
protected:
    // match: 0x00F153A0
    void ProcessMesh(const Asura_ServerContainerInstance_Mesh *pxEntry)
    {
        if (pxEntry->IsOff()) return;

        const Asura_Container_Mesh &xMeshContainer = pxEntry->GetContainer();
        const unsigned int uThisDepth = GetDepth(pxEntry->GetUniqueID());

        if (m_pxBestMesh)
        {

            if (uThisDepth > m_uBestDepth)
            {

                return;
            }

            if (uThisDepth == m_uBestDepth)
            {

                const bool bThisSharedDynamic = xMeshContainer.IsPhysicsObject() && !xMeshContainer.HasOwnPhysicsObject();
                const bool bBestSharedDynamic = m_pxBestMesh->IsPhysicsObject() && !m_pxBestMesh->HasOwnPhysicsObject();

                if (bBestSharedDynamic && !bThisSharedDynamic)
                {

                    return;
                }

                const bool bThisDynamic = xMeshContainer.IsPhysicsObject();
                const bool bBestDynamic = m_pxBestMesh->IsPhysicsObject();
                if (bBestDynamic && !bThisDynamic)
                {

                    return;
                }
            }
        }


        m_pxBestMesh = &xMeshContainer;
        m_uBestDepth = uThisDepth;
    }
    // match: 0x00F155F0
    static unsigned int GetDepth(unsigned int uUniqueID)
    {
        return Asura_Container_UID_Helper::GetDepthFromUniqueID(uUniqueID);
    }
protected:
    /* 0x0008 */ const Asura_Container_Mesh *m_pxBestMesh;
    /* 0x000C */ unsigned int m_uBestDepth;
};







// match: 0x00F14D00
void Asura_ContainerWrapper_ServerInstance::Destroy()
{
    if (m_pxServerInstance)
    {
        delete m_pxServerInstance;
        m_pxServerInstance = NULL;
    }
}






// match: 0x00F14DD0
void Asura_ContainerWrapper_ServerInstance::Create(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, bool bReplaceSkin)
{
    ASURA_ASSERT(m_pxParent, "Null parent pointer");
    if (!m_pxParent) return;

    if (m_pxServerInstance) return;


    if (!bReplaceSkin) return;









    m_pxServerInstance = Asura_Container_System::CreateServerInstance(uContainerHash, m_xInterface, NULL);
    if (!m_pxServerInstance) return;

    Asura_ServerContainerInstance_Properties xData(NULL, 999);
    m_pxServerInstance->SetUniqueID(0);
    m_pxServerInstance->Initialise(NULL, xData);
    m_pxServerInstance->ChangeState(xInputState, NULL);


    if (bReplaceSkin)
    {
        Asura_Container_ServerFunctor_FindMesh xFunctor;
        m_pxServerInstance->Traverse(xFunctor);

        ASURA_ASSERT(xFunctor.GetSkinHash() != ASURA_HASH_ID_UNSET, "Failed to replace skin with container mesh.");
        if (xFunctor.GetSkinHash())
        {

            m_pxParent->SetSkinAndAnimID(xFunctor.GetSkinHash(), xFunctor.GetAnimHash());
        }
    }
}




// match: 0x00F157A0
unsigned int Asura_ContainerWrapper_ServerInstance::GetContainerHash() const
{
    if (m_pxServerInstance)
    {
        return m_pxServerInstance->GetContainerHash();
    }

    return 0;
}




// match: 0x00F15810
const Asura_Container_InputState &Asura_ContainerWrapper_ServerInstance::GetInputState() const
{
    if (m_pxServerInstance)
    {
        return m_pxServerInstance->GetInputState();
    }
    return Asura_Container_InputState::Off();
}
