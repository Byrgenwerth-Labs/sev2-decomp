





#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Sniper2_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Timers.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/AnchorPoint/Sniper2_ServerNode_AnchorPoint.h"
#include "Entity/Locations/OrientedNode/SpawnPoint/Asura_ServerNode_SpawnPoint.h"
#include "Entity/Locations/SpawnController/Asura_ServerNode_SpawnController.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Turret/Sniper2_ServerEntity_Turret.h"
#include "Entity/SNIPER2_ENTITY_EVENT.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing_Actor.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Actor.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"

// data: 0x01A36968
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A3696C
static unsigned int dbg_uMinSquadSizeForResuscitation = 3;

// data: 0x01E660B8
Asura_Mempool *Sniper2_ServerEntity_Squad_Infantry::s_pxMemberDataMempool;
// data: 0x01E660BC
Asura_Mempool *Sniper2_ServerEntity_Squad_Infantry::s_pxTargetDataMempool;
// data: 0x01E660C0
Asura_Mempool *Sniper2_ServerEntity_Squad_Infantry::s_pxTurretDataMempool;
// data: 0x01E660C4
Sniper2_ServerEntity_Squad_Infantry *Sniper2_ServerEntity_Squad_Infantry::s_pxDefaultRussianSquad;
// data: 0x01E660C8
Sniper2_ServerEntity_Squad_Infantry *Sniper2_ServerEntity_Squad_Infantry::s_pxDefaultGermanSquad;
// data: 0x01E660CC
Sniper2_ServerEntity_Squad_Infantry *Sniper2_ServerEntity_Squad_Infantry::s_pxDefaultAlliedSquad;
// data: 0x01E660D0
Sniper2_ServerEntity_Squad_Infantry *Sniper2_ServerEntity_Squad_Infantry::s_pxDefaultNeutralSquad;
// data: 0x01E660F4
Asura_Hashed_List<Sniper2_ServerEntity_Squad_Infantry> Sniper2_ServerEntity_Squad_Infantry::s_xList(8, false);





















// match: 0x0163BFE0
Sniper2_SquadTurret::Sniper2_SquadTurret()
    : m_uGuid(999u), m_uAssignedUserGuid(999u), m_fLastTimeOccupied(0.0f)
{
}















