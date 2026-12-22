#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Entity/Container/Asura_ContainerEventContext.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Physics/Asura_Physics_Object.h"
#include "Core/Asura_Maths.h"
#include "Teleport/Asura_Teleport_Messages.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Core/Asura_BitPacker.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Entity/PhysicalObject/Asura_ApplyForce_Messages.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_Hierarchy.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"

















// data: 0x01BA493C
Asura_ContainerRegisterClientEntity<Asura_ClientEntity_Container> xRegisterClientEntity(false);










// match: 0x00EC90C0
Asura_Container_PhysicsBlock::Asura_Container_PhysicsBlock()
    : m_pxInterpolator(NULL), m_pxPosOri(NULL), m_uUniqueID(uASURA_CONTAINER_UNIQUE_ID_INVALID), m_pxPhysics(NULL), m_bPhysicsObjectCullingAllowed(false)
{
}
// match: 0x00EC9140
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_Container_PhysicsBlock::~Asura_Container_PhysicsBlock() {
    delete m_pxInterpolator;
    delete m_pxPosOri;
}
// match: 0x00EC9200
void Asura_Container_PhysicsBlock::SetPhysics(Asura_Physics_Object *pxPhysics)
{
    m_pxPhysics = pxPhysics;
    SetCollisionObject();
}
// match: 0x00EC9260
void Asura_Container_PhysicsBlock::SetCollisionObject()
{
    if (m_pxInterpolator != NULL) {

        const Asura_Collision_Object *pxCollisionObject = m_pxPhysics ? m_pxPhysics->GetCollisionObject() : NULL;
        m_pxInterpolator->SetCollisionObject(pxCollisionObject, -1);
        m_pxInterpolator->SetUseCentreOfMassOffset(pxCollisionObject != NULL);
    }
}



// data: 0x01BA4940
Asura_Container_PhysicsBlock_Storage::PhysicsBlockStorageCollection Asura_Container_PhysicsBlock_Storage::s_xPhysicsBlockStorageCollection(NULL);

// match: 0x00EC93C0
Asura_Container_PhysicsBlock_Storage::Asura_Container_PhysicsBlock_Storage()
    : m_xPhysicsBlockCollection(NULL), m_iNumDynamic(0), m_uOwnerEntityGuid(999)
{
}
// match: 0x00EC9440
Asura_Container_PhysicsBlock_Storage::~Asura_Container_PhysicsBlock_Storage()
{

    s_xPhysicsBlockStorageCollection.Erase(m_uOwnerEntityGuid);
}
// match: 0x00EC94B0
void Asura_Container_PhysicsBlock_Storage::SetOwner(unsigned int uOwnerEntityGuid)
{

    s_xPhysicsBlockStorageCollection.Erase(m_uOwnerEntityGuid);
    m_uOwnerEntityGuid = uOwnerEntityGuid;
    s_xPhysicsBlockStorageCollection.Insert(uOwnerEntityGuid, *this);
}

// match: 0x00EC9550
void Asura_Container_PhysicsBlock_Storage::RemoveAllInactive()
{
    PhysicsBlockCollection::Iterator xIterator = m_xPhysicsBlockCollection.BeginIteration();

    while (xIterator.IsIterating()) {

        Asura_Container_PhysicsBlock &xPhysicsBlock = xIterator.GetData();

        if (xPhysicsBlock.GetPhysics() == NULL) {

            m_xPhysicsBlockCollection.Erase(xIterator);




            xIterator = m_xPhysicsBlockCollection.BeginIteration();

        } else {

            xIterator.Next();
        }
    }
}



