#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_Animation.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Network/Asura_Network.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Message.h"
#include "Entity/Container/Asura_Container.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Network/Asura_Guid.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Create.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Container_ChangeState.h"






































// pdbx: 0x1F7B8, 12 bytes, vtable 0x01951F84
class Asura_PhysicalObject_AttachmentManager_BlueprintEnumerator_Group : public Asura_Blueprint_ParameterEnumerator_ByHash
{
public:



    Asura_PhysicalObject_AttachmentManager_BlueprintEnumerator_Group(const unsigned int uAttachID, Asura_PhysicalObject_AttachmentManager &xManager) : m_uAttachID(uAttachID), m_xManager(xManager) {}
    virtual ~Asura_PhysicalObject_AttachmentManager_BlueprintEnumerator_Group() {}

    virtual void BeginEnumeration() {}
    virtual void EndEnumeration(const bool) {}

    virtual bool Enumerate(const unsigned int, const unsigned int, const Asura_Value &xValue)
    {
        m_xManager.AddAttachmentToGroup(m_uAttachID, xValue.GetHashIDValue());
        return true;
    }

protected:
    /* 0x0004 */ const unsigned int m_uAttachID;
    /* 0x0008 */ Asura_PhysicalObject_AttachmentManager &m_xManager;
};










// match: 0x00E1E3C0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Asura_PhysicalObject_Attachment
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Asura_PhysicalObject_Attachment(const unsigned int uID, const Asura_Blueprint *pxBlueprint, Asura_PhysicalObject_AttachmentManager &xManager)
    : m_uID(uID), m_pxBlueprint(pxBlueprint), m_uMarkerID(pxBlueprint->GetParameterAsHash(0xE875596, 0u)), m_uAttachmentToLinkToID(0u), m_xManager(xManager), m_pxAnimAttachment(NULL)
{
}
// match: 0x00E1E5E0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::~Asura_PhysicalObject_Attachment
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::~Asura_PhysicalObject_Attachment()
{
    // pdbx: partial lift (1 of 46 instructions unrecognised)
    if (m_pxAnimAttachment != NULL) {
        if (m_pxAnimAttachment->IsLinked()) {
            m_pxAnimAttachment->UnlinkAttachment();
        }
    }

    m_xManager.RemoveAttachmentFromAllGroups(this);

    if (m_pxAnimAttachment != NULL) {
        m_pxAnimAttachment->~Asura_AnimationAttachment();
        // unrec +0x00B2: mov dword ptr [ebp - 0xe8], eax
        return;
    }
} // pdbx: the closing brace's line entry is line 107
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::operator== is line 111, but line 111 is the first free one
// match: 0x00E1E6F0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::operator==
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::operator==(const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment &xRight) const
{
    if (m_uID == xRight.m_uID && &m_xManager == &xRight.m_xManager) {
    } else {
    }
    return false;
} // pdbx: the closing brace's line entry is line 113
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Link is line 116, but line 121 is the first free one
// match: 0x00E1E770
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Link
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Link(unsigned int uAttachToLinkTo)
{
    Asura_Animation *pxParentAnim;
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttach;
    unsigned int uSearchForID;
    if (IsLinked()) {
        return true;
    }
    if (m_pxAnimAttachment != NULL && m_uMarkerID != 0u) {
        pxParentAnim = m_xManager.GetOwnerAnimation();
        if (uAttachToLinkTo == 0u) {
            if (m_uAttachmentToLinkToID != 0u) {
                uSearchForID = uAttachToLinkTo;
                if (uSearchForID == 0u) {
                    uSearchForID = m_uAttachmentToLinkToID;
                }
                pxAttach = m_xManager.GetAttachment(uSearchForID);
                if (pxAttach != NULL) {
                    if (pxAttach->GetAnimationAttachment()) {
                        if (pxAttach->GetAnimationAttachment()->GetAttachedAnimation()) {
                            pxParentAnim = pxAttach->GetAnimationAttachment()->GetAttachedAnimation();
                        }
                    }
                }
            }
            if (pxParentAnim != NULL) {
                return m_pxAnimAttachment->LinkAttachment(pxParentAnim, m_uMarkerID, false);
            }

        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 155
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Unlink is line 158, but line 157 is the first free one
// match: 0x00E1E930
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Unlink
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Unlink()
{
    if (m_pxAnimAttachment != NULL) {
        if (IsLinked()) {
            m_pxAnimAttachment->UnlinkAttachment();
        }
    }
} // pdbx: the closing brace's line entry is line 163
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::IsLinked is line 166, but line 168 is the first free one
// match: 0x00E1E9D0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::IsLinked
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::IsLinked() const
{
    if (m_pxAnimAttachment != NULL) {
    } else {
    }
    return false;
} // pdbx: the closing brace's line entry is line 168
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::CanBeTestedForLOS is line 171, but line 178 is the first free one
// match: 0x00E1EA50
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::CanBeTestedForLOS
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::CanBeTestedForLOS() const
{
    if (m_pxAnimAttachment != NULL) {
    } else {
    }
    return false;
} // pdbx: the closing brace's line entry is line 173
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetHashID is line 176, but line 188 is the first free one
// match: 0x00E1EAD0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetHashID
unsigned int Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetHashID() const
{
    return m_uID;
} // pdbx: the closing brace's line entry is line 178
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetMarkerID is line 181, but line 195 is the first free one
// match: 0x00E1EB10
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetMarkerID
unsigned int Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetMarkerID() const
{
    return m_uMarkerID;
} // pdbx: the closing brace's line entry is line 183
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetBlueprint is line 186, but line 202 is the first free one
// match: 0x00E1EB50
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetBlueprint
const Asura_Blueprint *Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetBlueprint() const
{
    return m_pxBlueprint;
} // pdbx: the closing brace's line entry is line 188
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetBlueprintID is line 191, but line 209 is the first free one
// match: 0x00E1EB90
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetBlueprintID
unsigned int Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetBlueprintID() const
{
    return m_pxBlueprint->GetHashID();
} // pdbx: the closing brace's line entry is line 193
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetAnimationAttachment is line 196, but line 216 is the first free one
// match: 0x00E1EBF0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetAnimationAttachment
Asura_AnimationAttachment *Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::GetAnimationAttachment() const
{
    return m_pxAnimAttachment;
} // pdbx: the closing brace's line entry is line 198
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetCanBeTestedForLOS is line 201, but line 223 is the first free one
// match: 0x00E1EC30
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetCanBeTestedForLOS
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetCanBeTestedForLOS(bool bEnable)
{
    Asura_AnimationAttachment *pxAttachment;
    pxAttachment = GetAnimationAttachment();
    if (pxAttachment != NULL) {
        pxAttachment->SetCanBeTestedForLOS(bEnable);
    }
} // pdbx: the closing brace's line entry is line 207
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetMarkerPoint is line 210, but line 234 is the first free one
// match: 0x00E1ECA0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetMarkerPoint
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetMarkerPoint(const unsigned int uMarkerID, const unsigned int uAttachToLinkToID)
{
    m_uAttachmentToLinkToID = uAttachToLinkToID;
    return SetMarkerPoint(uMarkerID);
} // pdbx: the closing brace's line entry is line 213
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetMarkerPoint is line 216, but line 242 is the first free one
// match: 0x00E1ED20
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetMarkerPoint
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetMarkerPoint(const unsigned int uMarkerID)
{
    Asura_Animation *pxParentAnim;
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttach;
    m_uMarkerID = uMarkerID;
    if (m_pxAnimAttachment != NULL && m_uMarkerID != 0u) {
        pxParentAnim = m_xManager.GetOwnerAnimation();
        if (m_uAttachmentToLinkToID != 0u) {
            pxAttach = m_xManager.GetAttachment(m_uAttachmentToLinkToID);
            if (pxAttach != NULL) {
                if (pxAttach->GetAnimationAttachment()) {
                    if (pxAttach->GetAnimationAttachment()->GetAttachedAnimation()) {
                        pxParentAnim = pxAttach->GetAnimationAttachment()->GetAttachedAnimation();
                    }
                }
            }
        }
        if (pxParentAnim != NULL) {
            return m_pxAnimAttachment->MoveAttachment(pxParentAnim, m_uMarkerID, false);
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 246
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::Asura_PhysicalObject_Attachment_Container is line 252, but line 268 is the first free one
// match: 0x00E1EEA0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::Asura_PhysicalObject_Attachment_Container
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::Asura_PhysicalObject_Attachment_Container(const unsigned int uID, const Asura_Blueprint *pxBlueprint, Asura_PhysicalObject_AttachmentManager &xManager)
    : Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment(uID, pxBlueprint, xManager)
{
    unsigned int uContainerID = pxBlueprint->GetParameterAsHash(0xE7814C81, ASURA_HASH_ID_UNSET);

    if (uContainerID == ASURA_HASH_ID_UNSET) {
        Asura_Collection_Vector<unsigned int> xContainerIDs;
        if (pxBlueprint->EnumerateParamsIntoCollection(0xE7814C81, 2, xContainerIDs) > 0) {
            const unsigned int uIndex = Asura_Random::GetSeededIntU(0, xContainerIDs.GetSize() - 1);
            uContainerID = xContainerIDs[uIndex];
        }
    }

    ASURA_ASSERTF((uContainerID != ASURA_HASH_ID_UNSET), "BLUEPRINT ERROR: Failed to find HashID 'Container' in specified attachment-blueprint. %0X", pxBlueprint->GetHashID());

    if (uContainerID != ASURA_HASH_ID_UNSET) {
        unsigned int uNumInputs = 1;
        const Asura_Container *const pxContainer = Asura_Container_System::FindContainer(uContainerID);
        if (pxContainer) {
            uNumInputs = pxContainer->GetNumInputs();
            ASURA_ASSERTF(uNumInputs >= 1, "Invalid number of container inputs (%u)!", uNumInputs);
        }
        Asura_Container_InputState xInputState;
        xInputState.SetNumInputs(uNumInputs);
        xInputState.SetOff();
        xInputState.SetStateHash(0, 0x201C7DA4);
        m_pxAnimAttachment = new Asura_AnimationAttachment_ClientContainerInstance(uContainerID, xInputState, xManager.GetOwnerGuid());
        m_pxAnimAttachment->SetID(uID);
    }
}
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::SpawnEntity is line 297, but line 322 is the first free one
// match: 0x00E1F3E0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::SpawnEntity
unsigned int Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::SpawnEntity(const Asura_Vector_3 &xImpulse) const
{
    if (!Asura_Network::IsServer()) {
        return ASURA_GUID_UNREGISTERED;
    }
    if (m_pxAnimAttachment == NULL) {
        return ASURA_GUID_UNREGISTERED;
    }
    Asura_Animation *pxParentAnimaton = m_xManager.GetOwnerAnimation();
    if (pxParentAnimaton == NULL) {
        return ASURA_GUID_UNREGISTERED;
    }
    Asura_Vector_3 xPosition;
    Asura_Matrix_3x3 xOrientation;
    if (!pxParentAnimaton->GetMarkerLocationFromHash(m_uMarkerID, &xPosition, &xOrientation, true, -1)) {
        return ASURA_GUID_UNREGISTERED;
    }

    Asura_Container_PosOrientVel xInitial;
    xInitial.m_xAngVelocity = Asura_Maths::ZeroVector3;
    xInitial.m_xLinVelocity = xImpulse;
    xInitial.m_xPosition = xPosition;
    xInitial.m_xOrient = Asura_Quat(xOrientation);

    Asura_Container_InputState xInputState;
    Asura_AnimationAttachment_ClientContainerInstance *pxContainerAttach = static_cast<Asura_AnimationAttachment_ClientContainerInstance *>(m_pxAnimAttachment);
    if (pxContainerAttach) {
        xInputState = pxContainerAttach->GetInputState();
        xInputState.SetStateHash(0, 0x3E428B72);
    } else {
        xInputState.SetSingleInputState(0x3E428B72);
    }
    const unsigned int uContainerID = static_cast<Asura_AnimationAttachment_ClientContainerInstance *>(m_pxAnimAttachment)->GetContainerHash();
    Asura_ServerEntity_Container *pxContainer = Asura_ServerEntity_Container::Create(uContainerID, xInputState, xInitial);
    if (pxContainer) {
        pxContainer->WakeUpPhysics();
        const Asura_ServerEntity_PhysicalObject *pxOwnerServer = Asura_ServerEntity_PhysicalObject::FindEntity(m_xManager.GetOwnerGuid());
        if (pxOwnerServer) {
            pxContainer->SetPhysicsHandleToIgnore(pxOwnerServer->GetPhysicsObjectHandle());
        }
    }
    if (pxContainer) {
        m_xManager.RegisterSpawnedEntity(GetHashID(), pxContainer->GetGuid());
    }
    return pxContainer ? pxContainer->GetGuid() : ASURA_GUID_UNREGISTERED;
}
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::SetPhysicsEnabled is line 355, but line 385 is the first free one
// match: 0x00E1FA60
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::SetPhysicsEnabled
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::SetPhysicsEnabled(bool bEnable)
{
    Asura_AnimationAttachment_ClientContainerInstance *pxContainerAttach = static_cast<Asura_AnimationAttachment_ClientContainerInstance *>(m_pxAnimAttachment);
    if (pxContainerAttach) {
        pxContainerAttach->SetIgnorePhysics(!bEnable);
    }
}
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::ChangeState is line 365, but line 396 is the first free one
// match: 0x00E1FB40
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::ChangeState
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::ChangeState(const unsigned int uStateID, const unsigned int uInputIndex)
{
    Asura_AnimationAttachment_ClientContainerInstance *pxContainerAttach = static_cast<Asura_AnimationAttachment_ClientContainerInstance *>(m_pxAnimAttachment);
    if (pxContainerAttach) {
        Asura_Container_InputState xState(pxContainerAttach->GetInputState());
        ASURA_ASSERTF(uInputIndex < xState.GetNumInputs(), "Invalid input index %u, container (0x%08x) only has %u inputs", uInputIndex, pxContainerAttach->GetContainerHash(), xState.GetNumInputs());
        if (uInputIndex < xState.GetNumInputs()) {
            xState.SetStateHash(uInputIndex, uStateID);
            pxContainerAttach->ChangeState(xState);
        }
    }
}
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::Asura_PhysicalObject_Attachment_Skin is line 390, but line 425 is the first free one
// match: 0x00E1FD70
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::Asura_PhysicalObject_Attachment_Skin
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::Asura_PhysicalObject_Attachment_Skin(const unsigned int uID, const Asura_Blueprint *pxBlueprint, Asura_PhysicalObject_AttachmentManager &xManager)
    : Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment(uID, pxBlueprint, xManager), m_pxAnimation(NULL)
{
    unsigned int uSkinID = pxBlueprint->GetParameterAsHash(0x35E57D, ASURA_HASH_ID_UNSET);

    if (uSkinID == ASURA_HASH_ID_UNSET) {
        Asura_Collection_Vector<unsigned int> xSkinIDs;
        if (pxBlueprint->EnumerateParamsIntoCollection(0x35E57D, 2, xSkinIDs) > 0) {
            const unsigned int uIndex = Asura_Random::GetSeededIntU(0, xSkinIDs.GetSize() - 1);
            uSkinID = xSkinIDs[uIndex];
        }
    }

    ASURA_ASSERTF((uSkinID != ASURA_HASH_ID_UNSET), "BLUEPRINT ERROR: Failed to find HashID 'Skin' in specified attachment-blueprint. %0X", pxBlueprint->GetHashID());

    if (uSkinID != ASURA_HASH_ID_UNSET) {
        m_pxAnimation = new Asura_Animation(uSkinID);
        m_pxAnimAttachment = new Asura_AnimationAttachment_Animation(m_pxAnimation, false);
        m_pxAnimAttachment->SetID(uID);
    }
}
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::~Asura_PhysicalObject_Attachment_Skin is line 421, but line 460 is the first free one
// match: 0x00E200A0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::~Asura_PhysicalObject_Attachment_Skin
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::~Asura_PhysicalObject_Attachment_Skin()
{
    // pdbx: partial lift (1 of 23 instructions unrecognised)
    if (m_pxAnimation != NULL) {
        m_pxAnimation->~Asura_Animation();
        // unrec +0x006A: mov dword ptr [ebp - 0xe8], eax
    } else {
    }
} // pdbx: the closing brace's line entry is line 423
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::ChangeState is line 429, but line 472 is the first free one
// match: 0x00E20160
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::ChangeState
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::ChangeState(const unsigned int uStateID, const unsigned int uInputIndex)
{
    unsigned int uSkinID;
    uSkinID = m_pxBlueprint->GetParameterAsHash(uStateID, 0u);
    if (uSkinID != 0u) {
        if (m_pxAnimAttachment->GetAttachedAnimation()) {
            m_pxAnimAttachment->GetAttachedAnimation()->SetSkin(uSkinID, 0u);
        }
    }
} // pdbx: the closing brace's line entry is line 436
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Asura_PhysicalObject_Attachment_SkinElement is line 444, but line 485 is the first free one
// match: 0x00E20230
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Asura_PhysicalObject_Attachment_SkinElement
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Asura_PhysicalObject_Attachment_SkinElement(const unsigned int uID, const Asura_Blueprint *pxBlueprint, Asura_PhysicalObject_AttachmentManager &xManager)
    : Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment(uID, pxBlueprint, xManager)
{
    m_iElementID = pxBlueprint->GetParameterAsInt(0xD2482DF, -1);

    if (m_iElementID == -1) {
        Asura_Collection_Vector<int> xSkinElementIDs;
        if (pxBlueprint->EnumerateParamsIntoCollection(0xD2482DF, 2, xSkinElementIDs) > 0) {
            const unsigned int uIndex = Asura_Random::GetSeededIntU(0, xSkinElementIDs.GetSize() - 1);
            m_iElementID = xSkinElementIDs[uIndex];
        }
    }

    ASURA_ASSERTF((m_iElementID != -1), "BLUEPRINT ERROR: Failed to find HashID 'SkinElement' in specified attachment-blueprint. %0X", pxBlueprint->GetHashID());
}
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Link is line 468, but line 512 is the first free one
// match: 0x00E204C0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Link
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Link(unsigned int uAttachToLinkTo)
{
    Asura_Animation *pxParentAnim;
    pxParentAnim = m_xManager.GetOwnerAnimation();
    if (m_iElementID != -1 && pxParentAnim != NULL) {
        pxParentAnim->SetSkinElementVisibility(m_iElementID, true);
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 477
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Unlink is line 480, but line 525 is the first free one
// match: 0x00E20550
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Unlink
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::Unlink()
{
    Asura_Animation *pxParentAnim;
    pxParentAnim = m_xManager.GetOwnerAnimation();
    if (m_iElementID != -1 && pxParentAnim != NULL) {
        pxParentAnim->SetSkinElementVisibility(m_iElementID, false);
    }
} // pdbx: the closing brace's line entry is line 486
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::IsLinked is line 489, but line 536 is the first free one
// match: 0x00E205D0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::IsLinked
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::IsLinked() const
{
    Asura_Animation *pxParentAnim;
    pxParentAnim = m_xManager.GetOwnerAnimation();
    if (pxParentAnim != NULL) {
        return pxParentAnim->GetSkinElementVisibility(m_iElementID);
    }
    return false;
} // pdbx: the closing brace's line entry is line 496
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::Asura_PhysicalObject_AttachmentGroup is line 506, but line 548 is the first free one
// match: 0x00E20650
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::Asura_PhysicalObject_AttachmentGroup
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::Asura_PhysicalObject_AttachmentGroup(unsigned int uID)
    : m_uID(uID), m_xAttachments(16u, NULL)
{
} // pdbx: the closing brace's line entry is line 507
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::~Asura_PhysicalObject_AttachmentGroup is line 510, but line 555 is the first free one
// match: 0x00E206C0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::~Asura_PhysicalObject_AttachmentGroup
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::~Asura_PhysicalObject_AttachmentGroup()
{
} // pdbx: the closing brace's line entry is line 511
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::operator== is line 515, but line 561 is the first free one
// match: 0x00E20720
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::operator==
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::operator==(const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup &xRight) const
{
    return m_uID == xRight.m_uID;
} // pdbx: the closing brace's line entry is line 517
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::FindAttachment is line 521, but line 568 is the first free one
// match: 0x00E20770
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::FindAttachment
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::FindAttachment(unsigned int uAttachID)
{
    return m_xAttachments.FindObjectByHashID(uAttachID);
} // pdbx: the closing brace's line entry is line 523
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::FindAttachment is line 526, but line 575 is the first free one
// match: 0x00E207D0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::FindAttachment
const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::FindAttachment(unsigned int uAttachID) const
{
    return m_xAttachments.FindObjectByHashID(uAttachID);
} // pdbx: the closing brace's line entry is line 528
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::AddToGroup is line 533, but line 582 is the first free one
// match: 0x00E20830
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::AddToGroup
bool Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::AddToGroup(Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxReturn;
    if (pxAttachment == NULL) {
        return false;
    }
    if (m_xAttachments.FindObject(*pxAttachment)) {
        return true;
    }
    pxReturn = m_xAttachments.AddUniqueObject(pxAttachment, true);
    return pxReturn == pxAttachment;
} // pdbx: the closing brace's line entry is line 549
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::RemoveFromGroup is line 552, but line 597 is the first free one
// match: 0x00E208D0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::RemoveFromGroup
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::RemoveFromGroup(Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment)
{
    if (pxAttachment != NULL) {
        m_xAttachments.RemoveObject(*pxAttachment);
    }
} // pdbx: the closing brace's line entry is line 557
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::DestroyAttachments is line 563, but line 606 is the first free one
// match: 0x00E20940
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::DestroyAttachments
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::DestroyAttachments()
{
    // pdbx: partial lift (1 of 55 instructions unrecognised)
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> xIt(&m_xAttachments);
    while (!xIt.Done()) {
        pxAttachment = xIt.GetCurrent();
        if (pxAttachment != NULL) {
            if (pxAttachment->IsLinked()) {
                pxAttachment->Unlink();
            }
        }
        xIt.DeleteCurrent();
        if (pxAttachment != NULL) {
            pxAttachment->~Asura_PhysicalObject_Attachment();
            // unrec +0x00CC: mov dword ptr [ebp - 0x108], eax
        } else {
        }
    }
} // pdbx: the closing brace's line entry is line 576
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::DetachAttachments is line 579, but line 629 is the first free one
// match: 0x00E20AB0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::DetachAttachments
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::DetachAttachments(const Asura_Vector_3 &xImpulse)
{
    // pdbx: partial lift (1 of 57 instructions unrecognised)
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> xIt(&m_xAttachments);
    while (!xIt.Done()) {
        pxAttachment = xIt.GetCurrent();
        if (pxAttachment != NULL) {
            if (pxAttachment->IsLinked()) {
                pxAttachment->SpawnEntity(xImpulse);
            }
        }
        xIt.DeleteCurrent();
        if (pxAttachment != NULL) {
            pxAttachment->~Asura_PhysicalObject_Attachment();
            // unrec +0x00D0: mov dword ptr [ebp - 0x108], eax
        } else {
        }
    }
} // pdbx: the closing brace's line entry is line 592
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::MoveAttachments is line 598, but line 652 is the first free one
// match: 0x00E20C30
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::MoveAttachments
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::MoveAttachments(Asura_ClientEntity_PhysicalObject *pxOther, const bool bUnhideOnMove)
{
    // pdbx: partial lift (1 of 111 instructions unrecognised)
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_PhysicalObject_AttachmentManager *pxTargetManager;
    Asura_Blueprint *pxBlueprint;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> xIt(&m_xAttachments);
    while (!xIt.Done()) {
        pxAttachment = xIt.GetCurrent();
        if (pxAttachment != NULL) {
            pxTargetManager = pxOther->GetAttachmentManager();
            if (pxTargetManager != NULL) {
                pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xD3F3CBB0, pxAttachment->GetHashID());
                pxTargetManager->AddAttachment(pxBlueprint, pxAttachment->GetHashID(), pxAttachment->GetMarkerID(), 0u);
                pxTargetManager->AddAttachmentToGroup(pxAttachment->GetHashID(), GetHashID());
                if (!pxAttachment->IsLinked() && !bUnhideOnMove) {
                    pxTargetManager->HideAttachment(pxAttachment->GetHashID());
                }
            }
            if (pxAttachment->IsLinked()) {
                pxAttachment->Unlink();
            }
        }
        xIt.DeleteCurrent();
        if (pxAttachment != NULL) {
            pxAttachment->~Asura_PhysicalObject_Attachment();
            // unrec +0x017C: mov dword ptr [ebp - 0x120], eax
        } else {
        }
    }
} // pdbx: the closing brace's line entry is line 628
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::MoveAttachments is line 634, but line 686 is the first free one
// match: 0x00E20EC0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::MoveAttachments
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::MoveAttachments(unsigned int uAttachID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> xIt(&m_xAttachments);
    for (; !xIt.Done(); xIt.Next()) {
        pxAttachment = xIt.GetCurrent();
        if (pxAttachment != NULL) {
            pxAttachment->SetMarkerPoint(pxAttachment->GetMarkerID(), uAttachID);
        }
    }
} // pdbx: the closing brace's line entry is line 644
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::HideAttachments is line 649, but line 700 is the first free one
// match: 0x00E20FB0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::HideAttachments
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::HideAttachments()
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> xIt(&m_xAttachments);
    for (; !xIt.Done(); xIt.Next()) {
        pxAttachment = xIt.GetCurrent();
        if (pxAttachment != NULL) {
            if (pxAttachment->IsLinked()) {
                pxAttachment->Unlink();
            }
        }
    }
} // pdbx: the closing brace's line entry is line 659
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::UnhideAttachments is line 664, but line 716 is the first free one
// match: 0x00E210C0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::UnhideAttachments
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::UnhideAttachments()
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> xIt(&m_xAttachments);
    for (; !xIt.Done(); xIt.Next()) {
        pxAttachment = xIt.GetCurrent();
        if (pxAttachment != NULL) {
            if (!pxAttachment->IsLinked()) {
                pxAttachment->Link(0u);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 674
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::ChangeAttachmentsState is line 679, but line 732 is the first free one
// match: 0x00E211D0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::ChangeAttachmentsState
void Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::ChangeAttachmentsState(const unsigned int uStateID, const unsigned int uInputIndex)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> xIt(&m_xAttachments);
    for (; !xIt.Done(); xIt.Next()) {
        pxAttachment = xIt.GetCurrent();
        if (pxAttachment != NULL) {
            pxAttachment->ChangeState(uStateID, uInputIndex);
        }
    }
} // pdbx: the closing brace's line entry is line 689
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentManager is line 699, but line 746 is the first free one
// match: 0x00E212C0
// Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentManager
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentManager(Asura_ClientEntity_PhysicalObject &xOwner)
    : m_xOwner(xOwner), m_xAllAttachments(0x4735B36F), m_xGroups(8u, NULL), m_xSpawnedEntityGuids()
{ }
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::~Asura_PhysicalObject_AttachmentManager is line 702, but line 752 is the first free one
// match: 0x00E213D0
// Asura_PhysicalObject_AttachmentManager::~Asura_PhysicalObject_AttachmentManager
Asura_PhysicalObject_AttachmentManager::~Asura_PhysicalObject_AttachmentManager()
{
    m_xAllAttachments.DestroyAttachments();
} // pdbx: the closing brace's line entry is line 704
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::Update is line 708, but line 759 is the first free one
// match: 0x00E21580
// Asura_PhysicalObject_AttachmentManager::Update
void Asura_PhysicalObject_AttachmentManager::Update()
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment> xIt(&m_xAllAttachments.GetAttachments());
    for (; !xIt.Done(); xIt.Next()) {
        pxAttachment = xIt.GetCurrent();
        if (pxAttachment != NULL) {
            pxAttachment->Update();
        }
    }
} // pdbx: the closing brace's line entry is line 718
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::HandleMessage is line 722, but line 773 is the first free one
// match: 0x00E216B0
// Asura_PhysicalObject_AttachmentManager::HandleMessage
bool Asura_PhysicalObject_AttachmentManager::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_ATTACHMENT_CREATE:
        {
            const Asura_Msg_Attachment_Create *pxData = static_cast<const Asura_Msg_Attachment_Create *>(pxMessage->GetData());
            if (pxData) {
                if (pxData->GetBlueprintID()) {
                    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xD3F3CBB0, pxData->GetBlueprintID());
                    if (pxBlueprint) {
                        AddAttachment(pxBlueprint, pxData->GetAttachID(), pxData->GetMarkerID(), ASURA_HASH_ID_UNSET);
                    }
                }
            }
            return true;
        }
    case ASURA_MSG_ATTACHMENT_DETACH:
        {
            const Asura_Msg_Attachment *pxData = static_cast<const Asura_Msg_Attachment *>(pxMessage->GetData());
            if (pxData) {
                DetachAttachment(pxData->GetAttachID(), Asura_Maths::ZeroVector3);
            }
            return true;
        }
    case ASURA_MSG_ATTACHMENT_DESTROY:
        {
            const Asura_Msg_Attachment *pxData = static_cast<const Asura_Msg_Attachment *>(pxMessage->GetData());
            if (pxData) {
                DestroyAttachment(pxData->GetAttachID());
            }
            return true;
        }
    case ASURA_MSG_ATTACHMENT_HIDE:
        {
            const Asura_Msg_Attachment *pxData = static_cast<const Asura_Msg_Attachment *>(pxMessage->GetData());
            if (pxData) {
                HideAttachment(pxData->GetAttachID());
            }
            return true;
        }
    case ASURA_MSG_ATTACHMENT_UNHIDE:
        {
            const Asura_Msg_Attachment *pxData = static_cast<const Asura_Msg_Attachment *>(pxMessage->GetData());
            if (pxData) {
                UnhideAttachment(pxData->GetAttachID());
            }
            return true;
        }
    case ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE:
        {
            const Asura_Msg_Attachment_Container_ChangeState *pxData = static_cast<const Asura_Msg_Attachment_Container_ChangeState *>(pxMessage->GetData());
            if (pxData) {
                ChangeAttachmentState(pxData->GetAttachID(), pxData->GetStateID(), 0);
            }
            return true;
        }
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::GetOwnerGuid is line 808, but line 821 is the first free one
// match: 0x00E21A00
// Asura_PhysicalObject_AttachmentManager::GetOwnerGuid
unsigned int Asura_PhysicalObject_AttachmentManager::GetOwnerGuid() const
{
    return m_xOwner.GetGuid();
    // unrec +0x0045: call 0xb249d4
} // pdbx: the closing brace's line entry is line 810
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::GetOwnerAnimation is line 815, but line 832 is the first free one
// match: 0x00E21A80
// Asura_PhysicalObject_AttachmentManager::GetOwnerAnimation
Asura_Animation *Asura_PhysicalObject_AttachmentManager::GetOwnerAnimation() const
{
    return m_xOwner.GetAnimation();
} // pdbx: the closing brace's line entry is line 817
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::CreateAttachment is line 821, but line 839 is the first free one
// match: 0x00E21AF0
// Asura_PhysicalObject_AttachmentManager::CreateAttachment
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *Asura_PhysicalObject_AttachmentManager::CreateAttachment(const Asura_Blueprint *pxBlueprint, unsigned int uAttachID)
{
    Asura_Value xValue;
    if (pxBlueprint->GetParameterValueByHashID(0xE7814C81, xValue)) {
        return new Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container(uAttachID, pxBlueprint, *this);
    }
    if (pxBlueprint->GetParameterValueByHashID(0x35E57D, xValue)) {
        return new Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin(uAttachID, pxBlueprint, *this);
    }
    if (pxBlueprint->GetParameterValueByHashID(0xD2482DF, xValue)) {
        return new Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement(uAttachID, pxBlueprint, *this);
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 839
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::AddAttachment is line 843, but line 856 is the first free one
// match: 0x00E21DA0
// Asura_PhysicalObject_AttachmentManager::AddAttachment
unsigned int Asura_PhysicalObject_AttachmentManager::AddAttachment(const Asura_Blueprint *pxBlueprint, unsigned int uAttachID, unsigned int uMarkerID, unsigned int uAttachToLinkToID)
{
    if (!pxBlueprint) {
        return ASURA_HASH_ID_UNSET;
    }
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment = NULL;
    if (uAttachID == ASURA_HASH_ID_UNSET) {
        uAttachID = pxBlueprint->GetParameterAsHash(3355u, pxBlueprint->GetHashID());
    }
    if (!m_xAllAttachments.FindAttachment(uAttachID)) {
        pxAttachment = CreateAttachment(pxBlueprint, uAttachID);
        ASURA_ASSERTF(pxAttachment, "Failed to create attachment from blueprint: 0%x", pxBlueprint->GetHashID());
    } else {
        ASURA_ASSERTF(false, "Failed to create attachment from blueprint as attachment with ID 0x%x already exists.", uAttachID);
    }
    if (pxAttachment) {
        if (uMarkerID != ASURA_HASH_ID_UNSET) {
            pxAttachment->SetMarkerPoint(uMarkerID);
        }
        bool bSuccess = pxAttachment->Link(uAttachToLinkToID);
        if (!bSuccess) {
            const char *szSkinName = "<none>";
            if (GetOwnerAnimation() && GetOwnerAnimation()->GetSkin(0)) {
                szSkinName = GetOwnerAnimation()->GetSkin(0)->GetName();
            }
            ASURA_ASSERTF(false, "Failed to link attachment '%s' to object with first skin '%s'. Was looking for a marker with ID '0x%x'", pxBlueprint->GetIdentifierString(), szSkinName, pxAttachment->GetMarkerID());
        }
        m_xAllAttachments.AddToGroup(pxAttachment);
        pxAttachment->SetPhysicsEnabled(pxBlueprint->GetParameterAsBool(0x3CFED3EB, false));
        pxAttachment->SetCanBeTestedForLOS(pxBlueprint->GetParameterAsBool(0x72348879, pxAttachment->CanBeTestedForLOS()));
        Asura_PhysicalObject_AttachmentManager_BlueprintEnumerator_Group xGroupEnumerator(pxAttachment->GetHashID(), *this);
        pxBlueprint->EnumerateParameters(0x5E0F67F, 2, xGroupEnumerator);
        if (m_xSpawnedEntityGuids.Contains(pxAttachment->GetHashID())) {
            m_xSpawnedEntityGuids.Erase(pxAttachment->GetHashID());
        }
    }
    return pxAttachment ? pxAttachment->GetHashID() : ASURA_HASH_ID_UNSET;
}
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::DestroyAttachment is line 927, but line 932 is the first free one
// match: 0x00E22480
// Asura_PhysicalObject_AttachmentManager::DestroyAttachment
void Asura_PhysicalObject_AttachmentManager::DestroyAttachment(const unsigned int uAttachID)
{
    // pdbx: partial lift (1 of 33 instructions unrecognised)
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        pxAttachment->Unlink();
        if (pxAttachment != NULL) {
            pxAttachment->~Asura_PhysicalObject_Attachment();
            // unrec +0x0089: mov dword ptr [ebp - 0xf4], eax
            return;
        }
    }
} // pdbx: the closing brace's line entry is line 934
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::DetachAttachment is line 938, but line 949 is the first free one
// match: 0x00E22560
// Asura_PhysicalObject_AttachmentManager::DetachAttachment
unsigned int Asura_PhysicalObject_AttachmentManager::DetachAttachment(const unsigned int uAttachID, const Asura_Vector_3 &xImpulse)
{
    unsigned int uNewEntity;
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    uNewEntity = 999u;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        if (pxAttachment->IsLinked()) {
            uNewEntity = pxAttachment->SpawnEntity(xImpulse);
        }
        DestroyAttachment(uAttachID);
    }
    return uNewEntity;
} // pdbx: the closing brace's line entry is line 950
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::HideAttachment is line 954, but line 966 is the first free one
// match: 0x00E22630
// Asura_PhysicalObject_AttachmentManager::HideAttachment
void Asura_PhysicalObject_AttachmentManager::HideAttachment(const unsigned int uAttachID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        pxAttachment->Unlink();
    }
} // pdbx: the closing brace's line entry is line 960
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::UnhideAttachment is line 964, but line 977 is the first free one
// match: 0x00E226B0
// Asura_PhysicalObject_AttachmentManager::UnhideAttachment
void Asura_PhysicalObject_AttachmentManager::UnhideAttachment(const unsigned int uAttachID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        pxAttachment->Link(0u);
    }
} // pdbx: the closing brace's line entry is line 970
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::ChangeAttachmentState is line 976, but line 988 is the first free one
// match: 0x00E22730
// Asura_PhysicalObject_AttachmentManager::ChangeAttachmentState
void Asura_PhysicalObject_AttachmentManager::ChangeAttachmentState(const unsigned int uAttachID, const unsigned int uStateID, const unsigned int uInputIndex)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        pxAttachment->ChangeState(uStateID, uInputIndex);
    }
} // pdbx: the closing brace's line entry is line 982
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::MoveAttachment is line 986, but line 999 is the first free one
// match: 0x00E227C0
// Asura_PhysicalObject_AttachmentManager::MoveAttachment
bool Asura_PhysicalObject_AttachmentManager::MoveAttachment(const unsigned int uAttachID, const unsigned int uMarkerID, const unsigned int uAttachToLinkToID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        if (pxAttachment->GetMarkerID() != uMarkerID) {
            return pxAttachment->SetMarkerPoint(uMarkerID);
        }
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 997
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::DoesAttachmentExist is line 1000, but line 1014 is the first free one
// match: 0x00E22860
// Asura_PhysicalObject_AttachmentManager::DoesAttachmentExist
bool Asura_PhysicalObject_AttachmentManager::DoesAttachmentExist(const unsigned int uAttachID) const
{
    if (GetAttachment(uAttachID)) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 1006
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::IsAttachmentLinked is line 1009, but line 1024 is the first free one
// match: 0x00E228D0
// Asura_PhysicalObject_AttachmentManager::IsAttachmentLinked
bool Asura_PhysicalObject_AttachmentManager::IsAttachmentLinked(const unsigned int uAttachID) const
{
    const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        return pxAttachment->IsLinked();
    }
    return false;
} // pdbx: the closing brace's line entry is line 1016
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::GetAttachmentMarkerID is line 1019, but line 1036 is the first free one
// match: 0x00E22960
// Asura_PhysicalObject_AttachmentManager::GetAttachmentMarkerID
unsigned int Asura_PhysicalObject_AttachmentManager::GetAttachmentMarkerID(unsigned int uAttachmentHash) const
{
    const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachmentHash);
    if (pxAttachment != NULL) {
        return pxAttachment->GetMarkerID();
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 1026
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::GetAttachmentBP is line 1029, but line 1048 is the first free one
// match: 0x00E229D0
// Asura_PhysicalObject_AttachmentManager::GetAttachmentBP
const Asura_Blueprint *Asura_PhysicalObject_AttachmentManager::GetAttachmentBP(const unsigned int uAttachID) const
{
    const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        return pxAttachment->GetBlueprint();
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1036
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::GetAnimationAttachment is line 1039, but line 1060 is the first free one
// match: 0x00E22A40
// Asura_PhysicalObject_AttachmentManager::GetAnimationAttachment
Asura_AnimationAttachment *Asura_PhysicalObject_AttachmentManager::GetAnimationAttachment(const unsigned int uAttachID) const
{
    const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        return pxAttachment->GetAnimationAttachment();
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1047
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::RegisterSpawnedEntity is line 1050, but line 1072 is the first free one
// match: 0x00E22AB0
// Asura_PhysicalObject_AttachmentManager::RegisterSpawnedEntity
void Asura_PhysicalObject_AttachmentManager::RegisterSpawnedEntity(const unsigned int uAttachID, const unsigned int uEntityGuid)
{
    if (m_xSpawnedEntityGuids.GetSize() == m_xSpawnedEntityGuids.GetCapacity()) {
        if (!m_xSpawnedEntityGuids.GetCapacity()) {
            m_xSpawnedEntityGuids.Reserve(5u);
        } else {
            m_xSpawnedEntityGuids.Reserve(m_xSpawnedEntityGuids.GetCapacity() << 1);
        }
    }
    if (uEntityGuid != 999u) {
        if (!m_xSpawnedEntityGuids.Contains(uAttachID)) {
            m_xSpawnedEntityGuids.Insert(uAttachID, uEntityGuid);
        }
    }
} // pdbx: the closing brace's line entry is line 1068
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::GetGuidOfSpawnedEntity is line 1071, but line 1090 is the first free one
// match: 0x00E22BA0
// Asura_PhysicalObject_AttachmentManager::GetGuidOfSpawnedEntity
unsigned int Asura_PhysicalObject_AttachmentManager::GetGuidOfSpawnedEntity(const unsigned int uAttachID) const
{
    Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int const > xConstIt = m_xSpawnedEntityGuids.FindIterator(uAttachID);
    if (xConstIt.IsValid()) {
        xConstIt.GetData();
        return xConstIt.GetData();
    }
    return 999u;
} // pdbx: the closing brace's line entry is line 1079
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::DestroyAllAttachments is line 1084, but line 1102 is the first free one
// match: 0x00E22C70
// Asura_PhysicalObject_AttachmentManager::DestroyAllAttachments
void Asura_PhysicalObject_AttachmentManager::DestroyAllAttachments()
{
    m_xAllAttachments.DestroyAttachments();
} // pdbx: the closing brace's line entry is line 1086
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::DetachAllAttachments is line 1089, but line 1109 is the first free one
// match: 0x00E22CD0
// Asura_PhysicalObject_AttachmentManager::DetachAllAttachments
void Asura_PhysicalObject_AttachmentManager::DetachAllAttachments(const Asura_Vector_3 &xImpulse)
{
    m_xAllAttachments.DetachAttachments(xImpulse);
} // pdbx: the closing brace's line entry is line 1091
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::HideAllAttachments is line 1094, but line 1116 is the first free one
// match: 0x00E22D30
// Asura_PhysicalObject_AttachmentManager::HideAllAttachments
void Asura_PhysicalObject_AttachmentManager::HideAllAttachments()
{
    m_xAllAttachments.HideAttachments();
} // pdbx: the closing brace's line entry is line 1096
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::UnhideAllAttachments is line 1099, but line 1123 is the first free one
// match: 0x00E22D90
// Asura_PhysicalObject_AttachmentManager::UnhideAllAttachments
void Asura_PhysicalObject_AttachmentManager::UnhideAllAttachments()
{
    m_xAllAttachments.UnhideAttachments();
} // pdbx: the closing brace's line entry is line 1101
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::DestroyAttachmentsInGroup is line 1108, but line 1130 is the first free one
// match: 0x00E22DF0
// Asura_PhysicalObject_AttachmentManager::DestroyAttachmentsInGroup
void Asura_PhysicalObject_AttachmentManager::DestroyAttachmentsInGroup(const unsigned int uGroupID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
    if (pxGroup != NULL) {
        pxGroup->DestroyAttachments();
        m_xGroups.RemoveObject(*pxGroup);
        if (pxGroup != NULL) {
            return;
        }
    }
} // pdbx: the closing brace's line entry is line 1118
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::DetachAttachmentsInGroup is line 1121, but line 1145 is the first free one
// match: 0x00E22F30
// Asura_PhysicalObject_AttachmentManager::DetachAttachmentsInGroup
void Asura_PhysicalObject_AttachmentManager::DetachAttachmentsInGroup(const unsigned int uGroupID, const Asura_Vector_3 &xImpulse)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
    if (pxGroup != NULL) {
        pxGroup->DetachAttachments(xImpulse);
        if (pxGroup->IsEmpty()) {
            m_xGroups.RemoveObject(*pxGroup);
            if (pxGroup != NULL) {
                return;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1134
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::MoveAttachmentsInGroup is line 1137, but line 1162 is the first free one
// match: 0x00E23080
// Asura_PhysicalObject_AttachmentManager::MoveAttachmentsInGroup
void Asura_PhysicalObject_AttachmentManager::MoveAttachmentsInGroup(const unsigned int uGroupID, Asura_ClientEntity_PhysicalObject *pxOther, const bool bUnhideOnMove)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
    if (pxGroup != NULL) {
        pxGroup->MoveAttachments(pxOther, bUnhideOnMove);
        if (pxGroup->IsEmpty()) {
            m_xGroups.RemoveObject(*pxGroup);
            if (pxGroup != NULL) {
                return;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1150
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::MoveAttachmentsInGroup is line 1154, but line 1179 is the first free one
// match: 0x00E23170
// Asura_PhysicalObject_AttachmentManager::MoveAttachmentsInGroup
void Asura_PhysicalObject_AttachmentManager::MoveAttachmentsInGroup(const unsigned int uGroupID, unsigned int uAttachID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
    if (pxGroup != NULL) {
        pxGroup->MoveAttachments(uAttachID);
        if (pxGroup->IsEmpty()) {
            m_xGroups.RemoveObject(*pxGroup);
            if (pxGroup != NULL) {
                return;
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1167
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::HideAttachmentsInGroup is line 1171, but line 1196 is the first free one
// match: 0x00E23260
// Asura_PhysicalObject_AttachmentManager::HideAttachmentsInGroup
void Asura_PhysicalObject_AttachmentManager::HideAttachmentsInGroup(const unsigned int uGroupID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
    if (pxGroup != NULL) {
        pxGroup->HideAttachments();
    }
} // pdbx: the closing brace's line entry is line 1177
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::UnhideAttachmentsInGroup is line 1180, but line 1207 is the first free one
// match: 0x00E232D0
// Asura_PhysicalObject_AttachmentManager::UnhideAttachmentsInGroup
void Asura_PhysicalObject_AttachmentManager::UnhideAttachmentsInGroup(const unsigned int uGroupID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
    if (pxGroup != NULL) {
        pxGroup->UnhideAttachments();
    }
} // pdbx: the closing brace's line entry is line 1186
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::ChangeAttachmentsStateInGroup is line 1190, but line 1218 is the first free one
// match: 0x00E23340
// Asura_PhysicalObject_AttachmentManager::ChangeAttachmentsStateInGroup
void Asura_PhysicalObject_AttachmentManager::ChangeAttachmentsStateInGroup(const unsigned int uGroupID, const unsigned int uStateID, const unsigned int uInputIndex)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
    if (pxGroup != NULL) {
        pxGroup->ChangeAttachmentsState(uStateID, uInputIndex);
    }
} // pdbx: the closing brace's line entry is line 1196
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::AddAttachmentToGroup is line 1201, but line 1229 is the first free one
// match: 0x00E233C0
// Asura_PhysicalObject_AttachmentManager::AddAttachmentToGroup
void Asura_PhysicalObject_AttachmentManager::AddAttachmentToGroup(const unsigned int uAttachID, const unsigned int uGroupID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
        if (pxGroup == NULL) {
            pxGroup = m_xGroups.AddUniqueObject(new Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup(uGroupID), false);
        }
        if (pxGroup != NULL) {
            pxGroup->AddToGroup(pxAttachment);
        }
    }
} // pdbx: the closing brace's line entry is line 1217
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::RemoveAttachmentFromGroup is line 1221, but line 1247 is the first free one
// match: 0x00E234E0
// Asura_PhysicalObject_AttachmentManager::RemoveAttachmentFromGroup
void Asura_PhysicalObject_AttachmentManager::RemoveAttachmentFromGroup(const unsigned int uAttachID, const unsigned int uGroupID)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment;
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    pxAttachment = GetAttachment(uAttachID);
    if (pxAttachment != NULL) {
        pxGroup = m_xGroups.FindObjectByHashID(uGroupID);
        if (pxGroup != NULL) {
            pxGroup->RemoveFromGroup(pxAttachment);
            if (pxGroup->IsEmpty()) {
                m_xGroups.RemoveObject(*pxGroup);
                if (pxGroup != NULL) {
                    return;
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 1237
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::GetAttachment is line 1242, but line 1268 is the first free one
// match: 0x00E235E0
// Asura_PhysicalObject_AttachmentManager::GetAttachment
Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *Asura_PhysicalObject_AttachmentManager::GetAttachment(const unsigned int uAttachID)
{
    return m_xAllAttachments.FindAttachment(uAttachID);
} // pdbx: the closing brace's line entry is line 1244
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::GetAttachment is line 1247, but line 1275 is the first free one
// match: 0x00E23640
// Asura_PhysicalObject_AttachmentManager::GetAttachment
const Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *Asura_PhysicalObject_AttachmentManager::GetAttachment(const unsigned int uAttachID) const
{
    return m_xAllAttachments.FindAttachment(uAttachID);
} // pdbx: the closing brace's line entry is line 1249
// pdbx: overlap: the first line entry of Asura_PhysicalObject_AttachmentManager::RemoveAttachmentFromAllGroups is line 1252, but line 1282 is the first free one
// match: 0x00E236A0
// Asura_PhysicalObject_AttachmentManager::RemoveAttachmentFromAllGroups
void Asura_PhysicalObject_AttachmentManager::RemoveAttachmentFromAllGroups(Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment *pxAttachment)
{
    Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup *pxGroup;
    Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup> xIt(&m_xGroups);
    while (!xIt.Done()) {
        pxGroup = xIt.GetCurrent();
        if (pxGroup != NULL) {
            if (pxGroup->FindAttachment(pxAttachment->GetHashID())) {
                pxGroup->RemoveFromGroup(pxAttachment);
                if (pxGroup->IsEmpty()) {
                    xIt.DeleteCurrent();
                    if (pxGroup != NULL) {
                    } else {
                    }
                    continue;
                }
            }
        }
        xIt.Next();
    }
    m_xAllAttachments.RemoveFromGroup(pxAttachment);
} // pdbx: the closing brace's line entry is line 1276

// pdbx: globals the PDB places in Asura_PhysicalObject_AttachmentManager.obj (their lines are not recorded):
//   0x01951A3C  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x01951A40  const float LargeFloat;
//   0x01951A44  const float Pi;
//   0x01951A48  const float fSQRT_2;
//   0x01BA313C  unsigned char ucIgnore;
//   0x01BA313D  unsigned char ucIgnore;
//   0x01BA3140  const float fONE_OVER_SQRT_2;
//   0x01BA3150  void *(__cdecl *Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::s_pMemSupplyFuncPtr)();
//   0x01BA3158  void *(__cdecl *Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::s_pMemSupplyFuncPtr)();
//   0x01BA3160  void (__cdecl *Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::s_pMemReturnFuncPtr)(void *);
//   0x01BA3164  void (__cdecl *Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::s_pMemReturnFuncPtr)(void *);

// pdbx: functions the PDB places in Asura_PhysicalObject_AttachmentManager.obj whose lines are in other files (or that have none):
//   0x00E1F7D0  Asura_AnimationAttachment_ContainerData::GetInputState  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:798
//   0x00E1F870  Asura_AnimationAttachment_ContainerData::GetContainerHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:799
//   0x00E1FD10  Asura_AnimationAttachment_ClientContainerInstance::ChangeState  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:910
//   0x00E1FAE0  Asura_AnimationAttachment_ClientContainerInstance::SetIgnorePhysics  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:911
//   0x00E1F770  Asura_AnimationAttachment_ClientContainerInstance::GetInputState  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:914
//   0x00E1F810  Asura_AnimationAttachment_ClientContainerInstance::GetContainerHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animationattachment.h:915
//   0x00E26670  Asura_Blueprint_ReadValue<int>  c:\sourcecode\asura_root\asura\independent\blueprint\asura_blueprint.h:291
//   0x00E264B0  Asura_Blueprint_ParameterEnumerator_FillCollectionVector<int>::Asura_Blueprint_ParameterEnumerator_FillCollectionVector<int>  c:\sourcecode\asura_root\asura\independent\blueprint\asura_blueprint.h:419
//   0x00E26520  Asura_Blueprint_ParameterEnumerator_FillCollectionVector<int>::~Asura_Blueprint_ParameterEnumerator_FillCollectionVector<int>  c:\sourcecode\asura_root\asura\independent\blueprint\asura_blueprint.h:421
//   0x00E26580  Asura_Blueprint_ParameterEnumerator_FillCollectionVector<int>::BeginEnumeration  c:\sourcecode\asura_root\asura\independent\blueprint\asura_blueprint.h:423
//   0x00E265C0  Asura_Blueprint_ParameterEnumerator_FillCollectionVector<int>::Enumerate  c:\sourcecode\asura_root\asura\independent\blueprint\asura_blueprint.h:425
//   0x00E266C0  Asura_Blueprint_ParameterEnumerator_FillCollectionVector<int>::EndEnumeration  c:\sourcecode\asura_root\asura\independent\blueprint\asura_blueprint.h:439
//   0x00E262F0  Asura_Blueprint::EnumerateParamsIntoCollection<int>  c:\sourcecode\asura_root\asura\independent\blueprint\asura_blueprint.h:697
//   0x00E28B60  Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:44
//   0x00E28C00  Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:49
//   0x00E27720  Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:54
//   0x00E256E0  Asura_Collection_MultiMap<unsigned int,unsigned int>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:126
//   0x00E25740  Asura_Collection_MultiMap<unsigned int,unsigned int>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:183
//   0x00E257A0  Asura_Collection_MultiMap<unsigned int,unsigned int>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:184
//   0x00E242E0  Asura_Collection_Map<unsigned int,unsigned int>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:263
//   0x00E24340  Asura_Collection_Map<unsigned int,unsigned int>::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:294
//   0x00E243A0  Asura_Collection_Map<unsigned int,unsigned int>::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:314
//   0x00E24410  Asura_Collection_Map<unsigned int,unsigned int>::Contains  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:317
//   0x00E24470  Asura_Collection_Map<unsigned int,unsigned int>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:320
//   0x00E244D0  Asura_Collection_Map<unsigned int,unsigned int>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:321
//   0x00E26A60  Asura_Collection_MultiMap<unsigned int,unsigned int>::Asura_Collection_MultiMap<unsigned int,unsigned int>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:356
//   0x00E26AD0  Asura_Collection_MultiMap<unsigned int,unsigned int>::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:422
//   0x00E26080  Asura_Collection_MultiMap<unsigned int,unsigned int>::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:457
//   0x00E260E0  Asura_Collection_MultiMap<unsigned int,unsigned int>::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:515
//   0x00E26190  Asura_Collection_MultiMap<unsigned int,unsigned int>::Contains  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:523
//   0x00E261F0  Asura_Collection_Map<unsigned int,unsigned int>::Asura_Collection_Map<unsigned int,unsigned int>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:535
//   0x00E26260  Asura_Collection_Map<unsigned int,unsigned int>::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_map.h:574
//   0x00E25BE0  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:85
//   0x00E25C40  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:153
//   0x00E25CA0  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:154
//   0x00E27570  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:167
//   0x00E275D0  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:168
//   0x00E26E90  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:170
//   0x00E26EF0  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:171
//   0x00E27290  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:189
//   0x00E27300  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:248
//   0x00E26B80  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:292
//   0x00E273E0  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:326
//   0x00E26C30  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:332
//   0x00E26CC0  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::Contains  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:338
//   0x00E25D00  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x00E25E00  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x00E25DC0  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x00E25E50  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x00E277A0  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x00E27E90  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetPointerToEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:238
//   0x00E27630  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x00E27670  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetPointerToEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:241
//   0x00E27840  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x00E25F00  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::~Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x00E25F60  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00E26770  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x00E27A10  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x00E27A80  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:429
//   0x00E270C0  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:435
//   0x00E27130  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:441
//   0x00E28C80  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::InsertIndexReturningData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:456
//   0x00E280B0  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::InsertIndexReturningIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:509
//   0x00E278C0  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:518
//   0x00E27960  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::EraseIndex  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:609
//   0x00E26FE0  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:625
//   0x00E26F50  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x00E267E0  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00E268D0  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x00E26970  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00E26A10  Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x00E285B0  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:239
//   0x00E28800  Asura_CollectionHelper_Algorithms::LowerBound<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:239
//   0x00E28E70  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:239
//   0x00E27C50  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:296
//   0x00E27DC0  Asura_CollectionHelper_Algorithms::LowerBound<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:296
//   0x00E28790  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:296
//   0x00E27470  Asura_CollectionHelper_Algorithms::BinarySearch<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:422
//   0x00E27CC0  Asura_CollectionHelper_Algorithms::BinarySearch<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:422
//   0x00E28380  Asura_CollectionHelper_Algorithms::Shift<Asura_Pair<unsigned int,unsigned int> *,Asura_Pair<unsigned int,unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:620
//   0x00E271A0  Asura_CollectionHelper_Allocation::AllocateArray<Asura_Pair<unsigned int,unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00E27210  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_Pair<unsigned int,unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00E27B50  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > > >::Create<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> >,Asura_Pair<unsigned int,unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00E27BD0  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > > >::Create<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > const ,Asura_Pair<unsigned int,unsigned int> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00E26450  Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int const >::Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:124
//   0x00E247F0  Asura_IteratorAdapter_KeyDataPair<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >,unsigned int const >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:141
//   0x00E289E0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::operator+  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:74
//   0x00E25800  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x00E25860  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x00E24850  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:98
//   0x00E27EE0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:155
//   0x00E27F40  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::operator-  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:161
//   0x00E28AA0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::operator+  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:167
//   0x00E276C0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x00E27FA0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x00E27FF0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x00E28050  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x00E282A0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x00E28130  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x00E26D70  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:241
//   0x00E27E30  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:249
//   0x00E28330  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::operator-  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:264
//   0x00E28E20  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x00E27AF0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Pair<unsigned int,unsigned int> > >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:330
//   0x00E26DD0  Asura_Pair<unsigned int,unsigned int>::Asura_Pair<unsigned int,unsigned int>  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00E26E30  Asura_Pair<unsigned int,unsigned int>::Asura_Pair<unsigned int,unsigned int>  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:52
//   0x00E24B60  Asura_Pair<unsigned int,unsigned int>::GetValue2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:87
//   0x00E277E0  Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:129
//   0x00E23820  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:91
//   0x00E23E70  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:91
//   0x00E23A10  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::~Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:113
//   0x00E23FF0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::~Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:113
//   0x00E24BA0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::AddObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:138
//   0x00E25140  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::AddObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:138
//   0x00E23A90  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::AddUniqueObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:173
//   0x00E24070  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::AddUniqueObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:173
//   0x00E23BD0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::FindObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:192
//   0x00E23C60  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::FindObjectByHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:204
//   0x00E241B0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::FindObjectByHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:204
//   0x00E23CF0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::FindObjectByHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:209
//   0x00E23D80  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::RemoveObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:218
//   0x00E24240  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::RemoveObject  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:218
//   0x00E24D30  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::Clear  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:246
//   0x00E252D0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::Clear  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:246
//   0x00E23E20  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:256
//   0x00E24E20  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::GetTableSize  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:260
//   0x00E253C0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::GetTableSize  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:260
//   0x00E258C0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::GetRowForHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:265
//   0x00E25A50  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::GetRowForHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:265
//   0x00E24E60  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::GetRow  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:271
//   0x00E25400  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::GetRow  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:271
//   0x00E25910  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::ClearRow  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:277
//   0x00E25AA0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::ClearRow  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:277
//   0x00E259C0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::FreeNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:295
//   0x00E25B50  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::FreeNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:295
//   0x00E24EC0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::RemoveNodeFromRow  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:308
//   0x00E25460  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::RemoveNodeFromRow  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:308
//   0x00E24FF0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::FindNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:333
//   0x00E25590  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::FindNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:333
//   0x00E250A0  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::FindNodeByHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:351
//   0x00E25640  Asura_HashTable<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::FindNodeByHashID  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:351
//   0x00E24530  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:400
//   0x00E248A0  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:400
//   0x00E24600  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:414
//   0x00E24970  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:414
//   0x00E24640  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::DeleteCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:425
//   0x00E249B0  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::DeleteCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:425
//   0x00E246D0  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:438
//   0x00E24A40  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:438
//   0x00E247A0  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:459
//   0x00E24B10  Asura_HashTable_It<Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_hashtable.h:459
//   0x00E1F2C0  Asura_Random::GetSeededIntU  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:561
//   0x00E1F9D0  Asura_Container_PosOrient::Asura_Container_PosOrient  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:69
//   0x00E1F950  Asura_Container_PosOrientVel::Asura_Container_PosOrientVel  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:86
//   0x00E1F230  Asura_Container_InputState::SetOff  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:265
//   0x00E1FCD0  Asura_Container_InputState::GetNumInputs  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:276
//   0x00E1E470  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::Update  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_physicalobject_attachmentmanager.h:66
//   0x00E1E4B0  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::ChangeState  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_physicalobject_attachmentmanager.h:69
//   0x00E1E4F0  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SpawnEntity  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_physicalobject_attachmentmanager.h:70
//   0x00E1E530  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::SetPhysicsEnabled  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_physicalobject_attachmentmanager.h:82
//   0x00E23020  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::IsEmpty  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_physicalobject_attachmentmanager.h:164
//   0x00E20E80  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::GetHashID  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_physicalobject_attachmentmanager.h:165
//   0x00E21670  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::GetAttachments  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_physicalobject_attachmentmanager.h:168
//   0x00E21900  Asura_Msg_Attachment::GetAttachID  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\attachmentsystem\asura_msg_attachment.h:72
//   0x00E21940  Asura_Msg_Attachment_Container_ChangeState::GetStateID  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\attachmentsystem\asura_msg_attachment_container_changestate.h:71
//   0x00E21980  Asura_Msg_Attachment_Create::GetMarkerID  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\attachmentsystem\asura_msg_attachment_create.h:71
//   0x00E219C0  Asura_Msg_Attachment_Create::GetBlueprintID  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\attachmentsystem\asura_msg_attachment_create.h:74
//   0x00E25E90  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00E263E0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00E239A0  Asura_Maths::GetCeilLog2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:131
//   0x00E1F8B0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018C1BB0  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00E1E570  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment::`scalar deleting destructor'  (no line entries)
//   0x00E1F320  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::`scalar deleting destructor'  (no line entries)
//   0x00E1F390  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Container::~Asura_PhysicalObject_Attachment_Container  (no line entries)
//   0x00E20030  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_Skin::`scalar deleting destructor'  (no line entries)
//   0x00E20400  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::`scalar deleting destructor'  (no line entries)
//   0x00E20470  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_Attachment_SkinElement::~Asura_PhysicalObject_Attachment_SkinElement  (no line entries)
//   0x00E21360  Asura_PhysicalObject_AttachmentManager::`scalar deleting destructor'  (no line entries)
//   0x00E21460  Asura_Collection_Map<unsigned int,unsigned int>::~Asura_Collection_Map<unsigned int,unsigned int>  (no line entries)
//   0x00E214C0  Asura_Collection_MultiMap<unsigned int,unsigned int>::~Asura_Collection_MultiMap<unsigned int,unsigned int>  (no line entries)
//   0x00E21520  Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::~Asura_Collection_SortedVector<unsigned int,Asura_Pair<unsigned int,unsigned int>,Asura_Map_CompareKey<Asura_Pair<unsigned int,unsigned int>,unsigned int,Asura_Pair_ReadFirst<Asura_Pair<unsigned int,unsigned int>,unsigned int>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  (no line entries)
//   0x00E22410  Asura_PhysicalObject_AttachmentManager_BlueprintEnumerator_Group::`scalar deleting destructor'  (no line entries)
//   0x00E22EC0  Asura_PhysicalObject_AttachmentManager::Asura_PhysicalObject_AttachmentGroup::`scalar deleting destructor'  (no line entries)
//   0x00E26700  Asura_Blueprint_ParameterEnumerator_FillCollectionVector<int>::`scalar deleting destructor'  (no line entries)
