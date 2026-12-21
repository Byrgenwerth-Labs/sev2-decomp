#include "Entity/PhysicalObject/Asura_ClientEntity_PickupObject.h"
#include "Entity/PhysicalObject/Asura_Entity_Pickup_Messages.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Container/Asura_ContainerWrapper.h"
#include "Core/Asura_DynamicBVH.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "Entity/Asura_Entity.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Guid.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Core/Asura_Maths.h"














// data: 0x01BA309C
Asura_Hashed_List<Asura_ClientEntity_PickupObject> Asura_ClientEntity_PickupObject::s_xList(4, false);

// data: 0x01BA30B0
Asura_DynamicBVH<Asura_ClientEntity_PickupObject> Asura_ClientEntity_PickupObject::s_xBVHTree;

// data: 0x01A2DA18
bool Asura_ClientEntity_PickupObject::s_bListHasChanged = true;



// match: 0x00E1A420
// Asura_ClientEntity_PickupObject::Asura_ClientEntity_PickupObject
Asura_ClientEntity_PickupObject::Asura_ClientEntity_PickupObject(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_ClientEntity_PhysicalObject(usClassification), m_uContainerHash(0u), m_uActivePFXHandle(0u), m_uPickupFlags(0u)
{
    SetBlueprintTypeHashID(0xDD8C4577);

    s_xList.AddToList(this, true);

    m_xContainer.SetParent(this);
    s_bListHasChanged = true;
}
// match: 0x00E1A800
Asura_ClientEntity_PickupObject::~Asura_ClientEntity_PickupObject()
{
    Asura_PFX_System::StopEffect(m_uActivePFXHandle, false);
    m_uActivePFXHandle = 0u;

    s_xList.RemoveFromList(this);
    s_bListHasChanged = true;
    Asura_Entity_Client::RemoveFromUpdateableClientList(this);
}
// match: 0x00E1A960
void Asura_ClientEntity_PickupObject::ProcessClientUpdate(const Asura_UpdateMsgData_PickupObject *pxData)
{
    const bool bWasHidden = IsHidden();

    m_uPickupFlags = pxData->GetPickupFlags();

    if (!m_xContainer.HasBeenCreated())
    {
        SetInvisibleFlag(IsHidden());
    }

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL)
    {
        const bool bIsHidden = IsHidden();
        if (bIsHidden && !bWasHidden)
        {

            Asura_PFX_System::StopEffect(m_uActivePFXHandle, false);
            m_uActivePFXHandle = 0u;

            CreatePFXEffect(0x62358047);
        }
        if (bWasHidden && !bIsHidden)
        {

            m_uActivePFXHandle = CreatePFXEffect(0xD180E532);
            CreatePFXEffect(0x485710BD);
        }
    }
}
// match: 0x00E1AB50
void Asura_ClientEntity_PickupObject::ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime)
{
    xStream >> m_uPickupFlags;
}
// match: 0x00E1ABB0
// Asura_ClientEntity_PickupObject::InitialiseFromBlueprint
void Asura_ClientEntity_PickupObject::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Asura_Entity::InitialiseFromBlueprint(xBlueprint);

    m_uContainerHash = xBlueprint.GetParameterAsHash(0xE7814C81, 0u);
}
// match: 0x00E1AC30
void Asura_ClientEntity_PickupObject::PostCreateInitialise()
{
    const Asura_Blueprint *pxBlueprint = GetBlueprint();

    if (pxBlueprint != NULL)
    {
        unsigned int uAttachBPType = pxBlueprint->GetParameterAsHash(0xB14A15CF, 0u);

        if (uAttachBPType != 0u)
        {
            if (GetAttachmentManager() == NULL)
            {
                CreateAttachmentManager();
            }
            if (GetAttachmentManager() != NULL)
            {
                Asura_Collection_Vector<unsigned int> xAttachments(static_cast<Asura_CollectionHelper_Allocation *>(NULL)); // RULE-EXCEPTION: R19, the bank header defaults both Vector constructors, so NULL is ambiguous; the original called the (Allocation *) overload
                unsigned int uCount = pxBlueprint->EnumerateParamsIntoCollection<unsigned int>(0x8AF75923, 2u, xAttachments);
                for (unsigned int u = 0u; u < uCount; ++u)
                {
                    if (ShouldUseAttachment(u))
                    {
                        const Asura_Blueprint *pxAttachBP = Asura_Blueprint_System::GetBlueprintByHashID(uAttachBPType, xAttachments[u]);
                        GetAttachmentManager()->AddAttachment(pxAttachBP, 0u, 0u, 0u);
                    }
                }
            }
        }
    }

    if (IsEntityActive() && !IsHidden())
    {
        m_uActivePFXHandle = CreatePFXEffect(0xD180E532);
    }
}
// match: 0x00E1AF20
void Asura_ClientEntity_PickupObject::InitContainer()
{
    m_xContainer.SetDisableWhenLinkedToParentEntity(true);
    m_xContainer.Destroy();
    m_xContainer.CreateAndLinkToBone(m_uContainerHash, Asura_Container_InputState::On(), -1, true);

    ChangeToShownState();

    if (m_xContainer.HasBeenCreated() && !IsUpdateable())
    {
        Asura_Entity_Client::AddToUpdateableClientList(this);
    }
}
// match: 0x00E1B0D0
void Asura_ClientEntity_PickupObject::GetShownState(Asura_Container_InputState &xState)
{
    xState = Asura_Container_InputState::On();
}
// match: 0x00E1B130
void Asura_ClientEntity_PickupObject::Update()
{
    if (m_xContainer.HasBeenCreated())
    {
        if (IsHidden())
        {
            ChangeToHiddenState();
        }
        else
        {
            ChangeToShownState();
        }
        m_xContainer.Update();
    }
}
// match: 0x00E1B200
void Asura_ClientEntity_PickupObject::ChangeToHiddenState()
{
    Asura_Container_InputState xHiddenState;
    xHiddenState.SetSingleInputState(0xB76E9DAA);
    m_xContainer.ChangeState(xHiddenState);
}
// match: 0x00E1B3C0
void Asura_ClientEntity_PickupObject::ChangeToShownState()
{
    m_xContainer.ChangeState(Asura_Container_InputState::On());
}
// match: 0x00E1B420
bool Asura_ClientEntity_PickupObject::IsHidden() const
{
    return (m_uPickupFlags & 1) != 0;
}
// match: 0x00E1B470
bool Asura_ClientEntity_PickupObject::IsDropped() const
{
    return (m_uPickupFlags & 2) != 0;
}
// match: 0x00E1B4C0
bool Asura_ClientEntity_PickupObject::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}
// match: 0x00E1B500
void Asura_ClientEntity_PickupObject::RenderShadow()
{
    if (m_xContainer.HasBeenCreated())
    {
        m_xContainer.RegisterShadow(false, false);
    }
    else
    {
        Asura_ClientEntity_PhysicalObject::RenderShadow();
    }
}

