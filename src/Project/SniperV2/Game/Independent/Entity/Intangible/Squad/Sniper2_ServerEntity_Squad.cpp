#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad.h"
#include "BehaviourTrees/Sniper2_BehaviourTree_Types.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Mempool.h"
#include "Core/Asura_Timers.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Debugging/Asura_Logfile.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Entity/StaticMessages/Intangible/Squad/Sniper2_Message_SetSquadRoleLimit.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_Settings.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A368BC
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A368C0
static float dbg_fTargetTimeout = 240.0f;
// data: 0x01A368C4
static int dbg_iMinNumberOfElitesForCoordination = 3;
// data: 0x01A368C8
static float dbg_fMinTimeBetweenGrenadeThrows = 5.0f;
// data: 0x01A368CC
static float dbg_fMinTimeBetweenTargetReevaluation = 5.0f;
// data: 0x01A368D0
unsigned int Sniper2_ServerEntity_Squad::s_uSquadInfoRenderingGuid = 999u;
// data: 0x01A368D4
const char *s_aszSniper2SquadRoleStrings[5] = {
    "Closer",
    "Attacker",
    "Distracted",
    "Other",
    "Flanker"
};
// data: 0x01E66088
Asura_Hashed_List<Sniper2_ServerEntity_Squad> Sniper2_ServerEntity_Squad::s_xList(12, false);





































// match: 0x0162FAD0
Sniper2_SquadMember::Sniper2_SquadMember()
    : m_uGuid(999u)
    , m_uTargetGuid(999u)
    , m_fThreatAge(LargeFloat)
    , m_fDistToThreat(LargeFloat)
    , m_xThreatPosition(Asura_Maths::ZeroVector3)
    , m_iTargetKnowledgeSenseType(-1)
    , m_pxActor(NULL)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_xCurrentRole(3, 0x443025F7)
    , m_uTransientFlags(0u)
{

}
// match: 0x0162FC80
void Sniper2_SquadMember::Reset()
{
    m_uTargetGuid = 999u;
}
// match: 0x0162FCD0
void Sniper2_SquadMember::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 2u;

    xStream << m_uGuid;
    xStream << m_uTargetGuid;
    xStream << m_fThreatAge;
    xStream << m_xThreatPosition;
    xStream << m_fDistToThreat;
    xStream << m_iTargetKnowledgeSenseType;
}
// match: 0x0162FDA0
void Sniper2_SquadMember::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(2u)) {

        ASURA_ASSERTF(false, "Sniper2_SquadTarget::ReadFromChunkStream() - invalid version %u", xReadHelper.GetVersion());
    }

    xReadHelper.Read(1u, m_uGuid);
    xReadHelper.Read(1u, m_uTargetGuid);

    unsigned int uAttackeeGuid;
    xReadHelper.ReadOld(1u, 2u, uAttackeeGuid);

    float fHealthFraction;
    xReadHelper.ReadOld(1u, 2u, fHealthFraction);

    bool bDistracted;
    xReadHelper.ReadOld(1u, 2u, bDistracted);

    xReadHelper.Read(1u, m_fThreatAge);
    xReadHelper.Read(1u, m_xThreatPosition);
    xReadHelper.Read(1u, m_fDistToThreat);
    xReadHelper.Read(1u, m_iTargetKnowledgeSenseType);
}
// match: 0x0162FFF0
void Sniper2_SquadMember::Update()
{
    m_bHasRequestedRoleChange = 0;
    m_bIsPriorityTarget = 0;
    m_pxActor = Sniper2_ServerEntity_Actor::FindEntity(GetGuid());
    if (m_pxActor != NULL) {

        m_xPosition = m_pxActor->GetPosition();

        Asura_Any_Type xAny;
        if (m_pxActor->GetProperty(0x175a5bc7, xAny, Asura_Any_Type::s_xEmpty)) {

            xAny.CopyTo(m_xCurrentRole);
        }

        if (m_pxActor->GetProperty(0x482d5a9e, xAny, Asura_Any_Type::s_xEmpty)) {

            bool bHappyWithRole = true;
            xAny.CopyTo(bHappyWithRole);
            m_bHasRequestedRoleChange = !bHappyWithRole;
        }

        if (m_pxActor->GetProjectBrain() && m_pxActor->GetProjectBrain()->GetActorKnowledgeSystem()) {

            m_bIsPriorityTarget = m_pxActor->GetProjectBrain()->GetActorKnowledgeSystem()->IsPriorityTarget(m_uTargetGuid);
        }
    }
    else {

        m_xPosition = Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat);
        m_xCurrentRole = Asura_Enum_Wrapper(3, 0x443025F7);
    }
}
// match: 0x01630380
void Sniper2_SquadMember::ResetKnowledgeData()
{
    m_fThreatAge = LargeFloat;
    m_fDistToThreat = LargeFloat;
    m_xThreatPosition = Asura_Maths::ZeroVector3;
    m_iTargetKnowledgeSenseType = -1;
}

// match: 0x01630410
void Sniper2_SquadMember::UpdateKnowledgeOfTarget(const Sniper2_SquadTarget *pxTarget) const
{
    if (pxTarget == NULL) { return; }



    if (GetTargetGuid() != 999u && GetTargetGuid() != pxTarget->GetGuid()) { return; }

    if (pxTarget->GetSourceOfKnowledge() == GetGuid()) { return; }

    Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(GetGuid());
    if (pxActor != NULL && pxActor->GetProjectBrain()) {

        const Sniper2_Knowledge *pxExistingKnowledge = pxActor->GetProjectBrain()->GetKnowledgeOfActor(pxTarget->GetGuid());
        if (pxExistingKnowledge == NULL) {

            if (pxTarget->GetBestKnowledgeSenseType() == 0) {

                pxActor->GetProjectBrain()->CreateVisionKnowledgeOfTarget(pxTarget->GetGuid(), pxTarget->GetBestKnowledgePosition(), pxTarget->GetBestKnowledgeFootPosition());
            }
            else {


                unsigned int uSoundType = 0x10002;
                if (pxTarget->GetBestKnowledgeSoundID() == 0u) {

                    uSoundType = 2u;
                }




                pxActor->GetProjectBrain()->CreateHearingKnowledgeOfTarget(pxTarget->GetGuid(), pxTarget->GetBestKnowledgePosition(), uSoundType, pxTarget->GetBestKnowledgeSoundID());
            }
        }
        else {

            pxActor->GetProjectBrain()->UpdateKnowledgeOfTarget(pxTarget);
        }
    }
}





// match: 0x01630620
void Sniper2_SquadTarget::Update()
{


    if (m_uGuid != 999u) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_uGuid);
        if (pxActor != NULL) {


            if (m_xOwnerSquad.GetSquadAllegianceBPHashID() != pxActor->GetAllegianceBPHashID() && (pxActor->IsDead() || !pxActor->IsEntityActive() || pxActor->IsEntityFrozen())) {

                m_bToBeDeleted = true;
            }
        }
        else {


            m_bToBeDeleted = true;
        }
    }

    if (!m_xOwnerSquad.GetNumSquadMembers()) {

        m_bToBeDeleted = true;
    }
    else {



        float fMaxTime = dbg_fTargetTimeout;
        if (!m_xOwnerSquad.ShouldMemberDiscardKnowledge()) {

            fMaxTime = LargeFloat;
        }
        else {

            Sniper2_ServerEntity_Actor *pxActorWhoProvidedKnowledge = Sniper2_ServerEntity_Actor::FindEntity(GetSourceOfKnowledge());
            if (pxActorWhoProvidedKnowledge != NULL && pxActorWhoProvidedKnowledge->GetProjectBrain() && pxActorWhoProvidedKnowledge->GetProjectBrain()->GetActorKnowledgeSystem()) {

                if (GetBestKnowledgeSenseType() == 0) {

                    fMaxTime = pxActorWhoProvidedKnowledge->GetProjectBrain()->GetActorKnowledgeSystem()->GetSettings().GetMaxAgeForVision();
                }
                else {

                    fMaxTime = pxActorWhoProvidedKnowledge->GetProjectBrain()->GetActorKnowledgeSystem()->GetSettings().GetMaxAgeForHearing();
                }
            }
        }

        if (Asura_Timers::GetLocalScaledTime() - GetBestKnowledgeTime() > fMaxTime) {

            m_bToBeDeleted = true;
        }
    }

    if (!m_bToBeDeleted) {

        Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIt = m_xOwnerSquad.GetMemberCollection().BeginIteration();
        while (xIt.IsIterating()) {

            const Sniper2_SquadMember *pxMember = xIt.GetData();
            if (pxMember != NULL) {

                pxMember->UpdateKnowledgeOfTarget(this);
            }
            xIt.Next();
        }
    }
}

