#include "Entity/Asura_Entity.h"

#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_String.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_PeriodicClientUpdateList.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/StaticMessages/Expression/Asura_Message_Expression.h"
#include "LoadAndSave/Asura_LoadAndSave.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"






























// match: 0x00D6D2A0
// Asura_Entity::Asura_Entity
Asura_Entity::Asura_Entity(unsigned short usClassification, unsigned int uGuid)
    : m_xStatus(true, false)
    , m_xTemplateStatus(true, false)
{
    m_bReadyToBeDestroyed = 0;
    m_bStatusInitialised = 0;
    m_bHasBeenShutdown = 0;
    m_bCanBeFrozen = 1;

    ASURA_ASSERT(usClassification != AsuraEntityClass_NotSet, "Asura_Entity::Asura_Entity - classification not set");
    m_usClassification = usClassification;
    m_uGuid = uGuid;

    m_uBlueprintHashID = 0u;
    m_uBlueprintTypeHashID = 0u;
}










// match: 0x00D6D920
// Asura_Entity::~Asura_Entity
Asura_Entity::~Asura_Entity()
{











    ASURA_ASSERTF(m_bHasBeenShutdown, "Asura_Entity::~Asura_Entity - entity %u has not been shutdown before destruction", GetGuid());
    Asura_Entity_System::RemoveFromDestroyList(this);
}

// match: 0x00D6DA10
// Asura_Entity::SetAsDestroyed
void Asura_Entity::SetAsDestroyed()
{
    if (!m_bReadyToBeDestroyed) {
        m_bReadyToBeDestroyed = 1;
        Asura_Entity_System::AddToDestroyList(this);
    }
}
// match: 0x00D6DA90
// Asura_Entity::PreDestructionShutdown
void Asura_Entity::PreDestructionShutdown()
{
    ASURA_ASSERTF(!m_bHasBeenShutdown, "Asura_Entity::PreDestructionShutdown - entity %u is being shutdown twice", GetGuid());
    m_bHasBeenShutdown = 1;
}
// match: 0x00D6DB80
void Asura_Entity::Send(Asura_Message *pxMessage, unsigned int uTo) const
{
    ASURA_ASSERT(m_uGuid != ASURA_GUID_UNREGISTERED, "Unregistered entity!");
    if (uTo == ASURA_GUID_UNREGISTERED) {
        uTo = GetGuid();
    }
    if (!pxMessage->GetEntityClassification()) {
        pxMessage->SetEntityClassification(GetClassification());
    }
    pxMessage->SetToGuid(uTo);
    pxMessage->SetFromGuid(GetGuid());
    Asura_Network::Send(pxMessage, true, true);
}







// match: 0x00D6DCF0
// Asura_Entity::SetEntityActive
void Asura_Entity::SetEntityActive(bool bActive)
{
    const Asura_Entity::Status xOldCombinedStatus(m_xStatus, m_xTemplateStatus);
    m_xStatus.SetActive(bActive);
    const Asura_Entity::Status xNewCombinedStatus(m_xStatus, m_xTemplateStatus);
    if (m_bStatusInitialised) {
        if (xOldCombinedStatus != xNewCombinedStatus) {
            OnStatusChanged(xOldCombinedStatus, xNewCombinedStatus);
        }
    } else {
        OnStatusInitialsed(xNewCombinedStatus);
        m_bStatusInitialised = 1;
    }
}








// match: 0x00D6E100
// Asura_Entity::SetTemplateInstanceActive
void Asura_Entity::SetTemplateInstanceActive(bool bActive)
{
    const Asura_Entity::Status xOldCombinedStatus(m_xStatus, m_xTemplateStatus);
    m_xTemplateStatus.SetActive(bActive);
    if (m_bStatusInitialised) {
        const Asura_Entity::Status xNewCombinedStatus(m_xStatus, m_xTemplateStatus);
        if (xOldCombinedStatus != xNewCombinedStatus) {
            OnStatusChanged(xOldCombinedStatus, xNewCombinedStatus);
        }
    }
}










// match: 0x00D6E290
// Asura_Entity::SetEntityFrozen
void Asura_Entity::SetEntityFrozen(bool bFrozen)
{
    if (m_bCanBeFrozen || !bFrozen) {
        const Asura_Entity::Status xOldCombinedStatus(m_xStatus, m_xTemplateStatus);
        m_xStatus.SetFrozen(bFrozen);
        const Asura_Entity::Status xNewCombinedStatus(m_xStatus, m_xTemplateStatus);
        if (m_bStatusInitialised) {
            if (xOldCombinedStatus != xNewCombinedStatus) {
                OnStatusChanged(xOldCombinedStatus, xNewCombinedStatus);
            }
        } else {
            OnStatusInitialsed(xNewCombinedStatus);
            m_bStatusInitialised = 1;
        }
    }
}









// match: 0x00D6E470
// Asura_Entity::SetTemplateInstanceFrozen
void Asura_Entity::SetTemplateInstanceFrozen(bool bFrozen)
{
    if (m_bCanBeFrozen || !bFrozen) {
        const Asura_Entity::Status xOldCombinedStatus(m_xStatus, m_xTemplateStatus);
        m_xTemplateStatus.SetFrozen(bFrozen);
        if (m_bStatusInitialised) {
            const Asura_Entity::Status xNewCombinedStatus(m_xStatus, m_xTemplateStatus);
            if (xOldCombinedStatus != xNewCombinedStatus) {
                OnStatusChanged(xOldCombinedStatus, xNewCombinedStatus);
            }
        }
    }
}