// match: 0x00E1B6B0
// PickupClientEntityBVH_Iterator::PickupClientEntityBVH_Iterator
PickupClientEntityBVH_Iterator::PickupClientEntityBVH_Iterator(const Asura_Hashed_List<Asura_ClientEntity_PickupObject> *pxList)
    : Asura_Hashed_List_It<Asura_ClientEntity_PickupObject>(pxList, true)


{
}
// match: 0x00E1D660
void PickupClientEntityBVH_Iterator::Next()
{
    do
    {
        Asura_Hashed_List_It<Asura_ClientEntity_PickupObject>::Next();
    }
    while (!Done() && GetCurrent()->IsDestroyed());
}




// match: 0x00E1D700
void PickupClientEntityBVH_BBRetrievalWrapper::GetAABB(Asura_ClientEntity_PickupObject &xEntity, Asura_Bounding_Box &xAABB)
{
    xEntity.GetLineOfSightAABB(xAABB);
}
// match: 0x00E1B590
// Asura_ClientEntity_PickupObject::GetPickupObjectBVH
const Asura_DynamicBVH<Asura_ClientEntity_PickupObject> &Asura_ClientEntity_PickupObject::GetPickupObjectBVH()
{


    if (s_bListHasChanged)
    {
        s_xBVHTree.Reset();
        s_bListHasChanged = false;
    }


    PickupClientEntityBVH_Iterator xIt(GetList());
    s_xBVHTree.CreateOrRefit<PickupClientEntityBVH_BBRetrievalWrapper, PickupClientEntityBVH_Iterator>(xIt);

    return s_xBVHTree;
}
// match: 0x00E1B760
void Asura_ClientEntity_PickupObject::Reset()
{
    s_xBVHTree.Reset();
}
// match: 0x00E1B7B0
unsigned int Asura_ClientEntity_PickupObject::CreatePFXEffect(const unsigned int uTemplateHash)
{
    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    const unsigned int uPFXTemplate = pxBlueprint != NULL ? pxBlueprint->GetParameterAsHash(uTemplateHash, 0u) : 0u;
    if (uPFXTemplate != 0u)
    {
        Asura_Vector_3 xUp(0.0f, -1.0f, 0.0f);
        return Asura_PFX_Effect::Create(GetCurrentPosition(), xUp, uPFXTemplate, NULL, 15, ASURA_GUID_UNREGISTERED, NULL);
    }
    return 0u;
}
