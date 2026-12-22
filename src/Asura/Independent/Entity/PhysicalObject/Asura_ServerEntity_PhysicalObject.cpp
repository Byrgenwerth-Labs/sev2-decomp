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
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Entity/Locations/OrientedNode/SpawnPoint/Asura_ServerNode_SpawnPoint.h"
#include "Entity/Locations/SpawnController/Asura_ServerNode_SpawnController.h"
#include "Entity/PhysicalObject/Asura_Dynamic_Extents.h"
#include "Debugging/Asura_Logfile.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "AI/Asura_AI_Navigation.h"
#include "Core/Memory/Asura_Mem.h"
#include "Core/Axon_Messages.h"
#include "Core/Asura_LOS.h"
#include "Network/Asura_NetMsg.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Hash.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_BrainInterface.h"
#include "Animation/Asura_Animation_BlendError_LogEntry.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_HashIDs.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Collections/Asura_Collection_Map.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Graph_Store.h"
#include "Core/Asura_KDTree.h"
#include "Core/Asura_MaterialFlags.h"
#include "Core/Asura_TextureFlags.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/MetaElements/Asura_MetaTag_ReferenceList.h"
#include "datacapture/database/Asura_DataBase_Row.h"
#include "datacapture/database/Asura_DataBase_Row_Entity.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/ParticleGenerator/Asura_Entity_PFX_Effect_Data.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_AttachmentManager.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicsObject.h"
#include "Mesh/Asura_Mesh.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"
#include "SpecialFX/Pfx/Asura_PFX_Volume.h"
#include "Teleport/Asura_Teleport_System.h"
#include "Volume/Asura_VolumeGroup.h"






// data: 0x01BA31B0
unsigned short *Asura_ServerEntity_PhysicalObject::s_pusWaypoints = NULL;
// data: 0x01BA31B4
unsigned int Asura_ServerEntity_PhysicalObject::s_uWaypointArrayCapacity = 0;
// data: 0x01BA31B8
unsigned int Asura_ServerEntity_PhysicalObject::s_uNumWaypoints = 0;
// data: 0x01BA31BC
Asura_AI_NavConnection_Index *Asura_ServerEntity_PhysicalObject::s_pxLinksToBlock = NULL;
// data: 0x01BA31C0
unsigned int Asura_ServerEntity_PhysicalObject::s_uLinkArrayCapacity = 0;
// data: 0x01BA31C4
unsigned int Asura_ServerEntity_PhysicalObject::s_uNumLinksToBlock = 0;
// data: 0x01BA31F8
Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> Asura_ServerEntity_PhysicalObject::s_xList(10, false);