// match: 0x00D6E620
// Asura_Entity::OnStatusInitialsed
void Asura_Entity::OnStatusInitialsed(Asura_Entity::Status xNewStatus)
{
    const bool bBecomingActive = (xNewStatus.GetState() == Asura_Entity::Status::ACTIVE);
    if (bBecomingActive) {
        OnEntityActivate();
    } else {
        OnEntityDeactivate();
    }
}




// match: 0x00D6E6C0
// Asura_Entity::OnStatusChanged
void Asura_Entity::OnStatusChanged(Asura_Entity::Status xOldStatus, Asura_Entity::Status xNewStatus)
{
    const bool bBecomingActive = (xOldStatus.GetState() != Asura_Entity::Status::ACTIVE) && (xNewStatus.GetState() == Asura_Entity::Status::ACTIVE);
    const bool bBecomingInactive = (xOldStatus.GetState() == Asura_Entity::Status::ACTIVE) && (xNewStatus.GetState() != Asura_Entity::Status::ACTIVE);
    if (bBecomingActive) {
        OnEntityActivate();
        OnEntityActivateMessage();
    } else if (bBecomingInactive) {
        OnEntityDeactivateMessage();
        OnEntityDeactivate();
    }
}





// match: 0x00D6E810
// Asura_Entity::GetProperty
bool Asura_Entity::GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {
    case 0xC49CE204:
        {
            Asura_Guid_Wrapper xGuidWrapper(GetGuid());
            xOutputValue = xGuidWrapper;
            return true;
        }
    case 0xCE76A1A1:
        {
            int iClassification = GetClassification();
            xOutputValue = iClassification;
            return true;
        }
    case 0x081975DD:
        {
            Asura_Blueprint_Reference xBPRef(m_uBlueprintTypeHashID, m_uBlueprintHashID);
            xOutputValue = xBPRef;
            return true;
        }
    case 0x139F0FAB:
        {
            Asura_Blueprint_Param_Reference xBPParamRef;
            xBPParamRef.Reset();
            if (!xAdditionalData.CopyTo(xBPParamRef) || !xBPParamRef.IsSet()) {
                return false;
            }
            Asura_Value xBPValue;
            bool bGotValue = false;
            if (xBPParamRef.m_uBPTypeHashID == m_uBlueprintTypeHashID) {
                const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(m_uBlueprintTypeHashID, m_uBlueprintHashID);
                bGotValue = (pxBlueprint != NULL) ? pxBlueprint->GetParameterValueByHashID(xBPParamRef.m_uBPParamHashID, xBPValue) : false;
            }
            if (!bGotValue) {
                const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xBPParamRef.m_uBPTypeHashID, xBPParamRef.m_uBPHashID);
                bGotValue = (pxBlueprint != NULL) ? pxBlueprint->GetParameterValueByHashID(xBPParamRef.m_uBPParamHashID, xBPValue) : false;
            }
            return bGotValue && xBPValue.ConvertToAnyType(xOutputValue);
        }
    case 0xB346D520:
        xOutputValue = IsEntityActive();
        return true;
    case 0xBCA068BA:
        xOutputValue = IsEntityFrozen();
        return true;
    default:
        return false;
    }
}




























// match: 0x00D6ED00
// Asura_Entity::SetProperty
bool Asura_Entity::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &)
{
    switch (uProperty) {
    case 0x081975DD:
        {
            Asura_Blueprint_Reference xRef(xASURA_BP_REF_UNSET);
            if (xValueToSet.CopyTo(xRef)) {
                m_uBlueprintTypeHashID = xRef.m_uBPTypeHashID;
                m_uBlueprintHashID = xRef.m_uBPHashID;
                return true;
            } else {
                return false;
            }
        }
    case 0xB346D520:
        {
            bool bActive = false;
            if (xValueToSet.CopyTo(bActive)) {
                SetEntityActive(bActive);
                return true;
            } else {
                return false;
            }
        }
    case 0xBCA068BA:
        {
            bool bFrozen = false;
            if (xValueToSet.CopyTo(bFrozen)) {
                SetEntityFrozen(bFrozen);
                return true;
            } else {
                return false;
            }
        }
    default:
        return false;
    }
}















// match: 0x00D6EEB0
// Asura_Entity::DoRenderDebugInfo
void Asura_Entity::DoRenderDebugInfo()
{
    Asura_Classified_List_It<Asura_Entity_Client> xClientIt(Asura_Entity_Client::GetList(), true);
    while (!xClientIt.Done()) {
        Asura_Entity_Client *pxEntity = xClientIt.GetCurrent();
        xClientIt.Next();
        if (pxEntity != NULL && !pxEntity->IsDestroyed()) {
            pxEntity->RenderDebugInfo();
        }
    }

    Asura_Classified_List_It<Asura_Entity_Server> xServerIt(Asura_Entity_Server::GetList(), true);
    while (!xServerIt.Done()) {
        Asura_Entity_Server *pxEntity = xServerIt.GetCurrent();
        xServerIt.Next();
        if (pxEntity != NULL && !pxEntity->IsDestroyed()) {
            pxEntity->RenderDebugInfo();
        }
    }
}