// match: 0x0163C050
Sniper2_ServerEntity_Squad_Infantry::Sniper2_ServerEntity_Squad_Infantry(unsigned short usClassification, unsigned int uGuid)
    : Sniper2_ServerEntity_Squad(usClassification, uGuid), m_uMemberToRescue(999u), m_uTurretToUse(999u), m_uForcedTurretToUse(999u), m_fTurretUseWeight(1.0f), m_fCullSearchedNodesTime(20.0f), m_xTurrets(), m_fTurretuseWeight_Coop(1.0f), m_xSearchedNodes(), m_bPassiveEventSent(true), m_bSuspiciousEventSent(false), m_bInitAlertEventSent(false), m_bAggressiveEventSent(false)
{
    m_xTurrets.Reserve(8);

    s_xList.AddToList(this, true);
}
// match: 0x0163C2F0
Sniper2_ServerEntity_Squad_Infantry::~Sniper2_ServerEntity_Squad_Infantry()
{

    if (IsDefaultSquad()) {

        switch (GetSquadAllegianceBPHashID()) {

        case 0xABAAAD87:
            s_pxDefaultAlliedSquad = NULL;
            break;

        case 0xB587E586:
            s_pxDefaultGermanSquad = NULL;
            break;

        case 0x6DEE1DC7:
            s_pxDefaultNeutralSquad = NULL;
            break;

        case 0x5CB7CF93:
            s_pxDefaultRussianSquad = NULL;
            break;
        }
    }





    m_xSearchedNodes.Clear();

    s_xList.RemoveFromList(this);
}
// match: 0x0163C490
Asura_Entity *Sniper2_ServerEntity_Squad_Infantry::Create(unsigned int uGUID)
{

    Sniper2_ServerEntity_Squad_Infantry *pxInfantrySquad = new Sniper2_ServerEntity_Squad_Infantry(SNIPER2_ENTITYCLASS_SQUAD_INFANTRY, uGUID);

    return pxInfantrySquad;
}
// match: 0x0163C550
void Sniper2_ServerEntity_Squad_Infantry::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Asura_Entity::InitialiseFromBlueprint(xBlueprint);

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    if (pxAIDiff != NULL) {

        m_fCullSearchedNodesTime = Sniper2_Blueprint_Helpers::GetParameterAsFloat(pxAIDiff, 0xEDEBE965, 20.0f);
    }
}
// match: 0x0163C5F0
void Sniper2_ServerEntity_Squad_Infantry::OnEntityActivate()
{
    Asura_Entity_Server::OnEntityActivate();
}
// match: 0x0163C640
void Sniper2_ServerEntity_Squad_Infantry::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << eCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_fTurretUseWeight;

    xStream << m_fTurretuseWeight_Coop;

    xStream << m_bPassiveEventSent;
    xStream << m_bSuspiciousEventSent;
    xStream << m_bInitAlertEventSent;
    xStream << m_bAggressiveEventSent;
}
// match: 0x0163C740
// stop: relocation CRC 0x82815490 vs 0x9076CEB0 (data CRC and all bytes/referents match; ucIgnore scope numbering)
void Sniper2_ServerEntity_Squad_Infantry::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(eCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "ReadFromChunkStream() - Unknown chunk version %d", xReadHelper.GetVersion());

    }
    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(2u, m_fTurretUseWeight, 1.0f);

    xReadHelper.Read(3u, m_fTurretuseWeight_Coop, 1.0f);


    if (IsDefaultSquad()) {

        switch (GetSquadAllegianceBPHashID()) {


        case 0xABAAAD87:

            ASURA_ASSERT(! s_pxDefaultAlliedSquad, "Sniper2_ServerEntity_Squad_Infantry::ReadFromChunkStream - already got a default Allied Infantry squad and another loaded");

            if (s_pxDefaultAlliedSquad == NULL) {

                s_pxDefaultAlliedSquad = this;
            }
            break;



        case 0xB587E586:

            ASURA_ASSERT(! s_pxDefaultGermanSquad, "Sniper2_ServerEntity_Squad_Infantry::ReadFromChunkStream - already got a default German Infantry squad and another loaded");

            if (s_pxDefaultGermanSquad == NULL) {

                s_pxDefaultGermanSquad = this;
            }
            break;



        case 0x6DEE1DC7:

            ASURA_ASSERT(! s_pxDefaultNeutralSquad, "Sniper2_ServerEntity_Squad_Infantry::ReadFromChunkStream - already got a default Neutral Infantry squad and another loaded");

            if (s_pxDefaultNeutralSquad == NULL) {

                s_pxDefaultNeutralSquad = this;
            }
            break;



        case 0x5CB7CF93:

            ASURA_ASSERT(! s_pxDefaultRussianSquad, "Sniper2_ServerEntity_Squad_Infantry::ReadFromChunkStream - already got a default Russian Infantry squad and another loaded");

            if (s_pxDefaultRussianSquad == NULL) {

                s_pxDefaultRussianSquad = this;
            }
            break;


        default:

            ASURA_ASSERT(false, "Sniper2_ServerEntity_Squad_Infantry::ReadFromChunkStream - Seem to think we are a default squad, but have an invalid allegiance BP hash ID set");
            break;


        }
    }
    xReadHelper.Read(4u, m_bPassiveEventSent);
    xReadHelper.Read(4u, m_bSuspiciousEventSent);
    xReadHelper.Read(4u, m_bInitAlertEventSent);
    xReadHelper.Read(4u, m_bAggressiveEventSent);
}
// match: 0x0163CC00
void Sniper2_ServerEntity_Squad_Infantry::RemoveMember(const unsigned int uGuid)
{
    PARENT::RemoveMember(uGuid);
}
// match: 0x0163CC60
bool Sniper2_ServerEntity_Squad_Infantry::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {


    case SNIPER2_MSGID_SQUAD_OR_AI_USE_TURRET: {

        const Sniper2_Message_SquadOrAI_Use_Turret *pxData = static_cast<const Sniper2_Message_SquadOrAI_Use_Turret *>(pxMessage->GetData());

        if (pxData) {

            Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(pxData->m_uTurretToUseGuid);
            if (pxTurret && pxTurret->IsEntityActive()) {

                m_uForcedTurretToUse = pxData->m_uTurretToUseGuid;
                m_uTurretToUse = m_uForcedTurretToUse;
                m_bShouldUpdateRoles = true;
            }
            else {



                ASURA_ASSERTF(false, "Sniper2_ServerEntity_Squad::HandleMessage,\nSNIPER2_MSGID_SQUAD_OR_AI_USE_TURRET - \n Turret Guid is either not set, or turret entity is Inactive\n check you tools setups. Turret Guid %d", pxData->m_uTurretToUseGuid);
            }
        }
        return true;


    }
    case SNIPER2_MSGID_SQUAD_OR_AI_LEAVE_TURRET: {

        const Sniper2_Message_SquadOrAI_Leave_Turret *pxData = static_cast<const Sniper2_Message_SquadOrAI_Leave_Turret *>(pxMessage->GetData());


        if (pxData) {

            if (GetForcedTurretToUse() != 999u) {

                Sniper2_SquadTurret *pxForcedTurret = GetSquadTurret(GetForcedTurretToUse());
                if (pxForcedTurret && pxForcedTurret->GetAssignedUserGuid() != 999u) {

                    Asura_Network::Forward(pxMessage, pxForcedTurret->GetAssignedUserGuid(), 999u, false, true);
                    pxForcedTurret->SetAssignedUserGuid(999u);

                }
                if (m_uTurretToUse == GetForcedTurretToUse()) {

                    m_uTurretToUse = 999u;
                }
            }
        }
        return true;


    }
    }
    return PARENT::HandleMessage(pxMessage);


}
// match: 0x0163CFC0
void Sniper2_ServerEntity_Squad_Infantry::Update()
{

    UpdateTransientData();


    UpdateResuscitation();
    UpdateTurretUse();


    UpdateCullOldVisitedNodesFromSeachedList();


    UpdateEvents();

    PARENT::Update();
}
// match: 0x0163D060
void Sniper2_ServerEntity_Squad_Infantry::UpdateEvents()
{
    unsigned int uNumPassiveMembers = 0;
    unsigned int uNumSuspiciousMembers = 0;
    unsigned int uNumInitAlertMembers = 0;
    unsigned int uNumAggressiveMembers = 0;

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xPushBackIt = m_xMembers.BeginIteration(); xPushBackIt.IsIterating(); xPushBackIt.Next()) {

        Sniper2_SquadMember *pxMember = xPushBackIt.GetData();
        Sniper2_ServerEntity_Actor *pxActor = (pxMember == NULL) ? NULL : pxMember->GetActor();
        Axon_Project_Brain *pxBrain = (pxActor == NULL) ? NULL : pxActor->GetProjectBrain();

        if (pxBrain) {

            if (pxBrain->GetInitiallyAlerted()) {

                uNumInitAlertMembers++;

            }

            else if (pxBrain->GetAlertState() == SNIPER2_ALERT_STATE_PASSIVE) {

                uNumPassiveMembers++;
            }
            else if (pxBrain->GetAlertState() == SNIPER2_ALERT_STATE_SUSPICIOUS) {

                uNumSuspiciousMembers++;
            }
            else if (pxBrain->GetAlertState() == SNIPER2_ALERT_STATE_AGGRESSIVE) {

                uNumAggressiveMembers++;

            }
        }
    }


    if (uNumPassiveMembers == m_xMembers.GetSize() && !m_bPassiveEventSent) {

        m_bPassiveEventSent = true;
        SendMessagesForEvent(SNIPER2_ENTITY_EVENT_SQUAD_ALL_MEMBERS_PASSIVE);

        m_bSuspiciousEventSent = false;
        m_bInitAlertEventSent = false;
        m_bAggressiveEventSent = false;


    }
    if (uNumSuspiciousMembers > 0 && !m_bSuspiciousEventSent) {

        m_bSuspiciousEventSent = true;
        SendMessagesForEvent(SNIPER2_ENTITY_EVENT_SQUAD_ANY_MEMBERS_SUSPICIOUS);

        m_bPassiveEventSent = false;


    }
    if (uNumInitAlertMembers > 0 && !m_bInitAlertEventSent) {

        m_bInitAlertEventSent = true;
        SendMessagesForEvent(SNIPER2_ENTITY_EVENT_SQUAD_ANY_MEMBERS_INITALERT);

        m_bPassiveEventSent = false;


    }
    if (uNumAggressiveMembers > 0 && !m_bAggressiveEventSent) {

        m_bAggressiveEventSent = true;
        SendMessagesForEvent(SNIPER2_ENTITY_EVENT_SQUAD_ANY_MEMBERS_AGGRESSIVE);

        m_bPassiveEventSent = false;
    }
}
// match: 0x0163D370
Sniper2_ServerEntity_Squad_Infantry *Sniper2_ServerEntity_Squad_Infantry::GetDefaultSquad(const unsigned int uAllegianceBPHashID)
{
    switch (uAllegianceBPHashID) {

    case 0xABAAAD87:
        return s_pxDefaultAlliedSquad;

    case 0xB587E586:
        return s_pxDefaultGermanSquad;

    case 0x6DEE1DC7:
        return s_pxDefaultNeutralSquad;

    case 0x5CB7CF93:
        return s_pxDefaultRussianSquad;

    default:

        ASURA_ASSERT(false, "Sniper2_ServerEntity_Squad_Infantry::GetDefaultSquad - An invalid allegiance BP hash ID passed into function");


    }
    return NULL;
}
// match: 0x0163D490
bool Sniper2_ServerEntity_Squad_Infantry::CanBeAddedToThisSquad(const unsigned int uEntityGuid)
{

    return PARENT::CanBeAddedToThisSquad(uEntityGuid);
}
// match: 0x0163D4F0
void Sniper2_ServerEntity_Squad_Infantry::PreDestructionShutdown()
{
    PARENT::PreDestructionShutdown();

    ClearAllTurrets();
}
// match: 0x0163D550
void Sniper2_ServerEntity_Squad_Infantry::AddTurret(unsigned int uGuid)
{

    if (GetSquadTurret(uGuid)) {

        return;


    }
    if (m_xTurrets.GetSize() >= m_xTurrets.GetCapacity()) {


        __Asura_OutputToDebugger("Sniper2_ServerEntity_Squad_Infantry::AddTurret() capacity of %u has been reached, extending\n", m_xTurrets.GetCapacity());
        m_xMembers.Reserve(m_xTurrets.GetSize() + 8);


    }
    Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(uGuid);
    if (pxTurret) {

        Sniper2_SquadTurret *pxNewSquadTurret = AllocateTurretData();
        if (pxNewSquadTurret) {

            pxNewSquadTurret->SetGuid(uGuid);
            m_xTurrets.PushBack(pxNewSquadTurret);
        }
    }
}
// match: 0x0163D6E0
void Sniper2_ServerEntity_Squad_Infantry::ClearAllTurrets()
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTurret *> > xIterator = m_xTurrets.BeginIteration();
    while (xIterator.IsIterating()) {

        const Sniper2_SquadTurret *pxSquadTurret = xIterator.GetData();
        if (pxSquadTurret) {

            RemoveTurretFromCollection(xIterator);
        }
        else {

            xIterator.Next();
        }
    }
}
// match: 0x0163D7C0
void Sniper2_ServerEntity_Squad_Infantry::RemoveTurretFromCollection(Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTurret *> > &xIterator)
{







    ReturnTurretData(xIterator.GetData());
    m_xTurrets.Erase(xIterator);
}
#include "Core/Asura_MemoryManagement_DebugOff.h"
// match: 0x0163D850
Sniper2_SquadTurret *Sniper2_ServerEntity_Squad_Infantry::CreateAndReturnSquadTurret(void *pxMemory)
{
    return new (pxMemory) Sniper2_SquadTurret();
}
#include "Core/Asura_MemoryManagement_DebugOn.h"