// match: 0x00E32570
Asura_Entity *Asura_ServerEntity_PhysicalObject::Create(const unsigned int uGuid)
{
    return new Asura_ServerEntity_PhysicalObject(AsuraEntityClass_PhysicalObject, uGuid);
}
// data: 0x01A2DA4C
static float dbg_fPhysicalObjectPositionChangeThreshold = 0.01f;
// data: 0x01A2DA50
static float dbg_fPhysicalObjectOrientationChangeThreshold = 0.01f;
// data: 0x01A2DA54
unsigned int Asura_Message_PhysicalObject_ClientUpdate::s_uHealthBits = 8;
// data: 0x01BA31E8
float Asura_Message_PhysicalObject_ClientUpdate::s_fHealthMin = 0.0f;
// data: 0x01A2DA58
float Asura_Message_PhysicalObject_ClientUpdate::s_fHealthMax = 255.0f;
// data: 0x01A2DA5C
float Asura_Message_PhysicalObject_ClientUpdate::s_fHealthChangeThreshold = 1.0f;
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
// stop: ucIgnore local-static scope ordinal (?M vs target ?O: 2 scopes with no code before line 781); bytes identical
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
// match: 0x00E34E30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ServerEntity_PhysicalObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    Asura_Vector_3 xPosition;
    Asura_Quat xOrientation;
    Asura_Vector_3 xVelocity;
    Asura_Vector_3 xAngVelocity;
    bool bIsAsleep;


    xStream >> uVersion;


    PARENT::ReadFromChunkStream(xStream);




    if (uVersion >= 22) {

        xStream >> xPosition;
        xStream >> xOrientation;
        xStream >> xVelocity;
        xStream >> xAngVelocity;
        xStream >> bIsAsleep;

        xStream >> m_fHealth;
        xStream >> m_fMaxHealth;
        if (uVersion <= 22) {

            unsigned int uOldFileID;
            xStream >> uOldFileID;
        }



        int iNumSavedSkins;
        xStream >> iNumSavedSkins;

        const int iNumSkinsToLoad = Asura_Maths::Min(iNumSavedSkins, ASURA_ANIMATION_SKIN_COUNT);
        for (int i = 0; i < iNumSkinsToLoad; i++) {

            xStream >> m_auSkinID[i];
        }

        for (int i = iNumSkinsToLoad; i < iNumSavedSkins; i++) {

            unsigned int uTempSkinID;
            xStream >> uTempSkinID;
            ASURA_ASSERT(uTempSkinID == 0, "Entity was saved out using more skins than is currently allowed , and one of the excess skins was being used.");
        }

        xStream >> m_uAnimID;
        if (uVersion <= 22) {

            unsigned int uOldAnimFileID;
            xStream >> uOldAnimFileID;
        }
        xStream >> m_iAnimFlags;
        if (uVersion < 25) {

            ConvertOldAnimFlags();
        }
        xStream >> m_iBBIndex;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        m_bBlockedLinks = false;
        xStream >> m_uPhysicalObjectFlags;
        xStream >> m_fAnimTimer;
        xStream >> m_sTextureAnimationSpeed;
        xStream >> m_ucTextureAnimationSequence;
        xStream >> m_uNumLinksToBlock;
        xStream >> m_fAnimEndTime;

        xStream.Skip4BytePadding();

        delete[] m_pxLinksToBlock;
        m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
            xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
        }

        if (m_bHasBrain) {






            if (GetBrain()) {

                GetBrain()->ReadFromChunkStream(xStream);

            } else {

                CreateAndInitialiseBrain();
                ASURA_ASSERT(GetBrain(), "Asura_ServerEntity_PhysicalObject::ReadFromChunkStream - no brain - we will not read all of our chunk data");
                if (GetBrain()) {

                    GetBrain()->ReadFromChunkStream(xStream);
                }
            }

        } else {

            ShutdownAndDestroyBrain();
        }

        xStream >> m_iNumCustomEvents;
        if (m_iNumCustomEvents > 0) {

            m_pxCustomEvents = new Asura_PhysicalObjectCustomEvent[m_iNumCustomEvents];
            for (int iCustomEvent = 0; iCustomEvent < m_iNumCustomEvents; iCustomEvent++) {

                xStream >> m_pxCustomEvents[iCustomEvent].m_uNameHash;
                m_pxCustomEvents[iCustomEvent].m_xMessageBlock.ReadFromChunkStream(xStream, uVersion < 24);
            }
        }













        int iDummy;
        xStream >> iDummy;
        if (iDummy > 0) {

            for (int iName = 0; iName < iDummy; iName++) {

                Asura_String xDummyName;

                xStream >> xDummyName;
                unsigned int uDummyID; xStream >> uDummyID;
            }

        }

        if (uVersion >= 28) {

            bool bRandomiseAnimTimer = false;
            xStream >> bRandomiseAnimTimer;




            if (bRandomiseAnimTimer) {


                m_fAnimTimer = Asura_Random::GetFloat(0.0f, 10.0f);
            }
        }


    } else
    if (uVersion == 21) {


        xStream >> xPosition;
        xStream >> xOrientation;
        xStream >> xVelocity;
        xStream >> xAngVelocity;
        xStream >> bIsAsleep;

        xStream >> m_fHealth;
        xStream >> m_fMaxHealth;
        unsigned int uDummy; xStream >> uDummy;



        int iNumSavedSkins;
        xStream >> iNumSavedSkins;

        const int iNumSkinsToLoad = Asura_Maths::Min(iNumSavedSkins, ASURA_ANIMATION_SKIN_COUNT);
        for (int i = 0; i < iNumSkinsToLoad; i++) {

            xStream >> m_auSkinID[i];
        }

        for (int i = iNumSkinsToLoad; i < iNumSavedSkins; i++) {

            unsigned int uTempSkinID;
            xStream >> uTempSkinID;
            ASURA_ASSERT(uTempSkinID == 0, "Entity was saved out using more skins than is currently allowed , and one of the excess skins was being used.");
        }

        xStream >> m_uAnimID;
        xStream >> uDummy;

        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();

        xStream >> m_iBBIndex;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        m_bBlockedLinks = false;
        xStream >> m_uPhysicalObjectFlags;
        xStream >> m_fAnimTimer;
        xStream >> m_sTextureAnimationSpeed;
        xStream >> m_ucTextureAnimationSequence;
        xStream >> m_uNumLinksToBlock;
        xStream >> m_fAnimEndTime;

        xStream.Skip4BytePadding();

        delete[] m_pxLinksToBlock;
        m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
            xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
        }

        if (m_bHasBrain) {



            ASURA_ASSERT(GetBrain(), "Asura_ServerEntity_PhysicalObject::ReadFromChunkStream - no brain - we will not read all of our chunk data");
            if (GetBrain()) {

                GetBrain()->ReadFromChunkStream(xStream);
            }

        } else {

            ShutdownAndDestroyBrain();
        } } else

    if (uVersion == 20) {


        xStream >> xPosition;
        xStream >> xOrientation;
        xStream >> xVelocity;
        xStream >> xAngVelocity;
        xStream >> bIsAsleep;

        xStream >> m_fHealth;
        xStream >> m_fMaxHealth;
        unsigned int uDummy; xStream >> uDummy;
        xStream >> m_auSkinID[0];
        xStream >> m_uAnimID;
        xStream >> uDummy;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();
        xStream >> m_iBBIndex;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        m_bBlockedLinks = false;
        xStream >> m_uPhysicalObjectFlags;
        xStream >> m_fAnimTimer;
        xStream >> m_sTextureAnimationSpeed;
        xStream >> m_ucTextureAnimationSequence;
        xStream >> m_uNumLinksToBlock;
        xStream >> m_fAnimEndTime;

        xStream.Skip4BytePadding();

        delete[] m_pxLinksToBlock;
        m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
            xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
        }

        if (m_bHasBrain) {



            ASURA_ASSERTF(GetBrain(), "Asura_ServerEntity_PhysicalObject::ReadFromChunkStream - no brain - we will not read all of our chunk data. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
            if (GetBrain()) {

                GetBrain()->ReadFromChunkStream(xStream);
            }

        } else {

            ShutdownAndDestroyBrain();
        } } else

    if (uVersion == 19) {


        xStream >> xPosition;
        xStream >> xOrientation;
        xStream >> xVelocity;
        xStream >> xAngVelocity;
        xStream >> bIsAsleep;

        xStream >> m_fHealth;
        xStream >> m_fMaxHealth;
        unsigned int uDummy; xStream >> uDummy;
        xStream >> m_auSkinID[0];
        xStream >> m_uAnimID;
        xStream >> uDummy;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();
        xStream >> m_iBBIndex;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        m_bBlockedLinks = false;
        xStream >> m_uPhysicalObjectFlags;
        xStream >> m_fAnimTimer;
        xStream >> m_sTextureAnimationSpeed;
        xStream >> m_ucTextureAnimationSequence;

        unsigned char ucNumLinksToBlock; xStream >> ucNumLinksToBlock;
        m_uNumLinksToBlock = ucNumLinksToBlock;
        xStream >> m_fAnimEndTime;

        xStream.Skip4BytePadding();

        delete[] m_pxLinksToBlock;
        m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
            xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
        }

        if (m_bHasBrain) {



            ASURA_ASSERTF(GetBrain(), "Asura_ServerEntity_PhysicalObject::ReadFromChunkStream - no brain - we will not read all of our chunk data. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
            if (GetBrain()) {

                GetBrain()->ReadFromChunkStream(xStream);
            }

        } else {

            ShutdownAndDestroyBrain();
        } } else

    if (uVersion == 18) {


        xStream >> xPosition;
        xStream >> xOrientation;
        xStream >> xVelocity;
        xStream >> xAngVelocity;
        xStream >> bIsAsleep;

        xStream >> m_fHealth;
        xStream >> m_fMaxHealth;
        unsigned int uDummy; xStream >> uDummy;
        xStream >> m_auSkinID[0];
        xStream >> m_uAnimID;
        xStream >> uDummy;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();
        xStream >> m_iBBIndex;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        m_bBlockedLinks = false;
        xStream >> m_uPhysicalObjectFlags;
        xStream >> m_fAnimTimer;
        xStream >> m_sTextureAnimationSpeed;
        xStream >> m_ucTextureAnimationSequence;

        unsigned char ucNumLinksToBlock; xStream >> ucNumLinksToBlock;
        m_uNumLinksToBlock = ucNumLinksToBlock;
        xStream >> m_fAnimEndTime;

        xStream.Skip4BytePadding();

        delete[] m_pxLinksToBlock;
        m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
            xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
        }
    }
    else if (uVersion == 17) {


        xStream >> xPosition;
        xStream >> xOrientation;
        xVelocity = Asura_Maths::ZeroVector3;
        xAngVelocity = Asura_Maths::ZeroVector3;
        bIsAsleep = true;

        xStream >> m_fHealth;
        xStream >> m_fMaxHealth;
        unsigned int uDummy; xStream >> uDummy;
        xStream >> m_auSkinID[0];
        xStream >> m_uAnimID;
        xStream >> uDummy;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();
        xStream >> m_iBBIndex;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        m_bBlockedLinks = false;
        xStream >> m_uPhysicalObjectFlags;
        xStream >> m_fAnimTimer;
        xStream >> m_sTextureAnimationSpeed;
        xStream >> m_ucTextureAnimationSequence;

        unsigned char ucNumLinksToBlock; xStream >> ucNumLinksToBlock;
        m_uNumLinksToBlock = ucNumLinksToBlock;
        xStream >> m_fAnimEndTime;

        xStream.Skip4BytePadding();

        delete[] m_pxLinksToBlock;
        m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
            xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
        }
    }
    else if (uVersion == 16) {


        xStream >> xPosition;
        xStream >> xOrientation;
        xVelocity = Asura_Maths::ZeroVector3;
        xAngVelocity = Asura_Maths::ZeroVector3;
        bIsAsleep = true;

        xStream >> m_fHealth;

        m_fMaxHealth = m_fHealth;
        unsigned int uDummy;
        xStream >> uDummy;
        xStream >> m_auSkinID[0];
        xStream >> m_uAnimID;
        xStream >> uDummy;
        xStream >> m_iAnimFlags;
        ConvertOldAnimFlags();

        xStream >> m_iBBIndex;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        m_bBlockedLinks = false;
        xStream >> m_uPhysicalObjectFlags;
        xStream >> m_fAnimTimer;
        xStream >> m_sTextureAnimationSpeed;
        xStream >> m_ucTextureAnimationSequence;

        unsigned char ucNumLinksToBlock; xStream >> ucNumLinksToBlock;
        m_uNumLinksToBlock = ucNumLinksToBlock;
        xStream >> m_fAnimEndTime;

        xStream.Skip4BytePadding();

        delete[] m_pxLinksToBlock;
        m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            xStream >> m_pxLinksToBlock[u].m_usWaypointIndex;
            xStream >> m_pxLinksToBlock[u].m_usConnectionIndex;
        }
    }
    else if (uVersion < 16) {

        ASURA_ASSERTF(false, "Asura_ServerEntity_PhysicalObject::ReadFromChunkStream - version no longer supported (%u)", uVersion);
        return;

    } else {

        ASURA_ASSERTF(false, "Asura_ServerEntity_PhysicalObject::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }






    SetBBIndex(m_iBBIndex);



    Asura_Matrix_3x3 xMat;
    xOrientation.ToMatrix(xMat);
    InitialisePosition(xPosition);
    SetOrientation(xMat);
    if (!bIsAsleep) {

        SetLinVelocity(xVelocity);
        SetAngVelocity(xAngVelocity);
    }
































    if (uVersion < 27) {


        if (m_uPhysicalObjectFlags & 0x1) {

            m_uPhysicalObjectFlags |= 0x20;

        } else {

            m_uPhysicalObjectFlags &= ~0x20;
        }



        m_uPhysicalObjectFlags &= ~0x400;
    }
}
// match: 0x00E371B0
void Asura_ServerEntity_PhysicalObject::ConvertOldAnimFlags()
{
    int iOldFlags = m_iAnimFlags;

    m_iAnimFlags = 9;

    if (iOldFlags & 0x1) { m_iAnimFlags |= 0x10000; }
    if (iOldFlags & 0x4) { m_iAnimFlags |= 0x20000; }
    if (iOldFlags & 0x400) { m_iAnimFlags |= 0x40000; }
}

// match: 0x00E37260
void Asura_ServerEntity_PhysicalObject::DoRenderAIControlledDebugInfo()
{
    for (Asura_Hashed_List_It<Asura_ServerEntity_PhysicalObject> xIter(GetList(), true); !xIter.Done(); xIter.Next()) {

        Asura_ServerEntity_PhysicalObject *pxPhyObj = xIter.GetCurrent();
        if (pxPhyObj->IsDestroyed()) {

            continue;
        }

        if (!pxPhyObj->GetBrain()) {

            continue;
        }

        pxPhyObj->RenderDebugInfo();
    }
}
// match: 0x00E373A0
void Asura_ServerEntity_PhysicalObject::RenderDebugInfo()
{
    PARENT::RenderDebugInfo();

    if (GetBrain() && GetBrain()->IsActive()) {

        GetBrain()->DoRenderDebugInfo();
    }
}






// match: 0x00E374C0
void Asura_ServerEntity_PhysicalObject::TakeDamage(float fDamage)
{
    if (IsDamageable()) {

        const float fOldHealth = GetHealth();

        m_fHealth -= fDamage;
        if (m_fHealth <= 0.0f) {

            m_fHealth = 0.0f;
            MakeDead();
        }

        SendOnHealthPercentMessages(fOldHealth, GetHealth());
    }
}
// match: 0x00E376C0
void Asura_ServerEntity_PhysicalObject::SendOnHealthPercentMessages(const float fOldHealth, const float fNewHealth)
{

    const Asura_EventAndMessage *pxNextEvent = GetEvents();
    for (int i = GetNumEvents(); i != 0; pxNextEvent++, i--) {

        if (!pxNextEvent->m_xMessageBlock.GetNumberOfMessagesInBlock()) { continue; }

        const unsigned short usEventID = pxNextEvent->m_usEventID;
        if (usEventID >= ASURA_ENTITY_EVENT_ONHEALTHPERCENT_0 && usEventID <= ASURA_ENTITY_EVENT_ONHEALTHPERCENT_99) {

            float fThreshold = GetMaxHealth() * (usEventID - ASURA_ENTITY_EVENT_ONHEALTHPERCENT_0) * 0.01f;
            if (fOldHealth > fThreshold && fThreshold >= fNewHealth) {

                pxNextEvent->m_xMessageBlock.SendMessages(GetGuid(), 0.0f);
            }
        }
    }
}




// match: 0x00E378A0
void Asura_ServerEntity_PhysicalObject::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();

    if (GetBrain()) {

        GetBrain()->PostLoadInitialise();
    }

    UpdateWaypointLinkBlocks(false);
}
// match: 0x00E37970
void Asura_ServerEntity_PhysicalObject::PreDestructionShutdown()
{
    if (m_pxDynamicObject) {

        Asura_Physics_Object::Destroy(m_pxDynamicObject);
        m_pxDynamicObject = NULL;
    }


    BlockLinks(false);
    delete[] m_pxLinksToBlock;
    m_pxLinksToBlock = NULL;
    m_uNumLinksToBlock = 0;

    ShutdownAndDestroyBrain();



    if (Asura_ServerNode_SpawnPoint::IsGuidInSpawnedList(GetGuid())) {

        if (!Asura_ServerNode_SpawnPoint::DoSpawnedEntityOutOfPlay(GetGuid(), false)) {



            __Asura_OutputToDebugger("Could not remove ourselves (Guid:%u) from a SpawnController/SpawnPoint.\n", GetGuid());
            Asura_ServerNode_SpawnPoint::RemoveFromSpawnedList(this);
        }
        Asura_ServerNode_SpawnController::DoSpawnedEntityOutOfPlay(GetGuid(), false);
    }

    PARENT::PreDestructionShutdown();
}
// match: 0x00E37BE0
void Asura_ServerEntity_PhysicalObject::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    PARENT::InitialiseFromBlueprint(xBlueprint);

    if (GetBrain()) {

        GetBrain()->InitialiseFromBlueprint(xBlueprint);
    }
}