// match: 0x01630960
void Sniper2_SquadTarget::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 5u;

    xStream << m_uGuid;

    xStream << m_fBestKnowledgeTime;
    xStream << m_xBestKnowledgePosition;
    xStream << m_xBestKnowledgeFootPosition;
    xStream << m_iBestKnowledgeSenseType;
    xStream << m_uSourceOfKnowledge;
    xStream << m_uSoundID;
}
// match: 0x01630A40
void Sniper2_SquadTarget::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);

    xReadHelper.ReadAndCheckVersion(5u);

    xReadHelper.Read(1u, m_uGuid);

    unsigned int uNumAttackers;
    xReadHelper.ReadOld(1u, 4u, uNumAttackers);
    unsigned int uNumTargeters;
    xReadHelper.ReadOld(1u, 4u, uNumTargeters);
    xReadHelper.Read(1u, m_fBestKnowledgeTime);
    xReadHelper.Read(1u, m_xBestKnowledgePosition);
    xReadHelper.Read(3u, m_xBestKnowledgeFootPosition);
    xReadHelper.Read(1u, m_iBestKnowledgeSenseType);
    xReadHelper.Read(2u, m_uSourceOfKnowledge);
    xReadHelper.Read(5u, m_uSoundID);
}

// match: 0x01630BF0
void Sniper2_SquadTarget::UpdateTargetsBestKnowledgeData(const Sniper2_Knowledge *pxKnowledge, unsigned int uSourceOfKnowledge)
{




    const float fKnowledgeTime = Asura_Timers::GetLocalScaledTime() - pxKnowledge->m_fAge;

    if (fKnowledgeTime > GetBestKnowledgeTime()) {


        SetSourceOfKnowledge(uSourceOfKnowledge);
        SetBestKnowledgePosition(pxKnowledge->m_xPosition);
        SetBestKnowledgeFootPosition(pxKnowledge->m_xFootPosition);
        SetBestKnowledgeSenseType(pxKnowledge->m_iSenseID);
        SetBestKnowledgeTime(fKnowledgeTime);
        SetBestKnowledgeSoundID(pxKnowledge->m_uSourceUniqueID);
    }

}






// match: 0x01630ED0
Sniper2_ServerEntity_Squad::Sniper2_ServerEntity_Squad(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_xMembers()
    , m_xTargets()
    , m_bUseCoopParams(false)
    , m_xSquadPosition(Asura_Maths::ZeroVector3)
    , m_uSquadAllegianceBPHashID(0u)
    , m_fGrenadeThrowTimer(0.0f)
    , m_fTargetReevalutionTimer(Asura_Timers::GetLocalScaledTime())
    , m_uFlags(0u)
    , m_iMaxFlankers_Coop(0)
    , m_iMaxClosers_Coop(0)
{

    SetNeverUpdateClient();


    m_xTargets.Reserve(8u);
    m_xMembers.Reserve(8u);


    for (int i = 0; i < 5; ++i) {

        m_aiSquadRoleLimits[i] = -1;
    }
    m_aiSquadRoleLimits[4] = 0;
    m_aiSquadRoleLimits[0] = 0;

    m_bCanPoint = 1;

    s_xList.AddToList(this, true);
}






// match: 0x01631240
Sniper2_ServerEntity_Squad::~Sniper2_ServerEntity_Squad()
{
    s_xList.RemoveFromList(this);
}






// match: 0x016312D0
void Sniper2_ServerEntity_Squad::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << 5;


    Asura_Entity_Server::WriteToChunkStream(xStream);


    xStream << m_xMembers.GetSize();
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        const Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
        ASURA_ASSERT(pxSquadMember, "Sniper2_ServerEntity_Squad::WriteToChunkStream() - invalid Sniper2_SquadMember from vector");
        if (pxSquadMember != NULL) {

            pxSquadMember->WriteToChunkStream(xStream);
        }
    }


    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> uFlagsWrapper(m_uFlags);
    uFlagsWrapper.Add(m_bIsDefaultSquad, 1u);
    uFlagsWrapper.Add(m_bEliminatedEventSent, 1u);
    uFlagsWrapper.Add(m_bHasHadMembers, 1u);
    uFlagsWrapper.Add(m_bShouldUpdateRoles, 1u);
    uFlagsWrapper.Add(m_bDontDiscardKnowledge, 1u);
    uFlagsWrapper.Add(m_bDontDiscardKnowledge_Coop, 1u);
    uFlagsWrapper.Add(m_bCanPoint, 1u);
    xStream << uFlagsWrapper;


    xStream << m_xTargets.GetSize();
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xIterator = m_xTargets.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        const Sniper2_SquadTarget *pxSquadTarget = xIterator.GetData();
        ASURA_ASSERT(pxSquadTarget, "Sniper2_ServerEntity_Squad::WriteToChunkStream() - invalid SquadTarget from vector");
        if (pxSquadTarget != NULL) {

            pxSquadTarget->WriteToChunkStream(xStream);
        }
    }


    xStream << 5;
    Asura_WriteToStream_Array_Wrapper<int> xWrapper(5u, m_aiSquadRoleLimits);
    xStream << xWrapper;


    xStream << m_uSquadAllegianceBPHashID;


    xStream << m_fGrenadeThrowTimer;


    xStream << m_bUseCoopParams;
    xStream << m_iMaxClosers_Coop;
    xStream << m_iMaxFlankers_Coop;
}






// match: 0x01631710
void Sniper2_ServerEntity_Squad::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);


    xReadHelper.ReadAndCheckVersion(5u);


    Asura_Entity_Server::ReadFromChunkStream(xStream);


    unsigned int uNumMembers = 0u;
    xReadHelper.Read(0u, uNumMembers);

    unsigned int uReserveSize = ((uNumMembers / 8u) + 1u) * 8u;
    m_xMembers.Reserve(uReserveSize);
    for (unsigned int uCount = 0u; uCount < uNumMembers; ++uCount) {

        Sniper2_SquadMember *pxSquadMember = AllocateMemberData();
        pxSquadMember->ReadFromChunkStream(xStream);
        m_xMembers.PushBack(pxSquadMember);
    }


    Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> uFlagsWrapper(m_uFlags);
    xReadHelper.Read(0u, uFlagsWrapper);


    unsigned int uNumTargets = 0u;
    xReadHelper.Read(0u, uNumTargets);

    uReserveSize = ((uNumTargets / 8u) + 1u) * 8u;
    m_xTargets.Reserve(uReserveSize);

    for (unsigned int uCount = 0u; uCount < uNumTargets; ++uCount) {

        Sniper2_SquadTarget *pxSquadTarget = AllocateTargetData();
        if (pxSquadTarget != NULL) {

            pxSquadTarget->ReadFromChunkStream(xStream);
            m_xTargets.PushBack(pxSquadTarget);
        }
    }


    unsigned int uNumRoles;
    xReadHelper.Read(2u, uNumRoles, 5u);
    Asura_ReadFromStream_Array_Wrapper<int> xArrayWrapper(uNumRoles, m_aiSquadRoleLimits);
    xReadHelper.Read(2u, xArrayWrapper);



    if (xReadHelper.GetVersion() < 2u) {

        unsigned int uAttackerLimit = 1u;
        unsigned int uTargeterLimit = 0u;
        xReadHelper.ReadOld(0u, 2u, uAttackerLimit);
        xReadHelper.ReadOld(0u, 2u, uTargeterLimit);


        m_aiSquadRoleLimits[0] = uTargeterLimit;
    }


    xReadHelper.Read(1u, m_uSquadAllegianceBPHashID);

    xReadHelper.Read(3u, m_fGrenadeThrowTimer, 0.0f);


    xReadHelper.Read(4u, m_bUseCoopParams);
    xReadHelper.Read(4u, m_iMaxClosers_Coop);
    xReadHelper.Read(4u, m_iMaxFlankers_Coop);
}






// match: 0x01631B70
void Sniper2_ServerEntity_Squad::PostLoadInitialise()
{
    Asura_Entity_Server::PostLoadInitialise();



    m_bCanPoint = 1;
}