// match: 0x0163D8F0
Sniper2_SquadTurret *Sniper2_ServerEntity_Squad_Infantry::AllocateTurretData()
{
    Sniper2_SquadTurret *pxInstance = NULL;
    if (GetTurretDataMempool()) {

        void *pxMemory = GetTurretDataMempool()->Allocate();
        ASURA_ASSERT(pxMemory, "Mempool exhausted! You are probably doing something very wrong... otherwise increase size");

        if (pxMemory != NULL) {

            pxInstance = CreateAndReturnSquadTurret(pxMemory);
        }
    }
    else {

        ASURA_ASSERT(false, "AllocateTurretData() - you have forgotten to initialise your mempool data");
    }
    return pxInstance;
}



// match: 0x0163DA90
void Sniper2_ServerEntity_Squad_Infantry::ReturnTurretData(Sniper2_SquadTurret *pxTurretData)
{

    if (GetTurretDataMempool()) {

        GetTurretDataMempool()->Deallocate(pxTurretData);
    }
}


// match: 0x0163DB30
Sniper2_SquadTurret *Sniper2_ServerEntity_Squad_Infantry::GetSquadTurret(const unsigned int uGuid)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTurret *> > xIterator = m_xTurrets.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {


        Sniper2_SquadTurret *pxSquadTurret = xIterator.GetData();
        if (pxSquadTurret && pxSquadTurret->GetGuid() == uGuid) {

            return pxSquadTurret;
        }
    }

    return NULL;
}