// match: 0x00D6F0C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Entity::EnumerateProperties
void Asura_Entity::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_Guid_Wrapper xGuidWrapper(GetGuid());
    xEnumerator.Enumerate(0xC49CE204, xGuidWrapper, 3u, 1u, "Guid", "The unique ID for this object.");
    xEnumerator.Enumerate(0xCE76A1A1, 0, 3u, 1u, "Classification", "The type of this object.");
    Asura_Blueprint_Reference xBPRef(m_uBlueprintTypeHashID, m_uBlueprintHashID);
    xEnumerator.Enumerate(0x081975DD, xBPRef, 3u, 3u, "Blueprint", "The blueprint this object has been set to use.");
    xEnumerator.Enumerate(0x139F0FAB, Asura_Any_Type::s_xEmpty, 3u, 1u, "Blueprint Parameter Value", "The value of a blueprint parameter for this entity.");
    xEnumerator.Enumerate(0xB346D520, IsEntityActive(), 3u, 3u, "Is Active", "Whether this object is active or not.");
    xEnumerator.Enumerate(0xBCA068BA, IsEntityFrozen(), 3u, 3u, "Is Frozen", "Whether this object is frozen or not.");
}





















// match: 0x00D6F590
// Asura_Entity::HandleMessage

bool Asura_Entity::HandleMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "");
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_DESTRUCT: {
            SetAsDestroyed();
            return true;
        }
        case ASURA_MSG_ACTIVATE: {
            SetEntityActive(true);
            return true;
        }
        case ASURA_MSG_DEACTIVATE: {
            SetEntityActive(false);
            return true;
        }
        case ASURA_MSG_FREEZE: {
            SetEntityFrozen(true);
            return true;
        }
        case ASURA_MSG_UNFREEZE: {
            SetEntityFrozen(false);
            return true;
        }
        default: {
            break;
        }
        }
    }

    char acGuidFrom[32];
    char acGuidTo[32];
    const char *szGuidTo = NULL;
    const char *szGuidFrom = NULL;
    const char *szMsgID = NULL;
    Asura_Network::GetMsgIDDesc(pxMessage->GetMsgID(), &szMsgID);
    Asura_Network::GetGuidDesc(pxMessage->GetToGuid(), &szGuidTo);
    Asura_Network::GetGuidDesc(pxMessage->GetFromGuid(), &szGuidFrom);
    if (szGuidFrom == NULL) {
        Asura_PrintfToBfr(acGuidFrom, "%u", 32u, true, pxMessage->GetFromGuid());
        szGuidFrom = acGuidFrom;
    }
    if (szGuidTo == NULL) {
        Asura_PrintfToBfr(acGuidTo, "%u", 32u, true, pxMessage->GetToGuid());
        szGuidTo = acGuidTo;
    }












    ASURA_ASSERTF(false, "Unhandled message (To: %s From: %s ID:%s)", szGuidTo, szGuidFrom, szMsgID);
    return false;
}






// match: 0x00D6FA80
// Asura_Entity::Update
void Asura_Entity::Update()
{
}
// match: 0x00D6FAC0
// Asura_Entity::InitFromBlueprint
void Asura_Entity::InitFromBlueprint()
{
    Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL) {
        InitialiseFromBlueprint(*pxBlueprint);
    }
}
// match: 0x00D6FB40
// Asura_Entity::GetBlueprint
Asura_Blueprint *Asura_Entity::GetBlueprint() const
{
    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(m_uBlueprintTypeHashID, m_uBlueprintHashID);




    ASURA_ASSERTF(m_uBlueprintHashID == ASURA_HASH_ID_UNSET || m_uBlueprintTypeHashID == ASURA_HASH_ID_UNSET || pxBlueprint, "Asura_Entity::GetBlueprint - Entity %d couldn't find blueprint 0x%0X in type 0x%0X", GetGuid(), m_uBlueprintHashID, m_uBlueprintTypeHashID);
    return pxBlueprint;
}





























































// match: 0x00D6FC50
// Asura_Entity::GetPeriodicClientUpdateList
Asura_Entity_PeriodicClientUpdateList *Asura_Entity::GetPeriodicClientUpdateList() const
{
    return Asura_Entity_System::GetPeriodicClientUpdateList();
}
// match: 0x00D6FCE0
// Asura_Entity::GetConstantClientUpdateList
Asura_Hashed_List<Asura_Entity_Server> *Asura_Entity::GetConstantClientUpdateList() const
{
    return Asura_Entity_System::GetConstantClientUpdateList();
}

// data: 0x01BA0ED8
Asura_Classified_List<Asura_Entity_Server> Asura_Entity_Server::s_xList(10);
// data: 0x01BA0F0C
Asura_Classified_List<Asura_Entity_Server> Asura_Entity_Server::s_xUpdateableList(8);
// data: 0x01BA0F40
Asura_Chunk_Memory_Stream Asura_Entity_Server::s_xClientCreateStream(2048, false);