// match: 0x00E37CA0
void Asura_ServerEntity_PhysicalObject::MakeDead()
{
    m_fHealth = 0.0f;


    SetBrainActive(false);


    SendOnDeathMessages();



    if (Asura_ServerNode_SpawnPoint::IsGuidInSpawnedList(GetGuid())) {

        if (!Asura_ServerNode_SpawnPoint::DoSpawnedEntityOutOfPlay(GetGuid(), true)) {



            __Asura_OutputToDebugger("Could not remove ourselves (Guid:%u) from a SpawnController/SpawnPoint.\n", GetGuid());
            Asura_ServerNode_SpawnPoint::RemoveFromSpawnedList(this);
        }
        Asura_ServerNode_SpawnController::DoSpawnedEntityOutOfPlay(GetGuid(), true);
    }
}

// match: 0x00E37DF0
void Asura_ServerEntity_PhysicalObject::PlayDialogue(const unsigned int uDialogueHash, bool bForcePlay)
{
    if (uDialogueHash) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_PLAY_DIALOGUE_EVENT, sizeof(Asura_Message_PlayDialogueEvent), 0, NULL);
        if (pxMessage) {

            Asura_Message_PlayDialogueEvent *const pxData = static_cast<Asura_Message_PlayDialogueEvent *>(pxMessage->GetData());
            pxData->SetDialogueHashID(uDialogueHash);
            pxData->SetForcePlay(bForcePlay);
            Send(pxMessage, 2);
        }
    }
}

// match: 0x00E37F50
void Asura_ServerEntity_PhysicalObject::PlaySoundEvent(const unsigned int uSoundEventHash)
{
    if (uSoundEventHash) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_PLAYSOUNDEVENT, sizeof(Asura_MsgData_PlaySoundEvent), 0, NULL);
        if (pxMessage) {

            Asura_MsgData_PlaySoundEvent *const pxSoundEventMsgData = static_cast<Asura_MsgData_PlaySoundEvent *>(pxMessage->GetData());
            pxSoundEventMsgData->m_uSoundEventHash = uSoundEventHash;
            Send(pxMessage, 2);
        }
    }
}
// match: 0x00E38000
void Asura_ServerEntity_PhysicalObject::ResetCollisionObject()
{
    if (m_pxDynamicObject) {

        if (IsMergedWithEnvironment() || IsMergedWithSkybox()) {

            m_pxDynamicObject->SetIgnore(true);

        } else





        if (HasIgnoreForPhysicsFlag()) {

            m_pxDynamicObject->SetIgnore(true);
        }



        const Asura_Collision_Object *pxCollisionObject = Asura_Dynamic_Extents::GetCollisionObject(m_iBBIndex, GetGuid());
        m_pxDynamicObject->SetCollisionObject(pxCollisionObject);
    }
}





// match: 0x00E381F0
bool Asura_ServerEntity_PhysicalObject::GetMarkerLocationFromHash(const unsigned int uMarkerHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientMat, bool bUseWorldSpace, int iAttachmentID, bool bUseCachedData) const
{
    if (uMarkerHash) {

        const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = Asura_ClientEntity_PhysicalObject::FindEntity(GetGuid());
        if (pxClientPhyObj) {

            if (pxClientPhyObj->GetAnimation()) {

                if (bUseCachedData) {

                    return pxClientPhyObj->GetAnimation()->GetCachedMarkerLocationFromHash(uMarkerHash, pxPosition, pxOrientMat, bUseWorldSpace, iAttachmentID);

                } else {

                    return pxClientPhyObj->GetAnimation()->GetMarkerLocationFromHash(uMarkerHash, pxPosition, pxOrientMat, bUseWorldSpace, iAttachmentID);
                }

            } else {

                const unsigned int uSkinHash = pxClientPhyObj->GetSkinInstance().GetSkinHashID();
                const Asura_Hierarchy_Skin *const pxSkin = Asura_Animation_System::GetSkinByHash(uSkinHash);

                if (pxSkin && pxSkin->GetMarkerPositionInRestPose(uMarkerHash, pxPosition, pxOrientMat)) {

                    if (bUseWorldSpace) {


                        if (pxPosition) {

                            *pxPosition = *pxPosition * GetOrientation();
                            *pxPosition += GetPosition();
                        }
                        if (pxOrientMat) {

                            *pxOrientMat = GetOrientation() * *pxOrientMat;
                        }
                    }
                    return true;
                }
            }
        }
    }

    return false;
}
// match: 0x00E38460
void Asura_ServerEntity_PhysicalObject::SetPhysicalObjectFlags(unsigned int uFlags)
{
    unsigned int uChangedFlags = m_uPhysicalObjectFlags ^ uFlags;
    m_uPhysicalObjectFlags = uFlags;









    if (uChangedFlags & 0x4) {

        if (m_pxDynamicObject) {

            if (HasIgnoreForPhysicsFlag()) {


                m_pxDynamicObject->SetIgnore(true);
                m_bPhysicsObjectIgnoredByDeactivate = false;

            } else


            if (!IsMergedWithEnvironment()) {

                if (!IsEntityActive()) {






                    m_bPhysicsObjectIgnoredByDeactivate = true;

                } else {




                    m_pxDynamicObject->SetIgnore(false);
                }
            }
        }
    }

    if (uChangedFlags & 0x80) {


        ForceUpdateMessage();
        MakeClientUpdateMessage();
    }
}