// match: 0x0163DC60
Sniper2_ServerEntity_Squad_Infantry *Sniper2_ServerEntity_Squad_Infantry::FindEntity(const unsigned int uGuid, const bool bIgnoreDestroyed)
{
    return s_xList.FindEntity(uGuid, bIgnoreDestroyed);
}






// match: 0x0163DCC0
void Sniper2_ServerEntity_Squad_Infantry::InitialiseMempools()
{
    s_pxMemberDataMempool = new Asura_Mempool(sizeof(Sniper2_SquadMember), 128);
    s_pxTargetDataMempool = new Asura_Mempool(sizeof(Sniper2_SquadTarget), 128);
    s_pxTurretDataMempool = new Asura_Mempool(sizeof(Sniper2_SquadTurret), 128);
}
// match: 0x0163DE60
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_ServerEntity_Squad_Infantry::ShutdownMempools() {

    ASURA_ASSERT(s_pxMemberDataMempool->GetNumAllocated() == 0, "Sniper2_ServerEntity_Squad_Infantry::ShutdownMempools\n- there are still Infantry squad member data allocated, deleting them now.");

    delete s_pxMemberDataMempool;
    s_pxMemberDataMempool = NULL;


    ASURA_ASSERT(s_pxTargetDataMempool->GetNumAllocated() == 0, "Sniper2_ServerEntity_Squad_Infantry::ShutdownMempools\n- there are still Infantry squad target data allocated, deleting them now.");

    delete s_pxTargetDataMempool;
    s_pxTargetDataMempool = NULL;


    ASURA_ASSERT(s_pxTurretDataMempool->GetNumAllocated() == 0, "Sniper2_ServerEntity_Squad_Infantry::ShutdownMempools\n- there are still Infantry squad turret data allocated, deleting them now.");

    delete s_pxTurretDataMempool;
    s_pxTurretDataMempool = NULL;
}