// match: 0x00D6FD70
// Asura_Entity_Server::Asura_Entity_Server
Asura_Entity_Server::Asura_Entity_Server(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , m_iNumberOfEvents(0)
    , m_pxEvents(NULL)
    , m_uProxyTriggerGuid(ASURA_GUID_UNREGISTERED)
    , m_bShouldAddToUpdateListWhenActivated(0)
    , m_bShouldAddToClientUpdateListWhenActivated(0)
    , m_bAlwaysUpdateClient(0)
    , m_bIsInServerUpdateableList(0)
    , m_bSentBaseEventMessage(0)
{
    if (uGuid == ASURA_GUID_UNREGISTERED) {
        Asura_Entity_System::RegisterServerEntity(this, false);
    }

    AddToList();
    GetPeriodicClientUpdateList()->AddToList(this);
    AddToUpdateableList();
}
// match: 0x00D70060
// Asura_Entity_Server::~Asura_Entity_Server
Asura_Entity_Server::~Asura_Entity_Server()
{
    Asura_NetMsg_System::EntityDestroyed(GetGuid());

    if (!GetPeriodicClientUpdateList()->RemoveFromList(this)) {
        GetConstantClientUpdateList()->RemoveFromListIfPresent(this);
    }

    if (m_pxEvents != NULL) delete[] m_pxEvents;


    RemoveFromUpdateableList();
    RemoveFromList();

    Asura_Entity_System::RemoveFromServerDebugRenderList(*this);
}



// match: 0x00D70160
// Asura_Entity_Server::HandleMessage
bool Asura_Entity_Server::HandleMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "");
    if (pxMessage != NULL) {
        switch (pxMessage->GetMsgID()) {
        case ASURA_MSG_DESTRUCT: {
            SetThisAndClientsAsDestroyed();
            return true;
        }
        case 156: {
            if (GetHasCreateMessage()) {
                MakeCreateMessage(pxMessage->GetFromGuid(), GetClientUpdateMode() < 0);
                return true;
            }
            break;
        }
        case 150:
            {
                const unsigned int uExpressionChunkSize = Asura_Message_Expression::GetExpressionChunkDataSize(pxMessage);
                if (uExpressionChunkSize > 0u) {
                    Asura_Chunk_Memory_Stream xMemoryStream(uExpressionChunkSize, Asura_Message_Expression::GetExpressionChunkDataPtr(pxMessage));
                    Asura_Any_Expression xExpression;
                    if (xExpression.ReadFromChunkStream(xMemoryStream)) {
                        Asura_Any_Expression::Context xContext;
                        xContext.m_uOwnerGuid = GetGuid();
                        Asura_Any_Type xBBDFetcher;
                        if (GetProperty(0x4D04EFF1, xBBDFetcher, Asura_Any_Type::s_xEmpty)) {
                            xBBDFetcher.CopyTo(xContext.m_xBlackboardFetcher);
                        }

                        Asura_Any_Type xDummyResult;
                        bool bEvaluatedOk = xExpression.Evaluate(xDummyResult, xContext);

























                        ASURA_ASSERTF(bEvaluatedOk, "HandleMessage - entity %u failed to evaluated expression in message from %u", GetGuid(), pxMessage->GetFromGuid());
                    }
                }
                return true;
            }
        default: {
            break;
        }
        }
    }
    return Asura_Entity::HandleMessage(pxMessage);
}


// match: 0x00D706C0
// Asura_Entity_Server::PostLoadInitialise
void Asura_Entity_Server::PostLoadInitialise()
{
    Asura_Entity::PostLoadInitialise();
    SetEntityActive(GetEntityActiveIgnoringTemplate());
}
// match: 0x00D707E0
void Asura_Entity_Server::SetAlwaysUpdateClient(bool bEnable)
{



    ASURA_ASSERT(!GetConstantClientUpdateList()->FindEntity(GetGuid()), "");
    GetPeriodicClientUpdateList()->SetAlwaysUpdate(this, bEnable);
}
// match: 0x00D708C0
// Asura_Entity_Server::SetNeverUpdateClient
void Asura_Entity_Server::SetNeverUpdateClient()
{



    ASURA_ASSERT(!GetConstantClientUpdateList()->FindEntity(GetGuid()), "");
    GetPeriodicClientUpdateList()->RemoveFromList(this);
}
// match: 0x00D709A0
// Asura_Entity_Server::RequestClientUpdate
void Asura_Entity_Server::RequestClientUpdate()
{



    ASURA_ASSERT(!GetConstantClientUpdateList()->FindEntity(GetGuid()), "");
    GetPeriodicClientUpdateList()->UpdateNeeded(this);
}
// match: 0x00D70A80
// Asura_Entity_Server::IsInClientUpdateLists
bool Asura_Entity_Server::IsInClientUpdateLists() const
{
    return GetConstantClientUpdateList()->FindEntity(GetGuid(), true) != NULL || GetPeriodicClientUpdateList()->IsInList(GetGuid());
}
// match: 0x00D70BA0
int Asura_Entity_Server::GetClientUpdateMode() const
{
    return GetPeriodicClientUpdateList()->GetUpdateMode(GetGuid());
}
// match: 0x00D70C10
void Asura_Entity_Server::SetUpdateClientEveryFrame(bool bEnable)
{
    Asura_Entity_PeriodicClientUpdateList *const pxPeriodicList = GetPeriodicClientUpdateList();
    Asura_Hashed_List<Asura_Entity_Server> *const pxConstantList = GetConstantClientUpdateList();


    ASURA_ASSERT(!(pxPeriodicList->IsInList(GetGuid()) && pxConstantList->FindEntity(GetGuid())), "");
    if (bEnable) {
        if (!pxConstantList->FindEntity(GetGuid(), true)) {
            pxPeriodicList->RemoveFromList(this);
            pxConstantList->AddToList(this, true);
        }
    } else {
        if (!pxPeriodicList->IsInList(GetGuid())) {
            pxConstantList->RemoveFromList(this);
            SetAlwaysUpdateClient(true);
        }
    }
}











// match: 0x00D70D90
// Asura_Entity_Server::SetNeverUpdates
void Asura_Entity_Server::SetNeverUpdates(bool bNeverUpdates)
{
    if (bNeverUpdates) {
        RemoveFromUpdateableList();
    } else {
        AddToUpdateableList();
    }
}