// match: 0x00E385D0
void Asura_ServerEntity_PhysicalObject::SetHealth(float fHealth)
{
    ASURA_ASSERTF(fHealth>=0.0f, "Invalid health. Guid %u", GetGuid());
    m_fHealth = fHealth;
}
// match: 0x00E386D0
void Asura_ServerEntity_PhysicalObject::SetIgnoreForPhysicsFlag(bool bSet)
{
    if (bSet) {

        SetPhysicalObjectFlags(m_uPhysicalObjectFlags | 0x4);

    } else {

        SetPhysicalObjectFlags(m_uPhysicalObjectFlags & ~0x4);
    }
}
// match: 0x00E38750
void Asura_ServerEntity_PhysicalObject::SetBlockNavDataGenerationFlag(bool bBlock)
{
    if (bBlock) {

        SetPhysicalObjectFlags(m_uPhysicalObjectFlags | 0x2000);

    } else {

        SetPhysicalObjectFlags(m_uPhysicalObjectFlags & ~0x2000);
    }
}
// match: 0x00E387E0
void Asura_ServerEntity_PhysicalObject::SetAttachedWithPhysicsFlag(bool bAttachWithPhysics)
{
    if (bAttachWithPhysics) {

        SetPhysicalObjectFlags(m_uPhysicalObjectFlags | 0x4000);

    } else {

        SetPhysicalObjectFlags(m_uPhysicalObjectFlags & ~0x4000);
    }
}
// match: 0x00E38870
void Asura_ServerEntity_PhysicalObject::SetBlockWaypointLinksFlag(bool bBlock)
{
    if (bBlock) {

        SetPhysicalObjectFlags(m_uPhysicalObjectFlags | 0x200);

    } else {

        SetPhysicalObjectFlags(m_uPhysicalObjectFlags & ~0x200);
    }
}
// match: 0x00E38900
void Asura_ServerEntity_PhysicalObject::InitialiseWaypointLinkBlockCalculations()
{
    if (!WaypointLinkBlockCalculationsInitialised()) {

        static const unsigned int uINITIAL_ARRAY_SIZE = 512;

        s_uWaypointArrayCapacity = uINITIAL_ARRAY_SIZE;
        s_pusWaypoints = new unsigned short[s_uWaypointArrayCapacity];
        s_uNumWaypoints = 0;

        s_uLinkArrayCapacity = uINITIAL_ARRAY_SIZE;
        s_pxLinksToBlock = new Asura_AI_NavConnection_Index[s_uLinkArrayCapacity];
        s_uNumLinksToBlock = 0;
    }
}
// match: 0x00E38A70
void Asura_ServerEntity_PhysicalObject::ShutdownWaypointLinkBlockCalculations()
{
    if (WaypointLinkBlockCalculationsInitialised()) {

        delete[] s_pusWaypoints;
        s_pusWaypoints = NULL;
        s_uWaypointArrayCapacity = 0;
        s_uNumWaypoints = 0;

        delete[] s_pxLinksToBlock;
        s_pxLinksToBlock = NULL;
        s_uLinkArrayCapacity = 0;
        s_uNumLinksToBlock = 0;
    }
}
// match: 0x00E38B50
void Asura_ServerEntity_PhysicalObject::CalculateWaypointLinkBlocksForAllPhysicalObjects()
{
    InitialiseWaypointLinkBlockCalculations();

    for (Asura_Hashed_List_It<Asura_ServerEntity_PhysicalObject> xIter(GetList(), true);
         !xIter.Done();
         xIter.Next()) {

        xIter.GetCurrent()->CalculateWaypointLinkBlocks();
    }

    ShutdownWaypointLinkBlockCalculations();
}
// match: 0x00E38C50
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_ServerEntity_PhysicalObject::CalculateWaypointLinkBlocks() {
    if (!WaypointLinkBlockCalculationsInitialised()) {


        ASURA_ASSERTF(false, "Asura_ServerEntity_PhysicalObject::CalculateWaypointLinkBlocks - calculations not initialised yet. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
        return false;
    }

    if (!m_pxDynamicObject) {


        ASURA_ASSERTF(false, "Asura_ServerEntity_PhysicalObject::CalculateWaypointLinkBlocks - no physics object. This may leave links unblocked. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
        return false;
    }


    const unsigned int uOldCount = m_uNumLinksToBlock;
    const Asura_AI_NavConnection_Index *const pxOldList = m_pxLinksToBlock;

    BlockLinks(false);
    m_uNumLinksToBlock = 0;
    m_pxLinksToBlock = NULL;

    if (!HasBlockWaypointLinksFlag()) {

        delete[] pxOldList;
        return uOldCount > 0;
    }


    s_uNumWaypoints = 0;
    s_uNumLinksToBlock = 0;

    Asura_Bounding_Box xEnlargedBB = m_pxDynamicObject->GetBoundingBox();
    xEnlargedBB.Grow(Asura_AI_Navigation_System::GetMaxWaypointRadius() * 1.5f);
    Asura_AI_Navigation_System::SearchWaypoints(xEnlargedBB, AddWaypointToTest);
    TestForBlockedLinks(m_pxDynamicObject);


    if (s_uNumLinksToBlock) {

        m_uNumLinksToBlock = s_uNumLinksToBlock;
        m_pxLinksToBlock = new Asura_AI_NavConnection_Index[m_uNumLinksToBlock];
        Asura_Mem::Copy(m_pxLinksToBlock, s_pxLinksToBlock, m_uNumLinksToBlock * sizeof(Asura_AI_NavConnection_Index));
    }

    if (uOldCount != m_uNumLinksToBlock) {

        delete[] pxOldList;
        return true;

    } else {

        bool bDifferent = false;
        for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

            if (pxOldList[u] != m_pxLinksToBlock[u]) {

                bDifferent = true;
                break;
            }
        }
        delete[] pxOldList;
        return bDifferent;
    }
}
// match: 0x00E392B0
void Asura_ServerEntity_PhysicalObject::TestForBlockedLinks(Asura_Physics_Object *pxPhysicsObject)
{
    s_uNumLinksToBlock = 0;

    for (unsigned int uWP = 0; uWP < s_uNumWaypoints; uWP++) {

        const unsigned short usWPIndex = s_pusWaypoints[uWP];
        const Asura_AI_NavVertex *pxWP = Asura_AI_Navigation_System::GetWaypoint(usWPIndex);
        for (unsigned int uLink = 0; uLink < pxWP->GetNumLinks(); uLink++) {

            const unsigned int uTargetWPIndex = pxWP->GetLink(uLink).GetIndex();
            const Asura_AI_NavVertex *pxTargetWP = Asura_AI_Navigation_System::GetWaypoint(uTargetWPIndex);

            for (float fOffset = 0.0f; fOffset < 0.51f; fOffset += 0.5f) {

                Asura_Vector_3 xAlpha = pxWP->m_xPosition + pxWP->GetNormal() * fOffset;
                xAlpha -= pxPhysicsObject->GetPosition();
                xAlpha = pxPhysicsObject->GetOrientation().ApplyTranspose(xAlpha);

                Asura_Vector_3 xBeta = pxTargetWP->m_xPosition - pxWP->m_xPosition;
                const float fMaxDist = xBeta.Magnitude();
                if (fMaxDist <= 0.0001f) { continue; }
                xBeta *= 1.0f / fMaxDist;
                xBeta = pxPhysicsObject->GetOrientation().ApplyTranspose(xBeta);
                float fCollisionDist;

                if (Asura_Maths::RayIntersectsBoundingBox(xAlpha, xBeta, pxPhysicsObject->GetCollisionObject()->GetBoundingBox(), &fCollisionDist, NULL, NULL, NULL)) {

                if (fMaxDist >= fCollisionDist) {

                    if (!AddLinkToBlock(usWPIndex, uLink)) { return; }



                    bool bBlockLinkComingOtherWay = true;
                    for (unsigned short uWP2 = 0; uWP2 < s_uNumWaypoints && bBlockLinkComingOtherWay; uWP2++) {

                        if (uTargetWPIndex == s_pusWaypoints[uWP2]) {

                            bBlockLinkComingOtherWay = false;
                        }
                    }

                    if (bBlockLinkComingOtherWay) {


                        for (unsigned int uTargetLinkIndex = 0; uTargetLinkIndex < pxTargetWP->GetNumLinks(); uTargetLinkIndex++) {

                            if (pxTargetWP->GetLink(uTargetLinkIndex).GetIndex() == usWPIndex) {

                                if (!AddLinkToBlock(uTargetWPIndex, uTargetLinkIndex)) { return; }
                                break;
                            }
                        }
                    }


                    break;
                } }

            }
        }
    }
}
// match: 0x00E39720
void Asura_ServerEntity_PhysicalObject::AddWaypointToTest(const unsigned int uWaypointIndex)
{
    if (s_uNumWaypoints == s_uWaypointArrayCapacity) {

        static const unsigned int uARRAY_SIZE_INCREMENT = 256;


        unsigned short *pusNewArray = new unsigned short[s_uWaypointArrayCapacity + uARRAY_SIZE_INCREMENT];
        if (!pusNewArray) {

            ASURA_ASSERT(false, "Asura_ServerEntity_PhysicalObject::AddWaypointToTest - cannot allocate any more memory");
            return;
        }

        Asura_Mem::Copy(pusNewArray, s_pusWaypoints, s_uWaypointArrayCapacity * sizeof(unsigned short));
        s_uWaypointArrayCapacity += uARRAY_SIZE_INCREMENT;

        delete[] s_pusWaypoints;
        s_pusWaypoints = pusNewArray;
    }

    s_pusWaypoints[s_uNumWaypoints++] = static_cast<unsigned short>(uWaypointIndex);

}
// match: 0x00E398C0
bool Asura_ServerEntity_PhysicalObject::AddLinkToBlock(const unsigned int uWPID, const unsigned int uLinkIndex)
{
    if (s_uNumLinksToBlock == s_uLinkArrayCapacity) {

        static const unsigned int uARRAY_SIZE_INCREMENT = 256;


        Asura_AI_NavConnection_Index *pusNewArray = new Asura_AI_NavConnection_Index[s_uLinkArrayCapacity + uARRAY_SIZE_INCREMENT];
        if (!pusNewArray) {

            ASURA_ASSERT(false, "Asura_ServerEntity_PhysicalObject::AddLinkToBlock - cannot allocate any more memory");
            return false;
        }

        Asura_Mem::Copy(pusNewArray, s_pxLinksToBlock, s_uLinkArrayCapacity * sizeof(Asura_AI_NavConnection_Index));
        s_uLinkArrayCapacity += uARRAY_SIZE_INCREMENT;

        delete[] s_pxLinksToBlock;
        s_pxLinksToBlock = pusNewArray;
    }

    s_pxLinksToBlock[s_uNumLinksToBlock].m_usWaypointIndex = static_cast<unsigned short>(uWPID);
    s_pxLinksToBlock[s_uNumLinksToBlock].m_usConnectionIndex = static_cast<unsigned short>(uLinkIndex);
    s_uNumLinksToBlock++;
    return true;
}
// match: 0x00E39A80
void Asura_ServerEntity_PhysicalObject::UpdateWaypointLinkBlocks(const bool bForceRemoval)
{
    bool bShouldBlockLinks = true;



    if (bForceRemoval || !HasBlockWaypointLinksFlag() || HasIgnoreForPhysicsFlag() || IsPhysicsObjectIgnored()) {

        bShouldBlockLinks = false;
    }

    BlockLinks(bShouldBlockLinks);
}
// match: 0x00E39BB0
void Asura_ServerEntity_PhysicalObject::BlockLinks(const bool bBlock)
{
    if (!!m_bBlockedLinks == bBlock) {

        return;
    }

    for (unsigned int u = 0; u < m_uNumLinksToBlock; u++) {

        Asura_AI_Navigation_System::MarkConnectionAsBlocked(m_pxLinksToBlock[u], bBlock);
    }

    m_bBlockedLinks = bBlock;
}
// match: 0x00E39C80
bool Asura_ServerEntity_PhysicalObject::DiscardWaypointLinkBlockInformation()
{
    const bool bHadLinks = m_uNumLinksToBlock != 0;

    delete[] m_pxLinksToBlock;
    m_pxLinksToBlock = NULL;
    m_uNumLinksToBlock = 0;
    m_bBlockedLinks = false;

    return bHadLinks;
}
// match: 0x00E39D30
void Asura_ServerEntity_PhysicalObject::ChangeAnim(const Asura_Message_PhysicalObject_ChangeAnimation *pxData)
{
    ASURA_ASSERT(pxData, "Missing data in change anim request!\n");
    if (!pxData) { return; }

    ASURA_ASSERTF(m_auSkinID[0] != ASURA_HASH_ID_UNSET, "can't change anim without a skin. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());

    m_uAnimID = pxData->GetAnimID();
    m_iAnimFlags = pxData->GetFlags();
    m_fAnimTimer = 0.0f;
    if (pxData->ShouldUseEndTime()) {

        m_fAnimEndTime = pxData->GetEndTime();

    } else

    if (m_iAnimFlags & 0x20000) {

        m_fAnimEndTime = 0.0f;

    } else {

        m_fAnimEndTime = 1.0f;
    }



    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CHANGE_ANIMATION, sizeof(Asura_Message_PhysicalObject_ChangeAnimation), 0, NULL);
    if (pxMessage) {


        Asura_Message_PhysicalObject_ChangeAnimation *pxChangeAnimData = static_cast<Asura_Message_PhysicalObject_ChangeAnimation *>(pxMessage->GetData());
        *pxChangeAnimData = *pxData;






        Send(pxMessage, 2);
    }
}


// match: 0x00E39F80
void Asura_ServerEntity_PhysicalObject::CreateAttachment(const unsigned int uBlueprintID, const unsigned int uMarkerID) const
{

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ATTACHMENT_CREATE, sizeof(Asura_Msg_Attachment_Create), 0, NULL);

    if (!pxMessage) {

        ASURA_ASSERT(pxMessage, "Failed to create attachment create message.");
        return;
    }


    Asura_Msg_Attachment_Create *pxMsgData = static_cast<Asura_Msg_Attachment_Create *>(pxMessage->GetData());

    pxMsgData->Initialise(NULL);
    pxMsgData->SetBlueprintID(uBlueprintID);
    pxMsgData->SetMarkerID(uMarkerID);

    Send(pxMessage, 2);
}
// match: 0x00E3A140
void Asura_ServerEntity_PhysicalObject::DestroyAttachment(const unsigned int uAttachmentID) const
{
    SendBaseAttachmentMessage(uAttachmentID, ASURA_MSG_ATTACHMENT_DESTROY);
}
// match: 0x00E3A1A0
void Asura_ServerEntity_PhysicalObject::DetachAttachment(const unsigned int uAttachmentID) const
{
    SendBaseAttachmentMessage(uAttachmentID, ASURA_MSG_ATTACHMENT_DETACH);
}
// match: 0x00E3A200
void Asura_ServerEntity_PhysicalObject::HideAttachment(const unsigned int uAttachmentID) const
{
    SendBaseAttachmentMessage(uAttachmentID, ASURA_MSG_ATTACHMENT_HIDE);
}
// match: 0x00E3A260
void Asura_ServerEntity_PhysicalObject::UnhideAttachment(const unsigned int uAttachmentID) const
{
    SendBaseAttachmentMessage(uAttachmentID, ASURA_MSG_ATTACHMENT_UNHIDE);
}