// match: 0x0163E0F0
void Sniper2_ServerEntity_Squad_Infantry::UpdateSquadRoles()
{
    if (m_uMemberToRescue != 999u) {

        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xBestMember = m_xMembers.GetEnd();
        Sniper2_ServerEntity_Actor *pxInjuredParty = Sniper2_ServerEntity_Actor::FindEntity(m_uMemberToRescue);
        if (pxInjuredParty && !pxInjuredParty->IsDead() && m_xMembers.GetSize() >= dbg_uMinSquadSizeForResuscitation) {





            float fBestDistSq = LargeFloat;
            for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration();
                xMemberIt.IsIterating();
                xMemberIt.Next()) {

                Sniper2_SquadMember *pxMember = xMemberIt.GetData();








                if (pxMember && pxMember->GetCurrentRole().GetValue() != 2 && pxMember->GetActor() && pxMember->GetGuid() != m_uMemberToRescue && pxMember->GetActor()->IsAIActor() && !pxMember->GetActor()->IsAISniper() && pxMember->GetActor()->GetBrain() && (pxMember->GetCurrentRole().GetValue() != 0 || !pxMember->GetActor()->IsElite()) && pxMember->GetActor()->GetProjectBrain()->GetActorToRescueGuid() == 999u) {

                    float fDistSq = (pxMember->GetPosition() - pxInjuredParty->GetPosition()).MagnitudeSquared();
                    if (fDistSq < fBestDistSq) {




                        fBestDistSq = fDistSq;
                        xBestMember = xMemberIt;

                    }
                }
            }


        }
        if (xBestMember.IsValid()) {

            Sniper2_SquadMember *pxBestMember = xBestMember.GetData();
            Sniper2_ServerEntity_Actor *pxRescuer = pxBestMember->GetActor();

            if (pxRescuer) {

                pxRescuer->GetProjectBrain()->SetActorToRescueGuid(m_uMemberToRescue);
                m_uMemberToRescue = 999u;

                pxBestMember->SetCurrentRole(Asura_Enum_Wrapper(2, 0x443025F7));
                pxBestMember->SetTargetGuid(999u);
                pxBestMember->SetTargetPosition(Asura_Maths::ZeroVector3);

            }
        }

        else if (pxInjuredParty) {

            pxInjuredParty->SetShouldBeRescued(false);

            if (Asura_ServerNode_SpawnPoint::IsGuidInSpawnedList(m_uMemberToRescue)) {

                Asura_ServerNode_SpawnPoint::DoSpawnedEntityOutOfPlay(m_uMemberToRescue, true);
                Asura_ServerNode_SpawnController::DoSpawnedEntityOutOfPlay(m_uMemberToRescue, true);

            }
            else {
                pxInjuredParty->SendOnDeathMessages();

            }
            m_uMemberToRescue = 999u;


        }
    }
    if (m_uTurretToUse != 999u) {

        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xBestMember = m_xMembers.GetEnd();
        Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(m_uTurretToUse);
        if (pxTurret && pxTurret->GetOccupierGuid() == 999u) {




            Sniper2_SquadTurret *pxTurretData = GetSquadTurret(m_uTurretToUse);
            float fBestDistSq = LargeFloat;
            for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration();
                xMemberIt.IsIterating();
                xMemberIt.Next()) {

                Sniper2_SquadMember *pxMember = xMemberIt.GetData();
                Sniper2_ServerEntity_AnchorPoint *pxAnchor = NULL;
                if (pxMember && pxMember->GetActor() && pxMember->GetActor()->GetCurrentAnchor() != 999u) {

                    pxAnchor = Sniper2_ServerEntity_AnchorPoint::FindEntity(pxMember->GetActor()->GetCurrentAnchor());












                }
                if (pxMember && pxMember->GetCurrentRole().GetValue() != 2 && pxMember->GetCurrentRole().GetValue() != 0 && pxMember->GetCurrentRole().GetValue() != 4 && pxMember->GetActor() && pxMember->GetActor()->IsAIActor() && !pxMember->GetActor()->IsAISniper() && !pxMember->GetActor()->IsElite() && pxMember->GetActor()->GetBrain() && pxMember->GetActor()->GetProjectBrain()->GetTurretToMountGuid() == 999u && (!pxTurretData || pxTurretData->GetPreviouslyAssignedUserGuid() != pxMember->GetGuid()) && (!pxAnchor || pxAnchor->Contains(pxTurret->GetPosition()))) {

                    float fDistSq = (pxMember->GetPosition() - pxTurret->GetPosition()).MagnitudeSquared();
                    if (fDistSq < fBestDistSq) {




                        fBestDistSq = fDistSq;
                        xBestMember = xMemberIt;

                    }
                }
            }


        }
        if (xBestMember.IsValid()) {


            bool bTargetInFieldOfFire = false;
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xTargetIt = m_xTargets.BeginIteration();
            while (xTargetIt.IsIterating()) {

                if (pxTurret->IsPositionInFieldOfFire(xTargetIt.GetData()->GetBestKnowledgePosition())) {

                    bTargetInFieldOfFire = true;
                    break;
                }
                xTargetIt.Next();

            }
            if (bTargetInFieldOfFire || m_uTurretToUse == m_uForcedTurretToUse) {

                Sniper2_SquadMember *pxBestMember = xBestMember.GetData();
                Sniper2_ServerEntity_Actor *pxUser = pxBestMember->GetActor();

                if (pxUser) {

                    const bool bForced = m_uTurretToUse == m_uForcedTurretToUse;
                    pxUser->GetProjectBrain()->SetTurretToMountGuid(m_uTurretToUse, bForced);

                    Sniper2_SquadTurret *pxTurretData = GetSquadTurret(m_uTurretToUse);
                    if (!pxTurretData) {

                        AddTurret(m_uTurretToUse);
                        pxTurretData = GetSquadTurret(m_uTurretToUse);

                    }
                    if (pxTurretData) {

                        pxTurretData->SetAssignedUserGuid(pxBestMember->GetGuid());

                    }
                    m_uTurretToUse = 999u;

                    pxBestMember->SetCurrentRole(Asura_Enum_Wrapper(2, 0x443025F7));
                    if (xTargetIt.IsValid()) {

                        pxBestMember->SetTargetGuid(xTargetIt.GetData()->GetGuid());
                        pxBestMember->SetTargetPosition(xTargetIt.GetData()->GetBestKnowledgePosition());
                    }
                    else {

                        pxBestMember->SetTargetGuid(999u);
                        pxBestMember->SetTargetPosition(Asura_Maths::ZeroVector3);

                    }
                }
            }
        }
    }
    PARENT::UpdateSquadRoles();
}