// match: 0x00D70E00
// Asura_Entity_Server::SetThisAndClientsAsDestroyed
void Asura_Entity_Server::SetThisAndClientsAsDestroyed()
{
    SetAsDestroyed();
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_DESTRUCT, 0u, 0, NULL);
    if (pxMessage != NULL) {
        pxMessage->UseGuaranteedDelivery();
        Send(pxMessage, 2u);
    }
}
// match: 0x00D70EF0
// Asura_Entity_Server::AddToList
void Asura_Entity_Server::AddToList()
{
    Asura_Entity_Server::s_xList.AddToList(this, false);
}
// match: 0x00D70F50
// Asura_Entity_Server::RemoveFromList
void Asura_Entity_Server::RemoveFromList()
{
    Asura_Entity_Server::s_xList.RemoveFromList(this);
}
// match: 0x00D70FB0
// Asura_Entity_Server::AddToUpdateableList
void Asura_Entity_Server::AddToUpdateableList()
{
    if (!m_bIsInServerUpdateableList) {
        Asura_Entity_Server::s_xUpdateableList.AddToList(this, false);
        m_bIsInServerUpdateableList = 1;
    }
}
// match: 0x00D71030
// Asura_Entity_Server::RemoveFromUpdateableList
void Asura_Entity_Server::RemoveFromUpdateableList()
{
    if (m_bIsInServerUpdateableList) {
        Asura_Entity_Server::s_xUpdateableList.RemoveFromList(this);
        m_bIsInServerUpdateableList = 0;
    }
}