// match: 0x00E3A2C0
void Asura_ServerEntity_PhysicalObject::ChangeAttachmentState(unsigned int uAttachmentID, unsigned int uStateID) const
{


    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE, sizeof(Asura_Msg_Attachment_Container_ChangeState), 0, NULL);

    if (!pxMessage) {

        ASURA_ASSERT(pxMessage, "Failed to create attachment state change message.");
        return;
    }


    Asura_Msg_Attachment_Container_ChangeState *pxMsgData = static_cast<Asura_Msg_Attachment_Container_ChangeState *>(pxMessage->GetData());

    pxMsgData->Initialise(NULL);
    pxMsgData->SetStateID(uStateID);
    pxMsgData->SetAttachID(uAttachmentID);

    Send(pxMessage, 2);
}

// match: 0x00E3A490
void Asura_ServerEntity_PhysicalObject::SendBaseAttachmentMessage(const unsigned int uAttachmentID, const unsigned short uMessageID) const
{



    Asura_Message *pxMessage = Asura_Network::CreateMessage(uMessageID, sizeof(Asura_Msg_Attachment), 0, NULL);

    if (!pxMessage) {


        ASURA_ASSERTF(pxMessage, "Failed to create an attachment message of type '%s'.", Asura_Network::GetMsgIDDesc(uMessageID));
        return;
    }


    Asura_Msg_Attachment *pxMsgData = static_cast<Asura_Msg_Attachment *>(pxMessage->GetData());

    pxMsgData->Initialise(NULL);
    pxMsgData->SetAttachID(uAttachmentID);

    Send(pxMessage, 2);
}
// match: 0x00E3A5D0
void Asura_ServerEntity_PhysicalObject::SendOnDestructionMessages()
{
    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDESTRUCTION);
}
// match: 0x00E3A640
void Asura_ServerEntity_PhysicalObject::SendOnDeathMessages()
{
    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDEATH);
}
// match: 0x00E3A6B0
void Asura_ServerEntity_PhysicalObject::OnStatusInitialsed(Asura_Entity::Status xNewStatus)
{
    const bool bBecomingActive = xNewStatus.GetState() == Asura_Entity::Status::ACTIVE;

    if (bBecomingActive) {


        PARENT::OnStatusInitialsed(xNewStatus);

        if (m_bPhysicsObjectIgnoredByDeactivate) {

            m_bPhysicsObjectIgnoredByDeactivate = false;
            SetPhysicsObjectIgnore(false);
            UpdateWaypointLinkBlocks(false);
        }

        if (GetBrain() && CanActivateBrain()) {

            SetBrainActive(true);
        }

    } else {


        if (GetBrain()) {

            const bool bBecomingFrozen = xNewStatus.GetState() == Asura_Entity::Status::ACTIVE_BUT_FROZEN;

            if (bBecomingFrozen) {

                SetBrainPaused(true);

            } else {

                SetBrainActive(false);
            }
        }

        if (!IsPhysicsObjectIgnored() && !HasIgnoreForPhysicsFlag()) {

            m_bPhysicsObjectIgnoredByDeactivate = true;
            SetPhysicsObjectIgnore(true);
            UpdateWaypointLinkBlocks(false);
        }

        PARENT::OnStatusInitialsed(xNewStatus);
    }
}