// match: 0x0163EE50
void Sniper2_ServerEntity_Squad_Infantry::UpdateResuscitation()
{

    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIt = m_xMembers.BeginIteration();
    while (xIt.IsIterating()) {

        Sniper2_SquadMember *pxMember = xIt.GetData();
        if (pxMember) {

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxMember->GetGuid());




            if (pxActor && pxActor->IsEntityActive() && pxActor->IsIncapacitated() && pxActor->CanBeRescued() && !pxActor->IsBeingRescued()) {



                Asura_Hashed_List_It<Sniper2_ServerEntity_Actor> xAllActorsIt(Sniper2_ServerEntity_Actor::GetList(), true);
                while (!xAllActorsIt.Done()) {

                    Sniper2_ServerEntity_Actor *pxTestActor = xAllActorsIt.GetCurrent();






                    if (pxTestActor && pxTestActor->IsEntityActive() && !pxTestActor->IsDead() && pxTestActor->GetGuid() != pxMember->GetGuid() && pxTestActor->IsAIActor() && pxTestActor->GetBrain() && pxTestActor->GetProjectBrain()->GetActorToRescueGuid() == pxMember->GetGuid()) {


                        break;
                    }
                    xAllActorsIt.Next();
                }

                if (xAllActorsIt.Done()) {


                    m_uMemberToRescue = pxMember->GetGuid();
                    SetShouldUpdateRoles(true);
                    return;
                }
            }
        }
        xIt.Next();
    }
}