// match: 0x00D710B0
// Asura_Entity_Server::MakeClientUpdateMessage
void Asura_Entity_Server::MakeClientUpdateMessage()
{

    ASURA_ASSERT(false, "shouldn't get here");
}
// match: 0x00D71160
// Asura_Entity_Server::SkipDataInChunkStream
void Asura_Entity_Server::SkipDataInChunkStream(Asura_Chunk_Stream &xStream, Asura_Entity_Server::SkippedServerData *pxSkippedServerData)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    xReadHelper.ReadAndCheckVersion(CURRENT_CHUNK_VERSION, ~0u);
    int iVersion = xReadHelper.GetVersion();

    unsigned int uBlueprintHashID = 0u;
    unsigned int uBlueprintTypeHashID = 0u;
    Asura_Entity::Status xStatus(true, false);
    Asura_Entity::Status xTemplateStatus(true, false);
    bool bCanBeFrozen = true;



    if (iVersion & 0)
    {
        Asura_Entity::SkipDataInChunkStream(xStream);
    }
    iVersion &= ~0;

    if (iVersion >= 5)
    {

        xReadHelper.Read(1u, uBlueprintHashID);
        xReadHelper.Read(1u, uBlueprintTypeHashID);


        xReadHelper.Read(5u, xStatus);
        xReadHelper.Read(5u, xTemplateStatus);

        xReadHelper.Read(6u, bCanBeFrozen);


        int iNumberOfEvents;
        xReadHelper.Read(0u, iNumberOfEvents);
        if (pxSkippedServerData != NULL && pxSkippedServerData->m_bReadEvents)
        {

            pxSkippedServerData->m_iNumberOfEvents = iNumberOfEvents;

            if (iNumberOfEvents != 0)
            {
                pxSkippedServerData->m_pxEvents = new Asura_EventAndMessage[iNumberOfEvents];
                for (int i = 0; i < iNumberOfEvents; ++i)
                {
                    xReadHelper.Read(0u, pxSkippedServerData->m_pxEvents[i].m_usEventID);
                    pxSkippedServerData->m_pxEvents[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 4);
                }
            }
        }
        else
        {

            for (int i = 0; i < iNumberOfEvents; ++i)
            {
                xStream.Skip(2u);
                Asura_Entity_StaticMessageBlock::SkipInChunkStream(xStream, iVersion < 4);
            }
        }
    }
    else if (iVersion >= 3)
    {




        xStream >> uBlueprintHashID;
        xStream >> uBlueprintTypeHashID;
        bool bActive;
        bool bTemplateActive;
        xStream >> bActive;
        xStream >> bTemplateActive;
        xStatus.SetActive(bActive);
        xTemplateStatus.SetActive(bTemplateActive);

        bool bUnused1;
        bool bUnused2;
        xStream >> bUnused1;
        xStream >> bUnused2;


        int iNumberOfEvents;
        xStream >> iNumberOfEvents;
        if (pxSkippedServerData != NULL && pxSkippedServerData->m_bReadEvents)
        {

            pxSkippedServerData->m_iNumberOfEvents = iNumberOfEvents;

            if (iNumberOfEvents != 0)
            {
                pxSkippedServerData->m_pxEvents = new Asura_EventAndMessage[iNumberOfEvents];
                for (int i = 0; i < iNumberOfEvents; ++i)
                {
                    xStream >> pxSkippedServerData->m_pxEvents[i].m_usEventID;
                    pxSkippedServerData->m_pxEvents[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 4);
                }
            }
        }
        else
        {

            for (int i = 0; i < iNumberOfEvents; ++i)
            {
                xStream.Skip(2u);
                Asura_Entity_StaticMessageBlock::SkipInChunkStream(xStream, iVersion < 4);
            }
        }
    }
    else if (iVersion == 2)
    {

        xStream >> uBlueprintHashID;
        xStream >> uBlueprintTypeHashID;


        int iActive;
        xStream >> iActive;
        xStatus.SetActive(iActive != 0);


        int iNumberOfEvents;
        xStream >> iNumberOfEvents;
        for (int i = 0; i < iNumberOfEvents; ++i)
        {
            xStream.Skip(2u);
            Asura_Entity_StaticMessageBlock::SkipInChunkStream(xStream, iVersion < 4);
        }





























    }
    else
    {
        ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Entity_Server", iVersion);
    }

    if (pxSkippedServerData != NULL)
    {
        pxSkippedServerData->m_uBlueprintHashID = uBlueprintHashID;
        pxSkippedServerData->m_uBlueprintTypeHashID = uBlueprintTypeHashID;
        pxSkippedServerData->m_xStatus = xStatus;
        pxSkippedServerData->m_xTemplateStatus = xTemplateStatus;
        pxSkippedServerData->m_bCanBeFrozen = bCanBeFrozen;
    }
}
// match: 0x00D71B50
// Asura_Entity_Server::ReadFromChunkStream
void Asura_Entity_Server::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    xReadHelper.ReadAndCheckVersion(CURRENT_CHUNK_VERSION, ~0u);
    int iVersion = xReadHelper.GetVersion();

    if (iVersion & 0)
    {
        Asura_Entity::ReadFromChunkStream(xStream);
    }
    iVersion &= ~0;

    if (iVersion >= 5)
    {

        unsigned int uHashID;
        xReadHelper.Read(1u, uHashID, 0u);
        SetBlueprintHashID(uHashID);
        xReadHelper.Read(1u, uHashID, 0u);
        SetBlueprintTypeHashID(uHashID);



        Asura_Entity::Status xStatus(false, false);
        xReadHelper.Read(5u, xStatus);
        SetStatusFromLoad(xStatus);
        xReadHelper.Read(5u, xStatus);
        SetTemplateInstanceStatusFromLoad(xStatus);

        bool bCanBeFrozen = true;
        xReadHelper.Read(6u, bCanBeFrozen);
        m_bCanBeFrozen = bCanBeFrozen;

        if (Asura_LoadAndSave::IsLoadingFromBuffer())
        {





            InitFromBlueprint();
        }


        xReadHelper.Read(0u, m_iNumberOfEvents);
        if (m_iNumberOfEvents != 0)
        {


            if (m_pxEvents != NULL)
            {
                delete[] m_pxEvents;
            }
            m_pxEvents = new Asura_EventAndMessage[m_iNumberOfEvents];
            for (int i = 0; i < m_iNumberOfEvents; ++i)
            {
                xReadHelper.Read(0u, m_pxEvents[i].m_usEventID);
                m_pxEvents[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 4);
            }
        }
    }
    else if (iVersion >= 3)
    {

        unsigned int uHashID;
        xStream >> uHashID;
        SetBlueprintHashID(uHashID);
        xStream >> uHashID;
        SetBlueprintTypeHashID(uHashID);



        bool bActive;
        xStream >> bActive;
        SetStatusFromLoad(Asura_Entity::Status(bActive, false));

        bool bTemplateActive;
        xStream >> bTemplateActive;
        SetTemplateInstanceStatusFromLoad(Asura_Entity::Status(bTemplateActive, false));


        bool bUnused1;
        bool bUnused2;
        xStream >> bUnused1;
        xStream >> bUnused2;

        if (Asura_LoadAndSave::IsLoadingFromBuffer())
        {





            InitFromBlueprint();
        }


        xStream >> m_iNumberOfEvents;
        if (m_iNumberOfEvents != 0)
        {


            if (m_pxEvents != NULL)
            {
                delete[] m_pxEvents;
            }
            m_pxEvents = new Asura_EventAndMessage[m_iNumberOfEvents];
            for (int i = 0; i < m_iNumberOfEvents; ++i)
            {
                xStream >> m_pxEvents[i].m_usEventID;
                m_pxEvents[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 4);
            }
        }
    }
    else if (iVersion == 2)
    {

        unsigned int uHashID;
        xStream >> uHashID;
        SetBlueprintHashID(uHashID);
        xStream >> uHashID;
        SetBlueprintTypeHashID(uHashID);


        Asura_Entity::Status eStatus(false, false);
        int iActive;
        xStream >> iActive;
        eStatus.SetActive(iActive != 0);
        SetStatusFromLoad(eStatus);

        if (Asura_LoadAndSave::IsLoadingFromBuffer())
        {





            InitFromBlueprint();
        }


        xStream >> m_iNumberOfEvents;
        if (m_iNumberOfEvents != 0)
        {


            if (m_pxEvents != NULL)
            {
                delete[] m_pxEvents;
            }
            m_pxEvents = new Asura_EventAndMessage[m_iNumberOfEvents];
            for (int i = 0; i < m_iNumberOfEvents; ++i)
            {
                xStream >> m_pxEvents[i].m_usEventID;
                m_pxEvents[i].m_xMessageBlock.ReadFromChunkStream(xStream, iVersion < 4);
            }
        }



























































    }
    else
    {
        ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Entity_Server", iVersion);
    }







}











