// match: 0x00EC96B0
void Asura_Container_PhysicsBlock_Storage::UnregisterPhysicsObject(Asura_Container_PhysicsBlock &xPhysicsBlock)
{

    if (xPhysicsBlock.GetPhysics()) {

        ASURA_PHYSICS_OBJECT_TYPE eType = xPhysicsBlock.GetPhysics()->GetType();

        if (eType == ASURA_PHYSICS_OBJECT_DYNAMIC || eType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {

            Asura_ContainerIdentifier_ClientInstance xIdentifier(m_xInterfaceHandle, xPhysicsBlock.m_uUniqueID, 0);

            Asura_Container_System::UnregisterExternalMovement(xIdentifier);
        }

        --m_iNumDynamic;
        ASURA_ASSERT((m_iNumDynamic >= 0), "m_iNumDynamic is < 0 - something's gone wrong with our counting.");
    }


    xPhysicsBlock.SetPhysics(NULL);
}





// match: 0x00EC9820
void Asura_Container_PhysicsBlock_Storage::RegisterPhysicsObject(Asura_Container_PhysicsBlock &xPhysicsBlock, Asura_Physics_Object *pxPhysics, const unsigned int uUniqueID_Mesh)
{

    UnregisterPhysicsObject(xPhysicsBlock);


    xPhysicsBlock.SetPhysics(pxPhysics);

    if (pxPhysics != NULL) {

        ASURA_PHYSICS_OBJECT_TYPE eType = pxPhysics->GetType();

        if (eType == ASURA_PHYSICS_OBJECT_DYNAMIC || eType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {

            Asura_ContainerIdentifier_ClientInstance xIdentifier(m_xInterfaceHandle, uUniqueID_Mesh, 0);

            Asura_Container_System::RegisterExternalMovement(xIdentifier);
        }
        ++m_iNumDynamic;
    }
}



// match: 0x00EC9930
const Asura_Container_PhysicsBlock *Asura_Container_PhysicsBlock_Storage::GetFirstPhysicsBlock() const
{
    PhysicsBlockCollection::ConstIterator xIterator = m_xPhysicsBlockCollection.BeginIteration();

    if (xIterator.IsValid()) {

        return xIterator.GetDataPointer();

    } else {

        return NULL;
    }
}




// match: 0x00EC99F0
Asura_Container_PhysicsBlock &Asura_Container_PhysicsBlock_Storage::FindOrAdd(const unsigned int uUniqueID, bool *pbFound)
{
    PhysicsBlockCollection::Iterator xFoundIterator = m_xPhysicsBlockCollection.FindIterator(uUniqueID);
    const bool bFound = xFoundIterator.IsValid();

    if (pbFound != NULL) {

        *pbFound = bFound;
    }

    if (bFound) {

        return xFoundIterator.GetData();

    } else {

        PhysicsBlockCollection::Iterator xNewIterator = m_xPhysicsBlockCollection.InsertReturningIterator(uUniqueID, Asura_Container_PhysicsBlock());
        Asura_Container_PhysicsBlock &xPhysicsBlock = xNewIterator.GetData();

        xPhysicsBlock.m_uUniqueID = uUniqueID;
        return xPhysicsBlock;
    }
}



// match: 0x00EC9B60
const Asura_Container_PhysicsBlock *Asura_Container_PhysicsBlock_Storage::Find(const unsigned int uUniqueID) const
{
    PhysicsBlockCollection::ConstIterator xIterator = m_xPhysicsBlockCollection.FindIterator(uUniqueID);

    if (xIterator.IsValid()) {

        return xIterator.GetDataPointer();

    } else {

        return NULL;
    }
}
// match: 0x00EC9C30
Asura_Container_PhysicsBlock *Asura_Container_PhysicsBlock_Storage::Find(const unsigned int uUniqueID)
{
    PhysicsBlockCollection::Iterator xIterator = m_xPhysicsBlockCollection.FindIterator(uUniqueID);

    if (xIterator.IsValid()) {

        return xIterator.GetDataPointer();

    } else {

        return NULL;
    }
}



// match: 0x00EC9D00
void Asura_Container_PhysicsBlock_Storage::ResetPhysicsBlocks()
{
    for (PhysicsBlockCollection::Iterator xIterator = m_xPhysicsBlockCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_Container_PhysicsBlock &xPhysicsBlock = xIterator.GetData();

        UnregisterPhysicsObject(xPhysicsBlock);
    }
    ASURA_ASSERT((m_iNumDynamic == 0), "Physics-blocks haven't be unregistered correctly");
}





// match: 0x00EC9E50
void Asura_Container_PhysicsBlock_Storage::CopyDataToDynamicPhysics()
{
    if (m_xPhysicsBlockCollection.IsEmpty()) return;

    Asura_ServerEntity_Container *pxServer = NULL;

    if (Asura_Network::IsServer()) {

        pxServer = Asura_ServerEntity_Container::FindEntity(GetOwner(), true);
        ASURA_ASSERT(pxServer, "Null server entity.");
    }

    const bool bPendingVelocityData = pxServer ? pxServer->HasPendingVelocityData() : false;


    for (PhysicsBlockCollection::Iterator xIterator = m_xPhysicsBlockCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_Container_PhysicsBlock &xPhysicsBlock = xIterator.GetData();
        Asura_Physics_Object *pxPhysics = xPhysicsBlock.GetPhysics();
        if (pxPhysics == NULL) { continue; }

        const Asura_Container_PosOrient *const pxPosOri = xPhysicsBlock.m_pxPosOri;



        if (pxServer != NULL) {

            if (pxPosOri != NULL || bPendingVelocityData) {

                SetPendingVelocityForPhysics(pxPhysics, xPhysicsBlock.m_uUniqueID, false);
            }
        }


        CopyPosOriToDynamicPhysics(&xPhysicsBlock);
    }

    if (pxServer != NULL) {




        if (bPendingVelocityData) {

            pxServer->ClearPendingVelocity();
        }


        if (!pxServer->IsUpdateable()) {

            pxServer->UpdateDynamicPhysicsData(true);
        }
    }
}





// match: 0x00ECA1B0
bool Asura_Container_PhysicsBlock_Storage::CopyPosOriToDynamicPhysics(Asura_Container_PhysicsBlock *pxCurrent)
{
    if (pxCurrent == NULL) return false;

    Asura_Physics_Object *pxPhysics = pxCurrent->GetPhysics();
    if (pxPhysics == NULL) return false;

    const Asura_Container_PosOrient *const pxPosOri = pxCurrent->m_pxPosOri;
    if (pxPosOri != NULL) {


        const Asura_Vector_3 &xNewPos = pxPosOri->m_xPosition;

        Asura_Matrix_3x3 xNewOri;
        pxPosOri->m_xOrient.ToMatrix(xNewOri);

        MovePhysics(pxPhysics, xNewPos, xNewOri);
        return true;
    }


    const Asura_PosAndOriInterpolator *const pxInterpolator = pxCurrent->m_pxInterpolator;
    if (pxInterpolator != NULL) {

        ASURA_ASSERT(pxPhysics->GetType() == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL, "Physics object should be external control!");

        Asura_Vector_3 xNewPos;
        Asura_Vector_3 xNewVel;
        Asura_Matrix_3x3 xNewOri;
        pxInterpolator->GetCurrentPosition(xNewPos, xNewVel);
        pxInterpolator->GetCurrentOrientation(xNewOri);

        MovePhysics(pxPhysics, xNewPos, xNewOri);
        return true;
    }

    return false;
}



// match: 0x00ECA400
bool Asura_Container_PhysicsBlock_Storage::CopyPosOriToDynamicPhysics(Asura_Container_PhysicsBlock *pxCurrent, const Asura_Container_PhysicsBlock *pxSource, Asura_ClientEntity_Container *pxThis)
{
    if (pxCurrent == NULL || pxSource == NULL) { return false; }
    if (pxThis == NULL) { return false; }


    Asura_Vector_3 xPosition;
    Asura_Quat xOrient;
    float fServerTime = 0.0f;

    const Asura_Container_PosOrient *const pxPosOriFrom = pxSource->m_pxPosOri;
    if (pxPosOriFrom != NULL) {

        xPosition = pxPosOriFrom->m_xPosition;
        xOrient = pxPosOriFrom->m_xOrient;

    } else {

        const Asura_PosAndOriInterpolator *const pxInterpolatorFrom = pxSource->m_pxInterpolator;
        if (pxInterpolatorFrom != NULL) {

            xPosition = pxInterpolatorFrom->GetLastReportedPosition();
            xOrient = pxInterpolatorFrom->GetLastReportedOrientation();
            fServerTime = pxInterpolatorFrom->GetLastReportedServerTime();

        } else {

            return false;
        }
    }


    pxThis->ProcessDynamicPhysicsData(pxCurrent->m_uUniqueID, xPosition, xOrient, fServerTime);


    const bool bCopied = CopyPosOriToDynamicPhysics(pxCurrent);



    if (bCopied) {

        Asura_Physics_Object *pxPhysicsDest = pxCurrent->GetPhysics();
        SetPendingVelocityForPhysics(pxPhysicsDest, pxSource->m_uUniqueID, false);
    }

    return bCopied;
}














// match: 0x00ECA600
void Asura_Container_PhysicsBlock_Storage::SetPendingVelocityForPhysics(Asura_Physics_Object *pxPhysics, const unsigned int uUniqueID, const bool bCreatedNewPhysics)
{
    if (pxPhysics == NULL) return;
    if (!Asura_Network::IsServer()) return;

    Asura_ServerEntity_Container *pxServer = Asura_ServerEntity_Container::FindEntity(GetOwner(), true);
    ASURA_ASSERTF(pxServer, "Null server entity container %u.", GetOwner());
    if (pxServer == NULL) { return; }

    Asura_Vector_3 xLinVelocity, xAngVelocity;
    if (pxServer->GetStoredPhysicsVelocity(uUniqueID, xLinVelocity, xAngVelocity, bCreatedNewPhysics)) {



        if (!xLinVelocity.ApproximatelyEquals(Asura_Maths::ZeroVector3) || !xAngVelocity.ApproximatelyEquals(Asura_Maths::ZeroVector3)) {

            pxPhysics->SetVelocities(xLinVelocity, xAngVelocity);
        }
    }
}






// match: 0x00ECA810
void Asura_Container_PhysicsBlock_Storage::MovePhysics(Asura_Physics_Object *pxPhysics, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri)
{
    if (pxPhysics == NULL) { return; }

    if (!xPos.ApproximatelyEquals(pxPhysics->GetPosition())) {

        if (pxPhysics->GetPosition() == Asura_Maths::ZeroVector3) {




            pxPhysics->TeleportTo(xPos);

        } else {

            pxPhysics->SetPosition(xPos);
        }
    }

    if (!xOri.ApproximatelyEquals(pxPhysics->GetOrientation())) {

        pxPhysics->SetOrientation(xOri, false);
    }
}





// data: 0x01BA4950
Asura_Hashed_List<Asura_ClientEntity_Container> Asura_ClientEntity_Container::s_xList(6);










// match: 0x00ECA910
Asura_ClientEntity_Container::Asura_ClientEntity_Container()
    : Asura_Entity(83, ASURA_GUID_UNREGISTERED), Asura_Entity_Renderable(83), m_uContainerHash(0), m_pxInstance(NULL), m_fStateTimeStamp(0.0f), m_uFlags(0), m_uOverallRenderFlags(0), m_xPFXCollisionPlaneNormal(0.0f, -1.0f, 0.0f), m_xPFXCollisionPlaneOffset(Asura_Maths::ZeroVector3), m_xHandleEventContexts(2)
{
    s_xList.AddToList(this, true);

    m_xInputState.Reset();

    m_xPhysicsBlockStorage.SetOwner(GetGuid());
    m_xPhysicsBlockStorage.SetInterfaceHandle(m_xInterface.GetHandle());

    m_xInterface.SetEventContext(&m_xHandleEventContexts);
    m_xInterface.SetClientEntity(this);




    if (m_pxPosAndOriInterpolator != NULL) {

        delete m_pxPosAndOriInterpolator;
        m_pxPosAndOriInterpolator = NULL;
    }

}
// match: 0x00ECADE0
Asura_ClientEntity_Container::~Asura_ClientEntity_Container()
{
    s_xList.RemoveFromList(this);

    DestroyInstance();
}


// match: 0x00ECAF30
// stop: relocation CRC 0xB751CFDD vs 0xE381C16A (lines exact, bytes match; ucIgnore static scope ordinals differ)
bool Asura_ClientEntity_Container::HandleMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "Null message");
    if (!pxMessage) return false;

    switch (pxMessage->GetMsgID()) {



        case ASURA_MSG_CLIENTCREATE: {
            const Asura_Message_Container_Create *pxData = static_cast<const Asura_Message_Container_Create *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {


                Asura_Container_Create_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
                xStream.SetPosition(sizeof(Asura_Message_Container_Create));
                pxData->FillOut(xStream, this, pxMessage->GetSentTime());




                ASURA_ASSERTF(xStream.GetMemorySize() == xStream.GetPosition(), "Failed to read all data in client creation chunk for container entity %d (%d bytes unread)", GetGuid(), xStream.GetMemorySize() - xStream.GetPosition());
            }

            return true;
        }



        case ASURA_MSG_CLIENTUPDATE: {
            const Asura_Message_Container_ClientUpdate *pxData = static_cast<const Asura_Message_Container_ClientUpdate *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {

                pxData->FillOut(this, pxMessage->GetSentTime());
            }

            return true;
        }



        case ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED1: {
            const Asura_Message_Container_ClientUpdate_Extended1 *pxData = static_cast<const Asura_Message_Container_ClientUpdate_Extended1 *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {

                pxData->FillOut(this, pxMessage->GetSentTime());
            }

            return true;
        }



        case ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED: {
            const Asura_Message_Container_ClientUpdate_Extended *pxData = static_cast<const Asura_Message_Container_ClientUpdate_Extended *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {

                pxData->FillOut(this, pxMessage->GetSentTime());
            }

            return true;
        }


        case ASURA_MSG_CONTAINER_CHANGE_HEALTH: {
            const Asura_Message_Container_ChangeHealth *pxData = static_cast<const Asura_Message_Container_ChangeHealth *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {

                SetHealth(pxData->m_uUniqueID, pxData->m_fHealth, pxMessage->GetSentTime());
            }

            return true;
        }


        case ASURA_MSG_CONTAINER_FORCE_INSTANCE_OFF: {
            const Asura_Message_Container_ForceInstanceOff *pxData = static_cast<const Asura_Message_Container_ForceInstanceOff *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {

                ForceOff(pxData->m_uUniqueID);
            }

            return true;
        }


        case ASURA_MSG_CONTAINER_OVERRIDE_STATE: {
            const Asura_Message_Container_OverrideState *pxData = static_cast<const Asura_Message_Container_OverrideState *>(pxMessage->GetData());
            ASURA_ASSERT(pxData, "Null message data pointer");
            if (pxData) {

                ProcessOverrideState(pxData, pxMessage->GetSentTime());
            }
            return true;
        }


        case ASURA_MSG_RESTORE_HEALTH: {
            RestoreHealth(pxMessage->GetSentTime());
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


        case ASURA_MSGID_TELEPORT: {
            const Asura_Message_Teleport *pxData = static_cast<const Asura_Message_Teleport *>(pxMessage->GetData());
            if (pxData) {

                Asura_Vector_3 xPosition;
                Asura_Matrix_3x3 xOrientM;

                pxData->GetPosition(xPosition);
                pxData->GetOrientation(xOrientM);

                TeleportTo(xPosition, xOrientM);
            }

            return true;
        }



    }

    return PARENT::HandleMessage(pxMessage);
}



// match: 0x00ECB9E0
void Asura_ClientEntity_Container::SendRequestCreateMessage(unsigned int uGuid)
{
    if (uGuid < 1000u) {

        ASURA_ASSERTF(0, "Invalid guid for create request (%u)", uGuid);
        return;
    }

    Asura_Message *pxRequestMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENT_REQUESTCREATEMSG, 0, 83, NULL);
    if (pxRequestMsg) {

        pxRequestMsg->SetToGuid(uGuid);
        pxRequestMsg->SetFromGuid(Asura_Network::GetClientID());
        Asura_Network::Send(pxRequestMsg, true, true);
    }
}




// match: 0x00ECBB00
Asura_Entity *Asura_ClientEntity_Container::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "Null message pointer");
    if (!pxMessage) return NULL;

    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {

        ASURA_ASSERT(0, "Wrong msg ID!");
        return NULL;
    }

    if (!pxMessage->GetData()) {

        ASURA_ASSERT(0, "Null message data pointer");
        return NULL;
    }

    Asura_ClientEntity_Container *pxClient = Asura_ContainerRegistry::CreateClientEntity();

    if (pxClient) {

        pxClient->HandleMessage(pxMessage);
        return pxClient;
    }

    return NULL;
}