// match: 0x0163F260
void Sniper2_ServerEntity_Squad_Infantry::UpdateTurretUse() {
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTurret *> > xTurretIt = m_xTurrets.BeginIteration(); xTurretIt.IsIterating(); xTurretIt.Next()) {

        if (xTurretIt.GetData()->GetAssignedUserGuid() != 999u) {

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(xTurretIt.GetData()->GetAssignedUserGuid());
            if (pxActor && pxActor->IsEntityActive() && !pxActor->IsDead()) {

                Asura_Any_Type xAny;
                Asura_GuidAndUserData xGuid;
                if (pxActor->GetProperty(0xE6AD1907, xAny, Asura_Any_Type::s_xEmpty) && xAny.CopyTo(xGuid)) {

                    if (xGuid.m_uGuid != xTurretIt.GetData()->GetGuid()) {

                        xTurretIt.GetData()->SetAssignedUserGuid(999u);
                        xTurretIt.GetData()->SetLastTimeOccupied(0.0f);
                    }
                }
                else {

                    xTurretIt.GetData()->SetAssignedUserGuid(999u);
                    xTurretIt.GetData()->SetLastTimeOccupied(0.0f);
                }
            }
            else {

                xTurretIt.GetData()->SetAssignedUserGuid(999u);

                xTurretIt.GetData()->SetLastTimeOccupied(Asura_Timers::GetLocalScaledTime());
            }
        }
    }


    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration(); xMemberIt.IsIterating(); xMemberIt.Next()) {

        if (xMemberIt.GetData()->GetCurrentRole() == 2) {

            Sniper2_ServerEntity_Actor *pxActor = xMemberIt.GetData()->GetActor();
            if (pxActor && pxActor->GetOccupiedTurretGuid() != 999u) {


                Sniper2_ServerEntity_Turret *pxTurret = Sniper2_ServerEntity_Turret::FindEntity(pxActor->GetOccupiedTurretGuid());
                if (pxTurret) {

                    if (xMemberIt.GetData()->GetTargetGuid() != 999u) {

                        Sniper2_SquadTarget *pxTarget = GetSquadTarget(xMemberIt.GetData()->GetTargetGuid());
                        if (!pxTarget || !pxTurret->IsPositionInFieldOfFire(pxTarget->GetBestKnowledgePosition())) {

                            xMemberIt.GetData()->SetTargetGuid(999u);
                            xMemberIt.GetData()->SetTargetPosition(Asura_Maths::ZeroVector3);
                            pxActor->SetProperty(0x534da006, Asura_Any_Type(Asura_Guid_Wrapper(xMemberIt.GetData()->GetTargetGuid())), Asura_Any_Type::s_xEmpty);
                            pxActor->SetProperty(0xb3ff0e9b, Asura_Any_Type(Asura_Maths::ZeroVector3), Asura_Any_Type::s_xEmpty);

                        }
                    }
                    if (xMemberIt.GetData()->GetTargetGuid() == 999u) {


                        bool bTargetInFieldOfFire = false;
                        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xTargetIt = m_xTargets.BeginIteration();
                        while (xTargetIt.IsIterating()) {

                            if (pxTurret->IsPositionInFieldOfFire(xTargetIt.GetData()->GetBestKnowledgePosition())) {

                                bTargetInFieldOfFire = true;
                                break;
                            }
                            xTargetIt.Next();
                        }

                        if (bTargetInFieldOfFire) {

                            xMemberIt.GetData()->SetTargetGuid(xTargetIt.GetData()->GetGuid());
                            xMemberIt.GetData()->SetTargetPosition(xTargetIt.GetData()->GetBestKnowledgePosition());
                            pxActor->SetProperty(0x534da006, Asura_Any_Type(Asura_Guid_Wrapper(xMemberIt.GetData()->GetTargetGuid())), Asura_Any_Type::s_xEmpty);
                            pxActor->SetProperty(0xb3ff0e9b, Asura_Any_Type(xMemberIt.GetData()->GetTargetPosition()), Asura_Any_Type::s_xEmpty);

                        }
                    }
                }
                else {

                    xMemberIt.GetData()->SetCurrentRole(Asura_Enum_Wrapper(3, 0x443025F7));
                    xMemberIt.GetData()->SetTargetGuid(999u);
                    pxActor->SetProperty(0xddac0746, Asura_Any_Type(xMemberIt.GetData()->GetCurrentRole()), Asura_Any_Type::s_xEmpty);
                    pxActor->SetProperty(0x534da006, Asura_Any_Type(Asura_Guid_Wrapper(xMemberIt.GetData()->GetTargetGuid())), Asura_Any_Type::s_xEmpty);
                    pxActor->SetProperty(0xb3ff0e9b, Asura_Any_Type(Asura_Maths::ZeroVector3), Asura_Any_Type::s_xEmpty);
                }
            }
        }
    }




    if (GetTurretUseWeight() < 0.1f) { return; }




    if (m_uForcedTurretToUse != 999u) {



        if (m_uForcedTurretToUse != m_uTurretToUse) {

            Sniper2_SquadTurret *pxSquadTurret = GetSquadTurret(m_uForcedTurretToUse);
            if (pxSquadTurret && pxSquadTurret->GetAssignedUserGuid() == 999u) {

                m_uTurretToUse = m_uForcedTurretToUse;

            }
        }
        if (m_uForcedTurretToUse == m_uTurretToUse) {

            m_bShouldUpdateRoles = true;
            return;




        }
    }
    float fDistanceToNearestTurretSq = LargeFloat;
    unsigned int uBestTurretGuid = 999u;
    Asura_Hashed_List_It<Sniper2_ServerEntity_Turret> xTurretIt(Sniper2_ServerEntity_Turret::GetList(), true);
    for (; !xTurretIt.Done(); xTurretIt.Next()) {

        Sniper2_ServerEntity_Turret *pxTurret = xTurretIt.GetCurrent();



        if (pxTurret && pxTurret->IsEntityActive() && !pxTurret->IsDead() && pxTurret->GetOccupierGuid() == 999u) {

            bool bTargetInFieldOfFire = false;
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xTargetIt = m_xTargets.BeginIteration();
            while (xTargetIt.IsIterating()) {

                if (pxTurret->IsPositionInFieldOfFire(xTargetIt.GetData()->GetBestKnowledgePosition())) {

                    bTargetInFieldOfFire = true;
                    break;
                }
                xTargetIt.Next();
            }


            if (!bTargetInFieldOfFire) { continue; }

            Sniper2_SquadTurret *pxTurretData = GetSquadTurret(pxTurret->GetGuid());
            if (pxTurretData) {

                if (pxTurretData->GetAssignedUserGuid() != 999u) { continue; }

                if (Asura_Timers::GetLocalScaledTime() < pxTurret->GetTimeForNextOccupancy()) { continue; }



            }
            Asura_Hashed_List_It<Sniper2_ServerEntity_Actor> xAllActorsIt(Sniper2_ServerEntity_Actor::GetList(), true);
            while (!xAllActorsIt.Done()) {

                Sniper2_ServerEntity_Actor *pxTestActor = xAllActorsIt.GetCurrent();






                if (pxTestActor && pxTestActor->IsEntityActive() && !pxTestActor->IsDead() && pxTestActor->GetGuid() != pxTurret->GetGuid() && pxTestActor->IsAIActor() && pxTestActor->GetBrain() && pxTestActor->GetProjectBrain()->GetTurretToMountGuid() == pxTurret->GetGuid()) {


                    break;
                }
                xAllActorsIt.Next();
            }

            if (xAllActorsIt.Done()) {

                float fDistSq = (GetSquadPosition() - pxTurret->GetPosition()).MagnitudeSquared();
                if (fDistSq < fDistanceToNearestTurretSq) {

                    fDistanceToNearestTurretSq = fDistSq;
                    uBestTurretGuid = pxTurret->GetGuid();
                }
            }
        }
    }

    if (uBestTurretGuid != 999u) {


        m_uTurretToUse = uBestTurretGuid;
        SetShouldUpdateRoles(true);
    }
}
// match: 0x01640270
void Sniper2_ServerEntity_Squad_Infantry::PropagateVisionKnowledge(Sniper2_Knowledge *pxKnowledge, unsigned int uKnowledgeOwnerGuid)
{

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator(m_xMembers.BeginIteration()); xIterator.IsIterating(); xIterator.Next()) {

        const Sniper2_SquadMember *pxSquadMember = xIterator.GetData();

        if (pxSquadMember && pxSquadMember->GetGuid() != uKnowledgeOwnerGuid) {

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxSquadMember->GetGuid());

            if (pxActor) {

                Axon_Project_Brain *pxBrain = pxActor->GetProjectBrain();
                Sniper2_Knowledge_System_Actor *pxKnowledgeSystem = (pxBrain == NULL) ? NULL : pxBrain->GetActorKnowledgeSystem();
                Sniper2_Sense_Vision_Actor *pxVisionSense = (pxKnowledgeSystem == NULL) ? NULL : pxKnowledgeSystem->GetActorVisionSense();

                if (pxVisionSense) {

                    if (!pxVisionSense->DoesHaveMoreRecentKnowledgeOf(pxKnowledge->GetGuid(), pxKnowledge->m_fAge)) {

                        pxKnowledge->m_uPropagatedFrom = uKnowledgeOwnerGuid;
                        pxVisionSense->AddNewKnowledgeToList(pxKnowledge);
                        pxKnowledge->m_uPropagatedFrom = 999u;
                    }
                }
            }
        }
    }
}
// match: 0x01640470
void Sniper2_ServerEntity_Squad_Infantry::PropagateHearingKnowledge(Sniper2_Knowledge *pxKnowledge, unsigned int uKnowledgeOwnerGuid)
{

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator(m_xMembers.BeginIteration()); xIterator.IsIterating(); xIterator.Next()) {

        const Sniper2_SquadMember *pxSquadMember = xIterator.GetData();

        if (pxSquadMember && pxSquadMember->GetGuid() != uKnowledgeOwnerGuid) {

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxSquadMember->GetGuid());

            if (pxActor) {

                Axon_Project_Brain *pxBrain = pxActor->GetProjectBrain();
                Sniper2_Knowledge_System_Actor *pxKnowledgeSystem = (pxBrain == NULL) ? NULL : pxBrain->GetActorKnowledgeSystem();
                Sniper2_Sense_Hearing_Actor *pxHearingSense = (pxKnowledgeSystem == NULL) ? NULL : pxKnowledgeSystem->GetActorHearingSense();

                if (pxHearingSense) {

                    if (!pxHearingSense->DoesHaveMoreRecentKnowledgeOf(pxKnowledge->GetGuid(), pxKnowledge->m_fAge)) {

                        pxKnowledge->m_uPropagatedFrom = uKnowledgeOwnerGuid;
                        pxHearingSense->AddNewKnowledgeToList(pxKnowledge);
                        pxKnowledge->m_uPropagatedFrom = 999u;
                    }
                }
            }
        }
    }
}
// match: 0x01640670
void Sniper2_ServerEntity_Squad_Infantry::UpdateCullOldVisitedNodesFromSeachedList()
{
    const float fCullTime = Asura_Timers::GetLocalScaledTime() - m_fCullSearchedNodesTime;

    while (m_xSearchedNodes.GetFront() && m_xSearchedNodes.GetFront()->GetValue2() < fCullTime) {

        m_xSearchedNodes.PopFront();
    }
}
// match: 0x01640720
bool Sniper2_ServerEntity_Squad_Infantry::IsNodeInSearchedList(const unsigned int uNodeGuid) const
{
    if (m_xSearchedNodes.IsEmpty()) {

        return false;

    }
    for (SearchedNodesConstIter xIter = m_xSearchedNodes.BeginIteration(); xIter.IsIterating(); xIter.Next()) {

        const unsigned int uThisNodeGuid = xIter.GetData().GetValue1();

        if (uThisNodeGuid == uNodeGuid) {


            return true;
        }
    }

    return false;
}
// match: 0x01640830
void Sniper2_ServerEntity_Squad_Infantry::AddNodeToSearchedList(const unsigned int uNodeGuid)
{
    if (!m_xSearchedNodes.IsEmpty()) {

        for (SearchedNodesConstIter xIter = m_xSearchedNodes.BeginIteration(); xIter.IsIterating(); xIter.Next()) {

            const unsigned int uThisNodeGuid = xIter.GetData().GetValue1();

            if (uThisNodeGuid == uNodeGuid) {


                return;
            }
        }


    }
    Asura_Pair<unsigned int, float> xNewEntry(uNodeGuid, Asura_Timers::GetLocalScaledTime());

    m_xSearchedNodes.PushBack(xNewEntry);
}
// match: 0x01640990
float Sniper2_ServerEntity_Squad_Infantry::GetTurretUseWeight() const
{
    if (m_bUseCoopParams) {

        return m_fTurretuseWeight_Coop;

    }
    return m_fTurretUseWeight;
}
