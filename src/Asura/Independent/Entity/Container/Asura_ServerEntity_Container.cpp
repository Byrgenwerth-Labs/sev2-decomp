
















































#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Container/Asura_ContainerEventContext.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Container/Asura_Container_BrainInterface.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeState.h"
#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeStateExtended.h"
#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeStateMultipleInputs.h"
#include "Entity/PhysicalObject/Asura_ApplyForce_Messages.h"
#include "Entity/Intangible/Asura_ServerEntity_Physics_Constraint.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "AI/Asura_AI_Navigation.h"
#include "Core/Asura_Maths.h"
#include "Network/Asura_Message.h"
#include "Core/Axon_Brain.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_ApplyForce_Linear.h"
// match: 0x00F229F0
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_WaypointBlockerLink &xData)
{
    const unsigned int uUniqueID = xData.m_uUniqueID;
    xStream << uUniqueID;
    xStream << xData.m_xLink.m_usWaypointIndex;
    xStream << xData.m_xLink.m_usConnectionIndex;

    return xStream;
}
// match: 0x00F22A80
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_WaypointBlockerLink &xData)
{
    unsigned int uUniqueID = 0u;
    xStream >> uUniqueID;
    xData.m_uUniqueID = uUniqueID;

    xStream >> xData.m_xLink.m_usWaypointIndex;
    xStream >> xData.m_xLink.m_usConnectionIndex;

    return xStream;
}





// data: 0x01BA60CA
Asura_ContainerRegisterServerEntity<Asura_ServerEntity_Container> xRegisterServerEntity(false);




// data: 0x01BA60D0
Asura_Hashed_List<Asura_ServerEntity_Container> Asura_ServerEntity_Container::s_xList(8);





















// match: 0x00F22B50
Asura_ServerEntity_Container::Asura_ServerEntity_Container(unsigned int uGuid)
    : Asura_Entity_Server(83, uGuid), m_uContainerHash(0u), m_xPosition(Asura_Maths::ZeroVector3), m_xOriQuat(Asura_Maths::IdentityQuat), m_pxBrainInterface(NULL), m_pxBrain(NULL), m_pxPendingVel(NULL), m_iNumAppliedLinkBlocks(0), m_uNumPhysicsParam(0u), m_uNumDynamicPhysics(0u), m_uUpdatedDynamicPhysicsFrameStamp(0u), m_pxServerInstance(NULL), m_uNumFloatParamTotal(0u), m_uNumForcedOffInstanceParam(0u), m_uNumOverrideStatesToSend(0u), m_uNumSharedMeshCachedData(0u), m_fGameTimeToDie(-1.0f), m_xPFXCollisionPlaneNormal(0.0f, -1.0f, 0.0f), m_xPFXCollisionPlaneOffset(Asura_Maths::ZeroVector3), m_xHandleEventContexts(1u), m_pxConstraints(NULL)
{
    s_xList.AddToList(this, true);


    m_uContainerFlags = 0u;

    m_xInputState.Reset();

    m_xInterface.SetEventContext(&m_xHandleEventContexts);
    m_xInterface.SetServerEntity(this);



    if (Asura_Container_System::GetEnableHeartbeats()) {

        SetAlwaysUpdateClient(false);

    } else {

        SetNeverUpdateClient();

    }
    m_bUpdateAlways = false;
}
// match: 0x00F231E0
Asura_ServerEntity_Container::~Asura_ServerEntity_Container()
{
    s_xList.RemoveFromList(this);

    DestroyInstance();


    delete m_pxConstraints;


    ASURA_ASSERTF(m_iNumAppliedLinkBlocks == 0, "Failed to remove all of the waypoint link blocks (count=%d)", m_iNumAppliedLinkBlocks);
}






// match: 0x00F23490
void Asura_ServerEntity_Container::SetLifetime(float fSeconds)
{
    if (fSeconds >= 0.0f) {


        m_fGameTimeToDie = Asura_Timers::GetLocalScaledTime() + fSeconds;

        return;

    }
    m_fGameTimeToDie = -1.0f;

}



// match: 0x00F23520
void Asura_ServerEntity_Container::Create(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_Container *pxEntity = Asura_ContainerRegistry::CreateServerEntity(uGuid);
    if (pxEntity) {

        pxEntity->ReadFromChunkStream(xStream);
    }
}

// match: 0x00F235A0
Asura_Entity *Asura_ServerEntity_Container::Create(unsigned int uGuid) {
    return Asura_ContainerRegistry::CreateServerEntity(uGuid);
}




// match: 0x00F235F0
Asura_ServerEntity_Container *Asura_ServerEntity_Container::Create(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientationQuat)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(0, "Can't create server entities on remote client machines!");
        return NULL;

    }
    Asura_ServerEntity_Container *pxEntity = Asura_ContainerRegistry::CreateServerEntity(Asura_Entity_System::GetCreatedByGameGuid());
    if (pxEntity) {

        pxEntity->m_uContainerHash = uContainerHash;
        pxEntity->m_xInputState = xInputState;
        pxEntity->m_xPosition = xPosition;
        pxEntity->m_xOriQuat = xOrientationQuat;

        pxEntity->PostLoadInitialise();


        const bool bGuarantee = !Asura_Container_System::GetEnableHeartbeats();
        pxEntity->MakeCreateMessage(999u, bGuarantee);
        pxEntity->m_bSentCreateMessages = true;

    }
    return pxEntity;
}




// match: 0x00F23790
Asura_ServerEntity_Container *Asura_ServerEntity_Container::Create(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, const Asura_Container_PosOrientVel &xInitial)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(0, "Can't create server entities on remote client machines!");
        return NULL;

    }
    Asura_ServerEntity_Container *pxEntity = Asura_ContainerRegistry::CreateServerEntity(Asura_Entity_System::GetCreatedByGameGuid());
    if (pxEntity) {

        pxEntity->m_uContainerHash = uContainerHash;
        pxEntity->m_xInputState = xInputState;
        pxEntity->m_xPosition = xInitial.m_xPosition;
        pxEntity->m_xOriQuat = xInitial.m_xOrient;

        pxEntity->m_pxPendingVel = new Asura_Container_Velocity;
        pxEntity->m_pxPendingVel->m_xLinVelocity = xInitial.m_xLinVelocity;
        pxEntity->m_pxPendingVel->m_xAngVelocity = xInitial.m_xAngVelocity;

        pxEntity->PostLoadInitialise();


        const bool bGuarantee = !Asura_Container_System::GetEnableHeartbeats();
        pxEntity->MakeCreateMessage(999u, bGuarantee);
        pxEntity->m_bSentCreateMessages = true;

    }
    return pxEntity;
}




// match: 0x00F23A40
void Asura_ServerEntity_Container::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);


    if (!xReadHelper.ReadAndCheckVersion(11u)) {

        ASURA_ASSERTF(0, "Unknown chunk version %d for container entity", xReadHelper.GetVersion());
        return;
    }
    const int iVersion = xReadHelper.GetVersion();

    PARENT::ReadFromChunkStream(xStream);

    xStream >> m_uContainerHash;
    xStream >> m_xPosition;
    xStream >> m_xOriQuat;

    if (iVersion >= 6) {


        unsigned int uNumInputs = 1u;
        xStream >> uNumInputs;
        m_xInputState.SetNumInputs(uNumInputs);
        ASURA_ASSERTF(uNumInputs == m_xInputState.GetNumInputs(), "Invalid number of state inputs (%u)", uNumInputs);

        for (unsigned int u = 0u; u < uNumInputs; ++u) {

            unsigned int uStateHash = 0u;
            xStream >> uStateHash;









            if (u < m_xInputState.GetNumInputs()) {

                m_xInputState.SetStateHash(u, uStateHash);
            }
        }

    } else if (iVersion >= 1) {


        m_xInputState.SetNumInputs(1u);
        unsigned int uStateHash = 0u;
        xStream >> uStateHash;
        m_xInputState.SetStateHash(0u, uStateHash);



    }
    if (iVersion >= 2 && iVersion < 4) {

        int iNumDynamicPhysics;
        xStream >> iNumDynamicPhysics;

        if (iNumDynamicPhysics > 0) {

            for (int i = 0; i < iNumDynamicPhysics; ++i) {

                Asura_Vector_3 xDummyVec;
                Asura_Quat xDummyQuat;
                xStream >> xDummyVec;
                xStream >> xDummyQuat;
            }


        }
    }
    if (iVersion >= 10) {


        m_xWaypointLinks.Clear();
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xWaypointLinks, xStream);










    }
    if (iVersion >= 3) {


        CreateInstance(false);


        m_uNumPhysicsParam = 0u;
        m_uNumOverrideStatesToSend = 0u;
        m_uNumOverrideStatesToSend = 0u;
        Asura_ServerContainerInstance::ReadAllData(xStream, m_pxServerInstance, *this);


        if (m_pxServerInstance) {

            m_pxServerInstance->ChangeState(m_xInputState, NULL);

        }
    }
    m_uUpdatedDynamicPhysicsFrameStamp = Asura_Timers::GetFrameNumber();



    if (iVersion >= 5) {

        unsigned int uNumLinksToBlock = 0u;
        xStream >> uNumLinksToBlock;

        for (unsigned int u = 0u; u < uNumLinksToBlock; ++u) {

            unsigned short usDummy;
            xStream >> usDummy;
            xStream >> usDummy;
        }

    }
    if (iVersion >= 7) {

        xStream >> m_xPFXCollisionPlaneNormal;
        xStream >> m_xPFXCollisionPlaneOffset;

    }
    if (iVersion >= 8) {

        bool bHadBrain;
        xStream >> bHadBrain;
        if (bHadBrain) {






            if (GetBrain()) {

                GetBrain()->ReadFromChunkStream(xStream);

            } else {

                CreateAndInitialiseBrain();
                ASURA_ASSERT(GetBrain(), "Asura_ServerEntity_Container::ReadFromChunkStream - no brain - we will not read all of our chunk data");
                if (GetBrain()) {

                    GetBrain()->ReadFromChunkStream(xStream);

                }
            }
        } else {

            ShutdownAndDestroyBrain();

        }
    }
    {
        bool bExternallyControlled = false;



        xReadHelper.Read(9u, bExternallyControlled);
        m_bExternallyControlled = bExternallyControlled;

    }
    bool bDisableShadows = false;
    xReadHelper.Read(11u, bDisableShadows);
    m_bDisableShadows = bDisableShadows;

    bool bDisableCSMShadows = false;
    xReadHelper.Read(11u, bDisableCSMShadows);
    m_bDisableCSMShadows = bDisableCSMShadows;

}




// match: 0x00F24380
void Asura_ServerEntity_Container::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    UpdateStoredAnimTimerData();


    UpdateStoredConstraintData();

    xStream << 11;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uContainerHash;
    xStream << m_xPosition;
    xStream << m_xOriQuat;


    const unsigned int uNumInputs = m_xInputState.GetNumInputs();
    xStream << uNumInputs;

    for (unsigned int u = 0u; u < uNumInputs; ++u) {

        const unsigned int uStateHash = m_xInputState.GetStateHash(u);
        xStream << uStateHash;
    }



    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xWaypointLinks, xStream);


    Asura_ServerContainerInstance::WriteAllData(xStream, m_pxServerInstance);


    unsigned int uNumLinksToBlock = 0u;
    xStream << uNumLinksToBlock;

    xStream << m_xPFXCollisionPlaneNormal;
    xStream << m_xPFXCollisionPlaneOffset;

    if (m_bHasBrain) {

        xStream << true;

        ASURA_ASSERTF(GetBrain(), "Asura_ServerEntity_Container::WriteToChunkStream - we must have a brain at this point. Guid %u", GetGuid());
        if (GetBrain()) {

            GetBrain()->WriteToChunkStream(xStream);

        }
    } else {

        xStream << false;

    }
    xStream << m_bExternallyControlled;
    xStream << m_bDisableShadows;
    xStream << m_bDisableCSMShadows;
}



// match: 0x00F24660
bool Asura_ServerEntity_Container::HandleMessage(const Asura_Message *pxMessage)
{
    if (!pxMessage) return false;

    switch (pxMessage->GetMsgID()) {


        case ASURA_MSG_CLIENT_REQUESTCREATEMSG: {
            MakeCreateMessage(pxMessage->GetFromGuid(), false);
            return true;


        }
        case ASURA_MSG_CONTAINER_CHANGE_STATE: {
            const Asura_Message_Container_ChangeState *pxData = static_cast<const Asura_Message_Container_ChangeState *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {


                Asura_Container_InputState xNewInput(m_xInputState);
                xNewInput.SetStateHash(0u, pxData->GetStateHash());
                ChangeState(xNewInput);
            }
            return true;


        }
        case ASURA_MSG_CONTAINER_CHANGE_STATE_EXTENDED: {
            const Asura_Message_Container_ChangeStateExtended *pxData = static_cast<const Asura_Message_Container_ChangeStateExtended *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {

                Asura_Container_InputState xNewInput(m_xInputState);
                xNewInput.SetStateHash(pxData->GetInputIndex(), pxData->GetStateHashID());
                ChangeState(xNewInput);
            }
            return true;


        }
        case ASURA_MSG_CONTAINER_CHANGE_STATE_MULTIPLE_INPUTS: {
            const Asura_Message_Container_ChangeStateMultipleInputs *pxData = static_cast<const Asura_Message_Container_ChangeStateMultipleInputs *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {

                Asura_Container_InputState xNewInput(m_xInputState);
                xNewInput.SetMultipleStateHashes(pxData->GetStateHashes(), 8u);
                ChangeState(xNewInput);
            }
            return true;



        }
        case ASURA_MSG_DESTRUCT: {
            SendOnDestructionMessages();
            SetThisAndClientsAsDestroyed();
            return true;


        }
        case ASURA_MSG_APPLY_LINEAR_FORCE: {
            ProcessMessage_ApplyLinearImpulse(pxMessage);
            return true;


        }
        case ASURA_MSG_RESTORE_HEALTH: {
            RestoreHealth(pxMessage);
            return true;


        }
        case ASURA_MSG_CONTAINER_ENABLE_EXTERNAL_CONTROL: {
            SetExternallyControlled(true);
            return true;

        }
        case ASURA_MSG_CONTAINER_DISABLE_EXTERNAL_CONTROL: {
            SetExternallyControlled(false);
            return true;


        }
        case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
        case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
        case ASURA_MSG_AXON_GS2_TAKE_LINK:
        case ASURA_MSG_AXON_GS2_LEAVE_NODE:
        case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE:
        case ASURA_MSG_AXON_GS2_ANIM_CHANGE:
        case ASURA_MSG_AXON_GS2_USE_NODE:
        case ASURA_MSG_AXON_SET_BEHAVIOUR_TREE:
        case ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE:
        case ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL: {
            if (GetBrain()) {

                GetBrain()->DoHandleMessage(pxMessage);
            }
            return true;




        }
        case ASURA_MSG_AXON_GS2_ANIM_SEQUENCE_DATA: {
            return true;




        }
    }
    return PARENT::HandleMessage(pxMessage);
}