// match: 0x00E3A950
void Asura_ServerEntity_PhysicalObject::OnStatusChanged(Asura_Entity::Status xOldStatus, Asura_Entity::Status xNewStatus)
{
    const bool bBecomingFrozen = xOldStatus.GetState() == Asura_Entity::Status::ACTIVE && xNewStatus.GetState() == Asura_Entity::Status::ACTIVE_BUT_FROZEN;
    const bool bBecomingUnfrozen = xOldStatus.GetState() == Asura_Entity::Status::ACTIVE_BUT_FROZEN && xNewStatus.GetState() == Asura_Entity::Status::ACTIVE;

    if (bBecomingFrozen) {


        if (GetBrain()) {

            SetBrainPaused(true);
        }

        if (!IsPhysicsObjectIgnored() && !HasIgnoreForPhysicsFlag()) {

            m_bPhysicsObjectIgnoredByDeactivate = true;
            SetPhysicsObjectIgnore(true);
            UpdateWaypointLinkBlocks(false);
        }

        PARENT::OnStatusChanged(xOldStatus, xNewStatus);
    }
    else if (bBecomingUnfrozen) {


        PARENT::OnStatusChanged(xOldStatus, xNewStatus);

        if (m_bPhysicsObjectIgnoredByDeactivate) {

            m_bPhysicsObjectIgnoredByDeactivate = false;
            SetPhysicsObjectIgnore(false);
            UpdateWaypointLinkBlocks(false);
        }

        if (GetBrain() && CanActivateBrain()) {



            if (!GetBrain()->IsActive()) {

                SetBrainActive(true);
            }

            SetBrainPaused(false);
        }

    } else {

        const bool bBecomingActive = xOldStatus.GetState() != Asura_Entity::Status::ACTIVE && xNewStatus.GetState() == Asura_Entity::Status::ACTIVE;
        const bool bBecomingInactive = xOldStatus.GetState() == Asura_Entity::Status::ACTIVE && xNewStatus.GetState() != Asura_Entity::Status::ACTIVE;

        if (bBecomingActive) {


            PARENT::OnStatusChanged(xOldStatus, xNewStatus);

            if (m_bPhysicsObjectIgnoredByDeactivate) {

                m_bPhysicsObjectIgnoredByDeactivate = false;
                SetPhysicsObjectIgnore(false);
                UpdateWaypointLinkBlocks(false);
            }

            if (GetBrain() && CanActivateBrain()) {

                SetBrainActive(true);
            }
        } else
        if (bBecomingInactive) {


            if (GetBrain()) {

                SetBrainActive(false);
            }

            if (!IsPhysicsObjectIgnored() && !HasIgnoreForPhysicsFlag()) {

                m_bPhysicsObjectIgnoredByDeactivate = true;
                SetPhysicsObjectIgnore(true);
                UpdateWaypointLinkBlocks(false);
            }

            PARENT::OnStatusChanged(xOldStatus, xNewStatus);
        }
    }
}
// match: 0x00E3AE70
Axon_Brain *Asura_ServerEntity_PhysicalObject::CreateBrain()
{
    SetBrainInterface(new Asura_PhysicalObject_BrainInterface(*this));
    if (GetBrainInterface()) {

        return new Axon_Brain(*GetBrainInterface());
    }
    return NULL;
}
// match: 0x00E3B040
void Asura_ServerEntity_PhysicalObject::DestroyBrain(Axon_Brain *pxBrain)
{
    delete pxBrain;
}
// match: 0x00E3B0F0
void Asura_ServerEntity_PhysicalObject::CreateAndInitialiseBrain()
{
    ASURA_ASSERTF(!GetBrain(), "Asura_ServerEntity_PhysicalObject::CreateAndInitialiseBrain - we already have a brain. Guid %u", GetGuid());
    if (GetBrain()) {

        m_bHasBrain = true;

    } else {

        m_pxBrain = CreateBrain();
        if (GetBrain()) {

            m_bHasBrain = true;
            GetBrain()->Initialise();

        } else {

            m_bHasBrain = false;
        } }
}
// match: 0x00E3B280
void Asura_ServerEntity_PhysicalObject::ShutdownAndDestroyBrain()
{
    if (GetBrain()) {

        GetBrain()->Shutdown();
        DestroyBrain(GetBrain());
        m_pxBrain = NULL;
    }
    if (GetBrainInterface()) {

        delete GetBrainInterface();
        SetBrainInterface(NULL);
    }
    m_bHasBrain = false;
}
// match: 0x00E3B3D0
void Asura_ServerEntity_PhysicalObject::SetBrainActive(const bool bActive)
{
    if (GetBrain()) {


        Asura_Message xTempMessage;
        Asura_Mem::Set(&xTempMessage, 0, sizeof(Asura_Message));
        xTempMessage.SetToGuid(GetGuid());
        xTempMessage.SetFromGuid(GetGuid());
        xTempMessage.SetMsgID(static_cast<unsigned short>(bActive ? ASURA_MSG_ACTIVATE : ASURA_MSG_DEACTIVATE));
        GetBrain()->DoHandleMessage(&xTempMessage);
    }
}
// match: 0x00E3B5A0
void Asura_ServerEntity_PhysicalObject::SetBrainPaused(const bool bPaused)
{
    if (GetBrain()) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_SET_PAUSED, sizeof(Axon_Msg_Set_Paused), 0, NULL);
        if (pxMessage) {

            Axon_Msg_Set_Paused *pxData = static_cast<Axon_Msg_Set_Paused *>(pxMessage->GetData());
            pxData->m_bPause = bPaused;
            GetBrain()->DoHandleMessage(pxMessage);
            Asura_Network::DestroyMessage(pxMessage);
        }
    }
}
// match: 0x00E3B660
void Asura_ServerEntity_PhysicalObject::SetBBIndex(int iIndex)
{
    m_iBBIndex = iIndex;
    ResetCollisionObject();
}



// match: 0x00E3B6C0
void Asura_ServerEntity_PhysicalObject::ResetAllCollisionObjects()
{
    for (Asura_Hashed_List_It<Asura_ServerEntity_PhysicalObject> xIter(GetList(), true); !xIter.Done(); xIter.Next()) {

        xIter.GetCurrent()->ResetCollisionObject();
    }
}
// match: 0x00E3B790
bool Asura_ServerEntity_PhysicalObject::LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData) const
{
    if (pxInputData->m_uEntityToIgnore == GetGuid()) { return false; }
    if (IsMergedWithEnvironment()) { return false; }
    if (IsMergedWithInstances()) { return false; }
    if (IsIgnoreForLOS()) { return false; }

    if (!m_pxDynamicObject) { return false; }
    const Asura_Collision_Object *pxCO = m_pxDynamicObject->GetCollisionObject();
    if (!pxCO) { return false; }

    if (!pxCO->LOSTest(GetPosition(), GetOrientation(), pxInputData, pxOutputData)) { return false; }

    pxOutputData->m_uHitEntity = GetGuid();
    return true;
}