// match: 0x00ECBD30
void Asura_ClientEntity_Container::PreStateChange()
{
    Asura_Container_System::SetDoingStateChange(true);
}




// match: 0x00ECBD90
void Asura_ClientEntity_Container::PostStateChange()
{
    Asura_Container_System::SetDoingStateChange(false);
}



// match: 0x00ECBDF0
void Asura_ClientEntity_Container::CreateInstance()
{

    m_xPhysicsBlockStorage.ResetPhysicsBlocks();

    const bool bTurnOff = m_xInputState.IsOff();

    if (m_pxInstance != NULL) {



        if (m_pxInstance->GetContainerHash() != m_uContainerHash || bTurnOff) {

            PreStateChange();
            DestroyInstance();
            PostStateChange();
        }
    }

    if (m_pxInstance == NULL && !bTurnOff) {


        m_pxInstance = Asura_Container_System::CreateClientInstance(m_uContainerHash, m_xInterface, NULL);

        if (m_pxInstance != NULL) {



            CopyFloatParamToInstance();
        }
    }


    m_xInterface.SetRootInstance(m_pxInstance);

    int iNumDynamicPhysics = 0;

    if (m_pxInstance != NULL) {




        PreStateChange();
        m_pxInstance->ChangeState(m_xInputState);


        CopyFloatParamToInstance();
        CopySharedMeshCachedDataToInstance();
        PostStateChange();


        Asura_ContainerInstance_Properties xData(this, GetGuid());

        m_pxInstance->Initialise(NULL, xData);
        m_pxInstance->TeleportAndInitialise(GetCurrentPosition(), GetCurrentOrientation());


        m_bShouldCallRenderShadow = xData.m_iNumRenderShadow > 0;
        m_bEnableLOSTest = xData.m_iNumLOS > 0;
        m_bHasHealthInstances = xData.m_uNumHealthInstances > 0;


        iNumDynamicPhysics = xData.m_iNumDynamicPhysics;


        if (m_bEnableLOSTest) {

            AddToLineOfSightList();

        } else {

            RemoveFromLineOfSightList();
        }

        if (!m_bHasHealthInstances) {


            m_bIsDamageable = false;
            m_bIsDamageableInitialised = true;
        }

    } else {

        RemoveFromLineOfSightList();


        m_uFlags = 0;
    }


    const bool bShouldUpdate = !Asura_Network::IsServer() && iNumDynamicPhysics > 0;
    if (IsUpdateable() != bShouldUpdate) {

        if (bShouldUpdate) {

            Asura_Entity_Client::AddToUpdateableClientList(this);

        } else {

            Asura_Entity_Client::RemoveFromUpdateableClientList(this);
        }
    }





    if (m_pxInstance != NULL && m_xLinkedAnimStorage.Size() > 0 && !IsDestroyed() && !bTurnOff) {

        for (Asura_LinkList_It<Asura_Container_LinkedAnim_Data> xIt(m_xLinkedAnimStorage);
             !xIt.Done();
             xIt.Next()) {

            RestoreLinkedAnim(xIt.GetCurrent());
        }
    }

    PostCreateOrDestroyInstance();
}



// match: 0x00ECC310
void Asura_ClientEntity_Container::DestroyInstance()
{
    Asura_Container_System::DestroyClientInstance(m_pxInstance);
    m_pxInstance = NULL;

    m_xPhysicsBlockStorage.ResetPhysicsBlocks();

    PostCreateOrDestroyInstance();
}












// match: 0x00ECC3B0
bool Asura_ClientEntity_Container::AddDynamicPhysics(Asura_Physics_Object *pxPhysics, const unsigned int uUniqueID_Storage, const unsigned int uUniqueID_Mesh, bool bShouldInitFromShared, bool bCullingAllowed)
{

    if (uUniqueID_Storage == uASURA_CONTAINER_UNIQUE_ID_INVALID || uUniqueID_Mesh == uASURA_CONTAINER_UNIQUE_ID_INVALID) {

        ASURA_ASSERT(0, "Invalid container unique ID");
        return false;
    }

    bool bFound = false;
    Asura_Container_PhysicsBlock &xBlock = m_xPhysicsBlockStorage.FindOrAdd(uUniqueID_Storage, &bFound);







    ASURA_ASSERTF(xBlock.GetPhysics() == NULL, "Collection has more than one enabled mesh with shared dynamic physics turned on! (entity %u)", GetGuid());


    xBlock.SetPhysicsObjectCullingAllowed(bCullingAllowed);
    m_xPhysicsBlockStorage.RegisterPhysicsObject(xBlock, pxPhysics, uUniqueID_Mesh);

    if (bFound) {






        return m_xPhysicsBlockStorage.CopyPosOriToDynamicPhysics(&xBlock);

    } else if (bShouldInitFromShared) {



        const unsigned int uParentUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID_Storage);
        const Asura_Container_PhysicsBlock *pxParentBlock = m_xPhysicsBlockStorage.Find(uParentUniqueID);
        if (pxParentBlock != NULL) {


            return m_xPhysicsBlockStorage.CopyPosOriToDynamicPhysics(&xBlock, pxParentBlock, this);
        }
    }


    m_xPhysicsBlockStorage.SetPendingVelocityForPhysics(pxPhysics, uUniqueID_Storage, true);

    return false;
}




// match: 0x00ECC690
void Asura_ClientEntity_Container::ProcessPhysicsParam(unsigned int uNumPhysicsParam, const Asura_Container_PhysicsParam *pxPhysicsData, float fServerTime)
{
    if (pxPhysicsData == NULL) return;

    for (unsigned int u = 0; u < uNumPhysicsParam; ++u) {

        const Asura_Container_PhysicsParam &xData = pxPhysicsData[u];
        ProcessDynamicPhysicsData(xData.m_uUniqueID, xData.m_xPosition, xData.m_xOrient, fServerTime);
    }
}
// match: 0x00ECC740
void Asura_ClientEntity_Container::ProcessPhysicsParam(unsigned int uNumPhysicsParam, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    for (unsigned int u = 0; u < uNumPhysicsParam; ++u) {

        Asura_Container_PhysicsParam xData;
        xStream >> xData;
        ProcessDynamicPhysicsData(xData.m_uUniqueID, xData.m_xPosition, xData.m_xOrient, fServerTime);
    }
}







// match: 0x00ECC880
void Asura_ClientEntity_Container::ProcessDynamicPhysicsData(unsigned int uUniqueID, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrient, float fServerTime)
{
    if (uUniqueID == uASURA_CONTAINER_UNIQUE_ID_INVALID) return;

    Asura_Container_PhysicsBlock &xBlock = m_xPhysicsBlockStorage.FindOrAdd(uUniqueID, NULL);

    if (Asura_Network::IsServer()) {



        if (xBlock.m_pxPosOri == NULL) {

            xBlock.m_pxPosOri = new Asura_Container_PosOrient;
        }

        Asura_Container_PosOrient *pxPosOri = xBlock.m_pxPosOri;
        if (pxPosOri) {

            pxPosOri->m_xPosition = xPosition;
            pxPosOri->m_xOrient = xOrient;
        }

    } else {


        if (xBlock.m_pxInterpolator == NULL) {

            xBlock.m_pxInterpolator = new Asura_PosAndOriInterpolator;
            xBlock.SetCollisionObject();
        }

        Asura_PosAndOriInterpolator *pxInterpolator = xBlock.m_pxInterpolator;
        if (pxInterpolator) {




            const float fMinTimeDiff = 0.04f;
            const float fLastServerTime = pxInterpolator->GetLastReportedServerTime() - pxInterpolator->GetProcessNewDataIncrement();
            if (Asura_Maths::Abs(fLastServerTime - fServerTime) > fMinTimeDiff) {


                pxInterpolator->ProcessNewData(xPosition, xOrient, fServerTime, NULL);
            }
        }
    }
}




// match: 0x00ECCB80
void Asura_ClientEntity_Container::ProcessStateChange()
{
    m_xPhysicsBlockStorage.CopyDataToDynamicPhysics();

    if (m_bHasHealthInstances) {


        m_bIsDamageableInitialised = false;
    }


    PostChangeInitialisation();
}
// match: 0x00ECCC30
void Asura_ClientEntity_Container::ProcessPFXCollisionPlane(const char acData[], const float fOffset)
{
    Asura_BitUnpacker xUnpacker(acData, 4);
    xUnpacker.UnpackUnitVector3(m_xPFXCollisionPlaneNormal, 17);
    m_xPFXCollisionPlaneOffset = m_xPFXCollisionPlaneNormal * fOffset;
}









// match: 0x00ECCD20
void Asura_ClientEntity_Container::ProcessFloatParam(unsigned int uMaxNumFloatParam, unsigned int uNumFloatParamSent, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    ASURA_ASSERT(uNumFloatParamSent <= uMaxNumFloatParam, "Error: sent more than maximum number of float parameters.");


    if (m_xFloatParamStorage.GetSize() != uMaxNumFloatParam) {

        m_xFloatParamStorage.Allocate(uMaxNumFloatParam);
    }


    for (unsigned int u = 0; u < uNumFloatParamSent; ++u) {

        Asura_Container_FloatParam xParam;
        xStream >> xParam;
        m_xFloatParamStorage.Add(xParam.m_uUniqueID, xParam.m_fFloatValue, fServerTime);
    }
}






// match: 0x00ECCEF0
void Asura_ClientEntity_Container::ProcessForcedOffInstanceParam(unsigned int uNumParams, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    bool bChanged = false;


    for (unsigned int u = 0; u < uNumParams; ++u) {

        Asura_Container_ForcedOffInstanceParam xParam;
        xStream >> xParam;

        if (m_pxInstance) {

            const unsigned int uUniqueID = xParam.m_uUniqueID;
            Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
            if (pxInstance && !pxInstance->IsForcedOff()) {


                pxInstance->SetFlag(0x80);
                bChanged = true;
            }
        }
    }


    if (bChanged && IsEntityActive()) {


        CreateInstance();

        ProcessStateChange();
    }
}






