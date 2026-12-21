#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ApplyForce_Messages.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_ApplyForce_Linear.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_PhysicalObject_ChangeAnimation.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_SetDestructible.h"
#include "Entity/StaticMessages/PhysicalObject/Asura_Message_TriggerEvent.h"
#include "Entity/StaticMessages/TextureAnimation/Asura_Message_TextureAnimation.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Create.h"
#include "Entity/StaticMessages/AttachmentSystem/Asura_Msg_Attachment_Container_ChangeState.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Object.h"
#include "Core/Asura_HashedList.h"
#include "Core/Axon_Brain.h"
#include "Core/Asura_Timers.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Rendering/Asura_Skin_Instance.h"
#include "Animation/Asura_Animation.h"
#include "Entity/Asura_Entity_System.h"





































































// data: 0x01BA31F8
Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> Asura_ServerEntity_PhysicalObject::s_xList(10, false);

// match: 0x00E32570
Asura_Entity *Asura_ServerEntity_PhysicalObject::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_PhysicalObject(AsuraEntityClass_PhysicalObject, uGuid);
}












// match: 0x00E32670
Asura_ServerEntity_PhysicalObject::Asura_ServerEntity_PhysicalObject(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
    , m_pxDynamicObject(NULL)
    , m_uPhysicalObjectFlags(0)
    , m_iNumCustomEvents(0)
    , m_pxCustomEvents(NULL)
    , m_uAnimID(0)
    , m_iAnimFlags(0x10000)
    , m_fAnimTimer(0.0f)
    , m_fAnimEndTime(1.0f)
    , m_fHealth(1.0f)
    , m_fMaxHealth(1.0f)
    , m_iBBIndex(-1)
    , m_uParentGuid(ASURA_GUID_UNREGISTERED)
    , m_uParentMarkerHashID(0)
    , m_ePhysicsTypeBeforeAttach(ASURA_PHYSICS_OBJECT_DYNAMIC)
    , m_sTextureAnimationSpeed(100)
    , m_ucTextureAnimationSequence(0)
    , m_uNumLinksToBlock(0)
    , m_pxLinksToBlock(NULL)
    , m_uFlags(0)
    , m_pxBrainInterface(NULL)
    , m_pxBrain(NULL)
    , m_pxGS2SequenceMessage(NULL)

{
    s_xList.AddToList(this, true);

    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; i++) {

        m_auSkinID[i] = 0;
    }
}
// match: 0x00E328C0
Asura_ServerEntity_PhysicalObject::~Asura_ServerEntity_PhysicalObject()
{
    if (m_pxCustomEvents) {

        delete[] m_pxCustomEvents;
        m_pxCustomEvents = NULL;
    }









    if (m_pxGS2SequenceMessage) {

        Asura_Network::DestroyMessage(m_pxGS2SequenceMessage);
        m_pxGS2SequenceMessage = NULL;
    }

    s_xList.RemoveFromList(this);
}
// match: 0x00E329D0
bool Asura_ServerEntity_PhysicalObject::HandleMessage(const Asura_Message *pxMessage)
{
    if (!pxMessage) { return false; }

    switch (pxMessage->GetMsgID()) {


    case ASURA_MSG_DESTRUCT:

        SendOnDestructionMessages();
        SetThisAndClientsAsDestroyed();
        return true;



    case ASURA_MSG_CHANGE_ANIMATION:
    {
        const Asura_Message_PhysicalObject_ChangeAnimation *pxData = static_cast<const Asura_Message_PhysicalObject_ChangeAnimation *>(pxMessage->GetData());
        ASURA_ASSERT(pxMessage->GetDataSize() == sizeof(Asura_Message_PhysicalObject_ChangeAnimation), "MH: serious error. data size has changed");
        ASURA_ASSERT(m_auSkinID[0] != ASURA_HASH_ID_UNSET, "can't change anim without a skin");
        ChangeAnim(pxData);
        return true;
    }


    case ASURA_MSG_TEXTUREANIMATION:
    {
        const Asura_Message_TextureAnimation *pxData = static_cast<const Asura_Message_TextureAnimation *>(pxMessage->GetData());
        ASURA_ASSERT(pxMessage->GetDataSize() == sizeof(Asura_Message_TextureAnimation), "serious error. data size has changed");

        if (pxData->GetChangeSequence()) {

            m_ucTextureAnimationSequence = static_cast<unsigned char>(pxData->GetSequence());
        }
        if (pxData->GetChangeSpeed()) {

            m_sTextureAnimationSpeed = static_cast<short>(Asura_Maths::FloatToInt(pxData->GetSpeed() * 100.0f));
        }



        Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
        return true;
    }


    case ASURA_MSG_HIDE:
    case ASURA_MSG_UNHIDE:

        if (pxMessage->GetMsgID() == ASURA_MSG_HIDE)
            SetPhysicalObjectFlags(m_uPhysicalObjectFlags | 0x40);
        else
            SetPhysicalObjectFlags(m_uPhysicalObjectFlags & ~0x40);


        Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
        return true;


    case ASURA_MSG_COLLISIONSON:

        SetIgnoreForPhysicsFlag(false);
        UpdateWaypointLinkBlocks(false);
        return true;


    case ASURA_MSG_COLLISIONSOFF:

        SetIgnoreForPhysicsFlag(true);
        UpdateWaypointLinkBlocks(false);
        return true;


    case ASURA_MSG_HIDEFORCUTSCENE:
    {

        const unsigned char *pucHide = static_cast<const unsigned char *>(pxMessage->GetData());
        HandleHideForCutscene(*pucHide != 0);
        return true;
    }

    case ASURA_MSG_SET_DESTRUCTIBLE:
    {
        const Asura_Message_SetDestructible *pxData = static_cast<const Asura_Message_SetDestructible *>(pxMessage->GetData());
        if (pxData) {

            SetDestructible(pxData->GetDestructible());
        }
        return true;
    }

    case ASURA_MSG_LINK_TO_PARENT:
    {
        const Asura_Message_PhysicalObject_LinkToParent *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParent *>(pxMessage->GetData());

        LinkToParent(pxData->GetParentGuid(), pxData->GetMarkerHash(), false);
        return true;
    }

    case ASURA_MSG_LINK_TO_PARENT_WITH_PHYSICS:
    {
        const Asura_Message_PhysicalObject_LinkToParent *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParent *>(pxMessage->GetData());

        LinkToParent(pxData->GetParentGuid(), pxData->GetMarkerHash(), true);
        return true;
    }

    case ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE:
    {
        const Asura_Message_PhysicalObject_LinkToParentBoneRelative *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParentBoneRelative *>(pxMessage->GetData());

        LinkToParent(pxData->GetParentGuid(), pxData->GetPosition(), pxData->GetOrientation(), pxData->GetBoneID(), static_cast<unsigned int>(-1));
        return true;
    }

    case ASURA_MSG_LINK_TO_PARENT_STICKY:
    {
        const Asura_Message_PhysicalObject_LinkToParentSticky *pxData = static_cast<const Asura_Message_PhysicalObject_LinkToParentSticky *>(pxMessage->GetData());

        LinkToParent(pxData->GetParentGuid(), pxData->GetMarkerHash(), pxData->GetBoneID(), pxData->GetPosition());
        return true;
    }

    case ASURA_MSG_UNLINK_FROM_PARENT:

        UnlinkFromParent();
        return true;



    case ASURA_MSG_DIALOGUE_PLAYLINEONENTITY:


        Asura_Network::Forward(pxMessage, 8, GetGuid(), false, true);
        return true;



    case ASURA_MSGID_TELEPORT:
    {
        const Asura_Message_Teleport *pxData = static_cast<const Asura_Message_Teleport *>(pxMessage->GetData());

        if (pxData) {

            Asura_Vector_3 xPosition;
            Asura_Matrix_3x3 xOrientation;

            pxData->GetPosition(xPosition);
            pxData->GetOrientation(xOrientation);
            TeleportTo(xPosition, xOrientation, true);
        }
        return true;
    }


    case ASURA_MSG_MOVECHAINCOMPLETE:

        return true;


    case ASURA_MSG_PLAY_PFX_ON_ENTITY:


        if (IsEntityActive()) {

            Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);
        }
        return true;


    case ASURA_MSG_RESTORE_HEALTH:

        SetHealth(GetMaxHealth());
        return true;


    case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
    case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
    case ASURA_MSG_AXON_GS2_TAKE_LINK:
    case ASURA_MSG_AXON_GS2_LEAVE_NODE:
    case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE:
    case ASURA_MSG_AXON_GS2_ANIM_CHANGE:
    case ASURA_MSG_AXON_GS2_USE_NODE:
    case ASURA_MSG_AXON_SET_BEHAVIOUR_TREE:
    case ASURA_MSG_AXON_GS2_ATTRACTOR_PULSE:
    case ASURA_MSG_AXON_GS2_ATTRACTOR_CANCEL:



        if (GetBrain()) {

            GetBrain()->DoHandleMessage(pxMessage);
        }
        return true;


    case ASURA_MSG_AXON_GS2_ANIM_SEQUENCE_DATA:

        if (Asura_ClientEntity_PhysicalObject::FindEntity(GetGuid())) {

            Asura_Network::Forward(pxMessage, 2, GetGuid(), false, true);

        } else {

            if (m_pxGS2SequenceMessage) {

                Asura_Network::DestroyMessage(m_pxGS2SequenceMessage);
                m_pxGS2SequenceMessage = NULL;
            }


            m_pxGS2SequenceMessage = Asura_Network::DuplicateMessage(pxMessage, false);
        }

        return true;


    case ASURA_MSG_APPLY_LINEAR_FORCE:

        ProcessMessage_ApplyLinearImpulse(pxMessage);
        return true;


    case ASURA_MSG_TRIGGER_EVENT:

        ProcessMessage_TriggerEvent(pxMessage);
        return true;


    case ASURA_MSG_ATTACHMENT_CREATE:
    case ASURA_MSG_ATTACHMENT_DESTROY:
    case ASURA_MSG_ATTACHMENT_DETACH:
    case ASURA_MSG_ATTACHMENT_HIDE:
    case ASURA_MSG_ATTACHMENT_UNHIDE:
    case ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE:


        Asura_Network::Forward(pxMessage, 2, GetGuid(), true, true);
        return true;

    default:
        break;
    }

    return PARENT::HandleMessage(pxMessage);
}