// match: 0x01631BE0
bool Sniper2_ServerEntity_Squad::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {




    case 3: {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
        while (xIterator.IsIterating()) {

            const Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
            if (pxSquadMember != NULL) {

                Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxSquadMember->GetGuid());
                if (pxActor != NULL && !pxActor->IsDead() && !pxActor->IsControlledByAnyPlayer()) {


                    pxActor->HandleMessage(pxMessage);
                }
            }
            xIterator.Next();
        }

        return Asura_Entity_Server::HandleMessage(pxMessage);
    }



    case 4: {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
        while (xIterator.IsIterating()) {

            const Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
            if (pxSquadMember != NULL) {

                Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxSquadMember->GetGuid());
                if (pxActor != NULL && !pxActor->IsControlledByAnyPlayer()) {


                    pxActor->HandleMessage(pxMessage);
                }
            }
            xIterator.Next();
        }


        ClearAllTargets();

        return Asura_Entity_Server::HandleMessage(pxMessage);
    }




    case 0x8008: {
        const Sniper2_Message_Squad_AddOrRemove_Member *pxData = static_cast<const Sniper2_Message_Squad_AddOrRemove_Member *>(pxMessage->GetData());

        if (pxData != NULL) {


            if (pxData->m_bAdd && IsMemberOfSquad(pxData->m_uGuidOfEntity)) {

                return true;
            }

            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxData->m_uGuidOfEntity);
            if (pxActor != NULL) {

                if (pxData->m_bAdd) {

                    if (CanBeAddedToThisSquad(pxData->m_uGuidOfEntity)) {


                        if (pxActor->GetSquadGuid() != 999u) {


                            Sniper2_ServerEntity_Squad *pxSquad = FindEntity(pxActor->GetSquadGuid());

                            if (pxSquad != NULL) {

                                pxSquad->RemoveMember(pxData->m_uGuidOfEntity);
                            }
                        }

                        AddMember(pxData->m_uGuidOfEntity);
                    }
                    else {




                        ASURA_ASSERT(false, "Sniper2_ServerEntity_Squad::HandleMessage,\nSNIPER2_MSGID_ADD_OR_REMOVE_SQUAD_MEMBER - \n an entity that is not a quadruped is tryingto be added to a quadruped squad, denying addition\n check you tools setups");

                        return true;
                    }
                }
                else {


                    if (IsMemberOfSquad(pxData->m_uGuidOfEntity)) {

                        RemoveMember(pxData->m_uGuidOfEntity);
                    }
                }
            }
        }
        return true;
    }



    case 0x801A: {
        const Sniper2_Message_SetSquadRoleLimit *pxData = static_cast<const Sniper2_Message_SetSquadRoleLimit *>(pxMessage->GetData());
        if (pxData != NULL && pxData->GetRole() < 5) {

            if (m_aiSquadRoleLimits[pxData->GetRole()] != pxData->GetLimit()) {

                m_aiSquadRoleLimits[pxData->GetRole()] = pxData->GetLimit();
                m_bShouldUpdateRoles = 1;
            }
        }
        return true;
    }


    case 104:
    case 0x8009:
    case 0x800A:
    case 0x800B:
    case 0x800C:
    case 0x801B:
    case 0x801C: {
        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration();
            xMemberIt.IsIterating();
            xMemberIt.Next()) {

            Sniper2_SquadMember *pxMember = xMemberIt.GetData();
            if (pxMember != NULL) {

                Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxMember->GetGuid());
                if (pxActor != NULL) {

                    pxActor->HandleMessage(pxMessage);
                }
            }
        }
        return true;
    }




    default:
        return Asura_Entity_Server::HandleMessage(pxMessage);
    }

}