// match: 0x00ECD0B0
void Asura_ClientEntity_Container::ProcessSharedMeshCachedData(unsigned int uNumSharedMeshCachedData, Asura_Container_Create_Stream &xStream, float fServerTime)
{

    if (m_xSharedMeshCachedDataStorage.GetSize() != uNumSharedMeshCachedData) {

        m_xSharedMeshCachedDataStorage.Allocate(uNumSharedMeshCachedData);
    }


    for (unsigned int u = 0; u < uNumSharedMeshCachedData; ++u) {

        Asura_Container_SharedMeshCachedData xParam;
        xStream >> xParam;
        m_xSharedMeshCachedDataStorage.Add(xParam.m_uUniqueID, xParam, fServerTime);
    }
}



// match: 0x00ECD2C0
void Asura_ClientEntity_Container::Update()
{
    PARENT::Update();


    if (!Asura_Network::IsServer()) {

        m_xPhysicsBlockStorage.CopyDataToDynamicPhysics();
    }
}



// match: 0x00ECD350
void Asura_ClientEntity_Container::Render()
{


    if (!IsInvisible() && Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_OBJECTS) && m_pxInstance != NULL) {

        Asura_ContainerTraversalFlags xTraversalFlags(Asura_ContainerTraversalFlags::RENDER);

        if (m_pxInstance->CanTraverse(xTraversalFlags)) {

            m_pxInstance->Render(m_uOverallRenderFlags, xTraversalFlags);
        }
    }
}




// match: 0x00ECD480
void Asura_ClientEntity_Container::RenderDebugInfo()
{
    {

        const unsigned int uColour = 0xFFFFFFFF;
        Asura_Vector_3 xWorldPosition = GetCurrentPosition();


        Asura_Primitive_Render::DrawTextWorld(xWorldPosition, uColour, "%d: Client-Container (%d PB, %d dynamic)", GetGuid(), m_xPhysicsBlockStorage.GetNumber(), m_xPhysicsBlockStorage.GetNumDynamic());


        if (GetGuid() == Asura_Container_System::GetClientEntityDebugRenderGuid()) {


            Asura_Primitive_Render::SetRenderParams(0.0f, Asura_Container_System::GetPrimitiveRenderCategory(), false);

            Asura_Vector_2 xPosition(Asura_Primitive_Render::GetDebugFontWidth(), Asura_Primitive_Render::GetDebugFontHeight());


            Asura_Primitive_Render::DrawTextScreenAbs(xPosition, uColour, "%d: Client-Container (%d PB, %d dynamic)", GetGuid(), m_xPhysicsBlockStorage.GetNumber(), m_xPhysicsBlockStorage.GetNumDynamic());
            xPosition[1] += Asura_Primitive_Render::GetDebugFontHeight();

            if (m_pxInstance != NULL) {

                const unsigned int uDepthLeftToDisplay = 0xFFFFFFFF;


                xPosition[0] += Asura_Primitive_Render::GetDebugFontWidth() * 2.0f;
                m_pxInstance->DebugRender(uDepthLeftToDisplay, xPosition);
            }

            Asura_Primitive_Render::UseDefaultRenderParams();
        }
    }

}



// match: 0x00ECD800
void Asura_ClientEntity_Container::DoRenderDebugInfo()
{
    for (Asura_Hashed_List_It<Asura_ClientEntity_Container> xIt(GetList(), true); !xIt.Done(); xIt.Next()) {

        Asura_ClientEntity_Container *pxEntity = xIt.GetCurrent();

        if (pxEntity) {

            pxEntity->RenderDebugInfo();
        }
    }
}




// match: 0x00ECD950
void Asura_ClientEntity_Container::SetTexturePriority()
{



    if (!IsInvisible() && Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_OBJECTS) && m_pxInstance != NULL) {

        m_xInterface.SetTexturePriority();
    }

}



// match: 0x00ECD9E0
void Asura_ClientEntity_Container::RenderShadow()
{
    bool bShadowsDisabled = (m_uOverallRenderFlags & 0x40000000) != 0;
    bool bCSMShadowsDisabled = (m_uOverallRenderFlags & 0x20000000) != 0;

    if (!HasShadow() || (bShadowsDisabled && bCSMShadowsDisabled)) {

        return;
    }

    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_OBJECTS)) {

        return;
    }

    if (m_pxInstance) {

        m_pxInstance->RegisterShadow(bShadowsDisabled, bCSMShadowsDisabled);
    }
}



// match: 0x00ECDB00
bool Asura_ClientEntity_Container::HasShadow()
{








    if ((m_uOverallRenderFlags & 0x60000000) == 0x60000000) {

        return false;
    }



    if (!m_bShouldCallRenderShadow || m_pxInstance == NULL || IsInvisible()) {

        return false;
    }

    return true;
}



// match: 0x00ECDBB0
void Asura_ClientEntity_Container::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{


    Asura_Entity_Renderable::TeleportTo(xPosition, xOrientation);

    if (m_pxInstance) {

        m_pxInstance->TeleportTo(xPosition, xOrientation);
    }
}



// match: 0x00ECDC50
void Asura_ClientEntity_Container::OnEntityActivate()
{
    Asura_Entity_Renderable::OnEntityActivate();

    Asura_Container_System::SetDoingActivate(true);


    CreateInstance();


    ProcessStateChange();

    Asura_Container_System::SetDoingActivate(false);
}



// match: 0x00ECDD30
void Asura_ClientEntity_Container::OnEntityDeactivate()
{

    Asura_Entity_Renderable::OnEntityDeactivate();


    m_uFlags = 0;

    Asura_Container_System::SetDoingDeactivate(true);


    DestroyInstance();


    PostChangeInitialisation();

    Asura_Container_System::SetDoingDeactivate(false);
}




// match: 0x00ECDE30
void Asura_ClientEntity_Container::GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const
{



    Asura_ClientEntity_Container::GetRenderAABB(xAABB);
}




// match: 0x00ECDE90
void Asura_ClientEntity_Container::GetRenderAABB(Asura_Bounding_Box &xAABB) const
{
    if (m_pxInstance == NULL || !m_pxInstance->GetRenderAABB(xAABB)) {

        const Asura_Vector_3 &xPosition = GetCurrentPosition();

        xAABB.SetToPoint(xPosition);
    }
}



// match: 0x00ECDF50
bool Asura_ClientEntity_Container::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput)
{
    if (IsInvisible()) {

        return false;
    }

    if (pxInput->m_uEntityToIgnore == GetGuid()) {

        return false;
    }

    if (!m_bEnableLOSTest) {


        return false;
    }

    if (pxInput == NULL || pxOutput == NULL) {

        ASURA_ASSERT(0, "Null pointer");
        return false;
    }

    if (m_pxInstance) {

        if (m_xInterface.LOSTest(pxInput, pxOutput)) {


            pxOutput->m_uHitEntity = GetGuid();
            return true;
        }
    }

    return false;
}




// match: 0x00ECE0D0
bool Asura_ClientEntity_Container::SetInputState(const Asura_Container_InputState &xInputState, float fServerTime)
{
    if (m_fStateTimeStamp > fServerTime) {

        return false;
    }

    m_fStateTimeStamp = fServerTime;

    if (m_xInputState != xInputState) {


        m_xInputState = xInputState;

        if (IsEntityActive()) {


            CreateInstance();

        } else {




            DestroyInstance();
        }
        return true;
    }

    return false;
}






// match: 0x00ECE1C0
void Asura_ClientEntity_Container::ProcessOverrideStates(unsigned int uNumOverrideStates, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    bool bChanged = false;

    for (unsigned int u = 0; u < uNumOverrideStates; ++u) {

        Asura_Message_Container_OverrideState xData;
        xStream >> xData;

        Asura_Container_OverrideFlags xFlags(xData.m_uStateOverrideFlags);

        xFlags.SetSticky();

        if (OverrideInputState(xData.m_uUniqueID, xData.m_auStateHash, xFlags, fServerTime)) {

            bChanged = true;
        }
    }

    if (bChanged && IsEntityActive() && m_pxInstance != NULL) {


        CreateInstance();

        ProcessStateChange();
    }
}


// match: 0x00ECE430
void Asura_ClientEntity_Container::ProcessOverrideState(const Asura_Message_Container_OverrideState *pxOverrideData, float fServerTime)
{
    if (pxOverrideData == NULL) return;
    if (m_pxInstance == NULL) return;

    bool bChanged = false;

    const Asura_Message_Container_OverrideState &xData = *pxOverrideData;
    Asura_Container_OverrideFlags xFlags(xData.m_uStateOverrideFlags);
    if (OverrideInputState(xData.m_uUniqueID, xData.m_auStateHash, xFlags, fServerTime)) {

        bChanged = true;
    }

    if (bChanged && IsEntityActive()) {


        CreateInstance();

        ProcessStateChange();
    }
}









// match: 0x00ECE570
bool Asura_ClientEntity_Container::OverrideInputState(const unsigned int uUniqueID, const unsigned int *puStateHash, const Asura_Container_OverrideFlags &xStateOverrideFlags, const float fServerTime)
{
    if (uUniqueID == uASURA_CONTAINER_UNIQUE_ID_INVALID) {

        return false;
    }

    if (m_pxInstance == NULL) return false;
    Asura_ClientContainerInstance_Collection *const pxCollection = m_pxInstance->FindFromUniqueID_Collection(uUniqueID);
    ASURA_ASSERT(pxCollection, "Null container collection pointer in OverrideInputState");
    if (!pxCollection) return false;

    const Asura_Container_InputState &xOldInputState = pxCollection->GetCurrentState();
    const unsigned int uNumInputs = xOldInputState.GetNumInputs();


    Asura_Container_InputState xNewInputState;
    xNewInputState.SetNumInputs(uNumInputs);
    for (unsigned int u = 0; u < uASURA_MAX_NUM_CONTAINER_INPUTS; ++u) {

        xNewInputState.SetStateHash(u, puStateHash[u]);
    }


    Asura_Container_InputStateWithOverride xNewOverrideState(pxCollection->GetCurrentState(), pxCollection->GetInputStateOverrideFlags());
    const bool bChanged = xNewOverrideState.MergeOverride(xNewInputState, xStateOverrideFlags);
    if (bChanged) {


        pxCollection->SetInputStateOverride(xNewOverrideState);
    }

    return bChanged;
}