// match: 0x00E33580
void Asura_ServerEntity_PhysicalObject::OnApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, unsigned int uFromGuid)
{
    if (HasPhysicsObject()) {

        Asura_Vector_3 xDestPos(m_pxDynamicObject->GetCentreOfMass());
        Asura_Vector_3 xDirection = xDestPos - xSourcePos;

        float fLength = xDirection.Normalise();

        float fImpulsePower = xImpulseData.CalculateImpulsePower(fLength);

        if (fImpulsePower != 0.0f) {


            if (fLength == 0.0f) {

                xDirection = Asura_Vector_3(0.0f, 1.0f, 0.0f);
            }

            ApplyImpulse(xDirection * fImpulsePower, xOffsetFromCentreOfMass + xDestPos, true);
        }
    }
}

// match: 0x00E33830
void Asura_ServerEntity_PhysicalObject::ApplyImpulse(const Asura_Vector_3 &xImpulse, bool bIgnoreMass)
{
    ASURA_ASSERTF(m_pxDynamicObject, "Physics object should not be NULL for entity with GUID \"%d\"", GetGuid());

    if (m_pxDynamicObject) {

        m_pxDynamicObject->ApplyImpulse(xImpulse, bIgnoreMass);
    }
}
// match: 0x00E33930
void Asura_ServerEntity_PhysicalObject::ApplyImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass)
{
    ASURA_ASSERTF(m_pxDynamicObject, "Physics object should not be NULL for entity with GUID \"%d\"", GetGuid());

    if (m_pxDynamicObject) {

        m_pxDynamicObject->ApplyImpulse(xImpulse, xPosition, bIgnoreMass);
    }
}