// match: 0x00D726B0
// Asura_Entity_Server::WriteToChunkStream
void Asura_Entity_Server::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const bool bCanBeFrozen = static_cast<bool>(m_bCanBeFrozen);
    xStream << static_cast<int>(CURRENT_CHUNK_VERSION);
    Asura_Entity::WriteToChunkStream(xStream);
    xStream << GetBlueprintHashID();
    xStream << GetBlueprintTypeHashID();
    xStream << m_xStatus;
    xStream << m_xTemplateStatus;
    xStream << bCanBeFrozen;
    xStream << m_iNumberOfEvents;
    for (int i = 0; i < m_iNumberOfEvents; ++i) {
        xStream << m_pxEvents[i].m_usEventID;
        m_pxEvents[i].m_xMessageBlock.WriteToChunkStream(xStream);
    }
}
// match: 0x00D72940
// Asura_Entity_Server::SendMessagesForEvent
void Asura_Entity_Server::SendMessagesForEvent(int iEventID)
{
    for (int i = 0; i < m_iNumberOfEvents; ++i) {
        if (m_pxEvents[i].m_usEventID == iEventID) {
            if (m_pxEvents[i].m_usEventID == 0 || m_pxEvents[i].m_usEventID == 1) {
                m_bSentBaseEventMessage = 1;
            }
            m_pxEvents[i].m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
        }
    }
    if (m_uProxyTriggerGuid != ASURA_GUID_UNREGISTERED) {
        Asura_Entity_Server *pxEntity = Asura_Entity_Server::FindEntity(m_uProxyTriggerGuid, true);
        if (pxEntity != NULL && pxEntity->IsEntityActive()) {












            ASURA_ASSERT(pxEntity->GetClassification() == AsuraEntityClass_ProxyTrigger, "Expecting to get a proxy trigger from m_uProxyTriggerGuid");
            pxEntity->SendMessagesForEvent(iEventID);
        }
    }
}













































































































































































































































// match: 0x00D72AF0
// Asura_Entity_Server::GetHasCreateMessage
bool Asura_Entity_Server::GetHasCreateMessage() const
{
    const Asura_EntityClass_Registration_Client *pxClientReg = Asura_EntityClass_Registry::GetClientRegistration(GetClassification());
    if (pxClientReg != NULL) {
        return pxClientReg->UsesCreateMessage();
    }
    return false;
}
// match: 0x00D72BC0
// Asura_Entity_Server::MakeCreateMessage
void Asura_Entity_Server::MakeCreateMessage(unsigned int, bool)
{
    ASURA_ASSERTF(false, "Entity %d (classification %d) doesn't have a create message.", m_uGuid, m_usClassification);
}

// match: 0x00D72CA0
// Asura_Entity_Server::ExpectingBaseEventMessage
bool Asura_Entity_Server::ExpectingBaseEventMessage(unsigned short usMsgID)
{
    if (!GetTemplateInstanceActive() || IsEntityFrozen()) {
        return false;
    }

    bool bActiveStatusChanging = false;
    if (usMsgID == ASURA_MSG_ACTIVATE && !IsEntityActive()) {
        bActiveStatusChanging = true;
    } else if (usMsgID == ASURA_MSG_DEACTIVATE && IsEntityActive()) {
        bActiveStatusChanging = true;
    }

    if (bActiveStatusChanging) {
        int iEventID = (usMsgID == ASURA_MSG_ACTIVATE) ? 0 : 1;
        for (int i = 0; i < m_iNumberOfEvents; ++i) {
            if (m_pxEvents[i].m_usEventID == iEventID) {
                if (m_pxEvents[i].m_xMessageBlock.GetNumberOfMessagesInBlock() != 0) {
                    m_bSentBaseEventMessage = 0;
                    return true;
                }
            }
        }
    }
    return false;
}















// match: 0x00D72E60
// Asura_Entity_Server::OnEntityActivate
void Asura_Entity_Server::OnEntityActivate()
{
    Asura_Entity::OnEntityActivate();
    if (m_bShouldAddToUpdateListWhenActivated) {
        SetNeverUpdates(false);
    }
    if (m_bShouldAddToClientUpdateListWhenActivated) {
        SetAlwaysUpdateClient(static_cast<bool>(m_bAlwaysUpdateClient));
    }
}

// match: 0x00D72F00
// Asura_Entity_Server::OnEntityDeactivate


void Asura_Entity_Server::OnEntityDeactivate()
{
    Asura_Entity::OnEntityDeactivate();
    if (IsUpdateable()) {
        m_bShouldAddToUpdateListWhenActivated = 1;
        SetNeverUpdates(true);
    } else {
        m_bShouldAddToUpdateListWhenActivated = 0;
    }
    if (IsInClientUpdateLists()) {










        ASURA_ASSERT(!GetConstantClientUpdateList()->FindEntity(GetGuid()), "code path not supported yet");
        m_bShouldAddToClientUpdateListWhenActivated = 1;
        m_bAlwaysUpdateClient = (GetClientUpdateMode() == ClientUpdateList_UpdateMode_Always);
        SetNeverUpdateClient();
    } else {
        m_bShouldAddToClientUpdateListWhenActivated = 0;
    }
}


















// match: 0x00D730F0
// Asura_Entity_Server::OnEntityActivateMessage
void Asura_Entity_Server::OnEntityActivateMessage()
{
    Asura_Entity::OnEntityActivateMessage();
    SendMessagesForEvent(0);

    if (HasClientEntities()) {
        if (GetHasCreateMessage()) {
            MakeCreateMessage(ASURA_GUID_UNREGISTERED, GetClientUpdateMode() < 0);
        } else {
            Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ACTIVATE, 0u, 0, NULL);
            if (pxMessage != NULL) {
                pxMessage->UseGuaranteedDelivery();
                Send(pxMessage, 2u);
            }
        }
    }
}








// match: 0x00D73210
// Asura_Entity_Server::OnEntityDeactivateMessage
void Asura_Entity_Server::OnEntityDeactivateMessage()
{
    Asura_Entity::OnEntityDeactivateMessage();
    SendMessagesForEvent(1);
    if (HasClientEntities()) {
        unsigned short usMsgID;
        if (GetHasCreateMessage()) {
            usMsgID = ASURA_MSG_DESTRUCT;
        } else {
            usMsgID = ASURA_MSG_DEACTIVATE;
        }
        Asura_Message *pxMessage = Asura_Network::CreateMessage(usMsgID, 0u, 0, NULL);
        if (pxMessage != NULL) {
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2u);
        }
    }
}