// match: 0x00ECE930
void Asura_ClientEntity_Container::SetHealth(unsigned int uUniqueID, float fHealth, float fServerTime)
{

    if (!m_xFloatParamStorage.Add(uUniqueID, fHealth, fServerTime)) {

        return;
    }

    if (m_pxInstance == NULL) return;

    Asura_ClientContainerInstance_Health *pxHealthInstance = m_pxInstance->FindFromUniqueID_Health(uUniqueID);
    if (pxHealthInstance) {

        const float fOldHealthPercent = pxHealthInstance->GetHealthPercent();
        pxHealthInstance->SetParam(fHealth);
        const float fNewHealthPercent = pxHealthInstance->GetHealthPercent();


        if (pxHealthInstance->HasDamageOverrideChanged(fOldHealthPercent, fNewHealthPercent)) {

            Asura_Container_System::SetDoingDamageOverrideChange(true);


            Asura_ClientContainerInstance_Collection *pxParent = pxHealthInstance->GetParentCollection();
            if (pxParent) {

                pxParent->SetInputStateOverrideStickyFlag();
            }


            CreateInstance();


            ProcessStateChange();

            Asura_Container_System::SetDoingDamageOverrideChange(false);
        }
    }

    if (m_bHasHealthInstances) {

        m_bIsDamageableInitialised = false;
    }
}


// data: 0x01BA4923
static bool dbg_bResetAllPositions = false;



// vtable: 0x0195D668
class Asura_Container_ClientFunctor_RestoreHealth : public Asura_Container_ClientFunctor_NonConst {
public:


    // match: 0x00ECEE40
    Asura_Container_ClientFunctor_RestoreHealth(Asura_Container_StorageArray<float> &xFloatStorage, float fServerTime) : m_xFloatStorage(xFloatStorage), m_fServerTime(fServerTime), m_bDataChanged(false) { }

    bool HasDataChanged() const { return m_bDataChanged; }
    // match: 0x00ECEED0
    virtual void Process(Asura_ClientContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == AsuraContainerClass_Health) {

            ProcessHealth(static_cast<Asura_ClientContainerInstance_Health *>(pxEntry));

        } else if (pxEntry->GetClassification() == AsuraContainerClass_Collection) {

            ProcessCollection(static_cast<Asura_ClientContainerInstance_Collection *>(pxEntry));
        }
    }
    // match: 0x00ECEF60
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
    {
        xFlags.Reset(AsuraContainerClass_Health);
        xFlags.AddClassification(AsuraContainerClass_Collection);
    }
private:
    // match: 0x00ECF030
    void ProcessHealth(Asura_ClientContainerInstance_Health *const pxHealth)
    {

        const float fCurrentHealth = pxHealth->GetHealth();
        const float fInitialHealth = pxHealth->GetInitialHealth();
        if (fCurrentHealth != fInitialHealth) {

            const unsigned int uUniqueID = pxHealth->GetUniqueID();
            if (m_xFloatStorage.Add(uUniqueID, fInitialHealth, m_fServerTime)) {

                pxHealth->SetHealth(fInitialHealth);
                m_bDataChanged = true;
            }
        }
    }
    // match: 0x00ECF180
    void ProcessCollection(Asura_ClientContainerInstance_Collection *const pxCollection)
    {
        if (pxCollection->HasInputStateOverrides()) {


            pxCollection->ResetInputStateOverride();
            m_bDataChanged = true;
        }
    }

    /* 0x0008 */ Asura_Container_StorageArray<float> &m_xFloatStorage;
    /* 0x000C */ float m_fServerTime;
    /* 0x0010 */ bool m_bDataChanged;
};











// match: 0x00ECEBC0
void Asura_ClientEntity_Container::RestoreHealth(float fServerTime)
{
    if (m_pxInstance == NULL) {



        m_pxInstance = Asura_Container_System::CreateClientInstance(m_uContainerHash, m_xInterface, NULL);
        ASURA_ASSERT(m_pxInstance, "Failed to create client instance!");
        if (m_pxInstance == NULL) return;
    }


    Asura_Container_ClientFunctor_RestoreHealth xFunctor(m_xFloatParamStorage, fServerTime);
    m_pxInstance->Traverse(xFunctor);

    if (dbg_bResetAllPositions) {





        m_xPhysicsBlockStorage.ResetAll();
    }

    Asura_Container_System::SetDoingDamageOverrideChange(true);


    CreateInstance();

    ProcessStateChange();

    if (!dbg_bResetAllPositions) {




        m_xPhysicsBlockStorage.RemoveAllInactive();
    }

    Asura_Container_System::SetDoingDamageOverrideChange(false);

    if (m_bHasHealthInstances) {

        m_bIsDamageableInitialised = false;
    }
}



// match: 0x00ECF400
void Asura_ClientEntity_Container::CopyFloatParamToInstance()
{
    m_xFloatParamStorage.CopyToInstance(m_pxInstance);
}



// match: 0x00ECF470
void Asura_ClientEntity_Container::CopySharedMeshCachedDataToInstance()
{
    m_xSharedMeshCachedDataStorage.CopyToInstance(m_pxInstance);
}





// match: 0x00ECF4E0
unsigned int Asura_ClientEntity_Container::FindUniqueIDFromRigidBodyHandle(int iHandle)
{
    if (m_pxInstance) {

        Asura_ClientContainerInstance *pxFound = m_xInterface.FindFromRigidBodyHandle(iHandle);
        if (pxFound) {

            return pxFound->GetUniqueID();
        }
    }
    return uASURA_CONTAINER_UNIQUE_ID_INVALID;
}





// match: 0x00ECF570
Asura_ClientContainerInstance *Asura_ClientEntity_Container::FindFromUniqueID(unsigned int uUniqueID)
{
    if (m_pxInstance) {

        return m_pxInstance->FindFromUniqueID(uUniqueID);
    }
    return NULL;
}
// match: 0x00ECF5F0
const Asura_ClientContainerInstance *Asura_ClientEntity_Container::FindFromUniqueID(unsigned int uUniqueID) const
{
    if (m_pxInstance) {

        return m_pxInstance->FindFromUniqueID(uUniqueID);
    }
    return NULL;
}




// match: 0x00ECF670
bool Asura_ClientEntity_Container::ForceOff(const unsigned int uUniqueID)
{
    if (m_pxInstance == NULL) {

        return false;
    }

    Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
    if (pxInstance == NULL || pxInstance->IsForcedOff()) {

        return false;
    }


    pxInstance->SetFlag(0x80);

    if (IsEntityActive()) {


        CreateInstance();

        ProcessStateChange();
    }

    return true;
}






// match: 0x00ECF750
Asura_Animation *Asura_ClientEntity_Container::GetAnimationFromUniqueID(unsigned int uUniqueID)
{
    if (m_pxInstance) {

        Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
        if (pxInstance) {

            return pxInstance->GetAnimation();
        }
    }
    return NULL;
}








// match: 0x00ECF7F0
const Asura_Container_Blueprint *Asura_ClientEntity_Container::FindBlueprint(unsigned int uBlueprintTypeHash, bool bIncludeDisabled) const
{
    if (m_pxInstance && m_pxInstance->GetClassification() == AsuraContainerClass_Collection) {

        return static_cast<Asura_ClientContainerInstance_Collection *>(m_pxInstance)->FindBlueprint(uBlueprintTypeHash, bIncludeDisabled);

    } else if (bIncludeDisabled) {


        const Asura_Container *pxContainer = Asura_Container_System::FindContainer(m_uContainerHash);
        if (pxContainer && pxContainer->GetClassification() == AsuraContainerClass_Collection) {

            const Asura_Container_Collection *const pxCollection = static_cast<const Asura_Container_Collection *>(pxContainer);
            return pxCollection->FindBlueprintContainer(uBlueprintTypeHash);
        }
    }
    return NULL;
}



// vtable: 0x0195D694
class Asura_Container_ClientFunctor_IsDamageable : public Asura_Container_ClientFunctor {

public:
    // match: 0x00ECFAA0
    Asura_Container_ClientFunctor_IsDamageable() : m_bDamageable(false) { }
    // match: 0x00ECFB10
    bool IsDamageable() const { return m_bDamageable; }
    // match: 0x00ECFB50
    virtual void Process(const Asura_ClientContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == AsuraContainerClass_Health) {

            ProcessHealth(static_cast<const Asura_ClientContainerInstance_Health *>(pxEntry));
        }
    }
    // match: 0x00ECFBC0
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
    {
        xFlags.Reset(AsuraContainerClass_Health);
    }
private:
    // match: 0x00ECFC20
    void ProcessHealth(const Asura_ClientContainerInstance_Health *const pxHealth)
    {
        if (pxHealth->GetHealth() > 0.0f && !pxHealth->IsOff()) {

            m_bDamageable = true;
            SetDone();
        }
    }

    /* 0x0008 */ bool m_bDamageable;
};





// match: 0x00ECF8E0
bool Asura_ClientEntity_Container::IsDamageable() const
{
    if (!m_bIsDamageableInitialised) {

        m_bIsDamageableInitialised = true;
        m_bIsDamageable = false;

        ASURA_ASSERT(m_pxInstance, "Null client instance");
        if (m_pxInstance) {

            Asura_Container_ClientFunctor_IsDamageable xFunctor;
            m_pxInstance->Traverse(xFunctor);
            m_bIsDamageable = xFunctor.IsDamageable();
        }
    }

    return m_bIsDamageable;
}


// match: 0x00ECFD70
const Asura_ClientContainerInstance_Health *Asura_ClientEntity_Container::GetHealthInstance(unsigned int uUniqueID, bool *pbIsDamageable) const
{
    if (pbIsDamageable) {

        *pbIsDamageable = false;
    }

    if (m_pxInstance == NULL) return NULL;

    if (uUniqueID == uASURA_CONTAINER_UNIQUE_ID_INVALID) {

        return NULL;
    }



    const unsigned int uParentUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
    Asura_ClientContainerInstance_Collection *const pxCollection = m_pxInstance->FindFromUniqueID_Collection(uParentUniqueID);
    ASURA_ASSERTF(pxCollection, "Couldn't find parent collection (id = 0x%02x) for entity %u.", uUniqueID, GetGuid());
    if (pxCollection == NULL) return NULL;

    const Asura_ClientContainerInstance_Health *const pxHealth = pxCollection->FindHealth(false);
    if (pxHealth == NULL) {


        return NULL;
    }

    if (pbIsDamageable) {


        const Asura_ClientContainerInstance_Mesh *const pxHitMesh = m_pxInstance->FindFromUniqueID_Mesh(uUniqueID);
        if (pxHitMesh == NULL || pxHitMesh->IsIgnoreForDamage()) {


            return pxHealth;
        }

        if (!pxHealth->IsOff() && pxHealth->GetHealth() > 0.0f) {


            *pbIsDamageable = true;
        }
    }

    return pxHealth;
}