// match: 0x00E33A40
void Asura_ServerEntity_PhysicalObject::ProcessMessage_ApplyLinearImpulse(const Asura_Message *pxMessage)
{
    const Asura_Message_ApplyForce_Linear *pxData = static_cast<const Asura_Message_ApplyForce_Linear *>(pxMessage->GetData());

    if (!pxData) {

        return;
    }


    Asura_Vector_3 xSourcePos(0.0f, 0.0f, 0.0f);
    if (pxData->m_uSourcePosObjectGuid != ASURA_GUID_UNREGISTERED) {

        bool bFound = GetEntityPositionFromPhysics(pxData->m_uSourcePosObjectGuid, xSourcePos);
        if (!bFound) {

            ASURA_ASSERTF(false, "Can't find Source pos object in Apply Linear Impulse message! Set it in Message Editor.\n(SourcePos object Guid: %d).\n(Receiver object Guid: %d).", pxData->m_uSourcePosObjectGuid, GetGuid());
            bFound = GetEntityPositionFromPhysics(pxMessage->GetFromGuid(), xSourcePos);
            if (!bFound) {

                ASURA_ASSERTF(false, "Can't even find the sender of Apply Linear Impulse message! Apply Linear Impulse will have no effect!\n(Sender Guid: %d).\n(Receiver Guid: %d).", pxMessage->GetFromGuid(), GetGuid());
                return;
            }
        }

    } else {


        Asura_Vector_3 xDir;
        float fSinHor, fCosHor, fSinVer, fCosVer;
        Asura_Maths::SinCos2(pxData->m_fHorizontalAngle, pxData->m_fVerticalAngle, fSinHor, fCosHor, fSinVer, fCosVer);


        xDir.x = fSinHor * fCosVer;
        xDir.y = -fSinVer;
        xDir.z = fCosHor * fCosVer;

        xSourcePos = GetPosition() - xDir;
    }

    ApplyForceMsg_ImpulseData xImpulseData;
    if (!xImpulseData.FillFromBlueprint(pxData->m_uExtraInfoBPHash)) {






        ASURA_ASSERTF(false, "Failed to find blueprint data for apply force message sent from object '%d'", GetGuid());


        return;
    }

    OnApplyLinearImpulseFromMsg(xSourcePos, pxData->m_xOffsetFromCentreOfMass, xImpulseData, pxMessage->GetFromGuid());
}
// match: 0x00E34010
void Asura_ServerEntity_PhysicalObject::ProcessMessage_TriggerEvent(const Asura_Message *pxMessage)
{
    if (pxMessage) {

        const Asura_Message_TriggerEvent *const pxData = static_cast<const Asura_Message_TriggerEvent *>(pxMessage->GetData());
        for (int i = 0; i < m_iNumCustomEvents; i++) {

            if (m_pxCustomEvents[i].m_uNameHash == pxData->GetNameHash()) {

                m_pxCustomEvents[i].m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
            }
        }
    }
}