// match: 0x00F24D10
void Asura_ServerEntity_Container::OnApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirection, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, unsigned int uFromGuid, int iRigidBodyHandle)
{
    if (!IsEntityActive()) return;
    if (m_xInputState.IsOff()) return;

    Asura_ClientEntity_Container *const pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (!pxClient) return;

    bool bApplyImpulses = true;


    if (xImpulseData.GetDamageAtNearRange() > 0.0f && IsDamageable()) {

        const Asura_ClientContainerInstance *pxClientInstance = pxClient->GetClientInstanceRoot();
        if (!pxClientInstance) return;


        Asura_Container_ClientFunctor_FindDamageableMeshes xFunctor(xSourcePos, iRigidBodyHandle, xImpulseData.GetFarRange());
        pxClientInstance->Traverse(xFunctor);


        for (unsigned int u = 0u; u < xFunctor.GetNumOutput(); ++u) {

            float fDistance = 0.0f;
            unsigned int uUniqueID = 0xFFFFFFFF;
            xFunctor.GetOutput(u, fDistance, uUniqueID);

            const float fDamageToApply = xImpulseData.CalculateDamagePower(fDistance);




            const bool bAllowImpulse = ApplyDamageFromMsg(uUniqueID, fDamageToApply, xSourcePos, xOffsetFromCentreOfMass, xImpulseData, uFromGuid, true);

            if (!bAllowImpulse) {


                bApplyImpulses = false;
            }
        }
    }


    if (bApplyImpulses && pxClient->GetPhysicsBlockStorage().HasDynamicObjects()) {

        pxClient->ApplyLinearImpulseFromMsg(xSourcePos, xDirection, xOffsetFromCentreOfMass, xImpulseData, iRigidBodyHandle);
    }
}



// match: 0x00F258A0
void Asura_ServerEntity_Container::ProcessMessage_ApplyLinearImpulse(const Asura_Message *pxMessage)
{
    if (!IsEntityActive()) return;

    const Asura_Message_ApplyForce_Linear *pxData = static_cast<const Asura_Message_ApplyForce_Linear *>(pxMessage->GetData());
    if (!pxData) return;


    Asura_Vector_3 xSourcePos(0.0f, 0.0f, 0.0f);
    Asura_Vector_3 xDirectionFromMsg(0.0f, 0.0f, 0.0f);
    if (pxData->m_uSourcePosObjectGuid != 999u) {

        bool bFound = Asura_ServerEntity_PhysicalObject::GetEntityPositionFromPhysics(pxData->m_uSourcePosObjectGuid, xSourcePos);
        if (!bFound) {

            ASURA_ASSERTF(false, "Can't find Source pos object in Apply Linear Impulse message! (Guid %d). Set it in Message Editor.", GetGuid());
            bFound = Asura_ServerEntity_PhysicalObject::GetEntityPositionFromPhysics(pxMessage->GetFromGuid(), xSourcePos);
            if (!bFound) {

                ASURA_ASSERTF(false, "Can't even find the sender of Apply Linear Impulse message! (Guid %d). Message ignored.", GetGuid());
                return;

            }
        }
    } else {
        float fSinHor, fCosHor;
        float fSinVer;
        float fCosVer;
        Asura_Maths::SinCos2(pxData->m_fHorizontalAngle, pxData->m_fVerticalAngle, fSinHor, fCosHor, fSinVer, fCosVer);


        xDirectionFromMsg.x = fSinHor * fCosVer;
        xDirectionFromMsg.y = -fSinVer;
        xDirectionFromMsg.z = fCosHor * fCosVer;

        xSourcePos = GetPosition() - xDirectionFromMsg;

    }
    ApplyForceMsg_ImpulseData xImpulseData;
    if (!xImpulseData.FillFromBlueprint(pxData->m_uExtraInfoBPHash)) {





        ASURA_ASSERTF(false, "Failed to find blueprint data for apply force message sent from container entity guid '%d' (container '0x%d')", GetGuid(), GetContainerHash());


        return;


    }
    OnApplyLinearImpulseFromMsg(xSourcePos, xDirectionFromMsg, pxData->m_xOffsetFromCentreOfMass, xImpulseData, pxMessage->GetFromGuid(), -1);
}