// match: 0x00ECFF50
bool Asura_ClientEntity_Container::IsDamageable(unsigned int uUniqueID) const
{
    bool bIsDamageable = false;
    GetHealthInstance(uUniqueID, &bIsDamageable);
    return bIsDamageable;
}
// match: 0x00ED0000
float Asura_ClientEntity_Container::GetHealth(unsigned int uUniqueID) const
{
    const Asura_ClientContainerInstance_Health *pxHealth = GetHealthInstance(uUniqueID, NULL);
    return pxHealth ? pxHealth->GetHealth() : 0.0f;
}
// match: 0x00ED00A0
float Asura_ClientEntity_Container::GetMaxHealth(unsigned int uUniqueID) const
{
    const Asura_ClientContainerInstance_Health *pxHealth = GetHealthInstance(uUniqueID, NULL);
    return pxHealth ? pxHealth->GetMaxHealth() : 0.0f;
}
// match: 0x00ED0140
float Asura_ClientEntity_Container::GetHealthPercent(unsigned int uUniqueID) const
{
    const Asura_ClientContainerInstance_Health *pxHealth = GetHealthInstance(uUniqueID, NULL);
    return pxHealth ? pxHealth->GetHealthPercent() : 100.0f;
}














// match: 0x00ED01E0
Asura_Container_ClientFunctor_ApplyImpulse::Asura_Container_ClientFunctor_ApplyImpulse(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirectionFromMsg, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, int iRigidBodyHandle) : m_xSourcePos(xSourcePos), m_xDirectionFromMsg(xDirectionFromMsg), m_xOffsetFromCentreOfMass(xOffsetFromCentreOfMass), m_xImpulseData(xImpulseData), m_iRigidBodyHandle(iRigidBodyHandle) { }
// match: 0x00ED02F0
void Asura_Container_ClientFunctor_ApplyImpulse::Process(Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == AsuraContainerClass_Mesh) {

        ProcessMesh(static_cast<Asura_ClientContainerInstance_Mesh *>(pxEntry));
    }
}
// match: 0x00ED0360
void Asura_Container_ClientFunctor_ApplyImpulse::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Mesh);
}
// match: 0x00ED03C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Container_ClientFunctor_ApplyImpulse::ProcessMesh(Asura_ClientContainerInstance_Mesh *pxEntry) {
    Asura_Physics_Object *pxPhysics = pxEntry->GetPhysicsObject();
    if (pxPhysics && pxPhysics->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC) {


        if (m_iRigidBodyHandle != -1 && pxPhysics->GetHandle() != m_iRigidBodyHandle) {

            return;
        }


        Asura_Vector_3 xDestPos = pxPhysics->GetCentreOfMass();
        Asura_Vector_3 xDirection;
        if (m_xDirectionFromMsg == Asura_Maths::ZeroVector3) {

            xDirection = xDestPos - m_xSourcePos;

        } else {

            xDirection = m_xDirectionFromMsg;
        }

        const float fLength = xDirection.Normalise();
        ASURA_ASSERT(fLength < 1.0e8f, "Very large length, probably due to bad data.");

        if (fLength > m_xImpulseData.GetFarRange()) {

            return;
        }

        const float fImpulsePower = m_xImpulseData.CalculateImpulsePower(fLength);

        if (fImpulsePower != 0.0f) {



            if (fLength == 0.0f) {

                xDirection = Asura_Vector_3(0.0f, 1.0f, 0.0f);
            }

            ApplyImpulse(pxEntry, xDirection * fImpulsePower, m_xOffsetFromCentreOfMass + xDestPos, m_xImpulseData.GetIgnoreMass());
        }
    }
}
// match: 0x00ED0790
void Asura_Container_ClientFunctor_ApplyImpulse::ApplyImpulse(Asura_ClientContainerInstance_Mesh *pxEntry, const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass)
{
    if (pxEntry) {

        pxEntry->ApplyImpulse(xImpulse, xPosition, bIgnoreMass);
    }
}







// match: 0x00ED0810
void Asura_ClientEntity_Container::ApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirectionFromMsg, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, int iRigidBodyHandle)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(0, "Only server can call ApplyLinearImpulseFromMsg!");
        return;
    }

    if (m_pxInstance) {

        Asura_Container_ClientFunctor_ApplyImpulse xFunctor(xSourcePos, xDirectionFromMsg, xOffsetFromCentreOfMass, xImpulseData, iRigidBodyHandle);
        m_pxInstance->Traverse(xFunctor);
    }
}















// match: 0x00ED0960
void Asura_ClientEntity_Container::ApplyLinearImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, unsigned int uUniqueID, bool bIgnoreMass, bool bCanTransfer)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(0, "Only server can call ApplyLinearImpulse!");
        return;
    }

    if (m_pxInstance == NULL) {

        return;
    }


    Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);



    if (bCanTransfer) {

        while (pxInstance && pxInstance->IsAttachedToMarker()) {

            bCanTransfer = false;

            Asura_ClientContainerInstance *pxParent = pxInstance->GetParent();
            if (pxParent && pxParent->GetClassification() == AsuraContainerClass_Attachment) {

                Asura_ClientContainerInstance_Attachment *pxAttachment = static_cast<Asura_ClientContainerInstance_Attachment *>(pxParent);
                if (pxAttachment->ShouldAttachToPhysicsObject()) {


                    Asura_ClientContainerInstance_Collection *pxGrandParent = pxInstance->GetParentCollection();
                    if (pxGrandParent) {

                        pxInstance = pxGrandParent->FindSharedPhysicsMesh();
                        break;
                    }

                } else {

                    Asura_ClientContainerInstance_Mesh *pxParentMesh = pxAttachment->GetParentMeshForMarker();
                    if (pxParentMesh) {


                        ASURA_ASSERT(pxParentMesh != pxInstance, "Attached to self in infinite loop!");
                        pxInstance = pxParentMesh;
                        continue;
                    }
                }
            }


            pxInstance = pxInstance->GetParentCollection();
        }
    }



    if (pxInstance == NULL && bCanTransfer) {


        const unsigned int uUniqueIDParent = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);

        Asura_ClientContainerInstance_Collection *pxCollectionInstance = m_pxInstance->FindFromUniqueID_Collection(uUniqueIDParent);
        if (pxCollectionInstance == NULL) {


            return;
        }

        if (pxCollectionInstance->IsAttachedToMarker()) {



            return;
        }


        const Asura_Container_Collection &xCollectionContainer = pxCollectionInstance->GetContainer();
        const unsigned int uChildNum = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(uUniqueID);

        const Asura_Container_Attachment *pxAttachment = NULL;
        const Asura_Container_Mesh *pxMesh = NULL;

        if (!xCollectionContainer.GetChildMesh(uChildNum, pxAttachment, pxMesh)) {

            return;
        }

        if (pxAttachment && pxAttachment->ShouldAttachToPhysicsObject()) { } else { // RULE-EXCEPTION: R17, the target jumps straight to the shared mesh lookup here




            if (pxAttachment && pxAttachment->GetMarkerPointHash()) return;



            else {

                if (pxMesh == NULL || !pxMesh->IsUsingSharedPhysics()) {

                    return;
                }
            }
        }
        pxInstance = pxCollectionInstance->FindSharedPhysicsMesh();
    }


    if (pxInstance && pxInstance->GetClassification() == AsuraContainerClass_Mesh) {

        Asura_ClientContainerInstance_Mesh *pxMesh = static_cast<Asura_ClientContainerInstance_Mesh *>(pxInstance);
        pxMesh->ApplyImpulse(xImpulse, xPosition, bIgnoreMass);
    }
}









// match: 0x00ED0E60
void Asura_ClientEntity_Container::ApplyRotationalImpulse(const Asura_Euler_3 &xImpulse, unsigned int uUniqueID, bool bIgnoreMass)
{
    if (!Asura_Network::IsServer()) {

        ASURA_ASSERT(0, "Only server can call ApplyRotationalImpulse!");
        return;
    }

    if (m_pxInstance == NULL) {

        return;
    }


    Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);


    if (pxInstance && pxInstance->GetClassification() == AsuraContainerClass_Mesh) {

        Asura_ClientContainerInstance_Mesh *pxMesh = static_cast<Asura_ClientContainerInstance_Mesh *>(pxInstance);
        pxMesh->ApplyRotationalImpulse(xImpulse, bIgnoreMass);
    }
}