// match: 0x00E34130
bool Asura_ServerEntity_PhysicalObject::GetEntityPositionFromPhysics(unsigned int uGuid, Asura_Vector_3 &xOutputPosition)
{
    if (uGuid == ASURA_GUID_UNREGISTERED) return false;

    const Asura_ServerEntity_PhysicalObject *pxSourceEntity = FindEntity(uGuid);
    if (pxSourceEntity) {

        xOutputPosition = pxSourceEntity->GetPosition();
        return true;
    }


    Asura_ServerEntity_Container *pxServerContainer = Asura_ServerEntity_Container::FindEntity(uGuid, true);
    if (pxServerContainer) {

        xOutputPosition = pxServerContainer->GetAveragePhysicsPosition();
        return true;
    }


    return false;
}
// match: 0x00E34210
void Asura_ServerEntity_PhysicalObject::Update()
{
    if (m_uAnimID) {

        m_fAnimTimer += Asura_Timers::GetGameTimeSlice();
    }
    if (m_uParentGuid != ASURA_GUID_UNREGISTERED && !HasAttachedWithPhysicsFlag()) {




        bool bUpdatedPosition = false;
        const Asura_ClientEntity_PhysicalObject *pxClient = Asura_ClientEntity_PhysicalObject::FindEntityIncludingDestroyed(GetGuid());
        if (pxClient && pxClient->GetParentGuid() == m_uParentGuid) {

            const Asura_Animation *pxAnimation = pxClient->GetSkinInstance().GetAnimation();
            if (pxAnimation) {




                const Asura_Vector_3 &xPosition = pxAnimation->GetPosition();
                const Asura_Quat &xQuat = pxAnimation->GetOrientQuat();
                Asura_Quat xPrevQuat(GetOrientation());
                if (!xQuat.ApproximatelyEquals(xPrevQuat, 0.000001f)) {

                    Asura_Matrix_3x3 xMat;
                    xQuat.ToMatrix(xMat);
                    SetOrientation(xMat);
                }
                if (!xPosition.ApproximatelyEquals(GetPosition(), 0.000001f)) {

                    SetPosition(xPosition);
                }
                bUpdatedPosition = true;
            }
        }

        if (!bUpdatedPosition) {



            const Asura_ServerEntity_PhysicalObject *pxParent = GetList()->FindObject(m_uParentGuid, false);
            if (pxParent) {

                SetPosition(pxParent->GetPosition());
                bUpdatedPosition = true;
            }
        }

        ASURA_ASSERTF(bUpdatedPosition, "parent entity for linked object not found. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
    }

    if (m_pxGS2SequenceMessage) {

        if (Asura_ClientEntity_PhysicalObject::FindEntity(GetGuid())) {

            Asura_Network::Forward(m_pxGS2SequenceMessage, 2, GetGuid(), false, true);
            Asura_Network::DestroyMessage(m_pxGS2SequenceMessage);
            m_pxGS2SequenceMessage = NULL;
        }
    }

    PARENT::Update();


    if (Asura_Entity_System::ShouldRenderServerPosOri()) {

        Asura_DebugLineRender::AddAxis(GetPosition(), GetOrientation(), 0.75f, 1.0f);
    }

}



// match: 0x00E347C0
void Asura_ServerEntity_PhysicalObject::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{







    const unsigned int uVersion = uCURRENT_CHUNK_VERSION;


    xStream << uVersion;


    PARENT::WriteToChunkStream(xStream);













    xStream << GetPosition();


    Asura_Quat xOrientation;
    xOrientation.FromMatrix(GetOrientation());


    xOrientation.Normalise();












    xStream << xOrientation;


    xStream << GetVelocity();

    Asura_Vector_3 xAngVelocity;
    GetAngVelocity(xAngVelocity);
    xStream << xAngVelocity;

    bool bIsAsleep = m_pxDynamicObject ? m_pxDynamicObject->IsAsleep() : true;
    xStream << bIsAsleep;

    xStream << GetHealth();
    xStream << GetMaxHealth();

    xStream << ASURA_ANIMATION_SKIN_COUNT;
    for (int i = 0; i < ASURA_ANIMATION_SKIN_COUNT; i++) {

        xStream << m_auSkinID[i];
    }
    xStream << m_uAnimID;
    xStream << m_iAnimFlags;
    xStream << GetBBIndex();

    {
        Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xFlagsBitfield.Add(m_bIsDestructible, 1);
        xFlagsBitfield.Add(m_bBlockedLinks, 1);
        xFlagsBitfield.Add(m_bPhysicsObjectIgnoredByDeactivate, 1);
        xFlagsBitfield.Add(m_bHasBrain, 1);
        xStream << xFlagsBitfield;
    }
    xStream << m_uPhysicalObjectFlags;
    xStream << m_fAnimTimer;
    xStream << m_sTextureAnimationSpeed;
    xStream << m_ucTextureAnimationSequence;

    unsigned int uNumLinksToBlock = m_uNumLinksToBlock;






    {
    }
    {
    }





    xStream << uNumLinksToBlock;
    xStream << m_fAnimEndTime;

    xStream.Write4BytePadding();


















    {
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            xStream << m_pxLinksToBlock[u].m_usWaypointIndex;
            xStream << m_pxLinksToBlock[u].m_usConnectionIndex;
        }
    }

    if (m_bHasBrain) {

        ASURA_ASSERTF(GetBrain(), "Asura_ServerEntity_PhysicalObject::WriteToChunkStream - we must have a brain at this point. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
        if (GetBrain()) {

            GetBrain()->WriteToChunkStream(xStream);
        }
    }

    xStream << m_iNumCustomEvents;
    for (int iCustomEvent = 0; iCustomEvent < m_iNumCustomEvents; ++iCustomEvent) {

        xStream << m_pxCustomEvents[iCustomEvent].m_uNameHash;
        m_pxCustomEvents[iCustomEvent].m_xMessageBlock.WriteToChunkStream(xStream);
    }









    xStream << 0u;









    xStream << false;









}