// match: 0x01632390
void Sniper2_ServerEntity_Squad::Update()
{
    Asura_Entity::Update();

    UpdateTransientData();

    UpdateSquadPosition();


    if (!m_bHasHadMembers && GetNumSquadMembers() > 0) {

        SetHasHadMembers(true);
    }

    UpdateSquadTargets();


    m_fGrenadeThrowTimer -= Asura_Timers::GetGameTimeSlice();
    if (m_fGrenadeThrowTimer < 0.0f) {

        m_fGrenadeThrowTimer = 0.0f;
    }


    if (!m_bShouldUpdateRoles) {

        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration(); xMemberIt.IsIterating(); xMemberIt.Next()) {

            if (xMemberIt.GetData()->HasRequestedRoleChange()) {

                m_bShouldUpdateRoles = 1;
                break;
            }
        }
    }

    if (!m_bShouldUpdateRoles) {

        if (Asura_Timers::GetLocalScaledTime() > m_fTargetReevalutionTimer + dbg_fMinTimeBetweenTargetReevaluation) {

            m_bShouldUpdateRoles = 1;
        }
    }

    if (m_bShouldUpdateRoles) {

        UpdateSquadRoles();
        m_bShouldUpdateRoles = 0;
    }
}
// match: 0x01632670
void Sniper2_ServerEntity_Squad::UpdateSquadTargets()
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xIterator = m_xTargets.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {

        Sniper2_SquadTarget *pxSquadTarget = xIterator.GetData();
        if (pxSquadTarget != NULL) {

            pxSquadTarget->Update();
        }
    }


    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xDeletionIterator = m_xTargets.BeginIteration();
    while (!xDeletionIterator.IsDone()) {

        Sniper2_SquadTarget *pxSquadTarget = xDeletionIterator.GetData();
        if (pxSquadTarget != NULL && pxSquadTarget->IsToBeDeleted()) {

            RemoveTargetFromCollection(xDeletionIterator);
        }
        else {

            xDeletionIterator.Next();
        }
    }
}
// match: 0x01632830
void Sniper2_ServerEntity_Squad::UpdateSquadRoles()
{
    if (!m_xMembers.GetSize()) { return; }
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration();
        xMemberIt.IsIterating();
        xMemberIt.Next()) {
        Sniper2_SquadMember *pxSquadMember = xMemberIt.GetData();
        if (pxSquadMember != NULL) {
            if (pxSquadMember->GetCurrentRole().GetValue() == 2) {
                continue;
            }
            Sniper2_ServerEntity_Actor *pxMember = pxSquadMember->GetActor();
            if (pxMember == NULL) {
                continue;
            }
            if (pxMember->IsPlayer() || pxMember->IsAISniper()) {
                continue;
            }
            if (pxSquadMember->GetTargetGuid() != 999u) {
                Sniper2_SquadTarget *pxTarget = GetSquadTarget(pxSquadMember->GetTargetGuid());
                if (pxTarget == NULL) {
                    pxSquadMember->SetTargetGuid(999u);
                    pxSquadMember->SetCurrentRole(Asura_Enum_Wrapper(3, 0x443025F7));
                }
            }
            const bool bReevaluateExistingTargets = (m_fTargetReevalutionTimer + dbg_fMinTimeBetweenTargetReevaluation < Asura_Timers::GetLocalScaledTime())
                && pxSquadMember->GetCurrentRole().GetValue() != 4
                && pxSquadMember->GetCurrentRole().GetValue() != 2;
            if (pxSquadMember->GetTargetGuid() == 999u || bReevaluateExistingTargets) {
                float fBestDistSq = LargeFloat;
                unsigned int uBestTarget = 999u;
                bool bBestTargetIsPriority = false;
                for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xTargetIt = m_xTargets.BeginIteration();
                    xTargetIt.IsIterating();
                    xTargetIt.Next()) {
                    Sniper2_SquadTarget *pxTarget = xTargetIt.GetData();
                    if (pxTarget != NULL) {
                        bool bNewTargetIsPriority = false;
                        if (pxSquadMember->GetActor() && pxSquadMember->GetActor()->GetProjectBrain() && pxSquadMember->GetActor()->GetProjectBrain()->GetActorKnowledgeSystem()) {
                            if (pxSquadMember->GetActor()->GetProjectBrain()->GetActorKnowledgeSystem()->ShouldIgnoreTarget(pxTarget->GetGuid())) {
                                continue;
                            }
                            if (pxSquadMember->GetActor()->GetProjectBrain()->GetActorKnowledgeSystem()->IsPriorityTarget(pxTarget->GetGuid())) {
                                bNewTargetIsPriority = true;
                            }
                        }
                        bool bCloserTarget = false;
                        const float fDistSq = (pxTarget->GetBestKnowledgeFootPosition() - pxSquadMember->GetPosition()).MagnitudeSquared();
                        if (fDistSq < fBestDistSq) {
                            bCloserTarget = true;
                        }
                        if (!bBestTargetIsPriority) {
                            if (bCloserTarget) {
                                fBestDistSq = fDistSq;
                                uBestTarget = pxTarget->GetGuid();
                                bBestTargetIsPriority = bNewTargetIsPriority;
                            }
                            else if (bNewTargetIsPriority) {
                                fBestDistSq = fDistSq;
                                uBestTarget = pxTarget->GetGuid();
                                bBestTargetIsPriority = bNewTargetIsPriority;
                            }
                        }
                        else {
                            if (bNewTargetIsPriority && bCloserTarget) {
                                fBestDistSq = fDistSq;
                                uBestTarget = pxTarget->GetGuid();
                                bBestTargetIsPriority = bNewTargetIsPriority;
                            }
                        }
                    }
                }
                if (uBestTarget != 999u && pxSquadMember->GetTargetGuid() != 999u && uBestTarget != pxSquadMember->GetTargetGuid()) {
                    const Sniper2_SquadTarget *pxExistingTarget = GetSquadTarget(pxSquadMember->GetTargetGuid());
                    if (pxExistingTarget != NULL) {
                        const float fDistSq = (pxExistingTarget->GetBestKnowledgeFootPosition() - pxSquadMember->GetPosition()).MagnitudeSquared();
                        if (fBestDistSq > fDistSq * 0.75f) {
                            uBestTarget = pxSquadMember->GetTargetGuid();
                        }
                    }
                }
                if (uBestTarget != 999u) {
                    pxSquadMember->SetTargetGuid(uBestTarget);
                    pxSquadMember->SetCurrentRole(Asura_Enum_Wrapper(3, 0x443025F7));
                }
            }
        }
    }
    m_fTargetReevalutionTimer = Asura_Timers::GetLocalScaledTime();
    Asura_Collection_Vector<Sniper2_SquadMember *> xTargeters(m_xMembers.GetSize(), NULL);
    Asura_Collection_Vector<Sniper2_SquadMember *> xEliteClosers(m_xMembers.GetSize(), NULL);
    Asura_Collection_Vector<Sniper2_SquadMember *> xEliteAttackers(m_xMembers.GetSize(), NULL);

    const int iNumClosersPerTarget = (m_xTargets.GetSize() > 0)
        ? ((GetMaxClosers() != -1) ? Asura_Maths::FloatToInt_Ceil(static_cast<float>(GetMaxClosers()) / static_cast<float>(m_xTargets.GetSize())) : m_xMembers.GetSize())
        : 0;
    const int iNumFlankersPerTarget = (m_xTargets.GetSize() > 0)
        ? ((GetMaxFlankers() != -1) ? Asura_Maths::FloatToInt_Ceil(static_cast<float>(GetMaxFlankers()) / static_cast<float>(m_xTargets.GetSize())) : m_xMembers.GetSize())
        : 0;

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xTargetIt = m_xTargets.BeginIteration();
        xTargetIt.IsIterating();
        xTargetIt.Next()) {
        Sniper2_SquadTarget *pxTarget = xTargetIt.GetData();
        if (pxTarget != NULL) {
            int iNumHappyClosers = 0;
            int iNumHappyClosersForTarget = 0;
            int iNumUnhappyClosers = 0;
            int iNumUnhappyClosersForTarget = 0;
            int iNumAttackers = 0;
            int iNumAttackersForTarget = 0;
            int iNumFlankers = 0;
            int iNumFlankersForTarget = 0;
            int iNumElitesForTarget = 0;
            int iNumUnhappyElitesForTarget = 0;
            xTargeters.Clear();
            xEliteClosers.Clear();
            xEliteAttackers.Clear();
            for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration();
                xMemberIt.IsIterating();
                xMemberIt.Next()) {
                Sniper2_SquadMember *pxMember = xMemberIt.GetData();
                if (pxMember != NULL && pxMember->GetActor() && pxMember->GetCurrentRole().GetValue() != 2) {
                    if (pxMember->GetActor()->IsElite() && pxMember->GetTargetGuid() == pxTarget->GetGuid()) {
                        ++iNumElitesForTarget;
                        if (pxMember->HasRequestedRoleChange()) {
                            ++iNumUnhappyElitesForTarget;
                        }
                        if (pxMember->GetCurrentRole().GetValue() == 0) {
                            xEliteClosers.PushBack(pxMember);
                        }
                        else {
                            xEliteAttackers.PushBack(pxMember);
                        }
                    }
                    switch (pxMember->GetCurrentRole().GetValue()) {
                    case 1:
                        ++iNumAttackers;
                        if (pxMember->GetTargetGuid() == pxTarget->GetGuid()) {
                            ++iNumAttackersForTarget;
                        }
                        break;
                    case 4:
                        ++iNumFlankers;
                        if (pxMember->GetTargetGuid() == pxTarget->GetGuid()) {
                            ++iNumFlankersForTarget;
                        }
                        break;
                    case 0:
                        if (pxMember->HasRequestedRoleChange()) {
                            ++iNumUnhappyClosers;
                            if (pxMember->GetTargetGuid() == pxTarget->GetGuid()) {
                                ++iNumUnhappyClosersForTarget;
                            }
                        }
                        else {
                            ++iNumHappyClosers;
                            if (pxMember->GetTargetGuid() == pxTarget->GetGuid()) {
                                ++iNumHappyClosersForTarget;
                            }
                        }
                        break;
                    default:
                        break;
                    }
                    xTargeters.PushBack(pxMember);
                }
            }
            if (xTargeters.GetSize() > 0) {
                bool bDoCoordination = false;
                if (iNumElitesForTarget >= dbg_iMinNumberOfElitesForCoordination) {
                    bDoCoordination = true;
                    const int iMaxNumberOfClosers = iNumElitesForTarget / 3;
                    if (iNumUnhappyElitesForTarget > 0) {
                        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xCloserIt = xEliteClosers.BeginIteration();
                        while (xCloserIt.IsIterating()) {
                            Sniper2_SquadMember *pxCurrentMember = xCloserIt.GetData();
                            if (pxCurrentMember->GetActor() && pxCurrentMember->HasRequestedRoleChange()) {
                                pxCurrentMember->SetCurrentRole(Asura_Enum_Wrapper(1, 0x443025F7));
                                pxCurrentMember->ResetRoleChangeRequest();
                                pxCurrentMember->GetActor()->GetProjectBrain()->ResetToBeingContentWithRole();
                                xEliteAttackers.PushBack(pxCurrentMember);
                                xEliteClosers.Erase(xCloserIt);
                            }
                            else {
                                xCloserIt.Next();
                            }
                        }
                    }
                    while (xEliteClosers.GetSize() < static_cast<unsigned int>(iMaxNumberOfClosers)) {
                        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xBestAttacker = xEliteAttackers.GetEnd();
                        float fGreatestDistanceSq = 0.0f;
                        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xAttackerIt = xEliteAttackers.BeginIteration();
                            xAttackerIt.IsIterating();
                            xAttackerIt.Next()) {
                            if (xAttackerIt.GetData()->HasRequestedRoleChange()) {
                                xBestAttacker = xAttackerIt;
                                break;
                            }
                            const float fDistSq = (pxTarget->GetBestKnowledgeFootPosition() - xAttackerIt.GetData()->GetPosition()).MagnitudeSquared();
                            if (fDistSq > fGreatestDistanceSq) {
                                xBestAttacker = xAttackerIt;
                                fGreatestDistanceSq = fDistSq;
                            }
                        }
                        if (xBestAttacker.IsValid()) {
                            xBestAttacker.GetData()->SetCurrentRole(Asura_Enum_Wrapper(0, 0x443025F7));
                            xBestAttacker.GetData()->ResetRoleChangeRequest();
                            xEliteClosers.PushBack(xBestAttacker.GetData());
                            xEliteAttackers.Erase(xBestAttacker);
                        }
                        else {
                            break;
                        }
                    }
                    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xAttackerIt = xEliteAttackers.BeginIteration();
                        xAttackerIt.IsIterating();
                        xAttackerIt.Next()) {
                        xAttackerIt.GetData()->SetCurrentRole(Asura_Enum_Wrapper(1, 0x443025F7));
                    }
                }
                if (iNumClosersPerTarget > 0) {
                    int iNumClosersSelected = iNumHappyClosers;
                    int iNumClosersSelectedForTarget = iNumHappyClosersForTarget;
                    while (iNumClosersSelectedForTarget < iNumClosersPerTarget && (iNumClosersSelected < GetMaxClosers() || GetMaxClosers() == -1)) {
                        float fBestDistSq = LargeFloat;
                        float fBestPreferredDistSq = LargeFloat;
                        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xClosestTargeter = xTargeters.GetEnd();
                        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xClosestPreferredTargeter = xTargeters.GetEnd();
                        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xTargeterIt = xTargeters.BeginIteration();
                            xTargeterIt.IsIterating();
                            xTargeterIt.Next()) {
                            Sniper2_SquadMember *pxMember = xTargeterIt.GetData();
                            if (pxMember != NULL) {
                                SNIPER2_SQUADROLE eCurrentRole = static_cast<SNIPER2_SQUADROLE>(pxMember->GetCurrentRole().GetValue());
                                if (eCurrentRole == SNIPER2_SQUADROLE_DISTRACTED || eCurrentRole == SNIPER2_SQUADROLE_FLANKER || eCurrentRole == SNIPER2_SQUADROLE_CLOSER || (bDoCoordination && pxMember->GetActor()->IsElite())) {
                                    continue;
                                }
                                const float fDistSq = (pxTarget->GetBestKnowledgeFootPosition() - pxMember->GetPosition()).MagnitudeSquared();
                                if (fDistSq < fBestDistSq) {
                                    xClosestTargeter = xTargeterIt;
                                    fBestDistSq = fDistSq;
                                }
                                if (fDistSq < fBestPreferredDistSq && pxMember->GetActor()->IsPreferredCloser()) {
                                    xClosestPreferredTargeter = xTargeterIt;
                                    fBestPreferredDistSq = fDistSq;
                                }
                            }
                        }
                        if (xClosestPreferredTargeter.IsValid()) {
                            xClosestTargeter = xClosestPreferredTargeter;
                        }
                        Sniper2_SquadMember *pxBestMember = xClosestTargeter.IsValid() ? xClosestTargeter.GetData() : NULL;
                        if (pxBestMember != NULL) {
                            pxBestMember->SetCurrentRole(Asura_Enum_Wrapper(0, 0x443025F7));
                            ++iNumClosersSelected;
                            ++iNumClosersSelectedForTarget;
                        }
                        else {
                            break;
                        }
                    }
                }
                if (iNumFlankersPerTarget > 0) {
                    int iNumFlankersSelected = iNumFlankers;
                    int iNumFlankersSelectedForTarget = iNumFlankersForTarget;
                    while (iNumFlankersSelectedForTarget < iNumFlankersPerTarget && (iNumFlankersSelected < GetMaxFlankers() || GetMaxFlankers() == -1)) {
                        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xFurthestTargeter = xTargeters.GetEnd();
                        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xFurthestPreferredTargeter = xTargeters.GetEnd();
                        float fBestDistSq = 0.0f;
                        float fBestPreferredDistSq = 0.0f;
                        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xTargeterIt = xTargeters.BeginIteration();
                            xTargeterIt.IsIterating();
                            xTargeterIt.Next()) {
                            Sniper2_SquadMember *pxMember = xTargeterIt.GetData();
                            if (pxMember != NULL) {
                                SNIPER2_SQUADROLE eCurrentRole = static_cast<SNIPER2_SQUADROLE>(pxMember->GetCurrentRole().GetValue());
                                if (eCurrentRole == SNIPER2_SQUADROLE_DISTRACTED || eCurrentRole == SNIPER2_SQUADROLE_FLANKER || eCurrentRole == SNIPER2_SQUADROLE_CLOSER || (bDoCoordination && pxMember->GetActor() && pxMember->GetActor()->IsElite())) {
                                    continue;
                                }
                                const float fDistSq = (pxTarget->GetBestKnowledgeFootPosition() - pxMember->GetPosition()).MagnitudeSquared();
                                if (fDistSq > fBestDistSq) {
                                    xFurthestTargeter = xTargeterIt;
                                    fBestDistSq = fDistSq;
                                }
                                if (fDistSq > fBestPreferredDistSq && pxMember->GetActor()->IsPreferredCloser()) {
                                    xFurthestPreferredTargeter = xTargeterIt;
                                    fBestPreferredDistSq = fDistSq;
                                }
                            }
                        }
                        if (xFurthestPreferredTargeter.IsValid()) {
                            xFurthestTargeter = xFurthestPreferredTargeter;
                        }
                        Sniper2_SquadMember *pxBestMember = xFurthestTargeter.IsValid() ? xFurthestTargeter.GetData() : NULL;
                        if (pxBestMember != NULL) {
                            pxBestMember->SetCurrentRole(Asura_Enum_Wrapper(4, 0x443025F7));
                            ++iNumFlankersSelected;
                            ++iNumFlankersSelectedForTarget;
                        }
                        else {
                            break;
                        }
                    }
                }
                for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xTargeterIt = xTargeters.BeginIteration();
                    xTargeterIt.IsIterating();
                    xTargeterIt.Next()) {
                    Sniper2_SquadMember *pxTargeter = xTargeterIt.GetData();
                    if (pxTargeter != NULL) {
                        if (bDoCoordination && pxTargeter->GetActor() && pxTargeter->GetActor()->IsElite()) {
                            continue;
                        }
                        switch (pxTargeter->GetCurrentRole().GetValue()) {
                        case 3:
                            pxTargeter->SetCurrentRole(Asura_Enum_Wrapper(1, 0x443025F7));
                            break;
                        case 0:
                            if (pxTargeter->HasRequestedRoleChange()) {
                                pxTargeter->SetCurrentRole(Asura_Enum_Wrapper(1, 0x443025F7));
                            }
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xPushBackIt = m_xMembers.BeginIteration();
        xPushBackIt.IsIterating();
        xPushBackIt.Next()) {
        Sniper2_SquadMember *pxMember = xPushBackIt.GetData();
        if (pxMember != NULL && pxMember->GetActor()) {
            Sniper2_ServerEntity_Actor *pxActor = pxMember->GetActor();
            if (pxMember->GetCurrentRole().GetValue() != 2) {
                pxActor->SetProperty(0xddac0746, Asura_Any_Type(pxMember->GetCurrentRole()), Asura_Any_Type::s_xEmpty);
            }
            pxActor->SetProperty(0x534da006, Asura_Any_Type(Asura_Guid_Wrapper(pxMember->GetTargetGuid())), Asura_Any_Type::s_xEmpty);
            Sniper2_SquadTarget *pxTarget = GetSquadTarget(pxMember->GetTargetGuid());
            if (pxTarget != NULL) {
                pxActor->SetProperty(0xb3ff0e9b, Asura_Any_Type(pxTarget->GetBestKnowledgePosition()), Asura_Any_Type::s_xEmpty);
            }
        }
    }
}

























































































































































































































// match: 0x016348A0
int Sniper2_ServerEntity_Squad::GetMaxClosers() const
{
    if (m_bUseCoopParams) {

        return m_iMaxClosers_Coop;
    }

    return m_aiSquadRoleLimits[0];
}
// match: 0x01634900
int Sniper2_ServerEntity_Squad::GetMaxFlankers() const
{
    if (m_bUseCoopParams) {

        return m_iMaxFlankers_Coop;
    }

    return m_aiSquadRoleLimits[4];
}
// match: 0x01634960
bool Sniper2_ServerEntity_Squad::ShouldMemberDiscardKnowledge() const
{
    if (m_bUseCoopParams) {

        return !m_bDontDiscardKnowledge_Coop;
    }

    return !m_bDontDiscardKnowledge;
}
// match: 0x016349E0
void Sniper2_ServerEntity_Squad::UpdateTransientData()
{
    if (Asura_Timers::GetFrameNumber() != m_uTransientDataUpdateFrameNumber) {

        m_uTransientDataUpdateFrameNumber = Asura_Timers::GetFrameNumber();

        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration();
            xMemberIt.IsIterating();
            xMemberIt.Next()) {

            xMemberIt.GetData()->Update();
        }
    }
}
















































































































































