// match: 0x00E3B9C0
bool Asura_Message_PhysicalObject_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");

        unsigned char ucNumFields = GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Asura_Message_PhysicalObject_ClientUpdate));
        RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }
    return false;
}
// match: 0x00E3BB60
void Asura_Message_PhysicalObject_ClientUpdate::SetHealthFieldAccuracy(unsigned int uBits, float fMin, float fMax, float fChangeThreshold)
{
    s_uHealthBits = uBits;
    s_fHealthMin = fMin;
    s_fHealthMax = fMax;
    s_fHealthChangeThreshold = fChangeThreshold;
}
// match: 0x00E3BBD0
void Asura_Message_PhysicalObject_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Asura_Message_PhysicalObject_ClientUpdate xDummy;
    pxNetMsg->RegisterField("m_xOrientation", Asura_FieldType_CompressedQuat, reinterpret_cast<unsigned int>(&xDummy.m_xOrientation) - reinterpret_cast<unsigned int>(&xDummy), 128u, 1, Asura_Threshold_Magnitude, dbg_fPhysicalObjectOrientationChangeThreshold); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_xPosition", Asura_FieldType_CompressedPosition, reinterpret_cast<unsigned int>(&xDummy.m_xPosition) - reinterpret_cast<unsigned int>(&xDummy), 96u, 1, Asura_Threshold_Magnitude, dbg_fPhysicalObjectPositionChangeThreshold); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance


    pxNetMsg->RegisterFloatFieldBits("m_fHealth", Asura_FieldType_CompressedFloat, reinterpret_cast<unsigned int>(&xDummy.m_fHealth) - reinterpret_cast<unsigned int>(&xDummy), 32u, s_uHealthBits, s_fHealthMin, s_fHealthMax, 1, Asura_Threshold_Magnitude, s_fHealthChangeThreshold); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance

    pxNetMsg->RegisterField("m_auSkinID", Asura_FieldType_uint, reinterpret_cast<unsigned int>(&xDummy.m_auSkinID) - reinterpret_cast<unsigned int>(&xDummy), 32u, 3, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_uAnimID", Asura_FieldType_uint, reinterpret_cast<unsigned int>(&xDummy.m_uAnimID) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_iAnimFlags", Asura_FieldType_int, reinterpret_cast<unsigned int>(&xDummy.m_iAnimFlags) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance


    pxNetMsg->RegisterField("m_fAnimTimer", Asura_FieldType_float, reinterpret_cast<unsigned int>(&xDummy.m_fAnimTimer) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_ConstantValue, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_fAnimEndTime", Asura_FieldType_float, reinterpret_cast<unsigned int>(&xDummy.m_fAnimEndTime) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance

    pxNetMsg->RegisterField("m_uPhysicalObjectFlags", Asura_FieldType_uint, reinterpret_cast<unsigned int>(&xDummy.m_uPhysicalObjectFlags) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_uParentGuid", Asura_FieldType_Guid, reinterpret_cast<unsigned int>(&xDummy.m_uParentGuid) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_uParentMarkerHashID", Asura_FieldType_uint, reinterpret_cast<unsigned int>(&xDummy.m_uParentMarkerHashID) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_uBlueprintHashID", Asura_FieldType_uint, reinterpret_cast<unsigned int>(&xDummy.m_uBlueprintHashID) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_sTextureAnimSpeed", Asura_FieldType_short, reinterpret_cast<unsigned int>(&xDummy.m_sTextureAnimSpeed) - reinterpret_cast<unsigned int>(&xDummy), 16u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_ucTextureAnimSequence", Asura_FieldType_uchar, reinterpret_cast<unsigned int>(&xDummy.m_ucTextureAnimSequence) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance

}




// match: 0x00E3BF60
void Asura_ServerEntity_PhysicalObject::HideForCutscene(bool bHide)
{

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_HIDEFORCUTSCENE, sizeof(unsigned char), 0, NULL);
    unsigned char *pucHide = static_cast<unsigned char *>(pxMessage->GetData());
    *pucHide = bHide ? 1 : 0;
    pxMessage->To = 2;
    pxMessage->From = GetGuid();
    Asura_Network::Send(pxMessage, true, true);


    HandleHideForCutscene(bHide);
}













































































































// match: 0x00E3C050
bool Asura_ServerEntity_PhysicalObject::LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const bool bWithPhysics)
{

    if (m_uParentGuid == ASURA_GUID_UNREGISTERED) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(static_cast<unsigned short>(bWithPhysics ? ASURA_MSG_LINK_TO_PARENT_WITH_PHYSICS : ASURA_MSG_LINK_TO_PARENT), sizeof(Asura_Message_PhysicalObject_LinkToParent), 0, NULL);

        if (!pxMessage) {

            return false;

        } else {

            Asura_Message_PhysicalObject_LinkToParent *pxData = static_cast<Asura_Message_PhysicalObject_LinkToParent *>(pxMessage->GetData());

            if (!pxData) {

                return false;

            } else {


                m_uParentGuid = uParentGuid;
                m_uParentMarkerHashID = uMarkerHash;
                SetAttachedWithPhysicsFlag(bWithPhysics);


                ASURA_ASSERTF(m_pxDynamicObject || !bWithPhysics, "Trying to attach with physics, but we don't have a physics object. Guid %u. NewParentGuid %u", GetGuid(), uParentGuid);
                if (m_pxDynamicObject) {

                    if (bWithPhysics) {



                        m_ePhysicsTypeBeforeAttach = m_pxDynamicObject->GetType();
                        m_pxDynamicObject->ChangeType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
                        const Asura_ServerEntity_PhysicalObject *pxParent = FindEntity(uParentGuid);
                        if (pxParent) {

                            m_pxDynamicObject->SetHandleToIgnore(pxParent->GetPhysicsObjectHandle());
                        }

                    } else {

                        m_pxDynamicObject->SetIgnore(true);
                    }
                }


                pxData->SetParentGuid(uParentGuid);
                pxData->SetMarkerHash(uMarkerHash);

                pxMessage->UseGuaranteedDelivery();
                Send(pxMessage, 2);
                return true;
            }
        }

    } else {

        ASURA_ASSERTF(false, "Already have a parent - cannot link to another one. Guid %u, OldParentGuid %u, NewParentGuid %u", GetGuid(), GetParentGuid(), uParentGuid);
        return false;
    }
}














// match: 0x00E3C400
bool Asura_ServerEntity_PhysicalObject::LinkToParent(const unsigned int uParentGuid, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, const unsigned int uBoneID, const unsigned int uUniqueID)
{




    ASURA_ASSERTF(!Asura_Network::IsExternalNetworkActive(), "this version of LinkToParent may break in networked games. Guid %u, NewParentGuid %u", GetGuid(), uParentGuid);

    const bool bUniqueIDSet = uUniqueID != 0xFFFFFFFF;


    if (m_uParentGuid == ASURA_GUID_UNREGISTERED) {

        Asura_Message *pxMessage = NULL;
        if (bUniqueIDSet) {

            pxMessage = Asura_Network::CreateMessage(ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE_EXTENDED, sizeof(Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended), 0, NULL);

        } else {

            pxMessage = Asura_Network::CreateMessage(ASURA_MSG_LINK_TO_PARENT_BONE_RELATIVE, sizeof(Asura_Message_PhysicalObject_LinkToParentBoneRelative), 0, NULL);
        }

        if (!pxMessage) {

            return false;

        } else {

            Asura_Message_PhysicalObject_LinkToParentBoneRelative *pxData = static_cast<Asura_Message_PhysicalObject_LinkToParentBoneRelative *>(pxMessage->GetData());

            if (!pxData) {

                return false;

            } else {


                m_uParentGuid = uParentGuid;
                if (m_pxDynamicObject) {

                    m_pxDynamicObject->SetIgnore(true);
                }


                pxData->SetParentGuid(uParentGuid);
                pxData->SetBoneID(uBoneID);
                pxData->SetPosition(xBoneRelativePos);
                pxData->SetOrientation(xBoneRelativeOri);

                if (bUniqueIDSet) {


                    Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended *pxDataExtended = static_cast<Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended *>(pxMessage->GetData());
                    pxDataExtended->SetUniqueID(uUniqueID);
                }

                pxMessage->UseGuaranteedDelivery();
                Send(pxMessage, 2);
                return true;
            }
        }

    } else {

        ASURA_ASSERTF(false, "Already have a parent - cannot link to another one. Guid %u, OldParentGuid %u, NewParentGuid %u", GetGuid(), GetParentGuid(), uParentGuid);
        return false;
    }
}













// match: 0x00E3C8B0
bool Asura_ServerEntity_PhysicalObject::LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const unsigned int uBoneID, const Asura_Vector_3 &xPosition)
{




    ASURA_ASSERTF(!Asura_Network::IsExternalNetworkActive(), "this version of LinkToParent may break in networked games. Guid %u, NewParentGuid %u", GetGuid(), uParentGuid);


    if (m_uParentGuid == ASURA_GUID_UNREGISTERED) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_LINK_TO_PARENT_STICKY, sizeof(Asura_Message_PhysicalObject_LinkToParentSticky), 0, NULL);

        if (!pxMessage) {

            return false;

        } else {

            Asura_Message_PhysicalObject_LinkToParentSticky *pxData = static_cast<Asura_Message_PhysicalObject_LinkToParentSticky *>(pxMessage->GetData());

            if (!pxData) {

                return false;

            } else {


                m_uParentGuid = uParentGuid;
                if (m_pxDynamicObject) {

                    m_pxDynamicObject->SetIgnore(true);
                }


                pxData->SetParentGuid(uParentGuid);
                pxData->SetMarkerHash(uMarkerHash);
                pxData->SetBoneID(uBoneID);
                pxData->SetPosition(xPosition);

                pxMessage->UseGuaranteedDelivery();
                Send(pxMessage, 2);
                return true;
            }
        }

    } else {

        ASURA_ASSERTF(false, "Already have a parent - cannot link to another one. Guid %u, OldParentGuid %u, NewParentGuid %u", GetGuid(), GetParentGuid(), uParentGuid);
        return false;
    }
}