// match: 0x00ED0F90
bool Asura_ClientEntity_Container::LinkAnimation_BoneRelativeObjectSpace(Asura_Animation *pxChildAnimation, const Asura_Vector_3 &xObjectSpacePos, const Asura_Quat &xObjectSpaceOri, int iBoneID, unsigned int uUniqueID, bool bDeleteWithParent)
{
    ASURA_ASSERT(pxChildAnimation, "Child animation is null, can't link.");
    if (pxChildAnimation == NULL) return false;

    if (uUniqueID == uASURA_CONTAINER_UNIQUE_ID_INVALID) {

        ASURA_ASSERTF(0, "Can't link anim to container. Invalid Unique ID (parent entity %u)", GetGuid());
        return false;
    }




    ASURA_ASSERT(!bDeleteWithParent, "bDeleteWithParent is not fully supported!");

    if (m_pxInstance) {

        Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
        if (pxInstance) {

            Asura_Animation *pxParentAnimation = pxInstance->GetAnimation();


            if (pxParentAnimation && pxParentAnimation->GetSkin(0) && pxParentAnimation->GetSkin(0)->NumberOfBones > iBoneID) {






                const bool bOk = pxParentAnimation->LinkAnimation_BoneRelativeObjectSpace(pxChildAnimation, xObjectSpacePos, xObjectSpaceOri, iBoneID, bDeleteWithParent, NULL);

                if (bOk && !bDeleteWithParent) {




                    Asura_Container_LinkedAnim_Data xTemp(pxChildAnimation, xObjectSpacePos, xObjectSpaceOri, iBoneID, uUniqueID);
                    m_xLinkedAnimStorage.Push_Front(xTemp);
                }
                return bOk;
            }
        }
    }

    ASURA_ASSERTF(false, "Failed to link to child entity %u.", GetGuid());
    return false;
}
// match: 0x00ED1420
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_AnimationAttachment_Animation *Asura_ClientEntity_Container::LinkAnimation(Asura_Animation *pxChildAnimation, unsigned int uMarker)
{
    ASURA_ASSERT(pxChildAnimation, "Child animation is null, can't link.");
    if (pxChildAnimation == NULL) return NULL;

    if (m_pxInstance) {

        Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindByMarker(uMarker);
        if (pxInstance) {

            Asura_Animation *pxParentAnimation = pxInstance->GetAnimation();
            if (pxParentAnimation) {

                Asura_AnimationAttachment_Animation *pxAttachment = new Asura_AnimationAttachment_Animation(pxChildAnimation, false);

                if (pxAttachment->LinkAttachment(pxParentAnimation, uMarker, false)) {

                    pxInstance->OnAttachedTo();

                    Asura_Container_LinkedAnim_Data xTemp(pxChildAnimation, uMarker, pxAttachment);
                    m_xLinkedAnimStorage.Push_Front(xTemp);
                    return pxAttachment;

                } else {

                    delete pxAttachment;
                }
            }
        }
    }

    ASURA_ASSERTF(false, "Failed to link to child entity %u.", GetGuid());
    return NULL;
}




// vtable: 0x0195D904
class Asura_Container_ClientFunctor_UnlinkAnimation : public Asura_Container_ClientFunctor_NonConst {
public:
    // match: 0x00ED1A50
    Asura_Container_ClientFunctor_UnlinkAnimation(Asura_Animation *pxAnimationToUnlink) : m_pxAnimationToUnlink(pxAnimationToUnlink), m_bUnlinked(false) { }
    // match: 0x00ED1AD0
    virtual void Process(Asura_ClientContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == AsuraContainerClass_Mesh) {

            ProcessMesh(static_cast<Asura_ClientContainerInstance_Mesh *>(pxEntry));
        }
    }
    // match: 0x00ED1B40
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
    {
        xFlags.Reset(AsuraContainerClass_Mesh);
    }
    // match: 0x00ED1BA0
    bool WasUnlinkedSuccessfully() const { return m_bUnlinked; }
protected:
    // match: 0x00ED1BE0
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *pxMesh)
    {


        Asura_Animation *pxAnimation = pxMesh->GetAnimation();
        if (pxAnimation && pxAnimation->UnlinkAnimation(m_pxAnimationToUnlink)) {


            m_bUnlinked = true;
            SetDone();
        }
    }
private:
    /* 0x0008 */ Asura_Animation *m_pxAnimationToUnlink;
    /* 0x000C */ bool m_bUnlinked;
};




// match: 0x00ED1850
bool Asura_ClientEntity_Container::UnlinkAnimation(Asura_Animation *pxAnimationToUnlink)
{
    if (pxAnimationToUnlink == NULL) return false;


    Asura_Container_LinkedAnim_Data xTemp(pxAnimationToUnlink);
    m_xLinkedAnimStorage.Remove(xTemp);


    if (m_pxInstance) {

        Asura_Container_ClientFunctor_UnlinkAnimation xFunctor(pxAnimationToUnlink);
        m_pxInstance->Traverse(xFunctor);
        return xFunctor.WasUnlinkedSuccessfully();
    }
    return false;
}





// vtable: 0x0195DA24
class Asura_Container_ClientFunctor_RelinkAnimation : public Asura_Container_ClientFunctor_NonConst {
public:


    // match: 0x00ED2470
    Asura_Container_ClientFunctor_RelinkAnimation(Asura_Container_LinkedAnim_Data *pxData, bool bCanChangeBoneID) : m_pxData(pxData), m_bRelinked(false), m_bCanChangeBoneID(bCanChangeBoneID) { }
    // match: 0x00ED24F0
    virtual void Process(Asura_ClientContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == AsuraContainerClass_Mesh) {

            ProcessMesh(static_cast<Asura_ClientContainerInstance_Mesh *>(pxEntry));
        }
    }
    // match: 0x00ED2560
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
    {
        xFlags.Reset(AsuraContainerClass_Mesh);
    }
    // match: 0x00ED25C0
    bool WasRelinkedSuccessfully() const { return m_bRelinked; }
protected:
    // match: 0x00ED2600
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *pxMesh)
    {

        Asura_Animation *pxParentAnimation = pxMesh->GetAnimation();
        if (pxParentAnimation == NULL) return;
        if (!pxParentAnimation->GetSkin(0)) return;

        int iBone = m_pxData->m_iBoneID;

        if (iBone >= pxParentAnimation->GetSkin(0)->NumberOfBones) {


            if (!m_bCanChangeBoneID) {

                return;
            }


            iBone = 0;
        }





        const bool bOk = pxParentAnimation->LinkAnimation_BoneRelativeObjectSpace(m_pxData->m_pxLinkedAnimation, m_pxData->m_xObjectSpacePos, m_pxData->m_xObjectSpaceOri, iBone, false, NULL);
        ASURA_ASSERT(bOk, "Failed to relink animation.");
        if (bOk) {


            m_pxData->m_uUniqueID = pxMesh->GetUniqueID();
            m_pxData->m_iBoneID = iBone;
            m_bRelinked = true;
            SetDone();
        }
    }
private:
    /* 0x0008 */ Asura_Container_LinkedAnim_Data *m_pxData;
    /* 0x000C */ bool m_bRelinked;
    /* 0x000D */ const bool m_bCanChangeBoneID;
};






// match: 0x00ED1D40
void Asura_ClientEntity_Container::RestoreLinkedAnim(Asura_Container_LinkedAnim_Data *pxData)
{
    if (pxData == NULL || pxData->m_pxLinkedAnimation == NULL) return;

    if (pxData->m_uMarker != 0 && pxData->m_pxAttachment != NULL) {

        if (pxData->m_pxLinkedAnimation->GetParent()) {


            return;
        }
        bool bRelinked = false;
        if (m_pxInstance) {

            Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindByMarker(pxData->m_uMarker);
            if (pxInstance) {

                Asura_Animation *pxParentAnimation = pxInstance->GetAnimation();
                if (pxParentAnimation) {

                    bRelinked = pxData->m_pxAttachment->LinkAttachment(pxParentAnimation, pxData->m_uMarker, false);
                    if (bRelinked && Asura_Network::IsServer()) {


                        Asura_ServerEntity_PhysicalObject *pxServerAttached = Asura_ServerEntity_PhysicalObject::FindEntity(pxData->m_pxLinkedAnimation->GetParentEntityGUID());
                        if (pxServerAttached) {


                            if (pxServerAttached->GetParentGuid() == GetGuid() && pxServerAttached->HasAttachedWithPhysicsFlag()) {

                                pxServerAttached->SetPhysicsObjectHandleToIgnore(GetPhysicsObjectHandleByMarker(pxData->m_uMarker));
                            }
                        }
                    }
                }
            }
        }
        ASURA_ASSERTF(bRelinked, "Failed to relink animation for container entity %u", GetGuid());
        return;
    }

    const unsigned int uUniqueID = pxData->m_uUniqueID;
    if (uUniqueID == uASURA_CONTAINER_UNIQUE_ID_INVALID) {

        ASURA_ASSERTF(0, "Invalid Unique ID (container entity %u)", GetGuid());
        return;
    }

    bool bRelinked = false;


    Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
    if (pxInstance) {


        Asura_Animation *const pxParentAnimation = pxInstance->GetAnimation();
        ASURA_ASSERTF(pxParentAnimation, "Null animation for container entity %u, unique ID %u)", GetGuid(), uUniqueID);
        if (pxParentAnimation) {

            for (Asura_AnimationAttachment *pxAttach = pxParentAnimation->GetFirstAttachment();
                 pxAttach != NULL;
                 pxAttach = pxAttach->GetNextAttachment()) {

                Asura_Animation *pxAttachedAnim = pxAttach->GetAttachedAnimation();
                if (pxAttachedAnim == pxData->m_pxLinkedAnimation) {


                    return;
                }
            }




            if (pxParentAnimation->GetSkin(0) && pxParentAnimation->GetSkin(0)->NumberOfBones > pxData->m_iBoneID) {





                bRelinked = pxParentAnimation->LinkAnimation_BoneRelativeObjectSpace(pxData->m_pxLinkedAnimation, pxData->m_xObjectSpacePos, pxData->m_xObjectSpaceOri, pxData->m_iBoneID, false, NULL);
            }
        }
    }




    if (!bRelinked) {



        const unsigned int uParentUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
        Asura_ClientContainerInstance *pxCollectionInstance = m_pxInstance->FindFromUniqueID(uParentUniqueID);
        if (pxCollectionInstance) {

            {

                Asura_Container_ClientFunctor_RelinkAnimation xFunctor(pxData, false);
                pxCollectionInstance->Traverse(xFunctor);
                bRelinked = xFunctor.WasRelinkedSuccessfully();
            }

            if (!bRelinked) {


                Asura_Container_ClientFunctor_RelinkAnimation xFunctor(pxData, true);
                pxCollectionInstance->Traverse(xFunctor);
                bRelinked = xFunctor.WasRelinkedSuccessfully();
            }
        }
    }

    ASURA_ASSERTF(bRelinked, "Failed to relink animation for container entity %u, unique ID %u", GetGuid(), uUniqueID);
}



// match: 0x00ED2870
const Asura_ContainerStateMachine *Asura_ClientEntity_Container::GetContainerStateMachine() const
{
    const Asura_Container *pxContainer = Asura_Container_System::FindContainer(m_uContainerHash);
    if (pxContainer && pxContainer->GetClassification() == AsuraContainerClass_Collection) {

        const Asura_Container_Collection *pxCollection = static_cast<const Asura_Container_Collection *>(pxContainer);
        return &pxCollection->GetStateMachine();
    }

    return NULL;
}