// match: 0x01634AF0
void Sniper2_ServerEntity_Squad::PreDestructionShutdown()
{

    ClearAllMembers();
    ClearAllTargets();

    Asura_Entity::PreDestructionShutdown();
}






// match: 0x01634B80
unsigned int Sniper2_ServerEntity_Squad::GetNumSquadMembers() const
{
    unsigned int uMembers = 0u;
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        const Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
        if (pxSquadMember != NULL) {


            Sniper2_ServerEntity_Actor *pxMember = Sniper2_ServerEntity_Actor::FindEntity(pxSquadMember->GetGuid());
            if (pxMember != NULL && pxMember->IsEntityActive() && !pxMember->IsDead()) {

                ++uMembers;
            }
        }
    }
    return uMembers;
}




// match: 0x01634CE0
void Sniper2_ServerEntity_Squad::ClearAllMembers()
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
    while (xIterator.IsIterating()) {

        const Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
        if (pxSquadMember != NULL) {

            RemoveMemberFromCollection(xIterator);
        }
        else {

            xIterator.Next();
        }
    }
}




// match: 0x01634DC0
void Sniper2_ServerEntity_Squad::ClearAllTargets()
{
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xIterator = m_xTargets.BeginIteration();
    while (xIterator.IsIterating()) {

        const Sniper2_SquadTarget *pxSquadTarget = xIterator.GetData();
        if (pxSquadTarget != NULL) {

            RemoveTargetFromCollection(xIterator);
        }
        else {

            xIterator.Next();
        }
    }
}
// match: 0x01634EA0
void Sniper2_ServerEntity_Squad::UpdateSquadPosition()
{
    m_xSquadPosition = Asura_Maths::ZeroVector3;
    float fNumPositions = 0.0f;


    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
        if (pxSquadMember != NULL && pxSquadMember->GetActor()) {

            m_xSquadPosition += pxSquadMember->GetActor()->GetPosition();
            fNumPositions += 1.0f;
        }
    }

    if (fNumPositions > 1.0f) {

        m_xSquadPosition /= fNumPositions;
    }
}