// match: 0x00D73310
// Asura_Entity_Server::AddProxyTriggerGuid
void Asura_Entity_Server::AddProxyTriggerGuid(unsigned int uGuid)
{
    if (uGuid == m_uProxyTriggerGuid) return;

    ASURA_ASSERTF(m_uProxyTriggerGuid==ASURA_GUID_UNREGISTERED, "Second proxy trigger attempting to watch entity %d for events.\nFirst %d.\nSecond %d", GetGuid(), m_uProxyTriggerGuid, uGuid);
    if (m_uProxyTriggerGuid == ASURA_GUID_UNREGISTERED) {
        m_uProxyTriggerGuid = uGuid;
    }
}
// match: 0x00D73420
// Asura_Entity_Server::RemoveProxyTriggerGuid
void Asura_Entity_Server::RemoveProxyTriggerGuid(unsigned int uGuid)
{
    if (uGuid == m_uProxyTriggerGuid) {
        m_uProxyTriggerGuid = ASURA_GUID_UNREGISTERED;
    }
}
// match: 0x00D73480
// Asura_Entity_Server::AcquireCreateStream
Asura_Chunk_Memory_Stream &Asura_Entity_Server::AcquireCreateStream()
{
    Asura_Entity_Server::s_xClientCreateStream.SetPosition(0u);
    return Asura_Entity_Server::s_xClientCreateStream;
}

// data: 0x01BA0F74
Asura_Classified_List<Asura_Entity_Client> Asura_Entity_Client::s_xList(10);
// data: 0x01BA0FA8
Asura_Classified_List<Asura_Entity_Client> Asura_Entity_Client::s_xUpdateableList(7);






// match: 0x00D734E0
// Asura_Entity_Client::Asura_Entity_Client
Asura_Entity_Client::Asura_Entity_Client(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid)
    , m_uClientFlags(0u)
{
    if (uGuid == ASURA_GUID_UNREGISTERED) {
        Asura_Entity_System::RegisterClientEntity(this);
    }
    AddToList();
    InitialiseClientEntityStatus();
}


// match: 0x00D73740
// Asura_Entity_Client::~Asura_Entity_Client
Asura_Entity_Client::~Asura_Entity_Client()
{
    RemoveFromList();
    RemoveFromUpdateableList();
    Asura_NetMsg_System::EntityDestroyed(GetGuid());
    if (Asura_Network::IsExternalNetworkActive()) {
        Asura_RecentlyDestroyedEntity_System::AddDestroyedEntity(GetGuid());
    }
    Asura_Entity_System::RemoveFromClientDebugRenderList(*this);
}











// match: 0x00D73860
// Asura_Entity_Client::SetAsDestroyed
void Asura_Entity_Client::SetAsDestroyed()
{
    Asura_Entity::SetAsDestroyed();
    if (Asura_Network::IsExternalNetworkActive()) {
        Asura_RecentlyDestroyedEntity_System::AddDestroyedEntity(GetGuid());
    }
}



// match: 0x00D73900
// Asura_Entity_Client::HasRecentlyBeenDestroyed
bool Asura_Entity_Client::HasRecentlyBeenDestroyed(unsigned int uGuid)
{
    if (Asura_Network::IsExternalNetworkActive()) {
        return Asura_RecentlyDestroyedEntity_System::HasRecentlyBeenDestroyed(uGuid);
    }
    return false;
}



// match: 0x00D73970
// Asura_Entity_Client::AddToList
void Asura_Entity_Client::AddToList()
{
    Asura_Entity_Client::s_xList.AddToList(this, false);
}
// match: 0x00D739D0
// Asura_Entity_Client::RemoveFromList
void Asura_Entity_Client::RemoveFromList()
{
    Asura_Entity_Client::s_xList.RemoveFromList(this);
}
// match: 0x00D73A30
// Asura_Entity_Client::AddToUpdateableList
void Asura_Entity_Client::AddToUpdateableList()
{
    if (!m_bIsInClientUpdateableList) {
        Asura_Entity_Client::s_xUpdateableList.AddToList(this, false);
        m_bIsInClientUpdateableList = 1;
    }
}
// match: 0x00D73AB0
// Asura_Entity_Client::RemoveFromUpdateableList
void Asura_Entity_Client::RemoveFromUpdateableList()
{
    if (m_bIsInClientUpdateableList) {
        Asura_Entity_Client::s_xUpdateableList.RemoveFromList(this);
        m_bIsInClientUpdateableList = 0;
    }
}


// match: 0x00D73B30
// Asura_Entity_Client::OnEntityActivate
void Asura_Entity_Client::OnEntityActivate()
{
    Asura_Entity::OnEntityActivate();
    if (m_bShouldAddToUpdateListWhenActivated) {
        AddToUpdateableList();
    }
}

// match: 0x00D73BB0
// Asura_Entity_Client::OnEntityDeactivate
void Asura_Entity_Client::OnEntityDeactivate()
{
    Asura_Entity::OnEntityDeactivate();
    if (IsUpdateable()) {
        m_bShouldAddToUpdateListWhenActivated = 1;
        RemoveFromUpdateableList();
    } else {
        m_bShouldAddToUpdateListWhenActivated = 0;
    }
}










// match: 0x00D73CB0
// Asura_Entity_Server::SkippedServerData::~SkippedServerData
Asura_Entity_Server::SkippedServerData::~SkippedServerData()
{
    delete[] m_pxEvents;
}