// match: 0x00ED2900
Asura_Physics_Object *Asura_ClientEntity_Container::GetPhysicsObject_Internal(unsigned int uUniqueID) const
{
    if (uUniqueID == uASURA_CONTAINER_UNIQUE_ID_INVALID) {


        return NULL;
    }

    if (m_pxInstance) {

        Asura_ClientContainerInstance_Mesh *pxMeshInstance = m_pxInstance->FindFromUniqueID_Mesh(uUniqueID);
        if (pxMeshInstance) {

            return pxMeshInstance->GetPhysicsObject();
        }
    }
    return NULL;
}




// match: 0x00ED29A0
const Asura_Container_PhysicsBlock *Asura_ClientEntity_Container::GetStoredPhysicsData(unsigned int uUniqueID) const
{

    const Asura_Container_PhysicsBlock *pxStored = m_xPhysicsBlockStorage.Find(uUniqueID);
    if (pxStored) {

        return pxStored;
    }


    if (m_pxInstance == NULL) return NULL;
    if (uUniqueID == 0) return NULL;

    const unsigned int uParentID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);

    const Asura_Container_PhysicsBlock *const pxStoredParent = m_xPhysicsBlockStorage.Find(uParentID);

    if (pxStoredParent && UsesParentStoredPhysicsData(uUniqueID)) {

        return pxStoredParent;
    }

    return NULL;
}




// match: 0x00ED2A90
Asura_Container_PhysicsBlock *Asura_ClientEntity_Container::GetStoredPhysicsData(unsigned int uUniqueID)
{

    Asura_Container_PhysicsBlock *pxStored = m_xPhysicsBlockStorage.Find(uUniqueID);
    if (pxStored) {

        return pxStored;
    }


    if (m_pxInstance == NULL) return NULL;
    if (uUniqueID == 0) return NULL;

    const unsigned int uParentID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);

    Asura_Container_PhysicsBlock *const pxStoredParent = m_xPhysicsBlockStorage.Find(uParentID);

    if (pxStoredParent && UsesParentStoredPhysicsData(uUniqueID)) {

        return pxStoredParent;
    }

    return NULL;
}


// match: 0x00ED2B80
Asura_AVector3 Asura_ClientEntity_Container::GetCentreOfMass(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics) {


        return pxPhysics->GetCentreOfMass();
    }


    Asura_Vector_3 xPosition(GetPosition(uUniqueID));
    return Asura_AVector3(xPosition);
}

// match: 0x00ED2DF0
const Asura_Vector_3 &Asura_ClientEntity_Container::GetPosition(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics) {


        return pxPhysics->GetPosition();
    }


    const Asura_Container_PhysicsBlock *pxStored = GetStoredPhysicsData(uUniqueID);
    if (pxStored) {

        if (pxStored->m_pxPosOri) {

            return pxStored->m_pxPosOri->m_xPosition;
        }
        if (pxStored->m_pxInterpolator) {


            return pxStored->m_pxInterpolator->GetLastReportedPosition();
        }
    }


    return GetCurrentPosition();
}
// match: 0x00ED2ED0
const Asura_Matrix_3x3 &Asura_ClientEntity_Container::GetOrientation(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    return pxPhysics ? pxPhysics->GetOrientation() : Asura_Maths::IdentityMatrix3x3;
}
// match: 0x00ED2F70
const Asura_Vector_3 &Asura_ClientEntity_Container::GetImpulse(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    return pxPhysics ? pxPhysics->GetLinImpulse() : Asura_Maths::ZeroVector3;
}
// match: 0x00ED3010
const Asura_Vector_3 &Asura_ClientEntity_Container::GetVelocity(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics) {


        return pxPhysics->GetLinVelocity();
    }
    return Asura_Maths::ZeroVector3;
}
// match: 0x00ED3090
void Asura_ClientEntity_Container::GetAngVelocity(unsigned int uUniqueID, Asura_Vector_3 &xAng) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics) {

        Asura_Vector_3 xLin;
        pxPhysics->GetVelocities(xLin, xAng);
        return;
    }
    xAng = Asura_Maths::ZeroVector3;
}
// match: 0x00ED3160
bool Asura_ClientEntity_Container::IsPhysicsObjectIgnored(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    return pxPhysics ? pxPhysics->IsIgnore() : true;
}
// match: 0x00ED31F0
int Asura_ClientEntity_Container::GetPhysicsObjectHandle(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    return pxPhysics ? pxPhysics->GetHandle() : -1;
}
// match: 0x00ED3280
int Asura_ClientEntity_Container::GetPhysicsObjectHandleByMarker(unsigned int uMarker) const
{
    Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindByMarker(uMarker);
    if (pxInstance) {

        return GetPhysicsObjectHandle(pxInstance->GetUniqueID());
    }
    return -1;
}

// match: 0x00ED3320
float Asura_ClientEntity_Container::GetInvMass(unsigned int uUniqueID, bool bReturnEffectiveValue) const
{
    const Asura_Physics_Object *const pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics) {

        return pxPhysics->GetInvMass(bReturnEffectiveValue);
    }


    return bReturnEffectiveValue ? 0.0f : 1.0f;
}





// match: 0x00ED33D0
bool Asura_ClientEntity_Container::GetMarkerLocationFromHash(unsigned int uUniqueID, unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient, bool bWorldSpace) const
{
    if (m_pxInstance) {

        const Asura_ClientContainerInstance *pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
        if (pxInstance) {

            Asura_Animation *pxAnim = pxInstance->GetAnimation();
            if (pxAnim) {

                return pxAnim->GetMarkerLocationFromHash(uMarkerHash, pxOutputPosition, pxOutputOrient, bWorldSpace, -1);
            }
        }
    }

    return false;
}






// match: 0x00ED34A0
void Asura_ClientEntity_Container::HandleEvents()
{
    if (m_pxInstance) {


        InitialiseEventContext();


        m_xInterface.HandleEvents(m_xHandleEventContexts);
    }
}



// match: 0x00ED3520
void Asura_ClientEntity_Container::InitialiseEventContext()
{
    if (m_xHandleEventContexts.IsEmpty()) {



        Asura_EventContext_ClientEntityContainer *pxNewContext_ClientEntityContainer;

        if (m_xHandleEventContexts.Create(pxNewContext_ClientEntityContainer)) {

            pxNewContext_ClientEntityContainer->SetEntity(*this);
        }

        Asura_EventContext_ClientContainerInstance_Collection *pxNewContext_ClientContainerInstance_Collection;
        if (m_xHandleEventContexts.Create(pxNewContext_ClientContainerInstance_Collection)) {

            pxNewContext_ClientContainerInstance_Collection->SetInstance(m_pxInstance);
        }


        Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
        m_xHandleEventContexts.Create(pxContext_UniqueID);


        Asura_EventContext_Container_MeshAnimFinished *pxContext_MeshContainerHash = NULL;
        m_xHandleEventContexts.Create(pxContext_MeshContainerHash);
    }
}



// match: 0x00ED3730
bool Asura_ClientEntity_Container::UsesParentStoredPhysicsData(unsigned int uUniqueID) const
{
    const unsigned int uParentID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);

    const Asura_ClientContainerInstance_Collection *pxCollectionInstance = m_pxInstance->FindFromUniqueID_Collection(uParentID);
    if (pxCollectionInstance == NULL) return false;

    const Asura_Container_Collection &xCollection = pxCollectionInstance->GetContainer();
    const Asura_Container_Attachment *pxAttachment = NULL;
    const Asura_Container_Mesh *pxMesh = NULL;
    const unsigned int uChildNum = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(uUniqueID);

    if (xCollection.GetChildMesh(uChildNum, pxAttachment, pxMesh)) {

        if (pxAttachment && pxAttachment->GetMarkerPointHash()) {

            return false;
        }


        if (pxMesh && pxMesh->IsUsingSharedPhysics()) {

            return true;
        }
    }

    return false;
}

// vtable: 0x0195DA58
class AnyMeshRendered_Functor : public Asura_Container_ClientFunctor {
public:
    // match: 0x00ED39E0
    AnyMeshRendered_Functor() : m_bResult(false) { }
    // match: 0x00ED3A50
    virtual void Process(const Asura_ClientContainerInstance *pxEntry)
    {
        Asura_Animation *pxAnim = pxEntry->GetAnimation();
        if (pxAnim) {

            if (pxAnim->GetLastRenderedFrameStamp() == Asura_Timers::GetFrameNumber()) {

                m_bResult = true;
            }
        }
    }
    // match: 0x00ED3AE0
    bool GetResult() const { return m_bResult; }
private: /* 0x0008 */ bool m_bResult;
};
// match: 0x00ED38A0
bool Asura_ClientEntity_Container::WasRenderedThisFrame() const
{
    AnyMeshRendered_Functor xFunctor;
    if (GetClientInstanceRoot()) {

        GetClientInstanceRoot()->Traverse(xFunctor);
        return xFunctor.GetResult();
    }
    return Asura_Entity_Renderable::WasRenderedThisFrame();
}





// match: 0x00ED3BE0
void Asura_Container_ClientFunctor_FindPhysicsHandle::ProcessMesh(const Asura_ClientContainerInstance_Mesh *pxEntry)
{

    const Asura_Container_Mesh &xMesh = pxEntry->GetContainer();
    if (xMesh.GetMeshGroupHash() == m_uMeshGroupHash) {


        const Asura_Physics_Object *pxPhysics = pxEntry->GetPhysicsObject();


        if (pxPhysics && !pxPhysics->IsIgnore() && pxPhysics->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC) {

            m_iHandle = pxPhysics->GetHandle();
            if (m_iFirstHandle == -1) {

                m_iFirstHandle = m_iHandle;
            }
        }
    }
}




// match: 0x00ED3CB0
void Asura_ClientEntity_Container::SetDisableShadows(bool bSet)
{
    if (bSet) {

        m_uOverallRenderFlags |= 0x40000000;

    } else {

        m_uOverallRenderFlags &= ~0x40000000;
    }
}
// match: 0x00ED3D30
void Asura_ClientEntity_Container::SetDisableCSMShadows(bool bSet)
{
    if (bSet) {

        m_uOverallRenderFlags |= 0x20000000;

    } else {

        m_uOverallRenderFlags &= ~0x20000000;
    }
}