// match: 0x01635050
void Sniper2_ServerEntity_Squad::AddMember(const unsigned int uGuid)
{

    if (IsMemberOfSquad(uGuid)) {

        return;
    }


    if (m_xMembers.GetSize() >= m_xMembers.GetCapacity()) {


        __Asura_OutputToDebugger("Sniper2_ServerEntity_Squad::AddMember() capacity of %u has been reached, extending\n", m_xMembers.GetCapacity());
        m_xMembers.Reserve(m_xMembers.GetSize() + 8);
    }


    Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(uGuid);
    if (pxActor != NULL) {

        Sniper2_SquadMember *pxNewSquadMember = AllocateMemberData();
        if (pxNewSquadMember != NULL) {

            pxNewSquadMember->SetGuid(uGuid);
            m_xMembers.PushBack(pxNewSquadMember);
            m_bShouldUpdateRoles = 1;

            pxActor->SetSquadGuid(GetGuid());
        }
    }
}
// match: 0x01635210
bool Sniper2_ServerEntity_Squad::CanBeAddedToThisSquad(const unsigned int uEntityGuid)
{
    bool bValidForUs = false;

    Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(uEntityGuid);
    if (pxActor != NULL) {


        bValidForUs = pxActor->GetAllegianceBPHashID() == GetSquadAllegianceBPHashID();

        if (!bValidForUs) {




            ASURA_ASSERTF(false, "Sniper2_ServerEntity_Squad::CanBeAddedToThisSquad,\nan entity Guid (%d) is trying to be added to a squad that has a different allegiance,\ndenying addition - check your tools setups", uEntityGuid);
        }
    }

    return bValidForUs;
}






// match: 0x01635330
void Sniper2_ServerEntity_Squad::RemoveMember(const unsigned int uGuid)
{

    Sniper2_SquadMember *pxSquadMember = GetSquadMember(uGuid);
    if (pxSquadMember != NULL) {

        RemoveMemberFromCollection(uGuid);


        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(uGuid);
        if (pxActor != NULL && !pxActor->IsDead()) {

            pxActor->SetSquadGuid(999u);
        }
    }
}






// match: 0x01635400
bool Sniper2_ServerEntity_Squad::IsMemberOfSquad(const unsigned int uGuid) const
{
    return GetSquadMember(uGuid) != NULL;
}







// match: 0x01635460
bool Sniper2_ServerEntity_Squad::IsTargetOfSquad(const unsigned int uGuid) const
{
    return GetSquadTarget(uGuid) != NULL;
}




// match: 0x016354C0
Sniper2_SquadTarget *Sniper2_ServerEntity_Squad::GetSquadTarget(const unsigned int uGuid)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xIterator = m_xTargets.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        Sniper2_SquadTarget *pxSquadTarget = xIterator.GetData();
        if (pxSquadTarget != NULL && pxSquadTarget->GetGuid() == uGuid) {

            return pxSquadTarget;
        }
    }

    return NULL;
}




// match: 0x016355B0
const Sniper2_SquadTarget *Sniper2_ServerEntity_Squad::GetSquadTarget(const unsigned int uGuid) const
{
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xIterator = m_xTargets.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        const Sniper2_SquadTarget *pxSquadTarget = xIterator.GetData();
        if (pxSquadTarget != NULL && pxSquadTarget->GetGuid() == uGuid) {

            return pxSquadTarget;
        }
    }

    return NULL;
}




// match: 0x016356A0
Sniper2_SquadMember *Sniper2_ServerEntity_Squad::GetSquadMember(const unsigned int uGuid)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
        if (pxSquadMember != NULL && pxSquadMember->GetGuid() == uGuid) {

            return pxSquadMember;
        }
    }

    return NULL;
}




// match: 0x01635790
const Sniper2_SquadMember *Sniper2_ServerEntity_Squad::GetSquadMember(const unsigned int uGuid) const
{
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        const Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
        if (pxSquadMember != NULL && pxSquadMember->GetGuid() == uGuid) {

            return pxSquadMember;
        }
    }

    return NULL;
}






// match: 0x01635880
void Sniper2_ServerEntity_Squad::AddTarget(const unsigned int uGuid)
{

    if (IsTargetOfSquad(uGuid)) {

        return;
    }


    if (m_xTargets.GetSize() >= m_xTargets.GetCapacity()) {


        __Asura_OutputToDebugger("Sniper2_ServerEntity_Squad::AddTarget() capacity of %u has been reached, extending\n", m_xTargets.GetCapacity());
        m_xTargets.Reserve(m_xTargets.GetSize() + 8);
    }


    Sniper2_ServerEntity_PhysicalObject *pxObject = Sniper2_ServerEntity_PhysicalObject::FindEntity(uGuid);
    if (pxObject != NULL) {

        Sniper2_SquadTarget *pxNewSquadTarget = AllocateTargetData();
        if (pxNewSquadTarget != NULL) {

            pxNewSquadTarget->SetGuid(uGuid);
            m_xTargets.PushBack(pxNewSquadTarget);
            m_bShouldUpdateRoles = 1;
        }
    }
}




// match: 0x01635A20
void Sniper2_ServerEntity_Squad::RemoveTargetFromCollection(const unsigned int uGuid)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xIterator = m_xTargets.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        Sniper2_SquadTarget *pxSquadTarget = xIterator.GetData();
        if (pxSquadTarget != NULL && pxSquadTarget->GetGuid() == uGuid) {

            RemoveTargetFromCollection(xIterator);
        }
    }
}




// match: 0x01635B10
void Sniper2_ServerEntity_Squad::RemoveTargetFromCollection(Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > &xIterator)
{





















    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt = m_xMembers.BeginIteration();
        xMemberIt.IsIterating();
        xMemberIt.Next()) {

        if (xMemberIt.GetData() != NULL && xMemberIt.GetData()->GetTargetGuid() == xIterator.GetData()->GetGuid()) {

            m_bShouldUpdateRoles = 1;
            break;
        }
    }

    ReturnTargetData(xIterator.GetData());
    m_xTargets.Erase(xIterator);

}




// match: 0x01635C60
void Sniper2_ServerEntity_Squad::RemoveMemberFromCollection(const unsigned int uGuid)
{
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIterator = m_xMembers.BeginIteration();
        xIterator.IsIterating(); xIterator.Next()) {

        Sniper2_SquadMember *pxSquadMember = xIterator.GetData();
        if (pxSquadMember != NULL && pxSquadMember->GetGuid() == uGuid) {

            RemoveMemberFromCollection(xIterator);
        }
    }
}




// match: 0x01635D50
void Sniper2_ServerEntity_Squad::RemoveMemberFromCollection(Asura_Iterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > &xIterator)
{

    Sniper2_SquadMember *pxMember = xIterator.GetData();
    if (pxMember != NULL && pxMember->GetTargetGuid() != 999u) {

        m_bShouldUpdateRoles = 1;
    }

    ReturnMemberData(xIterator.GetData());
    m_xMembers.Erase(xIterator);
}


// match: 0x01635E20
bool Sniper2_ServerEntity_Squad::IsValidTarget(const Sniper2_Knowledge *pxKnowledge) const
{
    if (pxKnowledge != NULL) {




        if (pxKnowledge->m_uStateInformation == 3u || pxKnowledge->m_uStateInformation == 0u) {

            return false;
        }

        switch (pxKnowledge->m_iSenseID) {




        case 0:
            if (pxKnowledge->m_uTypeInformation == 3u) {

                return false;
            }
            return true;





        case 1:
            if (pxKnowledge->m_uTypeInformation == 2u || pxKnowledge->m_uTypeInformation == 0x10002) {



                if (pxKnowledge->m_fAge > dbg_fTargetTimeout) {

                    return false;
                }

                return true;
            }

            return false;





        default:
            return false;
        }
    }



    return false;
}
// match: 0x01635F00
void Sniper2_ServerEntity_Squad::AddTargetKnowledge(const Sniper2_Knowledge *pxKnowledge, unsigned int uSourceOfKnowledge)
{
    if (pxKnowledge == NULL) return;


    Sniper2_SquadTarget *pxExistingTarget = GetSquadTarget(pxKnowledge->m_uSourceGuid);
    if (pxExistingTarget != NULL) {


        pxExistingTarget->UpdateTargetsBestKnowledgeData(pxKnowledge, uSourceOfKnowledge);
        return;
    }







    if (m_xTargets.GetSize() >= m_xTargets.GetCapacity()) {


        __Asura_OutputToDebugger("Sniper2_ServerEntity_Squad::AddTarget() capacity of %u has been reached, extending\n", m_xTargets.GetCapacity());
        m_xTargets.Reserve(m_xTargets.GetSize() + 8);
    }
    {






        Sniper2_SquadTarget *pxNewSquadTarget = AllocateTargetData();
        if (pxNewSquadTarget != NULL) {

            pxNewSquadTarget->SetGuid(pxKnowledge->m_uSourceGuid);
            pxNewSquadTarget->UpdateTargetsBestKnowledgeData(pxKnowledge, uSourceOfKnowledge);
            m_xTargets.PushBack(pxNewSquadTarget);
            m_bShouldUpdateRoles = 1;
        }
    }
}
// match: 0x01636090
void Sniper2_ServerEntity_Squad::SetTargetToIgnore(const Sniper2_Knowledge *pxKnowledge)
{
    if (pxKnowledge->m_uSourceGuid != 999u) {

        Sniper2_SquadTarget *pxTarget = GetSquadTarget(pxKnowledge->m_uSourceGuid);
        if (pxTarget != NULL) {

            RemoveTargetFromCollection(pxKnowledge->m_uSourceGuid);
        }
    }
}