// match: 0x00E3CC90
bool Asura_ServerEntity_PhysicalObject::UnlinkFromParent()
{

    if (m_uParentGuid == ASURA_GUID_UNREGISTERED) {

        ASURA_ASSERTF(false, "We don't have a parent - nothing to unlink from. Guid %u", GetGuid());
        return false;

    } else {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_UNLINK_FROM_PARENT, 0, 0, NULL);

        if (!pxMessage) {

            return false;

        } else {

            const Asura_ClientEntity_PhysicalObject *pxClient = Asura_ClientEntity_PhysicalObject::FindEntity(GetGuid());


            if (pxClient) {

                const Asura_Skin_Instance &xShapeInstance = pxClient->GetSkinInstance();
                const Asura_Animation *pxAnimation = xShapeInstance.GetAnimation();
                if (pxAnimation) {

                    const Asura_Vector_3 &xPosition = pxAnimation->GetPosition();
                    Asura_Matrix_3x3 xOrientation;

                    pxAnimation->GetOrientQuat().ToMatrix(xOrientation);
                    SetPosition(xPosition);
                    SetOrientation(xOrientation);
                }
            }


            m_uParentGuid = ASURA_GUID_UNREGISTERED;
            m_uParentMarkerHashID = 0;
            if (m_pxDynamicObject) {

                if (HasAttachedWithPhysicsFlag()) {


                    m_pxDynamicObject->ChangeType(m_ePhysicsTypeBeforeAttach);
                    m_pxDynamicObject->SetHandleToIgnore(-1);

                } else {

                    m_pxDynamicObject->SetIgnore(false);
                }
            }
            SetAttachedWithPhysicsFlag(false);


            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2);
            return true;
        }
    }
}



// match: 0x00E3CF70
void Asura_ServerEntity_PhysicalObject::ChangePhysicsObjectType(ASURA_PHYSICS_OBJECT_TYPE eType, bool bPreserveVelocity)
{
    if (m_pxDynamicObject) {

        m_pxDynamicObject->ChangeType(eType);
        if (!bPreserveVelocity) {

            m_pxDynamicObject->SetLinVelocity(Asura_Maths::ZeroVector3);
        }
    }
}
// match: 0x00E3D000
void Asura_ServerEntity_PhysicalObject::SetPhysicsObjectCollisionObject(int iActorBBIndex)
{
    if (m_pxDynamicObject) {

        const Asura_Collision_Object *pxCollObject = Asura_Dynamic_Extents::GetCollisionObject(iActorBBIndex, ASURA_GUID_UNREGISTERED);
        if (pxCollObject) {

            m_pxDynamicObject->SetCollisionObject(pxCollObject);
        }
    }
}
// match: 0x00E3D090
void Asura_ServerEntity_PhysicalObject::InitialisePosition(const Asura_Vector_3 &xInitialPosition)
{

    if (m_pxDynamicObject) {

        m_pxDynamicObject->TeleportTo(xInitialPosition);
    }








    SetPosition(xInitialPosition);
}



// match: 0x00E3D120
void Asura_ServerEntity_PhysicalObject::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients)
{

    if (m_pxDynamicObject) {

        m_pxDynamicObject->TeleportTo(xPosition);
        m_pxDynamicObject->SetOrientation(xOrientation, false);
    }

    if (bInformClients) {

        Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSGID_TELEPORT, sizeof(Asura_Message_Teleport), 0, NULL);
        if (pxMessage) {

            Asura_Message_Teleport *pxData = static_cast<Asura_Message_Teleport *>(pxMessage->GetData());
            pxData->SetPosition(xPosition);
            pxData->SetOrientation(xOrientation);

            pxMessage->UseGuaranteedDelivery();
            Send(pxMessage, 2);

        } else {

            ASURA_ASSERTF(false, "Failed to create teleport message. Guid %u, ParentGuid %u", GetGuid(), GetParentGuid());
        }
    }
}


// match: 0x00E3D390
void Asura_ServerEntity_PhysicalObject::ForceClientUpdate()
{
    ForceUpdateMessage();
    MakeClientUpdateMessage();
}
// match: 0x00E3D430
bool Asura_ServerEntity_PhysicalObject::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return usClassification == AsuraEntityClass_PhysicalObject ? true : PARENT::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x00E3D4C0
bool Asura_ServerEntity_PhysicalObject::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (GetBrain() && GetBrain()->GetProperty(uProperty, xValue, xAdditionalData)) {

        return true;
    }

    switch (uProperty) {


    case 0xDCC2CB82:
        xValue = IsDestructible();
        return true;



    case 0x727910FE:
        xValue = IsDead();
        return true;



    case 0x02A6AF24: {
        Asura_Vector_3 xPosition(GetPosition());

        Asura_Hash_ID_Wrapper xMarkerPointWrapper(0);
        if (xAdditionalData.CopyTo(xMarkerPointWrapper)) {

            GetMarkerLocationFromHash(xMarkerPointWrapper, &xPosition, NULL, true, -1, false);
        }

        xValue = xPosition;

        return true;
    }


    case 0x359CD9F5: {
        Asura_Quat xOrientQ(GetOrientation());
        xValue = xOrientQ;
        return true;
    }



    case 0xEDF9833F:
        xValue = GetOrientation().GetColumn2();
        return true;




    case 0x288598AB:
        xValue = -GetOrientation().GetColumn1();
        return true;




    case 0x8EECF456:
        xValue = GetOrientation().GetColumn0();
        return true;



    case 0xCFA6242C:
        xValue = GetVelocity().Magnitude();
        return true;



    case 0x4E55459D:
        xValue = GetHealth();
        return true;



    case 0xDCCBC4D2:
        xValue = GetMaxHealth();
        return true;



    case 0x9F6F5F1D:
        if (GetMaxHealth() > 0.0f) {

            xValue = Asura_Maths::ClampToRange(GetHealth() / GetMaxHealth() * 100.0f, 0.0f, 100.0f);

        } else {

            xValue = 0.0f;
        }
        return true;



    case 0xEFFAEBDC: {
        Asura_ClientEntity_PhysicalObject *pxClientPhysObj = Asura_ClientEntity_PhysicalObject::FindEntity(GetGuid());
        if (pxClientPhysObj && pxClientPhysObj->GetMovementSystem() && pxClientPhysObj->GetMovementSystem()->GetCurrentMove()) {

            xValue = true;

        } else {

            xValue = false;
        }
        return true;
    }
    default:
        break; }
    return PARENT::GetProperty(uProperty, xValue, xAdditionalData);

}
// match: 0x00E3DCF0
bool Asura_ServerEntity_PhysicalObject::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData)
{
    if (GetBrain() && GetBrain()->SetProperty(uProperty, xValueToSet, xAdditionalData)) {

        return true;
    }

    return PARENT::SetProperty(uProperty, xValueToSet, xAdditionalData);
}

// match: 0x00E3DDD0
void Asura_ServerEntity_PhysicalObject::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT::EnumerateProperties(xEnumerator);




    xEnumerator.Enumerate(0xDCC2CB82, IsDestructible(), 3u, 1u, "Is Destructible", "Whether this object can be destroyed or not.");



    xEnumerator.Enumerate(0x727910FE, IsDead(), 3u, 1u, "Is Dead", "Whether this object has less than zero health.");










    xEnumerator.Enumerate(0x02A6AF24, GetPosition(), Asura_Hash_ID_Wrapper(0, ASURA_HASH_RT_MARKERPOINT), 3u, 1u, "Position", "The position of this object.", "Marker Hash ID", "(optional) The hash ID of the relevant marker point.");
    Asura_Quat xOrientQ(GetOrientation());



    xEnumerator.Enumerate(0x359CD9F5, xOrientQ, 3u, 1u, "Orientation", "The orientation of this object.");



    xEnumerator.Enumerate(0xEDF9833F, GetOrientation().GetColumn2(), 3u, 1u, "Forward Vector", "The forward vector of this object.");



    xEnumerator.Enumerate(0x288598AB, GetOrientation().GetColumn1(), 3u, 1u, "Up Vector", "The up vector of this object.");



    xEnumerator.Enumerate(0x8EECF456, GetOrientation().GetColumn0(), 3u, 1u, "Right Vector", "The right vector of this object.");



    xEnumerator.Enumerate(0xCFA6242C, GetVelocity().Magnitude(), 3u, 1u, "Speed", "How fast this object is travelling in metres per second.");



    xEnumerator.Enumerate(0x4E55459D, GetHealth(), 3u, 1u, "Current Health", "How much health this object has.");



    xEnumerator.Enumerate(0xDCCBC4D2, GetMaxHealth(), 3u, 1u, "Max Health", "The max value of health this object can have.");



    xEnumerator.Enumerate(0xEFFAEBDC, false, 3u, 1u, "Is Playing A Move", "Whether this object is currently playing a move.");
    if (GetMaxHealth() > 0.0f) {




        xEnumerator.Enumerate(0x9F6F5F1D, Asura_Maths::ClampToRange(GetHealth() / GetMaxHealth() * 100.0f, 0.0f, 100.0f), 3u, 1u, "Health Percent", "The current health of this object as a percentage of the max health.");

    } else {




        xEnumerator.Enumerate(0x9F6F5F1D, 0.0f, 3u, 1u, "Health Percent", "The current health of this object as a percentage of the max health.");
    }

    if (GetBrain()) {

        GetBrain()->EnumerateProperties(xEnumerator);
    }
}