// match: 0x00F25E70
// Asura_ServerEntity_Container::ChangeState
void Asura_ServerEntity_Container::ChangeState(const Asura_Container_InputState &xNewInputState)
{





















    if (m_xInputState != xNewInputState) {
        PreStateChange();
        if (m_pxServerInstance != NULL) {
            m_pxServerInstance->PreStateChange(NULL);
        }
        m_uContainerFlags = m_uContainerFlags & 0xFFFFFFDF;
        m_xInputState = xNewInputState;
        RequestClientUpdate();
        if (m_pxServerInstance != NULL) {
            m_pxServerInstance->ChangeState(m_xInputState, NULL);
            m_pxServerInstance->PostStateChange(NULL);
        }
        PostStateChange();
    }
}
// match: 0x00F26010
// Asura_ServerEntity_Container::OverrideInputState
void Asura_ServerEntity_Container::OverrideInputState(const unsigned int uUniqueID, const Asura_Container_InputState &xInputState, const bool bPermanentOverride)
{






















    Asura_ServerContainerInstance_Collection *const pxCollection;
    Asura_Message *pxMessage;
    Asura_Message_Container_OverrideState *pxData;
    unsigned int u;
    ASURA_ASSERTF(m_pxServerInstance, "No server instance for container entity %u. Can't override input state.", GetGuid()); // @L802
    if (m_pxServerInstance == NULL) {
        return;
    }
    pxCollection = m_pxServerInstance->FindFromUniqueID_Collection(uUniqueID);
    ASURA_ASSERT(pxCollection, "Null container collection pointer in OverrideInputState");
    if (pxCollection == NULL) {
        return;
    }
    const bool bWasOverrideFlagSet = pxCollection->GetInputStateOverrideFlags().HasOverrides();
    const unsigned int uStateOverrideFlagMask = Asura_Container_OverrideFlags::GetFlagMask(bPermanentOverride);
    Asura_Container_OverrideFlags xFlagMask(uStateOverrideFlagMask);
    Asura_Container_InputStateWithOverride xNewOverrideState(pxCollection->GetInputState(), pxCollection->GetInputStateOverrideFlags());
    const bool bChanged = xNewOverrideState.MergeOverride(xInputState, xFlagMask);
    if (!bChanged) {
        return;
    }
    if (!bWasOverrideFlagSet) {
        ASURA_ASSERT(xNewOverrideState.GetFlags().HasOverrides(), "Expected override flag to be set!");
        IncrementNumOverrideStatesToSend();
    }
    PreStateChange();
    m_pxServerInstance->PreStateChange(NULL);
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFDF;
    pxCollection->SetInputStateOverride(xNewOverrideState);
    pxCollection->ChangeState(xNewOverrideState.GetState(), NULL);
    pxMessage = Asura_Network::CreateMessage(198, 40u, 0, NULL);
    if (pxMessage != NULL) {
        pxData = pxMessage->GetData();
        if (pxData != NULL) {
            pxData->m_uUniqueID = uUniqueID;
            pxData->m_uStateOverrideFlags = uStateOverrideFlagMask;
            if (!bPermanentOverride) {
                pxData->m_uStateOverrideFlags = Asura_Container_OverrideFlags::GetStickyMask() | pxData->m_uStateOverrideFlags;
            }
            const unsigned int uNumInputs = xInputState.GetNumInputs();
            u = 0u;
            for (; u < 8u; u = u + 1) {
                if (u < uNumInputs) {
                } else {
                }
                pxData->m_auStateHash[u] = 0u;
            }
        }
        pxMessage->UseGuaranteedDelivery();
        Send(pxMessage, 2u);
    }
    m_pxServerInstance->PostStateChange(NULL);
    PostStateChange();
}
// match: 0x00F26630
// Asura_ServerEntity_Container::GetHealthInstance
Asura_ServerContainerInstance_Health *Asura_ServerEntity_Container::GetHealthInstance(unsigned int uUniqueID, bool *pbIsDamageable) const
{



































    Asura_ServerContainerInstance_Collection *const pxCollection;
    Asura_ServerContainerInstance_Health *const pxHealth;
    if (pbIsDamageable != NULL) {
        *pbIsDamageable = false;
    }
    if (m_pxServerInstance == NULL) {
        return NULL;
    }
    if (uUniqueID == -1) {
        return NULL;
    }
    pxCollection = m_pxServerInstance->FindFromUniqueID_CollectionOrParent(uUniqueID);
    ASURA_ASSERTF(pxCollection, "Couldn't find relevant collection (id = 0x%02x) for entity %u.", uUniqueID, GetGuid()); // @L899
    if (pxCollection == NULL) {
        return NULL;
    }
    pxHealth = pxCollection->FindHealth(false);
    if (pxHealth == NULL) {
        return NULL;
    }
    const Asura_ServerContainerInstance_Mesh *const pxHitMesh = m_pxServerInstance->FindFromUniqueID_Mesh(uUniqueID);
    if (pxHitMesh != NULL) {
        if (!pxHitMesh->IsOff()) {
            if (pxHitMesh->IsIgnoreForDamage()) {
                return pxHealth;
            }
            if (pbIsDamageable != NULL) {
                if (!pxHealth->IsOff()) {
                    *pbIsDamageable = true;
                }
            }
        }
    }
    return pxHealth;
}
// match: 0x00F26810
// Asura_ServerEntity_Container::ApplyDamage
bool Asura_ServerEntity_Container::ApplyDamage(Asura_Container_ApplyDamageOutput &xOutput, const Asura_Container_ApplyDamageInput &xInput, unsigned int uUniqueID, bool bSendMessageToClient, Asura_Container_ServerFunctor_NonConst *pxPreStateChangeFunctor, Asura_Container_ServerFunctor_NonConst *pxStateChangeFunctor, Asura_Container_ServerFunctor_NonConst *pxPostStateChangeFunctor)
{











































































    Asura_ServerContainerInstance_Collection *const pxCollection;
    Asura_ServerContainerInstance_Health *const pxHealth;
    Asura_Message *pxMessage;
    Asura_Message_Container_ChangeHealth *pxData;
    Asura_Collection_Vector<Asura_ServerContainerInstance *> &xChildCollection;
    float fClosestDistanceSquared;
    unsigned int uClosestUniqueID;
    Asura_ServerContainerInstance *pxChild;
    float fBSRadius;
    const float fDamage = xInput.GetDamage();
    xOutput.Reset();
    if (fDamage == 0.0f) {
        return false;
    }
    if (m_pxServerInstance == NULL) {
        ASURA_ASSERTF(0, "No server instance for container entity %u. Can't apply damage.", GetGuid()); // @L968
        return false;
    }
    if (uUniqueID == -1) {
        ASURA_ASSERT(0, "Invalid unique ID.");
        return false;
    }
    pxCollection = m_pxServerInstance->FindFromUniqueID_CollectionOrParent(uUniqueID);
    if (pxCollection == NULL) {
        ASURA_ASSERTF(0, "Couldn't find relevant collection (id = 0x%02x) for entity %u. Can't apply damage.", uUniqueID, GetGuid()); // @L982
        return false;
    }
    pxHealth = pxCollection->FindHealth(true);
    if (pxHealth == NULL) {
        return false;
    }
    const Asura_ServerContainerInstance_Mesh *const pxHitMesh = m_pxServerInstance->FindFromUniqueID_Mesh(uUniqueID);
    if (pxHitMesh != NULL) {
        if (!pxHitMesh->IsOff()) {
            if (pxHitMesh->IsIgnoreForDamage()) {
                return false;
            }
            xOutput.m_bFound = true;
            xOutput.m_fOldHealth = pxHealth->GetHealth();
            xOutput.m_fOldHealthPercent = pxHealth->GetHealthPercent();
            const bool bChangedHealth = pxHealth->ApplyDamage(fDamage);
            xOutput.m_fNewHealth = pxHealth->GetHealth();
            xOutput.m_fNewHealthPercent = pxHealth->GetHealthPercent();
            if (!bChangedHealth) {
                return false;
            }
            xOutput.m_bChangedHealth = true;
            if (pxCollection->HasDamageOverrideChanged(xOutput.m_fOldHealthPercent, xOutput.m_fNewHealthPercent)) {
                PreStateChange();
                pxCollection->PreStateChange(pxPreStateChangeFunctor);
                pxCollection->SetInputStateOverrideStickyFlag();
                pxCollection->ChangeState(pxCollection->GetInputState(), pxStateChangeFunctor);
                xOutput.m_bDamageOverrideChanged = true;
                m_uContainerFlags = m_uContainerFlags & 0xFFFFFFDF;
                m_xInterface.RegisterForHandleEvents(*pxCollection, true, true);
            } else {
                if (xOutput.m_fOldHealth > 0.0f && xOutput.m_fNewHealth == 0.0f) {
                    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFDF;
                }
            }
            if (bSendMessageToClient) {
                const float fNewHealth = pxHealth->GetHealth();
                pxMessage = Asura_Network::CreateMessage(195, 8u, 0, NULL);
                if (pxMessage != NULL) {
                    pxData = pxMessage->GetData();
                    if (pxData != NULL) {
                        pxData->m_uUniqueID = pxHealth->GetUniqueID();
                        pxData->m_fHealth = fNewHealth;
                    }
                    if (fNewHealth == 0.0f) {
                        pxMessage->UseGuaranteedDelivery();
                    }
                    Send(pxMessage, 2u);
                }
            }
            if (xOutput.m_bDamageOverrideChanged) {
                const float fEnergyAbsorption = pxHealth->GetContainer().GetEnergyAbsorption();
                pxCollection->PostStateChange(pxPostStateChangeFunctor);
                PostStateChange();
                const float fChildDamage = fDamage * fEnergyAbsorption;
                if (1.0f > fEnergyAbsorption) {
                    fChildDamage = fDamage * fEnergyAbsorption;
                    if (fChildDamage > 0.0f) {
                        const Asura_ClientEntity_Container *pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
                        if (pxClient != NULL) {
                            xChildCollection = pxCollection->GetChildCollection();
                            uClosestUniqueID = 0xFFFFFFFF;
                            fClosestDistanceSquared = LargeFloat;
                            Asura_Vector_3 xDamagePosition;
                            xInput.GetPosition(xDamagePosition);
                            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ServerContainerInstance *> > xIterator = xChildCollection.BeginIteration();
                            for (; xIterator.IsIterating(); xIterator.Next()) {
                                xIterator.GetData();
                                pxChild = xIterator.GetData();
                                if (pxChild != NULL) {
                                    const unsigned int uChildUniqueID = pxChild->GetUniqueID();
                                    const Asura_ClientContainerInstance *pxClientChild = pxClient->FindFromUniqueID(uChildUniqueID);
                                    Asura_Vector_3 xBSCentre;
                                    if (pxClientChild != NULL) {
                                        if (pxClientChild->GetTightBoundingSphere(fBSRadius, xBSCentre)) {
                                            Asura_Vector_3 xDifference = xDamagePosition - xBSCentre;
                                            const float fDistanceSquared = xDifference.MagnitudeSquared();
                                            const float fBSRadiusSquared = Asura_Maths::Square<float>(fBSRadius);
                                            if (fBSRadiusSquared >= fDistanceSquared && fClosestDistanceSquared > fDistanceSquared) {
                                                fClosestDistanceSquared = fDistanceSquared;
                                                uClosestUniqueID = uChildUniqueID;
                                            }
                                        }
                                    }
                                }
                            }
                            if (uClosestUniqueID != -1) {
                                Asura_Container_ApplyDamageInput xChildInput(fChildDamage, xDamagePosition);
                                Asura_Container_ApplyDamageOutput xChildOutput;
                                ApplyDamage(xChildOutput, xInput, uClosestUniqueID, bSendMessageToClient, pxPreStateChangeFunctor, pxStateChangeFunctor, pxPostStateChangeFunctor);
                            }
                        }
                    }
                }
                if (!pxCollection->IsOff()) {
                    WakeUpPhysics(pxCollection->GetUniqueID());
                }
            }
            SendOnHealthPercentMessages(xOutput.m_fOldHealthPercent, xOutput.m_fNewHealthPercent);
        }
    }
    return true;
}
// match: 0x00F273F0
// Asura_ServerEntity_Container::FindFromUniqueID
Asura_ServerContainerInstance *Asura_ServerEntity_Container::FindFromUniqueID(unsigned int uUniqueID)
{
    if (m_pxServerInstance != NULL) {
        return m_pxServerInstance->FindFromUniqueID(uUniqueID);
    }
    return NULL;
}
// match: 0x00F27470
// Asura_ServerEntity_Container::FindFromUniqueID
const Asura_ServerContainerInstance *Asura_ServerEntity_Container::FindFromUniqueID(unsigned int uUniqueID) const
{




    if (m_pxServerInstance != NULL) {
        return m_pxServerInstance->FindFromUniqueID(uUniqueID);
    }
    return NULL;
}
// match: 0x00F274F0
// Asura_ServerEntity_Container::ForceOff
bool Asura_ServerEntity_Container::ForceOff(const unsigned int uUniqueID, const bool bSendMessageToClient)
{















    Asura_ServerContainerInstance *const pxInstance;
    Asura_Message *pxMessage;
    Asura_Message_Container_ForceInstanceOff *pxData;
    if (m_pxServerInstance == NULL) {
        return false;
    }
    pxInstance = m_pxServerInstance->FindFromUniqueID(uUniqueID);
    if (pxInstance == NULL) {
        ASURA_ASSERTF(0, "Failed to find container instance (uid=0x%x) for entity %u", uUniqueID, GetGuid()); // @L1193
        return false;
    }
    if (!pxInstance->ForceOff()) {
        return false;
    }
    if (bSendMessageToClient) {
        pxMessage = Asura_Network::CreateMessage(211, 4u, 0, NULL);
        if (pxMessage != NULL) {
            pxData = pxMessage->GetData();
            if (pxData != NULL) {
                pxData->m_uUniqueID = uUniqueID;
            }
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2u);
        }
    }
    m_uNumForcedOffInstanceParam = m_uNumForcedOffInstanceParam + 1;
    ASURA_ASSERT(CalculateNumForcedOffInstanceParam() == m_uNumForcedOffInstanceParam, "Error: mismatch in number of forced off instances!");
    InitialiseConstraints();
    return true;
}
// match: 0x00F27810
// Asura_Container_ServerFunctor_ForcedOffCounter::Asura_Container_ServerFunctor_ForcedOffCounter
Asura_Container_ServerFunctor_ForcedOffCounter::Asura_Container_ServerFunctor_ForcedOffCounter()
    : m_uCount(0u)
{ }
// match: 0x00F27880
// Asura_Container_ServerFunctor_ForcedOffCounter::GetCount
unsigned int Asura_Container_ServerFunctor_ForcedOffCounter::GetCount() const
{ return m_uCount; }
// match: 0x00F278C0
// Asura_Container_ServerFunctor_ForcedOffCounter::Process
void Asura_Container_ServerFunctor_ForcedOffCounter::Process(const Asura_ServerContainerInstance *pxEntry)
{





    if (pxEntry->GetFlag(2u)) {
        m_uCount = m_uCount + 1;
    }
}
// match: 0x00F27730
// Asura_ServerEntity_Container::CalculateNumForcedOffInstanceParam
unsigned int Asura_ServerEntity_Container::CalculateNumForcedOffInstanceParam() const
{





    Asura_Container_ServerFunctor_ForcedOffCounter xCounter;
    if (m_pxServerInstance != NULL) {
        m_pxServerInstance->Traverse(xCounter);
    }
    return xCounter.GetCount();
}
// match: 0x00F279F0
// Asura_ServerEntity_Container::SendOnHealthPercentMessages
void Asura_ServerEntity_Container::SendOnHealthPercentMessages(float fOldHealthPercent, float fNewHealthPercent)
{


    int i;
    const Asura_EventAndMessage *pxNextEvent = GetEvents();
    i = GetNumEvents();
    pxNextEvent = pxNextEvent + 1;
    i = i - 1;
    while (i != 0) {
        if (!pxNextEvent->m_xMessageBlock.GetNumberOfMessagesInBlock()) {
            continue;
        }
        const unsigned short usEventID = pxNextEvent->m_usEventID;
        if (usEventID >= 15 && usEventID <= 114) {
            const float fThresholdPercent = (float)(usEventID - 15);
            if (fOldHealthPercent > fThresholdPercent && fThresholdPercent >= fNewHealthPercent) {
                pxNextEvent->m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
            }
        }
    }
}
// match: 0x00F27EE0
// Asura_Container_ServerFunctor_RestoreHealth::Asura_Container_ServerFunctor_RestoreHealth
Asura_Container_ServerFunctor_RestoreHealth::Asura_Container_ServerFunctor_RestoreHealth()
    : m_bDataChanged(false)
{ }
// match: 0x00F28070
// Asura_Container_ServerFunctor_RestoreHealth::HasDataChanged
bool Asura_Container_ServerFunctor_RestoreHealth::HasDataChanged() const
{ return m_bDataChanged; }
// match: 0x00F280B0
// Asura_Container_ServerFunctor_RestoreHealth::Process
void Asura_Container_ServerFunctor_RestoreHealth::Process(Asura_ServerContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == 12u) {
        ProcessHealth(pxEntry);
        return;
    }
    if (pxEntry->GetClassification() == 3u) {
        ProcessCollection(pxEntry);
    }
}
// match: 0x00F28140
// Asura_Container_ServerFunctor_RestoreHealth::GetTraversalFlags
void Asura_Container_ServerFunctor_RestoreHealth::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Health);
    xFlags.AddClassification(AsuraContainerClass_Collection);
}
// match: 0x00F281A0
// Asura_Container_ServerFunctor_RestoreHealth::ProcessHealth
void Asura_Container_ServerFunctor_RestoreHealth::ProcessHealth(Asura_ServerContainerInstance_Health *const pxHealth)
{
    const float fCurrentHealth = pxHealth->GetHealth();
    const float fInitialHealth = pxHealth->GetInitialHealth();
    if (fCurrentHealth != fInitialHealth) {
        pxHealth->SetHealth(fInitialHealth);
        m_bDataChanged = true;
    }
}
// match: 0x00F28240
// Asura_Container_ServerFunctor_RestoreHealth::ProcessCollection
void Asura_Container_ServerFunctor_RestoreHealth::ProcessCollection(Asura_ServerContainerInstance_Collection *const pxCollection)
{











    if (pxCollection->HasInputStateOverrides()) {
        pxCollection->ResetInputStateOverride();
        m_bDataChanged = true;
    }
}
// match: 0x00F27B10
// Asura_ServerEntity_Container::RestoreHealth
void Asura_ServerEntity_Container::RestoreHealth(const Asura_Message *pxMessage)
{



























    if (pxMessage == NULL) {
        return;
    }
    if (m_pxServerInstance == NULL) {
        ASURA_ASSERTF(0, "No server instance for container entity %u. Can't restore health.", GetGuid()); // @L1357
        return;
    }
    Asura_Container_ServerFunctor_RestoreHealth xFunctor;
    m_pxServerInstance->Traverse(xFunctor);
    const bool bHasDataChanged = xFunctor.HasDataChanged();
    if (!bHasDataChanged) {
        return;
    }
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFDF;
    m_uNumPhysicsParam = 0u;
    m_pxServerInstance->ResetPhysicsParam();
    m_uNumOverrideStatesToSend = 0u;
    PreStateChange();
    m_pxServerInstance->PreStateChange(NULL);
    m_pxServerInstance->ChangeState(m_xInputState, NULL);
    Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
    UpdateDynamicPhysicsData(true);
    m_pxServerInstance->PostStateChange(NULL);
    PostStateChange();
    WakeUpPhysics();
}
// match: 0x00F285D0
// Asura_Container_ServerFunctor_IsDamageable::Asura_Container_ServerFunctor_IsDamageable
Asura_Container_ServerFunctor_IsDamageable::Asura_Container_ServerFunctor_IsDamageable()
    : m_bDamageable(false)
{ }
// match: 0x00F28640
// Asura_Container_ServerFunctor_IsDamageable::IsDamageable
bool Asura_Container_ServerFunctor_IsDamageable::IsDamageable() const
{ return m_bDamageable; }
// match: 0x00F28680
// Asura_Container_ServerFunctor_IsDamageable::Process
void Asura_Container_ServerFunctor_IsDamageable::Process(const Asura_ServerContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == 12u) {
        ProcessHealth(pxEntry);
    }
}
// match: 0x00F286F0
// Asura_Container_ServerFunctor_IsDamageable::GetTraversalFlags
void Asura_Container_ServerFunctor_IsDamageable::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Health);
}
// match: 0x00F28750
// Asura_Container_ServerFunctor_IsDamageable::ProcessHealth
void Asura_Container_ServerFunctor_IsDamageable::ProcessHealth(const Asura_ServerContainerInstance_Health *const pxHealth)
{








    if (!pxHealth->IsOff()) {
        m_bDamageable = true;
        SetDone();
    }
}
// match: 0x00F28430
// Asura_ServerEntity_Container::IsDamageable
bool Asura_ServerEntity_Container::IsDamageable() const
{









    m_uContainerFlags = m_uContainerFlags | 32;
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFEF;
    ASURA_ASSERT(m_pxServerInstance, "Null server instance");
    if (m_pxServerInstance != NULL) {
        Asura_Container_ServerFunctor_IsDamageable xFunctor;
        m_pxServerInstance->Traverse(xFunctor);
        m_uContainerFlags = m_uContainerFlags & 0xFFFFFFEF | (xFunctor.IsDamageable() & 1) << 4;
    }
    return m_uContainerFlags >> 4 & 1;
}
// match: 0x00F288A0
// Asura_ServerEntity_Container::IsDamageable
bool Asura_ServerEntity_Container::IsDamageable(unsigned int uUniqueID) const
{
    bool bIsDamageable;
    bIsDamageable = false;
    GetHealthInstance(uUniqueID, &bIsDamageable);
    return bIsDamageable;
}
// match: 0x00F28950
// Asura_ServerEntity_Container::GetHealth
float Asura_ServerEntity_Container::GetHealth(unsigned int uUniqueID) const
{
    const Asura_ServerContainerInstance_Health *pxHealth = GetHealthInstance(uUniqueID, NULL);
    if (pxHealth != NULL) {
    } else {
    }
    return 0.0f;
}
// match: 0x00F289F0
// Asura_ServerEntity_Container::GetMaxHealth
float Asura_ServerEntity_Container::GetMaxHealth(unsigned int uUniqueID) const
{
    const Asura_ServerContainerInstance_Health *pxHealth = GetHealthInstance(uUniqueID, NULL);
    if (pxHealth != NULL) {
    } else {
    }
    return 0.0f;
}
// match: 0x00F28A90
// Asura_ServerEntity_Container::GetHealthPercent
float Asura_ServerEntity_Container::GetHealthPercent(unsigned int uUniqueID) const
{
    const Asura_ServerContainerInstance_Health *pxHealth = GetHealthInstance(uUniqueID, NULL);
    if (pxHealth != NULL) {
    } else {
    }
    return 100.0f;
}
// match: 0x00F28B30
// Asura_ServerEntity_Container::AdjustNumberOfInputStates
void Asura_ServerEntity_Container::AdjustNumberOfInputStates()
{
    unsigned int u;
    const unsigned int uNumInputs = m_xInputState.GetNumInputs();
    const Asura_Container *pxContainer = Asura_Container_System::FindContainer(GetContainerHash());
    ASURA_ASSERTF(pxContainer, "Container (0x%08x) not found.", GetContainerHash()); // @L1506
    if (pxContainer == NULL) {
        return;
    }
    if (pxContainer->GetClassification() != 3u) {
        ASURA_ASSERT(0, "Wrong container classification");
        return;
    }
    const Asura_Container_Collection *const pxCollection = pxContainer;
    const unsigned int uNewNumInputs = pxCollection->GetNumInputs();
    if (uNewNumInputs != uNumInputs) {
        u = uNumInputs;
        for (; u < uNewNumInputs; u = u + 1) {
            m_xInputState.SetStateHash(u, 0u);
        }
        m_xInputState.SetNumInputs(uNewNumInputs);
    }
}
// match: 0x00F28D20
// Asura_ServerEntity_Container::PostLoadInitialise
void Asura_ServerEntity_Container::PostLoadInitialise()
{
    Asura_Entity_Server::PostLoadInitialise();
    CreateInstance(true);
    if (GetBrain()) {
        GetBrain()->PostLoadInitialise();
    }
}
// match: 0x00F28DC0
// Asura_ServerEntity_Container::PreDestructionShutdown
void Asura_ServerEntity_Container::PreDestructionShutdown()
{
    ShutdownAndDestroyBrain();
    DestroyInstance();
    Asura_Entity::PreDestructionShutdown();
}
// match: 0x00F28E40
// Asura_ServerEntity_Container::InitialiseFromBlueprint
void Asura_ServerEntity_Container::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{




    Asura_Entity::InitialiseFromBlueprint(xBlueprint);
    if (GetBrain()) {
        GetBrain()->InitialiseFromBlueprint(xBlueprint);
    }
}
// match: 0x00F28EE0
// Asura_ServerEntity_Container::SendOnDestructionMessages
void Asura_ServerEntity_Container::SendOnDestructionMessages()
{


    SendMessagesForEvent(119);
}
// match: 0x00F28F40
// Asura_ServerEntity_Container::MakeClientUpdateMessage
void Asura_ServerEntity_Container::MakeClientUpdateMessage()
{





















    Asura_Message *pxMessage;
    Asura_Message_Container_ClientUpdate *pxData;
    if (!Asura_Container_System::GetEnableHeartbeats()) {
        if (Asura_Network::IsExternalNetworkActive()) {
            const int eUpdateMode = GetPeriodicClientUpdateList()->GetUpdateMode(GetGuid());
            if (eUpdateMode == 2) {
                SetNeverUpdateClient();
                return;
            }
        }
    }
    UpdateDynamicPhysicsData(false);
    pxMessage = NULL;
    if (m_uNumPhysicsParam == 0u) {
        pxMessage = Asura_Network::CreateMessage(152, 8u, 0, NULL);
        if (pxMessage != NULL) {
            pxData = pxMessage->GetData();
            if (pxData != NULL) {
                pxData->FillIn(this);
            }
        }
    } else {
        if (m_uNumPhysicsParam == 1u) {
            pxMessage = Asura_Network::CreateMessage(196, 40u, 0, NULL);
            if (pxMessage != NULL) {
                pxData = pxMessage->GetData();
                if (pxData != NULL) {
                    pxData->FillIn(this);
                }
            }
        } else {
            pxMessage = Asura_Network::CreateMessage(197, 172u, 0, NULL);
            if (pxMessage != NULL) {
                pxData = pxMessage->GetData();
                if (pxData != NULL) {
                    pxData->FillIn(this);
                }
            }
        }
    }
    if (pxMessage != NULL) {
        Send(pxMessage, 2u);
    }
}
// match: 0x00F29110
// Asura_ServerEntity_Container::OnEntityActivateMessage
void Asura_ServerEntity_Container::OnEntityActivateMessage()
{









    MakeCreateMessage(999u, false);
    m_uContainerFlags = m_uContainerFlags | 1;
    Asura_Entity_Server::OnEntityActivateMessage();
    UpdateWaypointLinkBlocksOnActiveChange(true);
}
// match: 0x00F291B0
// Asura_ServerEntity_Container::OnEntityDeactivateMessage
void Asura_ServerEntity_Container::OnEntityDeactivateMessage()
{



    UpdateStoredConstraintData();
    Asura_Entity_Server::OnEntityDeactivateMessage();
    UpdateWaypointLinkBlocksOnActiveChange(false);
}
// match: 0x00F29220
// Asura_ServerEntity_Container::OnEntityActivate
void Asura_ServerEntity_Container::OnEntityActivate()
{

    Asura_Entity_Server::OnEntityActivate();
    if (GetBrain()) {
        SetBrainActive(true);
    }
}
// match: 0x00F29290
// Asura_ServerEntity_Container::OnEntityDeactivate
void Asura_ServerEntity_Container::OnEntityDeactivate()
{


    if (GetBrain()) {
        SetBrainActive(false);
    }
    Asura_Entity_Server::OnEntityDeactivate();
}
// match: 0x00F29300
// Asura_ServerEntity_Container::EnumerateProperties
void Asura_ServerEntity_Container::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{




































    Asura_Entity::EnumerateProperties(xEnumerator);
    xEnumerator.Enumerate(0x2A6AF24, Asura_Any_Type(GetPosition()), 3u, 1u, Asura_String("Position"), Asura_String("The base position of this container."));
    xEnumerator.Enumerate(0x359CD9F5, Asura_Any_Type(GetOrientationQuat()), 3u, 1u, Asura_String("Orientation"), Asura_String("The base orientation of this container."));
    Asura_Matrix_3x3 xOrientM;
    GetOrientationQuat().ToMatrix(xOrientM);
    xEnumerator.Enumerate(0xEDF9833F, Asura_Any_Type(xOrientM.GetColumn2()), 3u, 1u, Asura_String("Forward Vector"), Asura_String("The base forward vector of this container."));
    xEnumerator.Enumerate(0x288598AB, Asura_Any_Type(xOrientM.GetColumn1()), 3u, 1u, Asura_String("Up Vector"), Asura_String("The base up vector of this container."));
    xEnumerator.Enumerate(0x8EECF456, Asura_Any_Type(xOrientM.GetColumn0()), 3u, 1u, Asura_String("Right Vector"), Asura_String("The base right vector of this container."));
}
// match: 0x00F29730
// Asura_ServerEntity_Container::FillOverrideStates
unsigned int Asura_ServerEntity_Container::FillOverrideStates(Asura_Container_Create_Stream &xStream) const
{








    ASURA_ASSERT(m_pxServerInstance || m_uNumOverrideStatesToSend==0, "Null server instance");
    if (m_pxServerInstance != NULL && m_uNumOverrideStatesToSend > 0u) {
        xStream.ResetNumWritten();
        m_pxServerInstance->FillOverrideStates(xStream);
        ASURA_ASSERTF(xStream.GetNumWritten() == m_uNumOverrideStatesToSend, "Failed to write all of the container override states (wrote %u out of %u)", xStream.GetNumWritten(), m_uNumOverrideStatesToSend); // @L1754
        return xStream.GetNumWritten();
    }
    return 0u;
}
// match: 0x00F29990
// Asura_ServerEntity_Container::FillSharedMeshCachedData
unsigned int Asura_ServerEntity_Container::FillSharedMeshCachedData(Asura_Container_Create_Stream &xStream) const
{








    ASURA_ASSERT(m_pxServerInstance || m_uNumSharedMeshCachedData==0, "Null server instance");
    if (m_pxServerInstance != NULL && m_uNumSharedMeshCachedData > 0u) {
        xStream.ResetNumWritten();
        m_pxServerInstance->FillSharedMeshCachedData(xStream);
        ASURA_ASSERTF(xStream.GetNumWritten() == m_uNumSharedMeshCachedData, "Failed to write all of the container shared mesh parameters (wrote %u out of %u)", xStream.GetNumWritten(), m_uNumSharedMeshCachedData); // @L1775
        return xStream.GetNumWritten();
    }
    return 0u;
}
// match: 0x00F29B60
// Asura_ServerEntity_Container::MakeCreateMessage
void Asura_ServerEntity_Container::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
































    void *pStart;
    Asura_Message_Container_Create *pxData;
    Asura_Message *pxMessage;
    if (!IsEntityActive()) {
        return;
    }
    Asura_Container_Create_Stream xStream;
    pStart = xStream.GetAddress();
    Asura_Mem::Set(pStart, 0, 52u);
    pxData = pStart;
    ASURA_ASSERT(pxData, "Null message data pointer");
    xStream.SetPosition(52u);
    pxData->FillIn(xStream, this);
    const unsigned int uSize = xStream.GetPosition();
    pxMessage = Asura_Network::CreateMessage(153, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL) {
        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {
            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
    InitialiseConstraints();
}
// match: 0x00F29DE0
// Asura_ServerEntity_Container::GetProperty
bool Asura_ServerEntity_Container::GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const
{














    if (GetBrain()) {
        if (GetBrain()->GetProperty(uProperty, xOutputValue, xAdditionalData)) {
            return true;
        }
    }
    if (uProperty <= 0x359CD9F5) {
        if (uProperty != 0x359CD9F5) {
            if (uProperty != 0x2A6AF24) {
                if (uProperty != 0x288598AB) {
                    if (uProperty != 0x8EECF456) {
                        if (uProperty != 0xEDF9833F) {
                            xOutputValue = GetPosition();
                            return true;
                            xOutputValue = GetOrientationQuat();
                            return true;
                        }
                        Asura_Matrix_3x3 xOrientM;
                        GetOrientationQuat().ToMatrix(xOrientM);
                        xOutputValue = xOrientM.GetColumn2();
                        return true;
                        Asura_Matrix_3x3 xOrientM;
                        GetOrientationQuat().ToMatrix(xOrientM);
                        xOutputValue = xOrientM.GetColumn1().operator-();
                        return true;
                    }
                    Asura_Matrix_3x3 xOrientM;
                    GetOrientationQuat().ToMatrix(xOrientM);
                    xOutputValue = xOrientM.GetColumn0();
                    return true;
                    Asura_Entity::GetProperty(uProperty, xOutputValue, xAdditionalData);
                }
            }
        }
    }
    return Asura_Entity::GetProperty(uProperty, xOutputValue, xAdditionalData);
}
// match: 0x00F2A0C0
// Asura_ServerEntity_Container::RefreshUpdateableStatus
void Asura_ServerEntity_Container::RefreshUpdateableStatus()
{









    if (m_uNumDynamicPhysics <= 0u && m_uNumDynamicPhysics == 0u && m_uNumDynamicPhysics == 0u && m_fGameTimeToDie <= 0.0f) {
    } else {
    }
    const bool bShouldUpdate = true;
    const bool bIsInUpdateList = IsUpdateable();
    if (bShouldUpdate != bIsInUpdateList) {
        SetNeverUpdates(bShouldUpdate == bShouldUpdate);
    }
}
// match: 0x00F2A1B0
// Asura_ServerEntity_Container::Update
void Asura_ServerEntity_Container::Update()
{


































    Asura_Entity::Update();
    UpdateDynamicPhysicsData(true);
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFF7;
    operator delete(m_pxPendingVel);
    m_pxPendingVel = NULL;
    SetAlwaysUpdateClient(true);
    m_uContainerFlags = m_uContainerFlags | 2;
    if (Asura_Container_System::GetEnableHeartbeats()) {
        SetAlwaysUpdateClient(false);
    } else {
        SetNeverUpdateClient();
    }
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFFD;
    if (m_fGameTimeToDie > 0.0f) {
        SendOnDestructionMessages();
        SetThisAndClientsAsDestroyed();
    }
    RefreshUpdateableStatus();
}
// match: 0x00F2A360
// Asura_ServerEntity_Container::UpdateDynamicPhysicsData
void Asura_ServerEntity_Container::UpdateDynamicPhysicsData(bool bForceUpdate)
{






















    Asura_ServerContainerInstance *pxInstance;
    if (!bForceUpdate) {
        if (m_uUpdatedDynamicPhysicsFrameStamp == Asura_Timers::GetFrameNumber()) {
            return;
        }
    }
    m_uUpdatedDynamicPhysicsFrameStamp = Asura_Timers::GetFrameNumber();
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFFB;
    m_uNumDynamicPhysics = 0u;
    const Asura_ClientEntity_Container *pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClient == NULL) {
        return;
    }
    const Asura_Container_PhysicsBlock_Storage &xStorage = pxClient->GetPhysicsBlockStorage();
    const Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &xPhysicsBlocks = xStorage.GetPhysicsBlockCollection();
    Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock> xIterator = xPhysicsBlocks.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        const Asura_Container_PhysicsBlock &xPhysicsBlock = xIterator.GetData();
        const Asura_Physics_Object *pxPhysics = xPhysicsBlock.GetPhysics();
        if (pxPhysics != NULL) {
            ASURA_ASSERT(m_pxServerInstance, "Couldn't find container server instance to store physics data.");
            if (m_pxServerInstance != NULL) {
                pxInstance = m_pxServerInstance->FindFromUniqueID(xPhysicsBlock.m_uUniqueID);
                ASURA_ASSERT(pxInstance, "Couldn't find container server instance to store physics data.");
                if (pxInstance != NULL) {
                    const bool bAdded = pxInstance->StorePhysicsParam(pxPhysics);
                    if (bAdded) {
                        m_uNumPhysicsParam = m_uNumPhysicsParam + 1;
                    }
                }
            }
            if (!pxPhysics->IsIgnore()) {
                if (!pxPhysics->IsAsleep()) {
                    m_uContainerFlags = m_uContainerFlags | 4;
                }
                m_uNumDynamicPhysics = m_uNumDynamicPhysics + 1;
            }
        }
    }
    if (!IsUpdateable()) {
        RefreshUpdateableStatus();
    }
}
// match: 0x00F2A730
// Asura_ServerEntity_Container::GetStoredPhysicsVelocity
bool Asura_ServerEntity_Container::GetStoredPhysicsVelocity(const unsigned int uUniqueID, Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity, const bool bUseCreationVelocity)
{








    if (m_pxPendingVel != NULL && bUseCreationVelocity) {
        xLinVelocity = *m_pxPendingVel;
        xAngVelocity = m_pxPendingVel->m_xAngVelocity;
        return true;
    }
    if (m_pxServerInstance != NULL) {
        const Asura_ServerContainerInstance *pxFound = m_pxServerInstance->FindFromUniqueID(uUniqueID);
        if (pxFound != NULL) {
            return pxFound->GetPhysicsVelocity(xLinVelocity, xAngVelocity);
        }
    }
    return false;
}
// match: 0x00F2A820
// Asura_ServerEntity_Container::CreateInstance
void Asura_ServerEntity_Container::CreateInstance(bool bCallChangeState)
{





























    if (m_pxServerInstance != NULL) {
        if (m_pxServerInstance->GetContainerHash() != m_uContainerHash) {
            DestroyInstance();
        }
    }
    if (m_pxServerInstance == NULL) {
        ASURA_ASSERT(Asura_Container_System::GetSet().GetNumResources() > 0, "Failed to create server instance");
        m_pxServerInstance = Asura_Container_System::CreateServerInstance(m_uContainerHash, m_xInterface, m_pxServerInstance);
        if (m_pxServerInstance != NULL) {
            Asura_ServerContainerInstance_Properties xData(this, GetGuid());
            m_pxServerInstance->SetUniqueID(0u);
            m_pxServerInstance->Initialise(NULL, xData);
            AdjustNumberOfInputStates();
            if (bCallChangeState) {
                m_pxServerInstance->ChangeState(m_xInputState, NULL);
            }
            m_uNumFloatParamTotal = xData.m_uNumFloatParam;
            m_uContainerFlags = m_uContainerFlags & 0xFFFFFEFF | (0u < xData.m_uNumHealthInstances & 1) << 8;
            if (0u == xData.m_uNumHealthInstances) {
                m_uContainerFlags = m_uContainerFlags & 0xFFFFFFEF;
                m_uContainerFlags = m_uContainerFlags | 32;
            }
        }
    }
}
// match: 0x00F2AB00
// Asura_ServerEntity_Container::DestroyInstance
void Asura_ServerEntity_Container::DestroyInstance()
{



    Asura_Container_System::DestroyServerInstance(m_pxServerInstance);
    m_pxServerInstance = NULL;
    m_uNumPhysicsParam = 0u;
    operator delete(m_pxPendingVel);
    m_pxPendingVel = NULL;
}
// match: 0x00F2ABB0
// Asura_ServerEntity_Container::PostStateChange
void Asura_ServerEntity_Container::PostStateChange()
{



    InitialiseConstraints();
}
// match: 0x00F2AC00
// Asura_ServerEntity_Container::AddConstraint
void Asura_ServerEntity_Container::AddConstraint(unsigned int uConstraintEntityGuid)
{







    if (uConstraintEntityGuid != 999u) {
        if (m_pxConstraints == NULL) {
            m_pxConstraints = new Asura_Container_ConstraintList;
        }
        m_pxConstraints->Insert(uConstraintEntityGuid, uConstraintEntityGuid);
    }
}
// match: 0x00F2AD50
// Asura_ServerEntity_Container::InitialiseConstraints
void Asura_ServerEntity_Container::InitialiseConstraints()
{








    Asura_ServerEntity_Physics_Constraint *pxConstraintEntity;
    if (m_pxConstraints == NULL) {
        return;
    }
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> >,unsigned int,Asura_CollectionNode_HashTable<unsigned int,unsigned int> > xIter = m_pxConstraints->GetBegin();
    for (; xIter.IsIterating(); xIter.Next()) {
        xIter.GetData();
        const unsigned int uConstraintEntityGuid = xIter.GetData();
        pxConstraintEntity = Asura_ServerEntity_Physics_Constraint::FindEntity(uConstraintEntityGuid);
        if (pxConstraintEntity != NULL) {
            pxConstraintEntity->InitialiseConstraint();
        }
    }
}
// match: 0x00F2AEC0
// Asura_ServerEntity_Container::FillPhysicsParam
void Asura_ServerEntity_Container::FillPhysicsParam(Asura_Container_PhysicsParam *&pxPhysicsData, unsigned int uNumToWrite) const
{
    static unsigned char ucIgnore;
    ASURA_ASSERT(m_pxServerInstance, "Null server instance");
    if (m_pxServerInstance != NULL) {
        ASURA_ASSERT(uNumToWrite <= m_uNumPhysicsParam, "Requested too many physics param to write!");
        m_pxServerInstance->FillPhysicsParam(pxPhysicsData, uNumToWrite);
        AsuraAssert_CheckForInitialise();
        if (ucIgnore != g_ucAssertIgnoreCounter && uNumToWrite != 0u) {
            if (Asura_AssertFired("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_serverentity_container.cpp", 2198 + 6, "uNumToWrite == 0", "Failed to write all of the container physics parameters", &ucIgnore)) {
            }
        }
    }
}
// match: 0x00F2B080
// Asura_ServerEntity_Container::FillPhysicsParam
unsigned int Asura_ServerEntity_Container::FillPhysicsParam(Asura_Container_Create_Stream &xStream) const
{







    ASURA_ASSERT(m_pxServerInstance || m_uNumPhysicsParam==0, "Null server instance");
    if (m_pxServerInstance != NULL && m_uNumPhysicsParam > 0u) {
        xStream.ResetNumWritten();
        m_pxServerInstance->FillPhysicsParam(xStream);
        ASURA_ASSERTF(xStream.GetNumWritten() == m_uNumPhysicsParam, "Failed to write all of the container physics parameters (wrote %u out of %u)", xStream.GetNumWritten(), m_uNumPhysicsParam); // @L2220
        return xStream.GetNumWritten();
    }
    return 0u;
}
// match: 0x00F2B250
// Asura_ServerEntity_Container::FillFloatParam
unsigned int Asura_ServerEntity_Container::FillFloatParam(Asura_Container_Create_Stream &xStream) const
{








    ASURA_ASSERT(m_pxServerInstance || m_uNumFloatParamTotal==0, "Null server instance");
    if (m_pxServerInstance != NULL && m_uNumFloatParamTotal > 0u) {
        xStream.ResetNumWritten();
        m_pxServerInstance->FillFloatParam(xStream);
        ASURA_ASSERTF(xStream.GetNumWritten() <= m_uNumFloatParamTotal, "Too many float params (wrote %u out of %u)", xStream.GetNumWritten(), m_uNumFloatParamTotal); // @L2244
        return xStream.GetNumWritten();
    }
    return 0u;
}
// match: 0x00F2B420
// Asura_ServerEntity_Container::FillForcedOffInstanceParam
unsigned int Asura_ServerEntity_Container::FillForcedOffInstanceParam(Asura_Container_Create_Stream &xStream) const
{













    ASURA_ASSERT(m_pxServerInstance || m_uNumForcedOffInstanceParam==0, "Null server instance");
    if (m_pxServerInstance != NULL && m_uNumForcedOffInstanceParam > 0u) {
        xStream.ResetNumWritten();
        m_pxServerInstance->FillForcedOffInstanceParam(xStream);
        ASURA_ASSERTF(xStream.GetNumWritten() == m_uNumForcedOffInstanceParam, "Failed to write all of the container forced-off parameters (wrote %u out of %u)", xStream.GetNumWritten(), m_uNumForcedOffInstanceParam); // @L2265
        return xStream.GetNumWritten();
    }
    return 0u;
}
// match: 0x00F2B5F0
// Asura_ServerEntity_Container::FindBlueprint
const Asura_Container_Blueprint *Asura_ServerEntity_Container::FindBlueprint(unsigned int uBlueprintTypeHash, bool bIncludeDisabled) const
{


























































    if (bIncludeDisabled) {
        const Asura_Container *pxContainer = Asura_Container_System::FindContainer(m_uContainerHash);
        if (pxContainer != NULL) {
            if (pxContainer->GetClassification() == 3u) {
                const Asura_Container_Collection *const pxCollection = pxContainer;
                return pxCollection->FindBlueprintContainer(uBlueprintTypeHash);
            }
        }
    } else {
        const Asura_ClientContainerInstance *const pxClientInstance = GetClientInstance();
        if (pxClientInstance != NULL) {
            if (pxClientInstance->GetClassification() == 3u) {
                const Asura_ClientContainerInstance_Collection *const pxClientCollection = pxClientInstance;
                return pxClientCollection->FindBlueprint(uBlueprintTypeHash, bIncludeDisabled);
            }
        }
    }
    return NULL;
}
// match: 0x00F2B6E0
// Asura_ServerEntity_Container::GetClientInstance
const Asura_ClientContainerInstance *Asura_ServerEntity_Container::GetClientInstance() const
{












    if (m_xInputState.IsOff()) {
        return NULL;
    }
    const Asura_ClientEntity_Container *const pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClient != NULL) {
        return pxClient->GetClientInstanceRoot();
    }
    return NULL;
}
// match: 0x00F2B770
// Asura_ServerEntity_Container::SetExternallyControlled
void Asura_ServerEntity_Container::SetExternallyControlled(const bool bSet)
{



    Asura_Message *pxMessage;
    if ((m_uContainerFlags >> 7 & 1) != bSet) {
        if (bSet) {
        } else {
        }
        pxMessage = Asura_Network::CreateMessage(200, 0u, 0, NULL);
        if (pxMessage != NULL) {
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2u);
        }
        m_uContainerFlags = m_uContainerFlags & 0xFFFFFF7F | (bSet & 1) << 7;
    }
}
// match: 0x00F2B880
// Asura_ServerEntity_Container::CreateAndInitialiseBrain
void Asura_ServerEntity_Container::CreateAndInitialiseBrain()
{




    ASURA_ASSERTF(!GetBrain(), "Asura_ServerEntity_Container::CreateAndInitialiseBrain - we already have a brain. Guid %u", GetGuid()); // @L2408
    if (GetBrain()) {
        m_uContainerFlags = m_uContainerFlags | 64;
        return;
    }
    m_pxBrain = CreateBrain();
    if (GetBrain()) {
        m_uContainerFlags = m_uContainerFlags | 64;
        GetBrain()->Initialise();
        return;
    }
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFBF;
}
// match: 0x00F2BA10
// Asura_ServerEntity_Container::ShutdownAndDestroyBrain
void Asura_ServerEntity_Container::ShutdownAndDestroyBrain()
{
    if (GetBrain()) {
        GetBrain()->Shutdown();
        DestroyBrain(GetBrain());
        m_pxBrain = NULL;
    }
    if (GetBrainInterface()) {
        if (GetBrainInterface() != NULL) {
            GetBrainInterface()->~Axon_Brain_OwnerInterface();
        } else {
        }
        SetBrainInterface(NULL);
    }
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFBF;
}
// match: 0x00F2BC00
// Asura_ServerEntity_Container::CreateBrain
Axon_Brain *Asura_ServerEntity_Container::CreateBrain()
{
    SetBrainInterface(new Asura_Container_BrainInterface(*this));
    if (GetBrainInterface()) {
        return new Axon_Brain(*GetBrainInterface());
    }
    return NULL;
}
// match: 0x00F2BD40
// Asura_ServerEntity_Container::DestroyBrain
void Asura_ServerEntity_Container::DestroyBrain(Axon_Brain *pxBrain)
{
    if (pxBrain != NULL) {
        pxBrain->~Axon_Brain();
        return;
    }
}
// match: 0x00F2BDF0
// Asura_ServerEntity_Container::SetBrainActive
void Asura_ServerEntity_Container::SetBrainActive(const bool bActive)
{
    if (GetBrain()) {
        Asura_Message xTempMessage;
        Asura_Mem::Set(&xTempMessage, 0, 32u);
        xTempMessage.SetToGuid(GetGuid());
        xTempMessage.SetFromGuid(GetGuid());
        GetBrain()->DoHandleMessage(&xTempMessage);
    }
}
// match: 0x00F2BF00
// Asura_ServerEntity_Container::SetBrainPaused
void Asura_ServerEntity_Container::SetBrainPaused(const bool bPaused)
{
    Asura_Message *pxMessage;
    Axon_Msg_Set_Paused *pxData;
    if (GetBrain()) {
        pxMessage = Asura_Network::CreateMessage(42, 8u, 0, NULL);
        if (pxMessage != NULL) {
            pxData = pxMessage->GetData();
            pxData->m_bPause = bPaused;
            GetBrain()->DoHandleMessage(pxMessage);
            Asura_Network::DestroyMessage(pxMessage);
        }
    }
}
// match: 0x00F2BFC0
// Asura_ServerEntity_Container::CalculateLinkToBlock
bool Asura_ServerEntity_Container::CalculateLinkToBlock(const unsigned int uUniqueID, const Asura_Container &xContainer)
{
































    Asura_ClientEntity_Container *pxClientContianer;
    Asura_ClientContainerInstance *pxClientInstance;
    unsigned int u;
    unsigned int uNewSize;
    bool bFound;
    pxClientContianer = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClientContianer == NULL) {
        return false;
    }
    pxClientInstance = pxClientContianer->FindFromUniqueID(uUniqueID);
    if (pxClientInstance == NULL) {
        return false;
    }
    Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > xNewLinks(NULL);
    Asura_ContainerTraversalFlags xFlags;
    xFlags.AddClassification(AsuraContainerClass_WaypointBlocker);
    xFlags.AddClassification(AsuraContainerClass_Mesh);
    Asura_Container_ClientFunctor_GetBlockedLinks xFunctor(xNewLinks);
    pxClientInstance->Traverse(xFunctor, xFlags);
    if (!xNewLinks.GetSize()) {
        return false;
    }
    if (!m_xWaypointLinks.GetSize()) {
        if (xNewLinks.GetSize()) {
            m_xWaypointLinks = xNewLinks;
            return true;
        }
    }
    Asura_WaypointBlockerLink xSearch;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > xBegin(m_xWaypointLinks.GetBegin());
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > xStart(xBegin);
    xStart.GetData();
    if (xStart.GetData().m_uUniqueID != uUniqueID) {
        xStart = Asura_CollectionHelper_Algorithms::LowerBound<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > >(xBegin, m_xWaypointLinks.GetEnd(), xSearch);
    }
    if (xStart.IsInvalid()) {
        u = 0u;
        for (; u < xNewLinks.GetSize(); u = u + 1) {
            uNewSize = m_xWaypointLinks.GetSize() + 1;
            m_xWaypointLinks.Reserve(uNewSize);
            m_xWaypointLinks.Insert(xNewLinks[u]);
        }
    } else {
        u = 0u;
        for (; u < xNewLinks.GetSize(); u = u + 1) {
            bFound = false;
            Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > xIter(xStart);
            for (; xIter.IsIterating(); xIter.Next()) {
                const Asura_WaypointBlockerLink &xTestNode = xIter.GetData();
                const Asura_WaypointBlockerLink &xAddNode = xNewLinks[u];
                if (xTestNode.m_uUniqueID != uUniqueID) {
                    break;
                }
                if (xTestNode == xAddNode) {
                    bFound = true;
                }
            }
            if (!bFound) {
                uNewSize = m_xWaypointLinks.GetSize() + 1;
                m_xWaypointLinks.Reserve(uNewSize);
                m_xWaypointLinks.Insert(xNewLinks[u]);
            }
        }
    }
    if (m_xWaypointLinks.GetSize() > 0) {
        return true;
    } else {
        return false;
    }
}
// match: 0x00F2CC40
// Asura_ServerEntity_Container::BlockLinkForInstance
bool Asura_ServerEntity_Container::BlockLinkForInstance(const unsigned int uUniqueID, const Asura_Container &xContainer, bool bBlock)
{



















































    unsigned int uCount;
    if (!xContainer.ShouldBlockWaypointLinks()) {
        if (!xContainer.ShouldBlockWaypointLinksAtRuntime()) {
            return true;
        }
    }
    if (bBlock) {
        if (xContainer.ShouldBlockWaypointLinksAtRuntime()) {
            CalculateLinkToBlock(uUniqueID, xContainer);
        }
    }
    if (!m_xWaypointLinks.GetSize()) {
        return false;
    }
    Asura_WaypointBlockerLink xSearch;
    xSearch.m_uUniqueID = uUniqueID;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > xBegin(m_xWaypointLinks.GetBegin());
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > xStart(xBegin);
    xStart.GetData();
    if (xStart.GetData().m_uUniqueID != uUniqueID) {
        xStart = Asura_CollectionHelper_Algorithms::LowerBound<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > >(xBegin, m_xWaypointLinks.GetEnd(), xSearch);
    }
    if (xStart.IsInvalid()) {
        return false;
    }
    uCount = 0u;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > xIter(xStart);
    for (; xIter.IsIterating(); xIter.Next()) {
        const Asura_WaypointBlockerLink &xData = xIter.GetData();
        if (xData.m_uUniqueID != uUniqueID) {
            break;
        }
        const Asura_AI_NavConnection_Index &xNavConnectionIndex = xData.m_xLink;
        const Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(xNavConnectionIndex.m_usWaypointIndex);
        if (pxWaypoint == NULL) {
            continue;
        }
        const Asura_AI_NavConnection &xNavConnection = pxWaypoint->GetLink(xNavConnectionIndex.m_usConnectionIndex);
        if (!xNavConnection.IsBlocked()) {
            if (!bBlock) {
                if (xNavConnection.IsBlocked() && !bBlock) {
                    if (bBlock) {
                        m_iNumAppliedLinkBlocks = m_iNumAppliedLinkBlocks + 1;
                    } else {
                        m_iNumAppliedLinkBlocks = m_iNumAppliedLinkBlocks - 1;
                    }
                    uCount = uCount + 1;
                    if (xContainer.ShouldBlockLinksForAll()) {
                        Asura_AI_Navigation_System::MarkConnectionAsBlocked(xNavConnectionIndex, bBlock);
                    } else {
                        BlockLinkForInstanceProjectFlags(xNavConnectionIndex, uUniqueID, xContainer, bBlock);
                    }
                }
            }
        }
    }
    return true;
}
// match: 0x00F2D1C0
// Asura_Container_ServerFunctor_BlockLinkByActiveStatus::Asura_Container_ServerFunctor_BlockLinkByActiveStatus
Asura_Container_ServerFunctor_BlockLinkByActiveStatus::Asura_Container_ServerFunctor_BlockLinkByActiveStatus(bool bEntityActive)
    : m_bEntityActive(bEntityActive)
{ }
// match: 0x00F2D230
// Asura_Container_ServerFunctor_BlockLinkByActiveStatus::Process
void Asura_Container_ServerFunctor_BlockLinkByActiveStatus::Process(Asura_ServerContainerInstance *pxEntry)
{








    const Asura_Container &xContainer = pxEntry->GetBaseContainer();
    if (!xContainer.ShouldBlockWaypointLinks()) {
        if (!xContainer.ShouldBlockWaypointLinksAtRuntime()) {
            return;
        }
    }
    const bool bIsBlocked = pxEntry->GetFlag(4u);
    const bool bIsOff = pxEntry->GetFlag(1u);
    if (m_bEntityActive && !bIsOff) {
    } else {
    }
    const bool bShouldBlock = false;
    if (bShouldBlock != bIsBlocked) {
        pxEntry->BlockLink(bShouldBlock);
    }
}
// match: 0x00F2D010
// Asura_ServerEntity_Container::UpdateWaypointLinkBlocksOnActiveChange
void Asura_ServerEntity_Container::UpdateWaypointLinkBlocksOnActiveChange(bool bActive)
{











    if (!m_xWaypointLinks.GetSize()) {
        return;
    }
    if (!bActive) {
        if (!HasBlockedLinks()) {
            return;
        }
    }
    if (m_pxServerInstance != NULL) {
        Asura_ContainerTraversalFlags xFlags;
        xFlags.AddClassification(AsuraContainerClass_WaypointBlocker);
        xFlags.AddClassification(AsuraContainerClass_Mesh);
        Asura_Container_ServerFunctor_BlockLinkByActiveStatus xFunctor(bActive);
        m_pxServerInstance->Traverse(xFunctor, xFlags);
    }
}
// match: 0x00F2D450
// Asura_ServerEntity_Container::GetAveragePhysicsPosition
Asura_Vector_3 Asura_ServerEntity_Container::GetAveragePhysicsPosition() const
{




















    Asura_Container_PhysicsParam axPhysicsParam[5];
    Asura_Container_PhysicsParam *pxPhysicsData;
    unsigned int u;
    Asura_Vector_3 xPosition(m_xPosition);
    const unsigned int uNumPhysicsParam = GetNumPhysicsParam();
    if (uNumPhysicsParam > 0u) {
        const unsigned int uNumToWrite = Asura_Maths::Min<unsigned int>(uNumPhysicsParam, 5);
        pxPhysicsData = &axPhysicsParam;
        FillPhysicsParam(pxPhysicsData, uNumToWrite);
        xPosition.Zero();
        u = 0u;
        for (; u < uNumToWrite; u = u + 1) {
        }
    }
    return xPosition;
}
// match: 0x00F2D690
// Asura_ServerEntity_Container::ConvertToObjectSpace
bool Asura_ServerEntity_Container::ConvertToObjectSpace(unsigned int uUniqueID, const Asura_Vector_3 &xWorldPos, const Asura_Quat &xWorldOri, Asura_Vector_3 &xObjectRelativePos, Asura_Quat &xObjectRelativeOri) const
{
    Asura_ClientEntity_Container *pxClient;
    Asura_Quat xAnimQuat;
    pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    ASURA_ASSERTF(pxClient, "Couldn't find client entity %u", GetGuid()); // @L2820
    if (pxClient == NULL) {
        return false;
    }
    const Asura_Animation *pxAnimation = pxClient->GetAnimationFromUniqueID(uUniqueID);
    ASURA_ASSERTF(pxAnimation, "Couldn't find animation for entity %u (unique ID %u)", GetGuid(), uUniqueID); // @L2824
    if (pxAnimation == NULL) {
        return false;
    }
    const Asura_Vector_3 &xAnimPos = pxAnimation->GetPosition();
    xAnimQuat.x = pxAnimation->GetOrientQuat().x;
    xAnimQuat.y = pxAnimation->GetOrientQuat().y;
    xAnimQuat.z = pxAnimation->GetOrientQuat().z;
    xAnimQuat.w = pxAnimation->GetOrientQuat().w;
    pxAnimation->GetOrientQuat();
    xAnimQuat.Invert();
    xObjectRelativePos = xAnimQuat.RotateVector(xWorldPos - xAnimPos);
    return true;
}
// match: 0x00F2D920
// Asura_ServerEntity_Container::GetContainerStateMachine
const Asura_ContainerStateMachine *Asura_ServerEntity_Container::GetContainerStateMachine() const
{





    if (m_pxServerInstance != NULL) {
        const Asura_ServerContainerInstance_Collection *pxRootCollection = m_pxServerInstance->FindFromUniqueID_Collection(0u);
        if (pxRootCollection != NULL) {
            const Asura_Container_Collection &xCollection = pxRootCollection->GetContainer();
            const Asura_ContainerStateMachine &xStateMachine = xCollection.GetStateMachine();
            return &xStateMachine;
        }
    } else {
        const Asura_Container *pxContainer = Asura_Container_System::FindContainer(m_uContainerHash);
        if (pxContainer != NULL) {
            if (pxContainer->GetClassification() == 3u) {
                const Asura_Container_Collection *pxCollection = pxContainer;
                return &pxCollection->GetStateMachine();
            }
        }
    }
    return NULL;
}
// match: 0x00F2DA00
// Asura_ServerEntity_Container::TeleportTo
void Asura_ServerEntity_Container::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const bool bInformClients)
{



    Asura_Message *pxMessage;
    Asura_Message_Teleport *pxData;
    m_xPosition = xPosition;
    m_xOriQuat.FromMatrix(xOrient);
    if (bInformClients) {
        pxMessage = Asura_Network::CreateMessage(184, 28u, 0, NULL);
        if (pxMessage != NULL) {
            pxData = pxMessage->GetData();
            pxData->SetPosition(xPosition);
            pxData->SetOrientation(xOrient);
            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2u);
            return;
        }
        ASURA_ASSERTF(false, "Failed to create teleport message. Guid %u", GetGuid()); // @L2887
    }
}
// match: 0x00F2DB70
// Asura_ServerEntity_Container::SetPendingVelocity
void Asura_ServerEntity_Container::SetPendingVelocity(const Asura_Vector_3 &xLinVelocity, const Asura_Vector_3 &xAngVelocity)
{







    if (m_pxPendingVel == NULL) {
        m_pxPendingVel = new Asura_Container_Velocity;
    }
    if (m_pxPendingVel != NULL) {
        m_pxPendingVel->operator=(xLinVelocity);
        m_pxPendingVel->m_xAngVelocity = xAngVelocity;
    }
    m_uContainerFlags = m_uContainerFlags & 0xFFFFFFF7;
}
// match: 0x00F2DD50
// Asura_Container_ServerFunctor_UpdateStoredAnimTimers::Asura_Container_ServerFunctor_UpdateStoredAnimTimers
Asura_Container_ServerFunctor_UpdateStoredAnimTimers::Asura_Container_ServerFunctor_UpdateStoredAnimTimers(const Asura_ClientEntity_Container *pxClient)
    : m_pxClient(pxClient)
{ }
// match: 0x00F2DDC0
// Asura_Container_ServerFunctor_UpdateStoredAnimTimers::~Asura_Container_ServerFunctor_UpdateStoredAnimTimers
Asura_Container_ServerFunctor_UpdateStoredAnimTimers::~Asura_Container_ServerFunctor_UpdateStoredAnimTimers()
{ }
// match: 0x00F2DE20
// Asura_Container_ServerFunctor_UpdateStoredAnimTimers::Process
void Asura_Container_ServerFunctor_UpdateStoredAnimTimers::Process(const Asura_ServerContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == 1u) {
        ProcessMesh(pxEntry);
    }
}
// match: 0x00F2DE90
// Asura_Container_ServerFunctor_UpdateStoredAnimTimers::GetTraversalFlags
void Asura_Container_ServerFunctor_UpdateStoredAnimTimers::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Mesh);
}
// match: 0x00F2DEF0
// Asura_Container_ServerFunctor_UpdateStoredAnimTimers::ProcessMesh
void Asura_Container_ServerFunctor_UpdateStoredAnimTimers::ProcessMesh(const Asura_ServerContainerInstance_Mesh *pxEntry)
{












    float fTimer;
    const Asura_Container_Mesh &xMesh = pxEntry->GetContainer();
    if (xMesh.ShouldSaveAnimTimer()) {
        fTimer = 0.0f;
        const Asura_ClientContainerInstance *const pxInstance = m_pxClient->FindFromUniqueID(pxEntry->GetUniqueID());
        if (pxInstance != NULL) {
            if (pxInstance->GetClassification() == 1u) {
                const Asura_ClientContainerInstance_Mesh *const pxMeshInstance = pxInstance;
                const Asura_Animation *const pxAnim = pxInstance->GetAnimation();
                if (pxAnim != NULL && pxMeshInstance != NULL) {
                    const Asura_AnimationController_Animation *pxController = pxAnim->GetControllerAnimationFromHash(pxMeshInstance->GetAnimationControllerHash());
                    if (pxController != NULL) {
                        fTimer = pxController->GetParametricTimer();
                    }
                }
            }
        }
        pxEntry->SetCurrentAnimTimer(fTimer);
    }
}
// match: 0x00F2DC70
// Asura_ServerEntity_Container::UpdateStoredAnimTimerData
void Asura_ServerEntity_Container::UpdateStoredAnimTimerData() const
{






    if (m_pxServerInstance != NULL) {
        const Asura_ClientEntity_Container *const pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
        if (pxClient != NULL) {
            Asura_Container_ServerFunctor_UpdateStoredAnimTimers xFunctor(pxClient);
            m_pxServerInstance->Traverse(xFunctor);
        }
    }
}
// match: 0x00F2E290
// Asura_Container_ServerFunctor_UpdateStoredConstraintData::Asura_Container_ServerFunctor_UpdateStoredConstraintData
Asura_Container_ServerFunctor_UpdateStoredConstraintData::Asura_Container_ServerFunctor_UpdateStoredConstraintData(const Asura_ClientEntity_Container *pxClient)
    : m_pxClient(pxClient)
{ }
// match: 0x00F2E300
// Asura_Container_ServerFunctor_UpdateStoredConstraintData::Process
void Asura_Container_ServerFunctor_UpdateStoredConstraintData::Process(const Asura_ServerContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() != 17u) {
        if (pxEntry->GetClassification() == 18u) {
            ProcessConstraint(pxEntry);
        }
    }
}
// match: 0x00F2E380
// Asura_Container_ServerFunctor_UpdateStoredConstraintData::ProcessConstraint
void Asura_Container_ServerFunctor_UpdateStoredConstraintData::ProcessConstraint(const Asura_ServerContainerInstance_BaseConstraint *pxServerInstance)
{












    if (m_pxClient != NULL) {
        const Asura_ClientContainerInstance *pxInstance = m_pxClient->FindFromUniqueID(pxServerInstance->GetUniqueID());
        if (pxInstance != NULL) {
            if (pxInstance->GetClassification() != 17u) {
                if (pxInstance->GetClassification() == 18u) {
                    const Asura_ClientContainerInstance_BaseConstraint *pxClientInstance = pxInstance;
                    pxServerInstance->CopyDataFromClientInstance(pxClientInstance);
                }
            }
        }
    }
}
// match: 0x00F2E140
// Asura_ServerEntity_Container::UpdateStoredConstraintData
void Asura_ServerEntity_Container::UpdateStoredConstraintData() const
{











    if (m_xInterface.HasConstraints()) {
        const Asura_ClientEntity_Container *const pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
        if (pxClient != NULL) {
            Asura_Container_ServerFunctor_UpdateStoredConstraintData xFunctor(pxClient);
            m_xInterface.TraverseConstraints(xFunctor);
        }
    }
}
// match: 0x00F2E500
// Asura_ServerEntity_Container::GetPhysicsObject
const Asura_Physics_Object *Asura_ServerEntity_Container::GetPhysicsObject(unsigned int uUniqueID) const
{








    if (uUniqueID == -1) {
        return NULL;
    }
    if (m_xInputState.IsOff()) {
        return NULL;
    }
    const Asura_ClientEntity_Container *const pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClient == NULL) {
        return NULL;
    }
    return pxClient->GetPhysicsObject(uUniqueID);
}
// match: 0x00F2E5B0
// Asura_ServerEntity_Container::GetStoredPhysicsData
const Asura_Container_PosOrientVel *Asura_ServerEntity_Container::GetStoredPhysicsData(unsigned int uUniqueID) const
{







    if (m_pxServerInstance == NULL) {
        return NULL;
    }
    const Asura_ServerContainerInstance *pxInstance = m_pxServerInstance->FindFromUniqueID(uUniqueID);
    if (pxInstance == NULL) {
        return NULL;
    }
    const Asura_Container_PosOrientVel *pxStored = pxInstance->GetStoredPhysicsData();
    if (pxStored != NULL) {
        return pxStored;
    }
    if (pxInstance->GetClassification() == 1u) {
        const Asura_ServerContainerInstance_Mesh *pxMeshInstance = pxInstance;
        const Asura_Container_Mesh &xMesh = pxMeshInstance->GetContainer();
        if (xMesh.IsUsingSharedPhysics()) {
            const Asura_ServerContainerInstance *pxParent = m_pxServerInstance->FindFromUniqueID(Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID));
            if (pxParent != NULL) {
                return pxParent->GetStoredPhysicsData();
            }
        }
    }
    return NULL;
}
// match: 0x00F2E6F0
// Asura_ServerEntity_Container::GetCentreOfMass
Asura_AVector3 Asura_ServerEntity_Container::GetCentreOfMass(unsigned int uUniqueID) const
{






    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        *(null) = pxPhysics->GetCentreOfMass();
        pxPhysics->GetCentreOfMass();
    }
    const Asura_Container_PosOrientVel *pxStored = GetStoredPhysicsData(uUniqueID);
    if (pxStored != NULL) {
        return Asura_AVector3(*pxStored);
    }
    return Asura_AVector3(m_xPosition);
}
// match: 0x00F2E8E0
// Asura_ServerEntity_Container::GetPosition
bool Asura_ServerEntity_Container::GetPosition(unsigned int uUniqueID, Asura_Vector_3 &xPosition) const
{










    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        xPosition = pxPhysics->GetPosition();
        return true;
    }
    const Asura_Container_PosOrientVel *pxStored = GetStoredPhysicsData(uUniqueID);
    if (pxStored != NULL) {
        xPosition = *pxStored;
        return true;
    }
    return false;
}
// match: 0x00F2E9A0
// Asura_ServerEntity_Container::GetPosition
const Asura_Vector_3 &Asura_ServerEntity_Container::GetPosition(unsigned int uUniqueID) const
{







    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        return pxPhysics->GetPosition();
    }
    const Asura_Container_PosOrientVel *pxStored = GetStoredPhysicsData(uUniqueID);
    if (pxStored != NULL) {
        return *pxStored;
    }
    return m_xPosition;
}
// match: 0x00F2EA40
// Asura_ServerEntity_Container::GetOrientationQuat
Asura_Quat Asura_ServerEntity_Container::GetOrientationQuat(unsigned int uUniqueID) const
{





    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        return Asura_Quat(pxPhysics->GetOrientation());
    }
    const Asura_Container_PosOrientVel *pxStored = GetStoredPhysicsData(uUniqueID);
    if (pxStored != NULL) {
        *(null) = pxStored->m_xOrient;
    }
    *(null) = m_xOriQuat;
}
// match: 0x00F2EB30
// Asura_ServerEntity_Container::GetOrientation
const Asura_Matrix_3x3 &Asura_ServerEntity_Container::GetOrientation(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
    } else {
    }
    return Asura_Maths::IdentityMatrix3x3;
}
// match: 0x00F2EBD0
// Asura_ServerEntity_Container::GetImpulse
const Asura_Vector_3 &Asura_ServerEntity_Container::GetImpulse(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
    } else {
    }
    return Asura_Maths::ZeroVector3;
}
// match: 0x00F2EC70
// Asura_ServerEntity_Container::GetVelocity
const Asura_Vector_3 &Asura_ServerEntity_Container::GetVelocity(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        return pxPhysics->GetLinVelocity();
    }
    const Asura_Container_PosOrientVel *pxStored = GetStoredPhysicsData(uUniqueID);
    if (pxStored != NULL) {
        return pxStored->m_xLinVelocity;
    }
    return Asura_Maths::ZeroVector3;
}
// match: 0x00F2ED10
// Asura_ServerEntity_Container::GetAngVelocity
void Asura_ServerEntity_Container::GetAngVelocity(unsigned int uUniqueID, Asura_Vector_3 &xAng) const
{

    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        Asura_Vector_3 xLin;
        pxPhysics->GetVelocities(xLin, xAng);
        return;
    }
    const Asura_Container_PosOrientVel *pxStored = GetStoredPhysicsData(uUniqueID);
    if (pxStored != NULL) {
        xAng = pxStored->m_xAngVelocity;
        return;
    }
    xAng = Asura_Maths::ZeroVector3;
}
// match: 0x00F2EE10
// Asura_ServerEntity_Container::IsPhysicsObjectIgnored
bool Asura_ServerEntity_Container::IsPhysicsObjectIgnored(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
    } else {
    }
    return true;
}
// match: 0x00F2EEA0
// Asura_ServerEntity_Container::GetPhysicsObjectHandle
int Asura_ServerEntity_Container::GetPhysicsObjectHandle(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
    } else {
    }
    return -1;
}
// match: 0x00F2EF30
// Asura_ServerEntity_Container::GetInvMass
float Asura_ServerEntity_Container::GetInvMass(unsigned int uUniqueID, bool bReturnEffectiveValue) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        return pxPhysics->GetInvMass(bReturnEffectiveValue);
    }
    if (bReturnEffectiveValue) {
    } else {
    }
    return 1.0f;
}
// match: 0x00F2EFE0
// Asura_ServerEntity_Container::GetBoundingBox
void Asura_ServerEntity_Container::GetBoundingBox(unsigned int uUniqueID, Asura_Bounding_Box &xBB) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        xBB = pxPhysics->GetBoundingBox();
        pxPhysics->GetBoundingBox();
        return;
    }
    xBB.Zero();
}
// match: 0x00F2F090
// Asura_ServerEntity_Container::GetMarkerLocationFromHash
bool Asura_ServerEntity_Container::GetMarkerLocationFromHash(unsigned int uUniqueID, unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient, bool bWorldSpace) const
{













    if (uUniqueID == -1) {
        ASURA_ASSERT(0, "Invalid container ID");
        return false;
    }
    if (uMarkerHash == 0u) {
        return false;
    }
    const Asura_ClientEntity_Container *const pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClient != NULL) {
        if (pxClient->GetMarkerLocationFromHash(uUniqueID, uMarkerHash, pxOutputPosition, pxOutputOrient, bWorldSpace)) {
            return true;
        }
    }
    if (m_pxServerInstance == NULL) {
        return false;
    }
    const Asura_ServerContainerInstance_Mesh *pxMeshInstance = m_pxServerInstance->FindFromUniqueID_Mesh(uUniqueID);
    if (pxMeshInstance == NULL) {
        return false;
    }
    const Asura_Container_Mesh &xMeshContainer = pxMeshInstance->GetContainer();
    const unsigned int uSkinHash = xMeshContainer.GetSkinHash();
    const Asura_Hierarchy_Skin *const pxSkin = Asura_Animation_System::GetSkinByHash(uSkinHash);
    if (pxSkin == NULL) {
        return false;
    }
    Asura_Vector_3 xMarkerPos(Asura_Maths::ZeroVector3);
    Asura_Matrix_3x3 xMarkerOrient;
    xMarkerOrient.Identity();
    const Asura_Vector_3 &xParentPosition = GetPosition(uUniqueID);
    Asura_Quat xParentOri = GetOrientationQuat(uUniqueID);
    Asura_Matrix_3x3 xParentOrient;
    xParentOri.ToMatrix(xParentOrient);
    if (pxOutputPosition != NULL) {
        if (bWorldSpace) {
        } else {
        }
        pxOutputPosition->operator=(xMarkerPos);
    }
    if (pxOutputOrient != NULL) {
        if (bWorldSpace) {
        } else {
        }
        pxOutputOrient->operator=(xMarkerOrient);
    }
    return true;
    return false;
}
// match: 0x00F2F480
// Asura_ServerEntity_Container::WakeUpPhysics
void Asura_ServerEntity_Container::WakeUpPhysics()
{
    Asura_ClientEntity_Container *pxClient;
    Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &xPhysicsBlocks;
    Asura_Container_PhysicsBlock_Storage &xStorage;
    Asura_Container_PhysicsBlock &xPhysicsBlock;
    Asura_Physics_Object *pxPhysics;
    pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClient == NULL) {
        return;
    }
    xStorage = pxClient->GetPhysicsBlockStorage();
    xPhysicsBlocks = xStorage.GetPhysicsBlockCollection();
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock> xIterator = xPhysicsBlocks.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xPhysicsBlock = xIterator.GetData();
        pxPhysics = xPhysicsBlock.GetPhysics();
        if (pxPhysics != NULL) {
            if (pxPhysics->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC) {
                if (!pxPhysics->IsIgnore()) {
                    pxPhysics->WakeUp();
                    m_uContainerFlags = m_uContainerFlags | 4;
                }
            }
        }
    }
}
// match: 0x00F2F650
// Asura_ServerEntity_Container::WakeUpPhysics
void Asura_ServerEntity_Container::WakeUpPhysics(const unsigned int uUniqueID)
{
    Asura_ClientEntity_Container *pxClient;
    Asura_ClientContainerInstance *pxContainer;
    Asura_ClientContainerInstance_Collection *pxContainerCollection;
    pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClient != NULL) {
        pxContainer = pxClient->FindFromUniqueID(uUniqueID);
        if (pxContainer != NULL) {
            if (pxContainer->GetClassification() == 3u) {
                pxContainerCollection = pxContainer;
                const unsigned int uNumWoken = pxContainerCollection->WakeUpPhysics();
                m_uContainerFlags = m_uContainerFlags & 0xFFFFFFFB | (0u < uNumWoken & 1) << 2;
            }
        }
    }
}
// match: 0x00F2F720
// Asura_ServerEntity_Container::SetPhysicsHandleToIgnore
void Asura_ServerEntity_Container::SetPhysicsHandleToIgnore(int iHandle)
{



    Asura_ClientEntity_Container *pxClient;
    Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &xPhysicsBlocks;
    Asura_Container_PhysicsBlock_Storage &xStorage;
    Asura_Container_PhysicsBlock &xPhysicsBlock;
    Asura_Physics_Object *pxPhysics;
    pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClient == NULL) {
        return;
    }
    xStorage = pxClient->GetPhysicsBlockStorage();
    xPhysicsBlocks = xStorage.GetPhysicsBlockCollection();
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock> xIterator = xPhysicsBlocks.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xPhysicsBlock = xIterator.GetData();
        pxPhysics = xPhysicsBlock.GetPhysics();
        if (pxPhysics != NULL) {
            pxPhysics->SetHandleToIgnore(iHandle);
        }
    }
}
// match: 0x00F2F870
// Asura_ServerEntity_Container::GetDynamicPhysicsObjectHandleForMeshGroup
int Asura_ServerEntity_Container::GetDynamicPhysicsObjectHandleForMeshGroup(unsigned int uMeshGroupHash, unsigned int uIndex) const
{






















    const Asura_ClientEntity_Container *pxClient = Asura_ClientEntity_Container::FindEntity(GetGuid());
    if (pxClient != NULL) {
        const Asura_ContainerInterface_ClientInstance &xInterface = pxClient->GetInterface();
        Asura_Container_ClientFunctor_FindPhysicsHandle xFunctor(uMeshGroupHash);
        xInterface.TraverseMeshes(xFunctor);
        return xFunctor.GetHandle(uIndex);
    }
}
// match: 0x00F2F9B0
// Asura_ServerEntity_Container::HandleEvents
void Asura_ServerEntity_Container::HandleEvents()
{






    if (m_pxServerInstance != NULL) {
        InitialiseEventContext();
        m_xInterface.HandleEvents(m_xHandleEventContexts);
    }
}
// match: 0x00F2FA30
// Asura_ServerEntity_Container::InitialiseEventContext
void Asura_ServerEntity_Container::InitialiseEventContext()
{










    Asura_EventContext_Container_MeshAnimFinished *pxContext_MeshContainerHash;
    Asura_EventContext_ServerContainerInstance_Collection *pxNewContext_ServerContainerInstance_Collection;
    Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID;
    Asura_EventContext_ServerEntityContainer *pxNewContext_ServerEntityContainer;
    if (m_xHandleEventContexts.IsEmpty()) {
        if (m_xHandleEventContexts.Create<Asura_EventContext_ServerEntityContainer>(pxNewContext_ServerEntityContainer)) {
            pxNewContext_ServerEntityContainer->SetEntity(*this);
        }
        if (m_xHandleEventContexts.Create<Asura_EventContext_ServerContainerInstance_Collection>(pxNewContext_ServerContainerInstance_Collection)) {
            pxNewContext_ServerContainerInstance_Collection->SetInstance(m_pxServerInstance);
        }
        pxContext_UniqueID = NULL;
        m_xHandleEventContexts.Create<Asura_EventContext_ContainerInstance_UniqueID>(pxContext_UniqueID);
        pxContext_MeshContainerHash = NULL;
        m_xHandleEventContexts.Create<Asura_EventContext_Container_MeshAnimFinished>(pxContext_MeshContainerHash);
    }
}
// match: 0x00F2FC90
// Asura_ServerEntity_Container::RenderDebugInfo
void Asura_ServerEntity_Container::RenderDebugInfo()
{




















    Asura_Vector_2 xPosition;
    Asura_Entity::RenderDebugInfo();
    const unsigned int uColour = 0xFFFFFFFF;
    Asura_Vector_3 xWorldPosition(GetPosition());
    Asura_Primitive_Render::DrawTextWorld(xWorldPosition, -1, "%d: Server-Container (%d PB, %d dynamic) (WP: %u links, %d blocked)", GetGuid(), m_uNumPhysicsParam, m_uNumDynamicPhysics, m_xWaypointLinks.GetSize(), m_iNumAppliedLinkBlocks);
    if (GetGuid() == Asura_Container_System::GetServerEntityDebugRenderGuid()) {
        Asura_Primitive_Render::SetRenderParams(0.0f, Asura_Container_System::GetPrimitiveRenderCategory(), false);
        Asura_Primitive_Render::DrawTextScreenAbs(xPosition, -1, "Asura_ServerEntity_Container (GUID %d)", GetGuid());
        xPosition[1u] = Asura_Primitive_Render::GetDebugFontHeight() + xPosition[1u];
        if (m_pxServerInstance != NULL) {
            const unsigned int uDepthLeftToDisplay = 0xFFFFFFFF;
            m_pxServerInstance->DebugRender(-1, xPosition);
        }
        Asura_Primitive_Render::UseDefaultRenderParams();
    }
    if (GetBrain()) {
        GetBrain()->DoRenderDebugInfo();
    }
}
// match: 0x00F2FF60
// Asura_ServerEntity_Container::DoRenderDebugInfo
void Asura_ServerEntity_Container::DoRenderDebugInfo()
{
    Asura_ServerEntity_Container *pxContainer;
    Asura_Hashed_List_It<Asura_ServerEntity_Container> xIt(Asura_ServerEntity_Container::GetList(), true);
    for (; !xIt.Done(); xIt.Next()) {
        pxContainer = xIt.GetCurrent();
        if (pxContainer != NULL) {
            pxContainer->RenderDebugInfo();
        }
    }
}
// match: 0x00F30050
// Asura_ServerEntity_Container::DoRenderAIControlledDebugInfo
void Asura_ServerEntity_Container::DoRenderAIControlledDebugInfo()
{
    Asura_ServerEntity_Container *pxContainer;
    Asura_Hashed_List_It<Asura_ServerEntity_Container> xIt(Asura_ServerEntity_Container::GetList(), true);
    for (; !xIt.Done(); xIt.Next()) {
        pxContainer = xIt.GetCurrent();
        if (pxContainer->IsDestroyed()) {
            continue;
        }
        if (!pxContainer->GetBrain()) {
            continue;
        }
        pxContainer->RenderDebugInfo();
    }
}
// pdbx: globals the PDB places in Asura_ServerEntity_Container.obj (their lines are not recorded):
//   0x019627A0  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x019627A4  const float LargeFloat;
//   0x019627A8  const float Pi;
//   0x019627AC  const float fSQRT_2;
//   0x01BA60C8  unsigned char ucIgnore;
//   0x01BA60C9  unsigned char ucIgnore;
//   0x01BA60CC  const float fONE_OVER_SQRT_2;
// pdbx: functions the PDB places in Asura_ServerEntity_Container.obj whose lines are in other files (or that have none):
//   0x00F2C660  Asura_AI_NavConnection_Index::operator==  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:200
//   0x00F34560  Asura_AI_NavConnection_Index::operator<  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:204
//   0x00F318A0  Asura_AI_Navigation_System::OldFunctorWrapper<Asura_Container_ClientFunctor_GetBlockedLinks>::OldFunctorWrapper<Asura_Container_ClientFunctor_GetBlockedLinks>  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:499
//   0x00F32CB0  Asura_AI_Navigation_System::OldFunctorWrapper<Asura_Container_ClientFunctor_GetBlockedLinks>::operator()  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:502
//   0x00F311A0  Asura_AI_Navigation_System::SearchWaypoints<Asura_Container_ClientFunctor_GetBlockedLinks>  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:532
//   0x00F2E020  Asura_Animation::GetControllerAnimationFromHash  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:230
//   0x00F31000  Asura_Collection::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:327
//   0x00F30B50  Asura_CollectionNode_HashTable<unsigned int,unsigned int>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_hashtable.h:322
//   0x00F30160  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:85
//   0x00F301C0  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:131
//   0x00F30220  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:153
//   0x00F33770  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:156
//   0x00F30280  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:167
//   0x00F302E0  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:168
//   0x00F30F10  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:189
//   0x00F30F80  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:212
//   0x00F326D0  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::BeginSaveIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:239
//   0x00F31050  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:248
//   0x00F31140  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:300
//   0x00F31E20  Asura_CollectionHelper_Serialisation::Implementation::BeginReadingCollection<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_sortedvector.h:364
//   0x00F30860  Asura_Collection_Vector<Asura_WaypointBlockerLink>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:166
//   0x00F30920  Asura_Collection_Vector<Asura_WaypointBlockerLink>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:167
//   0x00F30BF0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:182
//   0x00F309E0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:188
//   0x00F32B00  Asura_Collection_Vector<Asura_WaypointBlockerLink>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:189
//   0x00F348F0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:190
//   0x00F337D0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::IsFull  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:191
//   0x00F31810  Asura_Collection_Vector<Asura_WaypointBlockerLink>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:237
//   0x00F31850  Asura_Collection_Vector<Asura_WaypointBlockerLink>::GetPointerToEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:238
//   0x00F341E0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::GetPointerToBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:240
//   0x00F320A0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::Asura_Collection_Vector<Asura_WaypointBlockerLink>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:262
//   0x00F30CB0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::~Asura_Collection_Vector<Asura_WaypointBlockerLink>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:310
//   0x00F32120  Asura_Collection_Vector<Asura_WaypointBlockerLink>::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:320
//   0x00F30D10  Asura_Collection_Vector<Asura_WaypointBlockerLink>::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:368
//   0x00F32220  Asura_Collection_Vector<Asura_WaypointBlockerLink>::Release  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:409
//   0x00F30E30  Asura_Collection_Vector<Asura_WaypointBlockerLink>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:423
//   0x00F30EA0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::GetEnd  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:429
//   0x00F339B0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:435
//   0x00F33A20  Asura_Collection_Vector<Asura_WaypointBlockerLink>::BeginSaveIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:447
//   0x00F34660  Asura_Collection_Vector<Asura_WaypointBlockerLink>::InsertIndexReturningData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:456
//   0x00F33930  Asura_Collection_Vector<Asura_WaypointBlockerLink>::InsertIndexReturningIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:509
//   0x00F32290  Asura_Collection_Vector<Asura_WaypointBlockerLink>::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:518
//   0x00F33820  Asura_Collection_Vector<Asura_WaypointBlockerLink>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:527
//   0x00F32330  Asura_Collection_Vector<Asura_WaypointBlockerLink>::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:689
//   0x00F323C0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::Allocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:748
//   0x00F324B0  Asura_Collection_Vector<Asura_WaypointBlockerLink>::Deallocate  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:771
//   0x00F32550  Asura_Collection_Vector<Asura_WaypointBlockerLink>::ElementConstructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:793
//   0x00F32600  Asura_Collection_Vector<Asura_WaypointBlockerLink>::ElementDestructor  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_vector.h:811
//   0x00F33E20  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:239
//   0x00F34000  Asura_CollectionHelper_Algorithms::LowerBound<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:239
//   0x00F32730  Asura_CollectionHelper_Algorithms::LowerBound<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:296
//   0x00F32A90  Asura_CollectionHelper_Algorithms::LowerBound<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:296
//   0x00F31520  Asura_CollectionHelper_Algorithms::LowerBound<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:305
//   0x00F34940  Asura_CollectionHelper_Algorithms::Shift<Asura_WaypointBlockerLink *,Asura_WaypointBlockerLink>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_algorithms.h:620
//   0x00F33D30  Asura_CollectionHelper_Allocation::AllocateArray<Asura_WaypointBlockerLink>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00F33DA0  Asura_CollectionHelper_Allocation::DeallocateArray<Asura_WaypointBlockerLink>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00F34880  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > >::Create<Asura_Collection_Vector<Asura_WaypointBlockerLink> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00F32650  Asura_CollectionIterator_Factory<Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > >::Create<Asura_Collection_Vector<Asura_WaypointBlockerLink>,Asura_WaypointBlockerLink>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00F34800  Asura_CollectionIterator_Factory<Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> > >::Create<Asura_Collection_Vector<Asura_WaypointBlockerLink> const ,Asura_WaypointBlockerLink const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00F31E90  Asura_CollectionHelper_Serialisation::Implementation::InsertReadDataIntoCollection<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >,Asura_WaypointBlockerLink>::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:64
//   0x00F31EF0  Asura_CollectionHelper_Serialisation::Implementation::EndReadingCollection<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:113
//   0x00F31F30  Asura_CollectionHelper_Serialisation::Implementation::BeginWritingCollection<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:127
//   0x00F31F70  Asura_CollectionHelper_Serialisation::Implementation::EndWritingCollection<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:141
//   0x00F31910  Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink>::SerialisationPolicy<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:168
//   0x00F31D20  Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink>::ReadData  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:171
//   0x00F31D80  Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink>::WriteData  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:177
//   0x00F31DE0  Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink>::GetStream  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:182
//   0x00F31960  Asura_CollectionHelper_Serialisation::Implementation::ReadFromChunkStream<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >,Asura_WaypointBlockerLink,Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:378
//   0x00F31BB0  Asura_CollectionHelper_Serialisation::Implementation::WriteToChunkStream<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >,Asura_WaypointBlockerLink,Asura_CollectionHelper_Serialisation::Implementation::SerialisationPolicy<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink> >::operator()  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:444
//   0x00F31250  Asura_CollectionHelper_Serialisation::ReadFromChunkStream<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:492
//   0x00F31310  Asura_CollectionHelper_Serialisation::WriteToChunkStream<Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_serialisation.h:506
//   0x00F30640  Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> >,unsigned int,Asura_CollectionNode_HashTable<unsigned int,unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_hashtable.h:164
//   0x00F34220  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::operator+  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:74
//   0x00F306E0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:87
//   0x00F30740  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:94
//   0x00F307A0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:96
//   0x00F32B40  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:98
//   0x00F30800  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::IsInvalid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:99
//   0x00F342E0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:155
//   0x00F32B90  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::operator-  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:161
//   0x00F34340  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::operator+  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:167
//   0x00F34600  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:183
//   0x00F34400  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:184
//   0x00F32BF0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:191
//   0x00F32C50  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:192
//   0x00F33BF0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:216
//   0x00F33A80  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:224
//   0x00F31410  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:241
//   0x00F31470  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:249
//   0x00F33C80  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::operator-  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:264
//   0x00F314D0  Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::Increment  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:311
//   0x00F33CD0  Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_WaypointBlockerLink> >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_randomaccessdata.h:330
//   0x00F30BB0  Asura_Pair<unsigned int,unsigned int>::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:84
//   0x00F34450  Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink>::operator()  c:\sourcecode\asura_root\asura\independent\core\asura_generalpurposefunctors.h:40
//   0x00F34D00  Asura_Hashed_List<Asura_ServerEntity_Container>::Asura_Hashed_List<Asura_ServerEntity_Container>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:69
//   0x00F34E60  Asura_Hashed_List<Asura_ServerEntity_Container>::~Asura_Hashed_List<Asura_ServerEntity_Container>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:84
//   0x00F34FC0  Asura_Hashed_List<Asura_ServerEntity_Container>::Clear  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:100
//   0x00F30340  Asura_Hashed_List<Asura_ServerEntity_Container>::AddToList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:121
//   0x00F30A20  Asura_Hashed_List<Asura_ServerEntity_Container>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:144
//   0x00F304D0  Asura_Hashed_List<Asura_ServerEntity_Container>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:186
//   0x00F305E0  Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint>::FindEntity  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:222
//   0x00F313D0  Asura_Maths::Square<float>  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:72
//   0x00F31FB0  Asura_Maths::IsPowerOf2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:360
//   0x00F327A0  Asura_StaticBVH::TestAABB<Asura_AI_Navigation_System::OldFunctorWrapper<Asura_Container_ClientFunctor_GetBlockedLinks> >  c:\sourcecode\asura_root\asura\independent\core\asura_staticbvh.h:166
//   0x00F31610  Asura_EventContextCollection::Create<Asura_EventContext_ServerEntityContainer>  c:\sourcecode\asura_root\asura\independent\core\events\asura_eventcontext.h:129
//   0x00F31710  Asura_EventContextCollection::Create<Asura_EventContext_ServerContainerInstance_Collection>  c:\sourcecode\asura_root\asura\independent\core\events\asura_eventcontext.h:129
//   0x00F30590  Asura_ResourceSet<Asura_Container,unsigned int,10>::GetNumResources  c:\sourcecode\asura_root\asura\independent\core\resources\asura_resourceset.h:66
//   0x00F25760  Asura_ClientContainerInstance::GetParentCollection  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:418
//   0x00F2C6F0  Asura_Container_ClientFunctor_GetBlockedLinks::Asura_Container_ClientFunctor_GetBlockedLinks  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2101
//   0x00F2C790  Asura_Container_ClientFunctor_GetBlockedLinks::Process  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2105
//   0x00F32D10  Asura_Container_ClientFunctor_GetBlockedLinks::VisitNode  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2123
//   0x00F2C860  Asura_Container_ClientFunctor_GetBlockedLinks::ProcessWaypointBlocker  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2137
//   0x00F2C9B0  Asura_Container_ClientFunctor_GetBlockedLinks::ProcessMesh  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2158
//   0x00F33240  Asura_Container_ClientFunctor_GetBlockedLinks::AddLinkToBlock  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2188
//   0x00F32E00  Asura_Container_ClientFunctor_GetBlockedLinks::VisitNode_Mesh  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2205
//   0x00F33340  Asura_Container_ClientFunctor_GetBlockedLinks::VisitNode_WaypointBlocker  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2254
//   0x00F25030  Asura_Container_PhysicsBlock_Storage::HasDynamicObjects  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:111
//   0x00F2F610  Asura_Container_PhysicsBlock_Storage::GetPhysicsBlockCollection  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:113
//   0x00F25080  Asura_ClientEntity_Container::GetPhysicsBlockStorage  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:394
//   0x00F2A6F0  Asura_ClientEntity_Container::GetPhysicsBlockStorage  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:395
//   0x00F2F970  Asura_ClientEntity_Container::GetInterface  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:414
//   0x00F250C0  Asura_Container_ClientFunctor_FindDamageableMeshes::Asura_Container_ClientFunctor_FindDamageableMeshes  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:672
//   0x00F25160  Asura_Container_ClientFunctor_FindDamageableMeshes::GetNumOutput  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:675
//   0x00F251A0  Asura_Container_ClientFunctor_FindDamageableMeshes::GetOutput  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:679
//   0x00F252A0  Asura_Container_ClientFunctor_FindDamageableMeshes::Process  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:694
//   0x00F25310  Asura_Container_ClientFunctor_FindDamageableMeshes::GetTraversalFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:702
//   0x00F25370  Asura_Container_ClientFunctor_FindDamageableMeshes::ProcessMesh  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:708
//   0x00F271A0  Asura_Container_Health::GetEnergyAbsorption  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:1223
//   0x00F239D0  Asura_Container_Velocity::Asura_Container_Velocity  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:104
//   0x00F29D60  Asura_Container_Create_Stream::Asura_Container_Create_Stream  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:211
//   0x00F29900  Asura_Container_Create_Stream::GetNumWritten  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:219
//   0x00F29940  Asura_Container_Create_Stream::ResetNumWritten  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:221
//   0x00F2AAC0  Asura_Container_System::GetSet  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_system.h:260
//   0x00F23130  Asura_Container_System::GetEnableHeartbeats  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_system.h:308
//   0x00F2FF20  Asura_Container_System::GetServerEntityDebugRenderGuid  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_system.h:314
//   0x00F2FC40  Asura_EventContext_ServerContainerInstance::SetInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containereventcontext.h:268
//   0x00F34BE0  Asura_ContainerRegisterServerEntity<Asura_ServerEntity_Container>::Asura_ContainerRegisterServerEntity<Asura_ServerEntity_Container>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:159
//   0x00F34C50  Asura_ContainerRegisterServerEntity<Asura_ServerEntity_Container>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:164
//   0x00F26560  Asura_Container_OverrideFlags::GetFlagMask  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:406
//   0x00F265B0  Asura_Container_OverrideFlags::GetStickyMask  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:407
//   0x00F27F50  Asura_Container_ServerFunctor_NonConst::Asura_Container_ServerFunctor_NonConst  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:68
//   0x00F2D350  Asura_ServerContainerInstance::GetBaseContainer  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:140
//   0x00F27E10  Asura_ServerContainerInstance::Traverse  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:249
//   0x00F27210  Asura_ServerContainerInstance_Collection::SetInputStateOverrideStickyFlag  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:368
//   0x00F282B0  Asura_ServerContainerInstance_Collection::ResetInputStateOverride  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:369
//   0x00F265F0  Asura_ServerContainerInstance_Collection::GetInputStateOverrideFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:370
//   0x00F28310  Asura_ServerContainerInstance_Collection::HasInputStateOverrides  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:371
//   0x00F27270  Asura_ServerContainerInstance_Health::GetHealth  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:482
//   0x00F2E080  Asura_ServerContainerInstance_Mesh::SetCurrentAnimTimer  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:563
//   0x00F22E10  Asura_ServerContainerInstance_Interface::SetEventContext  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:732
//   0x00F22E60  Asura_ServerContainerInstance_Interface::SetServerEntity  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:736
//   0x00F2E230  Asura_ServerContainerInstance_Interface::HasConstraints  c:\sourcecode\asura_root\asura\independent\entity\container\asura_servercontainerinstance.h:743
//   0x00F272B0  Asura_Container_ApplyDamageOutput::Reset  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:50
//   0x00F27350  Asura_Container_ApplyDamageInput::GetDamage  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:89
//   0x00F27390  Asura_Container_ApplyDamageInput::GetPosition  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:91
//   0x00F2ACF0  Asura_Container_ConstraintList::Asura_Container_ConstraintList  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:116
//   0x00F2C560  Asura_WaypointBlockerLink::Asura_WaypointBlockerLink  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:133
//   0x00F344B0  Asura_WaypointBlockerLink::operator<  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:139
//   0x00F2C5C0  Asura_WaypointBlockerLink::operator==  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:150
//   0x00F22EB0  Asura_ServerEntity_Container::CanBeSavedToChunk  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:195
//   0x00F22EF0  Asura_ServerEntity_Container::GetHasCreateMessage  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:204
//   0x00F24340  Asura_ServerEntity_Container::GetBrain  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:364
//   0x00F22F30  Asura_ServerEntity_Container::BlockLinkForInstanceProjectFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:388
//   0x00F22F70  Asura_ServerEntity_Container::GetNumBytesForProjectCreateMessageData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:394
//   0x00F22FB0  Asura_ServerEntity_Container::FillProjectCreateMessageData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:398
//   0x00F2BB70  Asura_ServerEntity_Container::SetBrainInterface  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:453
//   0x00F2BBC0  Asura_ServerEntity_Container::GetBrainInterface  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:454
//   0x00F2D170  Asura_ServerEntity_Container::HasBlockedLinks  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:458
//   0x00F22FF0  Asura_ServerEntity_Container::ApplyDamageFromMsg  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:473
//   0x00F230F0  Asura_ServerEntity_Container::PreStateChange  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:493
//   0x00F2AE60  Asura_ServerEntity_Physics_Constraint::FindEntity  c:\sourcecode\asura_root\asura\independent\entity\intangible\asura_serverentity_physics_constraint.h:224
//   0x00F25860  ApplyForceMsg_ImpulseData::GetDamageAtNearRange  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_applyforce_messages.h:35
//   0x00F24C10  Asura_Message_Container_ChangeState::GetStateHash  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\container\asura_message_container_changestate.h:67
//   0x00F24C50  Asura_Message_Container_ChangeStateExtended::GetInputIndex  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\container\asura_message_container_changestateextended.h:67
//   0x00F24C90  Asura_Message_Container_ChangeStateExtended::GetStateHashID  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\container\asura_message_container_changestateextended.h:70
//   0x00F24CD0  Asura_Message_Container_ChangeStateMultipleInputs::GetStateHashes  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\container\asura_message_container_changestatemultipleinputs.h:65
//   0x00F2E7D0  _mm_asura_loadu3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:99
//   0x00F30C40  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F34B70  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00F315A0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00F32000  Asura_Maths::GetCeilPow2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:166
//   0x00F25E00  Asura_Maths::SinCos  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:218
//   0x00F25D80  Asura_Maths::SinCos2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:242
//   0x00F256C0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018C5250  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00F23170  Asura_ServerEntity_Container::`scalar deleting destructor'  (no line entries)
//   0x00F23370  Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >::~Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> >  (no line entries)
//   0x00F233D0  Asura_Container_ConstraintList::`scalar deleting destructor'  (no line entries)
//   0x00F23440  Asura_Container_ConstraintList::~Asura_Container_ConstraintList  (no line entries)
//   0x00F257A0  Asura_Container_ClientFunctor_FindDamageableMeshes::`scalar deleting destructor'  (no line entries)
//   0x00F25810  Asura_Container_ClientFunctor_FindDamageableMeshes::~Asura_Container_ClientFunctor_FindDamageableMeshes  (no line entries)
//   0x00F27930  Asura_Container_ServerFunctor_ForcedOffCounter::`scalar deleting destructor'  (no line entries)
//   0x00F279A0  Asura_Container_ServerFunctor_ForcedOffCounter::~Asura_Container_ServerFunctor_ForcedOffCounter  (no line entries)
//   0x00F27FB0  Asura_Container_ServerFunctor_NonConst::`scalar deleting destructor'  (no line entries)
//   0x00F28020  Asura_Container_ServerFunctor_NonConst::~Asura_Container_ServerFunctor_NonConst  (no line entries)
//   0x00F28370  Asura_Container_ServerFunctor_RestoreHealth::`scalar deleting destructor'  (no line entries)
//   0x00F283E0  Asura_Container_ServerFunctor_RestoreHealth::~Asura_Container_ServerFunctor_RestoreHealth  (no line entries)
//   0x00F287E0  Asura_Container_ServerFunctor_IsDamageable::`scalar deleting destructor'  (no line entries)
//   0x00F28850  Asura_Container_ServerFunctor_IsDamageable::~Asura_Container_ServerFunctor_IsDamageable  (no line entries)
//   0x00F2CB80  Asura_Container_ClientFunctor_GetBlockedLinks::`scalar deleting destructor'  (no line entries)
//   0x00F2CBF0  Asura_Container_ClientFunctor_GetBlockedLinks::~Asura_Container_ClientFunctor_GetBlockedLinks  (no line entries)
//   0x00F2D390  Asura_Container_ServerFunctor_BlockLinkByActiveStatus::`scalar deleting destructor'  (no line entries)
//   0x00F2D400  Asura_Container_ServerFunctor_BlockLinkByActiveStatus::~Asura_Container_ServerFunctor_BlockLinkByActiveStatus  (no line entries)
//   0x00F2E0D0  Asura_Container_ServerFunctor_UpdateStoredAnimTimers::`scalar deleting destructor'  (no line entries)
//   0x00F2E440  Asura_Container_ServerFunctor_UpdateStoredConstraintData::`scalar deleting destructor'  (no line entries)
//   0x00F2E4B0  Asura_Container_ServerFunctor_UpdateStoredConstraintData::~Asura_Container_ServerFunctor_UpdateStoredConstraintData  (no line entries)
//   0x018FEC70  `dynamic atexit destructor for 'Asura_ServerEntity_Container::s_xList''  (no line entries)