// match: 0x01636120
bool Sniper2_ServerEntity_Squad::IsValidTarget(const unsigned int uTargetGuid)
{
    Sniper2_ServerEntity_Actor *pxTargetEntity = Sniper2_ServerEntity_Actor::FindEntity(uTargetGuid);

    if (pxTargetEntity == NULL) {

        return false;
    }

    return true;
}
// match: 0x01636190
bool Sniper2_ServerEntity_Squad::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    Asura_Guid_Wrapper uMemberGuid(999u);
    xAdditionalData.CopyTo(uMemberGuid);

    const Sniper2_SquadMember *pxSquadMember = (uMemberGuid == 999u) ? NULL : GetSquadMember(uMemberGuid);

    switch (uProperty) {


    case 0x2A6AF24: {
        if (!GetNumSquadMembers()) {

            return false;
        }

        if (pxSquadMember != NULL) {

            xValue = pxSquadMember->GetPosition();
        }
        else {

            xValue = GetSquadPosition();
        }
        return true;
    }


    case 0x75510D04: {
        xValue = CanThrowGrenade();
        return true;
    }



    case 0x70834430: {
        xValue = CanPoint() && GetNumSquadMembers() > 1u;
        return true;
    }



































    default:
        break;
    }
    return Asura_Entity::GetProperty(uProperty, xValue, xAdditionalData);


}
// match: 0x01636450
bool Sniper2_ServerEntity_Squad::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData)
{
    switch (uProperty) {


    case 0x70834430: {
        bool bCanPoint = false;
        if (xValueToSet.CopyTo(bCanPoint)) {

            SetCanPoint(bCanPoint);
        }
        return true;
    }
    default:
        break;
    }
    return Asura_Entity::SetProperty(uProperty, xValueToSet, xAdditionalData);


}

// match: 0x016365A0
bool Sniper2_ServerEntity_Squad::GetSquadTargetBestKnowledgePos(const unsigned int uMemberGuid, Asura_Vector_3 &xPos)
{



    if (DoesSquadShareKnowledge()) {

        return GetSquadTargetBestKnowledgePosFromTarget(uMemberGuid, xPos);
    }
    else {

        return GetSquadTargetBestKnowledgePosFromMember(uMemberGuid, xPos);
    }
}










// match: 0x01636670
bool Sniper2_ServerEntity_Squad::GetSquadTargetBestKnowledgePosFromMember(unsigned int uMemberGuid, Asura_Vector_3 &xPos)
{

    Sniper2_SquadMember *pxSquadMember = GetSquadMember(uMemberGuid);
    if (pxSquadMember != NULL) {

        if (pxSquadMember->GetTargetGuid() != 999u) {

            if (pxSquadMember->GetTargetAge() == 0.0f) {



                Sniper2_ServerEntity_PhysicalObject *pxTarget = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxSquadMember->GetTargetGuid());

                if (pxTarget != NULL) {

                    xPos = pxTarget->GetPosition();
                    return true;
                }
            }
            else if (pxSquadMember->GetTargetPosition() != Asura_Maths::ZeroVector3) {


                xPos = pxSquadMember->GetTargetPosition();
                return true;
            }
        }
    }
    return false;
}









// match: 0x01636840
bool Sniper2_ServerEntity_Squad::GetSquadTargetBestKnowledgePosFromTarget(unsigned int uMemberGuid, Asura_Vector_3 &xPos)
{
    Sniper2_SquadMember *pxSquadMember = GetSquadMember(uMemberGuid);
    if (pxSquadMember != NULL) {

        if (pxSquadMember->GetTargetGuid() != 999u) {

            Sniper2_SquadTarget *pxSquadTarget = GetSquadTarget(pxSquadMember->GetTargetGuid());
            if (pxSquadTarget != NULL) {

                if (pxSquadTarget->GetBestKnowledgeTime() != 0.0f && pxSquadTarget->GetBestKnowledgePosition() != Asura_Maths::ZeroVector3) {

                    if (pxSquadTarget->GetBestKnowledgeTime() >= Asura_Timers::GetLocalScaledTime() - 0.25f) {



                        Sniper2_ServerEntity_PhysicalObject *pxTarget = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxSquadTarget->GetGuid());

                        if (pxTarget != NULL) {

                            xPos = pxTarget->GetPosition();
                        }
                    }
                    else {


                        xPos = pxSquadTarget->GetBestKnowledgePosition();
                    }
                    return true;
                }
            }
        }
    }

    return false;
}
// match: 0x016369E0
bool Sniper2_ServerEntity_Squad::GetSquadTargetBestKnowledgeSenseType(const unsigned int uMemberGuid, int &iSenseType)
{



    if (DoesSquadShareKnowledge()) {

        return GetSquadTargetBestKnowledgeSenseTypeFromTarget(uMemberGuid, iSenseType);
    }
    else {

        return GetSquadTargetBestKnowledgeSenseTypeFromMember(uMemberGuid, iSenseType);
    }
}
// match: 0x01636AB0
bool Sniper2_ServerEntity_Squad::GetSquadTargetBestKnowledgeSenseTypeFromMember(unsigned int uMemberGuid, int &iSenseType)
{
    Sniper2_SquadMember *pxSquadMember = GetSquadMember(uMemberGuid);
    if (pxSquadMember != NULL) {

        iSenseType = pxSquadMember->GetTargetKnowledgeSenseType();
        return true;
    }

    return false;
}
// match: 0x01636B70
bool Sniper2_ServerEntity_Squad::GetSquadTargetBestKnowledgeSenseTypeFromTarget(unsigned int uMemberGuid, int &iSenseType)
{
    Sniper2_SquadMember *pxSquadMember = GetSquadMember(uMemberGuid);
    if (pxSquadMember != NULL) {

        if (pxSquadMember->GetTargetGuid() != 999u) {

            Sniper2_SquadTarget *pxSquadTarget = GetSquadTarget(pxSquadMember->GetTargetGuid());
            if (pxSquadTarget != NULL) {

                iSenseType = pxSquadTarget->GetBestKnowledgeSenseType();
                return true;
            }
        }
    }

    return false;
}
// match: 0x01636C20
void Sniper2_ServerEntity_Squad::ResetGrenadeThrowTimer()
{
    m_fGrenadeThrowTimer = dbg_fMinTimeBetweenGrenadeThrows;

    const Asura_Blueprint *pxAIDiff = Sniper2_Settings::GetDifficultyBPAI();
    if (pxAIDiff != NULL) {

        m_fGrenadeThrowTimer = pxAIDiff->GetParameterAsFloat(0xC8FD23A3, dbg_fMinTimeBetweenGrenadeThrows);
    }
}
// match: 0x01636CB0
bool Sniper2_ServerEntity_Squad::CanThrowGrenade() const
{
    return m_fGrenadeThrowTimer <= 0.0f;
}
// match: 0x01636D20
void Sniper2_ServerEntity_Squad::KickMembersOutOfInitiallyAlertState() const
{
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xIt = GetMemberCollection().BeginIteration();
    while (xIt.IsIterating()) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(xIt.GetData()->GetGuid());
        if (pxActor != NULL) {

            pxActor->SetProperty(0x3f5c3a03, false, true);
        }
        xIt.Next();
    }
}


// match: 0x01636EC0
void Sniper2_ServerEntity_Squad::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_Entity::EnumerateProperties(xEnumerator);

    xEnumerator.Enumerate(0x2A6AF24, Asura_Maths::ZeroVector3, 3u, 1u, "Position", "The averaged position of the squad members");
    xEnumerator.Enumerate(0x75510D04, false, 3u, 1u, "Can Throw Grenade", "Whether squad members are allowed to throw a grenade at this time.\n");
    xEnumerator.Enumerate(0x70834430, true, 3u, 3u, "Can Point", "Whether a squad member can play the 'point' anim or whether someone else already has.\n");








}





#include "Core/Asura_MemoryManagement_DebugOff.h"
// match: 0x01637120
Sniper2_SquadMember *Sniper2_ServerEntity_Squad::CreateAndReturnSquadMember(void *pxMemory)
{
    return new (pxMemory) Sniper2_SquadMember();
}






// match: 0x016371C0
Sniper2_SquadTarget *Sniper2_ServerEntity_Squad::CreateAndReturnSquadTarget(void *pxMemory)
{
    return new (pxMemory) Sniper2_SquadTarget(*this);
}
#include "Core/Asura_MemoryManagement_DebugOn.h"





// match: 0x01637440
Sniper2_SquadMember *Sniper2_ServerEntity_Squad::AllocateMemberData()
{
    Sniper2_SquadMember *pxInstance = NULL;
    if (GetMemberDataMempool()) {

        void *pxMemory = GetMemberDataMempool()->Allocate();
        ASURA_ASSERT(pxMemory, "Mempool exhausted! You are probably doing something very wrong... otherwise increase size");

        if (pxMemory != NULL) {

            pxInstance = CreateAndReturnSquadMember(pxMemory);
        }
    }
    else {

        ASURA_ASSERT(false, "AllocateMemberData() - you have forgotten to initialise your mempool data");
    }
    return pxInstance;
}






// match: 0x016375E0
Sniper2_SquadTarget *Sniper2_ServerEntity_Squad::AllocateTargetData()
{
    Sniper2_SquadTarget *pxInstance = NULL;
    if (GetTargetDataMempool()) {

        void *pxMemory = GetTargetDataMempool()->Allocate();
        ASURA_ASSERT(pxMemory, "Mempool exhausted! You are probably doing something very wrong... otherwise increase size");

        if (pxMemory != NULL) {

            pxInstance = CreateAndReturnSquadTarget(pxMemory);
            if (pxInstance != NULL) {

                pxInstance->Initialise();
            }
        }
    }
    else {

        ASURA_ASSERT(false, "AllocateTargetData() - you have forgotten to initialise your mempool data");
    }
    return pxInstance;
}






// match: 0x016377A0
void Sniper2_ServerEntity_Squad::ReturnMemberData(Sniper2_SquadMember *pxMemberData)
{
    pxMemberData->~Sniper2_SquadMember();
    if (GetMemberDataMempool()) {

        GetMemberDataMempool()->Deallocate(pxMemberData);
    }
}






// match: 0x01637860
void Sniper2_ServerEntity_Squad::ReturnTargetData(Sniper2_SquadTarget *pxSquadData)
{
    pxSquadData->~Sniper2_SquadTarget();
    if (GetTargetDataMempool()) {

        GetTargetDataMempool()->Deallocate(pxSquadData);
    }
}


// match: 0x01637920
void Sniper2_ServerEntity_Squad::RenderDebugInfo()
{
    Asura_Vector_3 xUnmodifiedBasePosition(GetSquadPosition());
    xUnmodifiedBasePosition.y -= 0.3f;
    Asura_Vector_3 xBasePosition(xUnmodifiedBasePosition);
    xBasePosition.y -= 1.0f;
    if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xBasePosition, true)) {
        if (xBasePosition.z > 0.0f) {
            Asura_Font_System::Print(xBasePosition.x, xBasePosition.y, 1.0f, 0xFFFFFFFFu, 4100u, "Squad: %d", GetGuid());
            xBasePosition.y -= Asura_Font_System::GetFontHeight();
            Asura_Font_System::Print(xBasePosition.x, xBasePosition.y, 1.0f, 0xFFFFFFFFu, 4100u, "Members: %d", GetNumSquadMembers());
            xBasePosition.y -= Asura_Font_System::GetFontHeight();
            Asura_Font_System::Print(xBasePosition.x, xBasePosition.y, 1.0f, 0xFFFFFFFFu, 4100u, "Targets: %d", GetNumSquadTargets());
            xBasePosition.y -= Asura_Font_System::GetFontHeight();
        }
    }

    xBasePosition = xUnmodifiedBasePosition;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xMemberIt(m_xMembers.BeginIteration());
    while (xMemberIt.IsIterating()) {
        const Sniper2_SquadMember *pxMember = xMemberIt.GetData();
        if (pxMember != NULL) {
            Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxMember->GetGuid());
            if (pxActor != NULL) {
                Asura_Vector_3 xActorPosition(pxActor->GetPosition());
                xActorPosition.y -= 0.3f;
                Asura_DebugLineRender::AddLine(xBasePosition, xActorPosition, 0xFF00FF00);
            }
        }
        xMemberIt.Next();
    }

    xBasePosition = xUnmodifiedBasePosition;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xTargetIt(m_xTargets.BeginIteration());
    while (xTargetIt.IsIterating()) {
        const Sniper2_SquadTarget *pxTarget = xTargetIt.GetData();
        if (pxTarget != NULL) {
            Asura_DebugLineRender::AddLine(xBasePosition, pxTarget->GetBestKnowledgePosition(), 0xFFFF0000);
            Asura_Vector_3 xTextPosition(pxTarget->GetBestKnowledgePosition());
            xTextPosition.y -= 1.0f;
            Asura_Camera::ProjectWorldCoordsToScreenSpace(xTextPosition, true);
        }
        xTargetIt.Next();
    }

    if (GetGuid() == s_uSquadInfoRenderingGuid) {
        const unsigned int uFontFlags = 4098u;
        const float fLineHeight = Asura_Font_System::GetFontHeight() * 0.5f;
        Asura_Vector_2 xRenderPos(20.0f, 20.0f);
        Asura_Font_System::Print(xRenderPos.x, xRenderPos.y, 0.5f, 0xFFFFFFFFu, uFontFlags, "Squad Targets (%d items):", m_xTargets.GetSize());
        xRenderPos.y += fLineHeight;

        xRenderPos.x += fLineHeight;
        Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadTarget *> > xDetailedTargetIt(m_xTargets.BeginIteration());
        while (!xDetailedTargetIt.IsDone()) {
            unsigned int uColour = 0xFFFFFFFF;
            const Sniper2_SquadTarget *pxTarget = xDetailedTargetIt.GetData();
            if (pxTarget != NULL) {
                Asura_String xKnowledgeString("Guid ");
                xKnowledgeString += pxTarget->GetGuid();
                xKnowledgeString += " (From: ";
                xKnowledgeString += pxTarget->GetSourceOfKnowledge();
                xKnowledgeString += " / Sense: ";
                xKnowledgeString += pxTarget->GetBestKnowledgeSenseType();
                xKnowledgeString += " / Age: ";
                xKnowledgeString += Asura_Timers::GetLocalScaledTime() - pxTarget->GetBestKnowledgeTime();
                xKnowledgeString += " / Pos { ";
                xKnowledgeString += pxTarget->GetBestKnowledgePosition();
                xKnowledgeString += " } )";
                Asura_Font_System::Print(xRenderPos.x, xRenderPos.y, 0.5f, uColour, uFontFlags, xKnowledgeString.GetString());
                xRenderPos.y += fLineHeight;
            }
            xDetailedTargetIt.Next();
        }
        xRenderPos.x -= fLineHeight;

        Asura_Font_System::Print(xRenderPos.x, xRenderPos.y, 0.5f, 0xFFFFFFFFu, uFontFlags, "Squad Members (%d items):", m_xMembers.GetSize());
        xRenderPos.y += fLineHeight;

        xRenderPos.x += fLineHeight;
        Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Sniper2_SquadMember *> > xDetailedMemberIt(m_xMembers.BeginIteration());
        while (!xDetailedMemberIt.IsDone()) {
            unsigned int uColour = 0xFFFFFFFF;
            const Sniper2_SquadMember *pxMember = xDetailedMemberIt.GetData();
            if (pxMember != NULL) {
                Asura_String xKnowledgeString("Guid ");
                xKnowledgeString += pxMember->GetGuid();
                xKnowledgeString += " (Target: ";
                xKnowledgeString += pxMember->GetTargetGuid();
                xKnowledgeString += " / Target Age: ";
                xKnowledgeString += pxMember->GetTargetAge();
                xKnowledgeString += " / Role: ";
                xKnowledgeString += pxMember->GetCurrentRole().GetValue();
                xKnowledgeString += " / Requested Change: ";
                xKnowledgeString += pxMember->HasRequestedRoleChange() ? "Yes" : "No";
                xKnowledgeString += ")";
                Asura_Font_System::Print(xRenderPos.x, xRenderPos.y, 0.5f, uColour, uFontFlags, xKnowledgeString.GetString());
                xRenderPos.y += fLineHeight;
            }
            xDetailedMemberIt.Next();
        }
        xRenderPos.x -= fLineHeight;
    }
}









































// match: 0x01638670
void Sniper2_ServerEntity_Squad::RenderAllSquads()
{
    for (Asura_Hashed_List_It<Sniper2_ServerEntity_Squad> xIt(GetList(), true); !xIt.Done(); xIt.Next()) {

        Sniper2_ServerEntity_Squad *pxSquad = xIt.GetCurrent();
        if (pxSquad != NULL) {
            pxSquad->RenderDebugInfo();
        }
    }
}
