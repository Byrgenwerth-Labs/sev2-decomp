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


























// data: 0x01BA493C
Asura_ContainerRegisterClientEntity<Asura_ClientEntity_Container> xRegisterClientEntity(false);










// match: 0x00EC90C0
Asura_Container_PhysicsBlock::Asura_Container_PhysicsBlock()
    : m_pxInterpolator(NULL), m_pxPosOri(NULL), m_uUniqueID(uASURA_CONTAINER_UNIQUE_ID_INVALID), m_pxPhysics(NULL), m_bPhysicsObjectCullingAllowed(false)
{
}
// match: 0x00EC9140
Asura_Container_PhysicsBlock::~Asura_Container_PhysicsBlock()
{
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
#if 0








// match: 0x00ECA910
// Asura_ClientEntity_Container::Asura_ClientEntity_Container
Asura_ClientEntity_Container::Asura_ClientEntity_Container()
    : Asura_Entity_Renderable(83), m_uContainerHash(0u), m_pxInstance(NULL), m_xPFXCollisionPlaneNormal(0.0f, -1.0f, 0.0f), m_xPFXCollisionPlaneOffset(Asura_Maths::ZeroVector3), m_xHandleEventContexts(2u)
{
    // pdbx: partial lift (23 of 135 instructions unrecognised)
    // unrec +0x002D: cmp dword ptr [ebp + 8], 0
    // unrec +0x0031: je 0xeca969
    // unrec +0x0036: mov dword ptr [eax + 4], 0x195d348
    // unrec +0x004D: call 0xae0888
    // unrec +0x0052: or dword ptr [ebp - 0xd4], 1
    // unrec +0x0071: mov ecx, dword ptr [eax + 4]
    // unrec +0x0074: mov edx, dword ptr [ecx + 4]
    // unrec +0x007A: mov dword ptr [eax + edx + 4], 0x195d278
    // unrec +0x0085: mov ecx, dword ptr [eax + 4]
    // unrec +0x0088: mov edx, dword ptr [ecx + 4]
    // unrec +0x008B: sub edx, 0x12c
    // unrec +0x0094: mov ecx, dword ptr [eax + 4]
    // unrec +0x0097: mov eax, dword ptr [ecx + 4]
    // unrec +0x009D: mov dword ptr [ecx + eax], edx
    m_fStateTimeStamp = 0.0f;
    m_uFlags = 0u;
    m_uOverallRenderFlags = 0u;
    Asura_ClientEntity_Container::s_xList.AddToList(this, true);
    m_xInputState.Reset();
    // unrec +0x019D: mov ecx, dword ptr [eax + 4]
    // unrec +0x01A0: mov edx, dword ptr [ecx + 4]
    // unrec +0x01A6: lea ecx, [eax + edx + 4]
    // unrec +0x01AA: call 0xb249d4
    // unrec +0x01AF: push eax
    // unrec +0x01B9: call 0xafcd99
    // unrec +0x01BE: push ecx
    // unrec +0x01BF: push esp
    // unrec +0x01D4: call 0xae6c60
    m_xInterface.SetEventContext(&m_xHandleEventContexts);
    m_xInterface.SetClientEntity(this);
    if (m_pxPosAndOriInterpolator != NULL) {
        if (m_pxPosAndOriInterpolator != NULL) {
        } else {
        }
        m_pxPosAndOriInterpolator = NULL;
    }
} // pdbx: the closing brace's line entry is line 533
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::~Asura_ClientEntity_Container is line 536, but line 551 is the first free one
// match: 0x00ECADE0
// Asura_ClientEntity_Container::~Asura_ClientEntity_Container
Asura_ClientEntity_Container::~Asura_ClientEntity_Container()
{
    // pdbx: partial lift (12 of 48 instructions unrecognised)
    // unrec +0x0026: mov dword ptr [eax - 0x130], 0x195d2e8
    // unrec +0x0033: mov ecx, dword ptr [eax - 0x12c]
    // unrec +0x0039: mov edx, dword ptr [ecx + 4]
    // unrec +0x003F: mov dword ptr [eax + edx - 0x12c], 0x195d278
    // unrec +0x004D: mov ecx, dword ptr [eax - 0x12c]
    // unrec +0x0053: mov edx, dword ptr [ecx + 4]
    // unrec +0x0056: sub edx, 0x12c
    // unrec +0x005F: mov ecx, dword ptr [eax - 0x12c]
    // unrec +0x0065: mov eax, dword ptr [ecx + 4]
    // unrec +0x006B: mov dword ptr [ecx + eax - 0x130], edx
    // unrec +0x0080: call 0xae97a8
    // unrec +0x008E: call 0xb17838
} // pdbx: the closing brace's line entry is line 540
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::HandleMessage is line 546, but line 570 is the first free one
// match: 0x00ECAF30
// Asura_ClientEntity_Container::HandleMessage
bool Asura_ClientEntity_Container::HandleMessage(const Asura_Message *pxMessage)
{
    // pdbx: partial lift (43 of 411 instructions unrecognised)
    static unsigned char ucIgnore;
    const Asura_Message_Container_Create *pxData;
    const bool bSetupOK;
    ASURA_ASSERT(pxMessage, "Null message");
    if (pxMessage == NULL) {
        return false;
    }
    if (pxMessage->GetMsgID() - 104 <= 107) {
        // unrec +0x00AD: movzx eax, byte ptr [edx + 0xecb604]
        // unrec +0x00B4: jmp dword ptr [eax*4 + 0xecb5d4]
        pxData = pxMessage->GetData();
        ASURA_ASSERT(pxData, "Null message data pointer");
        if (pxData != NULL) {
            Asura_Container_Create_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
            xStream.SetPosition(52u);
            // unrec +0x0146: push ecx
            // unrec +0x0147: fstp dword ptr [esp]
            // unrec +0x015A: call 0xaf654d
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter) {
                if (xStream.GetMemorySize() != xStream.GetPosition()) {
                    bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 546 + 21, "xStream.GetMemorySize() == xStream.GetPosition()", &ucIgnore);
                    if (bSetupOK) {
                        // unrec +0x01D3: mov ecx, dword ptr [eax - 0x12c]
                        // unrec +0x01D9: mov edx, dword ptr [ecx + 4]
                        // unrec +0x01DF: lea ecx, [eax + edx - 0x12c]
                        // unrec +0x01E6: call 0xb249d4
                        // unrec +0x01EB: push eax
                        // unrec +0x01F1: call 0xaff8c8
                        // unrec +0x01F9: movzx ecx, al
                        // unrec +0x01FC: test ecx, ecx
                        // unrec +0x01FE: je 0xecb131
                        // unrec +0x0200: int3
                    }
                }
            }
        }
        return true;
        pxData = pxMessage->GetData();
        ASURA_ASSERT(pxData, "Null message data pointer");
        if (pxData != NULL) {
            // unrec +0x0273: push ecx
            // unrec +0x0274: fstp dword ptr [esp]
            // unrec +0x0283: call 0xb1904d
        }
        return true;
        pxData = pxMessage->GetData();
        ASURA_ASSERT(pxData, "Null message data pointer");
        if (pxData != NULL) {
            // unrec +0x02F2: push ecx
            // unrec +0x02F3: fstp dword ptr [esp]
            // unrec +0x0302: call 0xafb061
        }
        return true;
        pxData = pxMessage->GetData();
        ASURA_ASSERT(pxData, "Null message data pointer");
        if (pxData != NULL) {
            // unrec +0x037A: push ecx
            // unrec +0x037B: fstp dword ptr [esp]
            // unrec +0x038D: call 0xb17f13
        }
        return true;
        pxData = pxMessage->GetData();
        ASURA_ASSERT(pxData, "Null message data pointer");
        if (pxData != NULL) {
            // unrec +0x0405: push ecx
            // unrec +0x0406: fstp dword ptr [esp]
            // unrec +0x0428: call 0xaf7484
        }
        return true;
        pxData = pxMessage->GetData();
        ASURA_ASSERT(pxData, "Null message data pointer");
        if (pxData != NULL) {
            // unrec +0x04AA: call 0xb0b123
        }
        return true;
        pxData = pxMessage->GetData();
        ASURA_ASSERT(pxData, "Null message data pointer");
        if (pxData != NULL) {
            // unrec +0x0522: push ecx
            // unrec +0x0523: fstp dword ptr [esp]
            // unrec +0x0536: call 0xb08360
        }
        return true;
        // unrec +0x054A: push ecx
        // unrec +0x054B: fstp dword ptr [esp]
        // unrec +0x0557: call 0xaf1606
        return true;
        // unrec +0x056E: call 0xb17de2
        return true;
        // unrec +0x0585: call 0xb17de2
        return true;
        pxData = pxMessage->GetData();
        if (pxData != NULL) {
            Asura_Vector_3 xPosition;
            Asura_Matrix_3x3 xOrientM;
            pxData->GetPosition(xPosition);
            pxData->GetOrientation(xOrientM);
            // unrec +0x05FE: mov eax, dword ptr [edx - 0x130]
            // unrec +0x0604: mov edx, dword ptr [eax + 0x10]
            // unrec +0x0607: call edx
        }
        return true;
    }




    // unrec +0x061B: mov edx, dword ptr [ecx - 0x12c]
    // unrec +0x0621: mov eax, dword ptr [edx + 4]
    // unrec +0x0627: lea ecx, [ecx + eax - 0x12c]
    // unrec +0x062E: call 0xb1cc75
} // pdbx: the closing brace's line entry is line 686
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::SendRequestCreateMessage is line 692, but line 689 is the first free one
// match: 0x00ECB9E0
// Asura_ClientEntity_Container::SendRequestCreateMessage
void Asura_ClientEntity_Container::SendRequestCreateMessage(unsigned int uGuid)
{
    // pdbx: partial lift (1 of 55 instructions unrecognised)
    Asura_Message *pxRequestMsg;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    if (uGuid < 1000u) {
        AsuraAssert_CheckForInitialise();
        if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 692 + 3, "0", &ucIgnore);
            if (bSetupOK) {
                if (Asura_AssertfFired("Invalid guid for create request (%u)", uGuid)) {
                    // unrec +0x008A: int3
                }
            }
        }
        return;
    }
    pxRequestMsg = Asura_Network::CreateMessage(156, 0u, 83, NULL);
    if (pxRequestMsg != NULL) {
        pxRequestMsg->SetToGuid(uGuid);
        pxRequestMsg->SetFromGuid(Asura_Network::GetClientID());
        Asura_Network::Send(pxRequestMsg, true, true);
    }
} // pdbx: the closing brace's line entry is line 706
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::CreateFromCreateMessage is line 713, but line 717 is the first free one
// match: 0x00ECBB00
// Asura_ClientEntity_Container::CreateFromCreateMessage
Asura_Entity *Asura_ClientEntity_Container::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    // pdbx: partial lift (12 of 113 instructions unrecognised)
    Asura_ClientEntity_Container *pxClient;
    ASURA_ASSERT(pxMessage, "Null message pointer");
    if (pxMessage == NULL) {
        return NULL;
    }
    if (pxMessage->GetMsgID() != 153) {
        ASURA_ASSERT(0, "Wrong msg ID!");
        return NULL;
    }
    if (!pxMessage->GetData()) {
        ASURA_ASSERT(0, "Null message data pointer");
        return NULL;
    }
    pxClient = Asura_ContainerRegistry::CreateClientEntity();
    if (pxClient != NULL) {
        // unrec +0x014F: mov edx, dword ptr [ecx + 4]
        // unrec +0x0152: mov eax, dword ptr [edx + 4]
        // unrec +0x0158: mov edx, dword ptr [ecx + 4]
        // unrec +0x015B: mov ecx, dword ptr [edx + 4]
        // unrec +0x0161: lea ecx, [edx + ecx + 4]
        // unrec +0x0168: mov eax, dword ptr [edx + eax + 4]
        // unrec +0x016C: mov edx, dword ptr [eax + 0x10]
        // unrec +0x016F: call edx
        if (pxClient == NULL) {
        } else {
            // unrec +0x018D: mov ecx, dword ptr [eax + 4]
            // unrec +0x0190: mov edx, dword ptr [ecx + 4]
            // unrec +0x0196: lea ecx, [eax + edx + 4]
            // unrec +0x019A: mov dword ptr [ebp - 0xd0], ecx
        }
        return NULL;
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 738
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::PreStateChange is line 745, but line 757 is the first free one
// match: 0x00ECBD30
// Asura_ClientEntity_Container::PreStateChange
void Asura_ClientEntity_Container::PreStateChange()
{
    Asura_Container_System::SetDoingStateChange(true);
} // pdbx: the closing brace's line entry is line 747
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::PostStateChange is line 754, but line 764 is the first free one
// match: 0x00ECBD90
// Asura_ClientEntity_Container::PostStateChange
void Asura_ClientEntity_Container::PostStateChange()
{
    Asura_Container_System::SetDoingStateChange(false);
} // pdbx: the closing brace's line entry is line 756
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::CreateInstance is line 762, but line 771 is the first free one
// match: 0x00ECBDF0
// Asura_ClientEntity_Container::CreateInstance
void Asura_ClientEntity_Container::CreateInstance()
{
    // pdbx: partial lift (14 of 272 instructions unrecognised)
    int iNumDynamicPhysics;
    const bool bTurnOff;
    const bool bShouldUpdate;
    Asura_ContainerInstance_Properties xData;
    m_xPhysicsBlockStorage.ResetPhysicsBlocks();
    bTurnOff = m_xInputState.IsOff();
    if (m_pxInstance != NULL) {
        if (m_pxInstance->GetContainerHash() == m_uContainerHash) {
            if (bTurnOff) {
                PreStateChange();
                DestroyInstance();
                PostStateChange();
            }
            if (m_pxInstance == NULL && !bTurnOff) {
                m_pxInstance = Asura_Container_System::CreateClientInstance(m_uContainerHash, m_xInterface, NULL);
                if (m_pxInstance != NULL) {
                    CopyFloatParamToInstance();
                }
            }
            m_xInterface.SetRootInstance(m_pxInstance);
            iNumDynamicPhysics = 0;
            if (m_pxInstance != NULL) {



                PreStateChange();
                m_pxInstance->ChangeState(m_xInputState);


                CopyFloatParamToInstance();
                CopySharedMeshCachedDataToInstance();
                PostStateChange();


                // unrec +0x0147: mov ecx, dword ptr [eax + 4]
                // unrec +0x014A: mov edx, dword ptr [ecx + 4]
                // unrec +0x0150: lea ecx, [eax + edx + 4]
                // unrec +0x0154: call 0xb249d4
                // unrec +0x0159: push eax
                // unrec +0x0161: call 0xb0ce47
                m_pxInstance->Initialise(NULL, xData);
                m_pxInstance->TeleportAndInitialise(GetCurrentPosition(), GetCurrentOrientation());
                m_uFlags = m_uFlags & 0xFFFFFFFE | xData.m_iNumRenderShadow > 0 & 1;
                m_uFlags = m_uFlags & 0xFFFFFFFD | (xData.m_iNumLOS > 0 & 1) << 1;
                m_uFlags = m_uFlags & 0xFFFFFFEF | (0u < xData.m_uNumHealthInstances & 1) << 4;
                iNumDynamicPhysics = xData.m_iNumDynamicPhysics;


                if (0u != xData.m_uNumHealthInstances) {

                    AddToLineOfSightList();

                } else {

                    RemoveFromLineOfSightList();
                }

                // unrec +0x0283: jne 0xecc09f


                m_uFlags = m_uFlags & 0xFFFFFFFB;
                m_uFlags = m_uFlags | 8;


            } else {

                RemoveFromLineOfSightList();


                m_uFlags = 0u;
            }


            if (!Asura_Network::IsServer() && iNumDynamicPhysics > 0) {
            } else {
            }
            bShouldUpdate = false;
            if (IsUpdateable() != bShouldUpdate) {
                if (bShouldUpdate) {
                    Asura_Entity_Client::AddToUpdateableClientList(this);
                } else {

                    Asura_Entity_Client::RemoveFromUpdateableClientList(this);
                }
            }





            if (m_pxInstance != NULL) {
                if (m_xLinkedAnimStorage.Size() > 0) {
                    // unrec +0x0347: mov ecx, dword ptr [eax + 4]
                    // unrec +0x034A: mov edx, dword ptr [ecx + 4]
                    // unrec +0x0350: lea ecx, [eax + edx + 4]
                    // unrec +0x0354: call 0xb0def5
                    // unrec +0x0359: movzx ecx, al
                    // unrec +0x035C: test ecx, ecx
                    // unrec +0x035E: jne 0xecc197
                    if (!bTurnOff) {
                        Asura_LinkList_It<Asura_Container_LinkedAnim_Data> xIt(m_xLinkedAnimStorage, NULL);
                        for (; !xIt.Done(); xIt.Next()) {
                            RestoreLinkedAnim(xIt.GetCurrent());
                        }
                    }
                }
            }
            PostCreateOrDestroyInstance();
        }
    }
} // pdbx: the closing brace's line entry is line 879
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::DestroyInstance is line 885, but line 888 is the first free one
// match: 0x00ECC310
// Asura_ClientEntity_Container::DestroyInstance
void Asura_ClientEntity_Container::DestroyInstance()
{
    Asura_Container_System::DestroyClientInstance(m_pxInstance);
    m_pxInstance = NULL;
    m_xPhysicsBlockStorage.ResetPhysicsBlocks();
    PostCreateOrDestroyInstance();
} // pdbx: the closing brace's line entry is line 892





// match: 0x00ECC3B0
// Asura_ClientEntity_Container::AddDynamicPhysics
bool Asura_ClientEntity_Container::AddDynamicPhysics(Asura_Physics_Object *pxPhysics, const unsigned int uUniqueID_Storage, const unsigned int uUniqueID_Mesh, bool bShouldInitFromShared, bool bCullingAllowed)
{
    // pdbx: partial lift (10 of 129 instructions unrecognised)
    bool bFound;
    Asura_Container_PhysicsBlock &xBlock;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    const Asura_Container_PhysicsBlock *pxParentBlock;
    const unsigned int uParentUniqueID;
    if (uUniqueID_Storage != -1) {
        if (uUniqueID_Mesh == -1) {
            ASURA_ASSERT(0, "Invalid container unique ID");
            return false;
        }
        bFound = false;
        xBlock = m_xPhysicsBlockStorage.FindOrAdd(uUniqueID_Storage, &bFound);


        AsuraAssert_CheckForInitialise();
        if (ucIgnore != g_ucAssertIgnoreCounter) {
            if (xBlock.GetPhysics()) {
                bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 907 + 17, "xBlock.GetPhysics() == NULL", &ucIgnore);
                if (bSetupOK) {
                    // unrec +0x00F1: mov ecx, dword ptr [eax + 4]
                    // unrec +0x00F4: mov edx, dword ptr [ecx + 4]
                    // unrec +0x00FA: lea ecx, [eax + edx + 4]
                    // unrec +0x00FE: call 0xb249d4
                    // unrec +0x0103: push eax
                    // unrec +0x0109: call 0xaff8c8
                    // unrec +0x0111: movzx ecx, al
                    // unrec +0x0114: test ecx, ecx
                    // unrec +0x0116: je 0xecc4c9
                    // unrec +0x0118: int3
                }
            }
        }
        xBlock.SetPhysicsObjectCullingAllowed(bCullingAllowed);
        m_xPhysicsBlockStorage.RegisterPhysicsObject(xBlock, pxPhysics, uUniqueID_Mesh);
        if (bFound) {
            return m_xPhysicsBlockStorage.CopyPosOriToDynamicPhysics(&xBlock);
        } else {
            if (bShouldInitFromShared) {
                uParentUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID_Storage);
                pxParentBlock = m_xPhysicsBlockStorage.Find(uParentUniqueID);
                if (pxParentBlock != NULL) {
                    return m_xPhysicsBlockStorage.CopyPosOriToDynamicPhysics(&xBlock, pxParentBlock, this);
                }
            }
        }
        m_xPhysicsBlockStorage.SetPendingVelocityForPhysics(pxPhysics, uUniqueID_Storage, true);
    }
    return false;
} // pdbx: the closing brace's line entry is line 956

// match: 0x00ECC690
// Asura_ClientEntity_Container::ProcessPhysicsParam
void Asura_ClientEntity_Container::ProcessPhysicsParam(unsigned int uNumPhysicsParam, const Asura_Container_PhysicsParam *pxPhysicsData, float fServerTime)
{
    unsigned int u;
    const Asura_Container_PhysicsParam &xData;
    if (pxPhysicsData == NULL) {
        return;
    }
    u = 0u;
    for (; u < uNumPhysicsParam; u = u + 1) {
        xData = (u << 5) + pxPhysicsData;
        ProcessDynamicPhysicsData(xData.m_uUniqueID, xData, xData.m_xOrient, fServerTime);
    }
} // pdbx: the closing brace's line entry is line 971
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::ProcessPhysicsParam is line 974, but line 974 is the first free one
// match: 0x00ECC740
// Asura_ClientEntity_Container::ProcessPhysicsParam
void Asura_ClientEntity_Container::ProcessPhysicsParam(unsigned int uNumPhysicsParam, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    // pdbx: partial lift (1 of 26 instructions unrecognised)
    unsigned int u;
    u = 0u;
    for (; u < uNumPhysicsParam; u = u + 1) {
        Asura_Container_PhysicsParam xData;
        xStream >> xData;
        // unrec +0x0067: call 0xb21ec8
    }
} // pdbx: the closing brace's line entry is line 981
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::ProcessDynamicPhysicsData is line 991, but line 988 is the first free one
// match: 0x00ECC880
// Asura_ClientEntity_Container::ProcessDynamicPhysicsData
void Asura_ClientEntity_Container::ProcessDynamicPhysicsData(unsigned int uUniqueID, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrient, float fServerTime)
{
    // pdbx: partial lift (4 of 116 instructions unrecognised)
    Asura_Container_PhysicsBlock &xBlock;
    Asura_Container_PosOrient *pxPosOri;
    Asura_PosAndOriInterpolator *pxInterpolator;
    const float fMinTimeDiff;
    const float fLastServerTime;
    if (uUniqueID == -1) {
        return;
    }
    xBlock = m_xPhysicsBlockStorage.FindOrAdd(uUniqueID, NULL);
    if (Asura_Network::IsServer()) {
        if (xBlock.m_pxPosOri == NULL) {
            xBlock.m_pxPosOri = new Asura_Container_PosOrient;
        }
        pxPosOri = xBlock.m_pxPosOri;
        if (pxPosOri != NULL) {
            pxPosOri->operator=(xPosition);
            pxPosOri->m_xOrient = xOrient;
        }
        return;
    }
    if (xBlock.m_pxInterpolator == NULL) {

        xBlock.m_pxInterpolator = new Asura_PosAndOriInterpolator;
        xBlock.SetCollisionObject();
    }

    pxInterpolator = xBlock.m_pxInterpolator;
    if (pxInterpolator != NULL) {




        fMinTimeDiff = 0.0399999991f;
        fLastServerTime = pxInterpolator->GetLastReportedServerTime() - pxInterpolator->GetProcessNewDataIncrement();
        // unrec +0x01A5: fxch st(1)
        // unrec +0x01A7: fcompi st(1)
        // unrec +0x01A9: fstp st(0)
        // unrec +0x01AB: jbe 0xecca46
        pxInterpolator->ProcessNewData(xPosition, xOrient, fServerTime, NULL);

    }
}



// match: 0x00ECCB80
// Asura_ClientEntity_Container::ProcessStateChange
void Asura_ClientEntity_Container::ProcessStateChange()
{
    // pdbx: partial lift (1 of 21 instructions unrecognised)
    m_xPhysicsBlockStorage.CopyDataToDynamicPhysics();
    // unrec +0x0040: je 0xeccbd7


    m_uFlags = m_uFlags & 0xFFFFFFF7;



    PostChangeInitialisation();
}
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::ProcessPFXCollisionPlane is line 1057, but line 1054 is the first free one
// match: 0x00ECCC30
// Asura_ClientEntity_Container::ProcessPFXCollisionPlane
void Asura_ClientEntity_Container::ProcessPFXCollisionPlane(const char *acData, const float fOffset)
{
    Asura_BitUnpacker xUnpacker(acData, 4u);
    xUnpacker.UnpackUnitVector3(m_xPFXCollisionPlaneNormal, 17u);
    m_xPFXCollisionPlaneOffset = m_xPFXCollisionPlaneNormal * fOffset;
} // pdbx: the closing brace's line entry is line 1061






// match: 0x00ECCD20
// Asura_ClientEntity_Container::ProcessFloatParam
void Asura_ClientEntity_Container::ProcessFloatParam(unsigned int uMaxNumFloatParam, unsigned int uNumFloatParamSent, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    // pdbx: partial lift (1 of 56 instructions unrecognised)
    static unsigned char ucIgnore;
    unsigned int u;
    ASURA_ASSERT(uNumFloatParamSent <= uMaxNumFloatParam, "Error: sent more than maximum number of float parameters.");
    if (m_xFloatParamStorage.GetSize() != uMaxNumFloatParam) {
        m_xFloatParamStorage.Allocate(uMaxNumFloatParam);
    }


    u = 0u;
    for (; u < uNumFloatParamSent; u = u + 1) {
        Asura_Container_FloatParam xParam;
        xStream >> xParam;
        // unrec +0x00DA: call 0xaed187
    }
}





// match: 0x00ECCEF0
// Asura_ClientEntity_Container::ProcessForcedOffInstanceParam
void Asura_ClientEntity_Container::ProcessForcedOffInstanceParam(unsigned int uNumParams, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    // pdbx: partial lift (7 of 54 instructions unrecognised)
    bool bChanged;
    unsigned int u;
    const unsigned int uUniqueID;
    Asura_ClientContainerInstance *pxInstance;
    bChanged = false;
    u = 0u;
    for (; u < uNumParams; u = u + 1) {
        Asura_Container_ForcedOffInstanceParam xParam;
        xStream >> xParam;
        if (m_pxInstance != NULL) {
            uUniqueID = xParam;
            pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
            if (pxInstance != NULL) {
                if (!pxInstance->IsForcedOff()) {
                    pxInstance->SetFlag(128u);
                    bChanged = true;
                }
            }
        }
    }

    if (bChanged) {
        // unrec +0x00AF: mov ecx, dword ptr [eax + 4]
        // unrec +0x00B2: mov edx, dword ptr [ecx + 4]
        // unrec +0x00B8: lea ecx, [eax + edx + 4]
        // unrec +0x00BC: call 0xae9578
        // unrec +0x00C1: movzx ecx, al
        // unrec +0x00C4: test ecx, ecx
        // unrec +0x00C6: je 0xeccfc8
        CreateInstance();
        ProcessStateChange();
    }
} // pdbx: the closing brace's line entry is line 1128

// match: 0x00ECD0B0
// Asura_ClientEntity_Container::ProcessSharedMeshCachedData
void Asura_ClientEntity_Container::ProcessSharedMeshCachedData(unsigned int uNumSharedMeshCachedData, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    unsigned int u;
    if (m_xSharedMeshCachedDataStorage.GetSize() != uNumSharedMeshCachedData) {

        m_xSharedMeshCachedDataStorage.Allocate(uNumSharedMeshCachedData);
    }


    u = 0u;
    for (; u < uNumSharedMeshCachedData; u = u + 1) {
        Asura_Container_SharedMeshCachedData xParam;
        xStream >> xParam;
        m_xSharedMeshCachedDataStorage.Add(xParam.m_uUniqueID, xParam, fServerTime);
    }
}


// match: 0x00ECD2C0
// Asura_ClientEntity_Container::Update
void Asura_ClientEntity_Container::Update()
{
    // pdbx: partial lift (5 of 13 instructions unrecognised)
    // unrec +0x0026: mov ecx, dword ptr [eax - 0x12c]
    // unrec +0x002C: mov edx, dword ptr [ecx + 4]
    // unrec +0x0032: lea ecx, [eax + edx - 0x12c]
    // unrec +0x0039: call 0xae6008
    if (!Asura_Network::IsServer()) {
        // unrec +0x0050: call 0xb1c644
    }
} // pdbx: the closing brace's line entry is line 1165

// match: 0x00ECD350
// Asura_ClientEntity_Container::Render
void Asura_ClientEntity_Container::Render()
{


    if (!IsInvisible()) {
        if (Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_OBJECTS) && m_pxInstance != NULL) {
            Asura_ContainerTraversalFlags xTraversalFlags(2u);

            if (m_pxInstance->CanTraverse(xTraversalFlags)) {

                m_pxInstance->Render(m_uOverallRenderFlags, xTraversalFlags);

            }
        }
    }
} // pdbx: the closing brace's line entry is line 1183

// match: 0x00ECD480
// Asura_ClientEntity_Container::RenderDebugInfo
void Asura_ClientEntity_Container::RenderDebugInfo()
{
    // pdbx: partial lift (47 of 118 instructions unrecognised)
    const unsigned int uColour;
    Asura_Vector_3 xWorldPosition;
    Asura_Vector_2 xPosition;
    const unsigned int uDepthLeftToDisplay;
    uColour = 0xFFFFFFFF;
    // unrec +0x0036: mov edx, dword ptr [eax - 0x130]
    // unrec +0x003E: mov eax, dword ptr [edx + 4]
    // unrec +0x0041: call eax
    // unrec +0x004A: push eax
    // unrec +0x004E: call 0xb0a4b2
    // unrec +0x0059: call 0xb0e8d2
    // unrec +0x005E: push eax
    // unrec +0x0065: call 0xb14bba
    // unrec +0x006A: push eax
    // unrec +0x006E: mov ecx, dword ptr [eax - 0x12c]
    // unrec +0x0074: mov edx, dword ptr [ecx + 4]
    // unrec +0x007A: lea ecx, [eax + edx - 0x12c]
    // unrec +0x0081: call 0xb249d4
    // unrec +0x0086: push eax
    // unrec +0x0092: call 0xb252e4
    // unrec +0x009D: mov ecx, dword ptr [eax - 0x12c]
    // unrec +0x00A3: mov edx, dword ptr [ecx + 4]
    // unrec +0x00A9: lea ecx, [eax + edx - 0x12c]
    // unrec +0x00B0: call 0xb249d4
    // unrec +0x00B5: mov esi, eax
    // unrec +0x00BC: cmp esi, eax
    // unrec +0x00BE: jne 0xecd646
    Asura_Primitive_Render::SetRenderParams(0.0f, Asura_Container_System::GetPrimitiveRenderCategory(), false);
    // unrec +0x00DF: push ecx
    // unrec +0x00E0: fstp dword ptr [esp]
    // unrec +0x00E8: push ecx
    // unrec +0x00E9: fstp dword ptr [esp]
    // unrec +0x00EF: call 0xb094a9
    // unrec +0x00FA: call 0xb0e8d2
    // unrec +0x00FF: push eax
    // unrec +0x0106: call 0xb14bba
    // unrec +0x010B: push eax
    // unrec +0x010F: mov ecx, dword ptr [eax - 0x12c]
    // unrec +0x0115: mov edx, dword ptr [ecx + 4]
    // unrec +0x011B: lea ecx, [eax + edx - 0x12c]
    // unrec +0x0122: call 0xb249d4
    // unrec +0x0127: push eax
    // unrec +0x0133: call 0xafa3be
    xPosition[1u] = Asura_Primitive_Render::GetDebugFontHeight() + xPosition[1u];
    // unrec +0x0163: cmp dword ptr [eax - 0xa0], 0
    // unrec +0x016A: je 0xecd641
    uDepthLeftToDisplay = 0xFFFFFFFF;
    // unrec +0x0188: fadd st(0), st(0)
    // unrec +0x0190: fadd dword ptr [eax]
    // unrec +0x0198: fstp dword ptr [ecx]
    // unrec +0x01A5: mov edx, dword ptr [ecx - 0xa0]
    // unrec +0x01AE: mov ecx, dword ptr [eax - 0xa0]
    // unrec +0x01B4: mov edx, dword ptr [edx]
    // unrec +0x01B6: mov eax, dword ptr [edx]
    // unrec +0x01B8: call eax
    Asura_Primitive_Render::UseDefaultRenderParams();
} // pdbx: the closing brace's line entry is line 1224
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::DoRenderDebugInfo is line 1230, but line 1248 is the first free one
// match: 0x00ECD800
// Asura_ClientEntity_Container::DoRenderDebugInfo
void Asura_ClientEntity_Container::DoRenderDebugInfo()
{
    // pdbx: partial lift (8 of 36 instructions unrecognised)
    Asura_ClientEntity_Container *pxEntity;
    Asura_Hashed_List_It<Asura_ClientEntity_Container> xIt(Asura_ClientEntity_Container::GetList(), true);
    for (; !xIt.Done(); xIt.Next()) {
        pxEntity = xIt.GetCurrent();
        if (pxEntity != NULL) {
            // unrec +0x005B: mov ecx, dword ptr [eax + 4]
            // unrec +0x005E: mov edx, dword ptr [ecx + 4]
            // unrec +0x0064: mov ecx, dword ptr [eax + 4]
            // unrec +0x0067: mov eax, dword ptr [ecx + 4]
            // unrec +0x006D: lea ecx, [ecx + eax + 4]
            // unrec +0x0074: mov edx, dword ptr [eax + edx + 4]
            // unrec +0x007A: mov eax, dword ptr [edx + 0x2c]
            // unrec +0x007D: call eax
        }
    }
} // pdbx: the closing brace's line entry is line 1240
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::SetTexturePriority is line 1247, but line 1270 is the first free one
// match: 0x00ECD950
// Asura_ClientEntity_Container::SetTexturePriority
void Asura_ClientEntity_Container::SetTexturePriority()
{
    if (!IsInvisible()) {
        if (Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_OBJECTS) && m_pxInstance != NULL) {
            m_xInterface.SetTexturePriority();
        }
    }
} // pdbx: the closing brace's line entry is line 1256
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::RenderShadow is line 1262, but line 1281 is the first free one
// match: 0x00ECD9E0
// Asura_ClientEntity_Container::RenderShadow
void Asura_ClientEntity_Container::RenderShadow()
{
    bool bShadowsDisabled;
    bool bCSMShadowsDisabled;
    bShadowsDisabled = (m_uOverallRenderFlags & 0x40000000) != 0;
    bCSMShadowsDisabled = (m_uOverallRenderFlags & 0x20000000) != 0;
    if (HasShadow()) {
        if (bShadowsDisabled && bCSMShadowsDisabled) {
            return;
        }
        if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_OBJECTS)) {
            return;
        }
        if (m_pxInstance != NULL) {
            m_pxInstance->RegisterShadow(bShadowsDisabled, bCSMShadowsDisabled);
        }
    }
} // pdbx: the closing brace's line entry is line 1280
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::HasShadow is line 1286, but line 1302 is the first free one
// match: 0x00ECDB00
// Asura_ClientEntity_Container::HasShadow
bool Asura_ClientEntity_Container::HasShadow()
{
    // pdbx: partial lift (1 of 22 instructions unrecognised)
    if ((m_uOverallRenderFlags & 0x60000000) == 0x60000000) {
        return false;
    }
    // unrec +0x004A: je 0xecdb67
    if (m_pxInstance != NULL) {
        if (IsInvisible()) {
            return false;
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 1308
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::TeleportTo is line 1314, but line 1319 is the first free one
// match: 0x00ECDBB0
// Asura_ClientEntity_Container::TeleportTo
void Asura_ClientEntity_Container::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Entity_Renderable::TeleportTo(xPosition, xOrientation);
    if (m_pxInstance != NULL) {
        m_pxInstance->TeleportTo(xPosition, xOrientation);
    }
} // pdbx: the closing brace's line entry is line 1323
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::OnEntityActivate is line 1329, but line 1329 is the first free one
// match: 0x00ECDC50
// Asura_ClientEntity_Container::OnEntityActivate
void Asura_ClientEntity_Container::OnEntityActivate()
{
    // pdbx: partial lift (3 of 15 instructions unrecognised)
    // unrec +0x002C: call 0xae4762
    Asura_Container_System::SetDoingActivate(true);
    // unrec +0x0044: call 0xae4523
    // unrec +0x0052: call 0xb193bd
    Asura_Container_System::SetDoingActivate(false);
}


// match: 0x00ECDD30
// Asura_ClientEntity_Container::OnEntityDeactivate
void Asura_ClientEntity_Container::OnEntityDeactivate()
{
    // pdbx: partial lift (6 of 23 instructions unrecognised)
    // unrec +0x002C: call 0xb060dd


    // unrec +0x0034: mov dword ptr [eax - 0x74], 0

    Asura_Container_System::SetDoingDeactivate(true);


    // unrec +0x004E: call 0xb17838


    // unrec +0x005F: mov edx, dword ptr [eax - 0x130]
    // unrec +0x0067: mov eax, dword ptr [edx + 0x44]
    // unrec +0x006A: call eax
    Asura_Container_System::SetDoingDeactivate(false);
} // pdbx: the closing brace's line entry is line 1363


// match: 0x00ECDE30
// Asura_ClientEntity_Container::GetLineOfSightAABB
void Asura_ClientEntity_Container::GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const
{



    GetRenderAABB(xAABB);
}



// match: 0x00ECDE90
// Asura_ClientEntity_Container::GetRenderAABB
void Asura_ClientEntity_Container::GetRenderAABB(Asura_Bounding_Box &xAABB) const
{
    const Asura_Vector_3 &xPosition;
    if (m_pxInstance != NULL) {
        if (!m_pxInstance->GetRenderAABB(xAABB)) {
            xPosition = GetCurrentPosition();
            xAABB.SetToPoint(xPosition);
        }
    }
} // pdbx: the closing brace's line entry is line 1389

// match: 0x00ECDF50
// Asura_ClientEntity_Container::LOSTest
bool Asura_ClientEntity_Container::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput)
{
    // pdbx: partial lift (12 of 76 instructions unrecognised)
    if (IsInvisible()) {
        return false;
    }

    // unrec +0x003C: mov ecx, dword ptr [eax + 4]
    // unrec +0x003F: mov edx, dword ptr [ecx + 4]
    // unrec +0x0045: lea ecx, [eax + edx + 4]
    // unrec +0x0049: call 0xb249d4
    // unrec +0x0051: cmp dword ptr [ecx + 0x24], eax
    // unrec +0x0054: jne 0xecdfad
    return false;
    // unrec +0x006B: jne 0xecdfc4
    return false;


    if (pxInput != NULL) {
        if (pxOutput == NULL) {
            ASURA_ASSERT(0, "Null pointer");
            return false;
        }

        if (m_pxInstance != NULL) {

            if (m_xInterface.LOSTest(pxInput, pxOutput)) {


                // unrec +0x00FA: mov ecx, dword ptr [eax + 4]
                // unrec +0x00FD: mov edx, dword ptr [ecx + 4]
                // unrec +0x0103: lea ecx, [eax + edx + 4]
                // unrec +0x0107: call 0xb249d4
                // unrec +0x010F: mov dword ptr [ecx + 4], eax
                return true;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 1429
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::SetInputState is line 1436, but line 1433 is the first free one
// match: 0x00ECE0D0
// Asura_ClientEntity_Container::SetInputState
bool Asura_ClientEntity_Container::SetInputState(const Asura_Container_InputState &xInputState, float fServerTime)
{
    // pdbx: partial lift (8 of 39 instructions unrecognised)
    if (m_fStateTimeStamp > fServerTime) {
        return false;
    }
    m_fStateTimeStamp = fServerTime;
    if (m_xInputState != xInputState) {


        m_xInputState = xInputState;

        // unrec +0x0076: mov ecx, dword ptr [eax + 4]
        // unrec +0x0079: mov edx, dword ptr [ecx + 4]
        // unrec +0x007F: lea ecx, [eax + edx + 4]
        // unrec +0x0083: call 0xae9578
        // unrec +0x0088: movzx ecx, al
        // unrec +0x008B: test ecx, ecx
        // unrec +0x008D: je 0xece169
        CreateInstance();
        // unrec +0x0097: jmp 0xece171

        DestroyInstance();

        return true;
    }

    return false;
}





// match: 0x00ECE1C0
// Asura_ClientEntity_Container::ProcessOverrideStates
void Asura_ClientEntity_Container::ProcessOverrideStates(unsigned int uNumOverrideStates, Asura_Container_Create_Stream &xStream, float fServerTime)
{
    // pdbx: partial lift (11 of 54 instructions unrecognised)
    bool bChanged;
    unsigned int u;
    Asura_Message_Container_OverrideState xData;
    bChanged = false;
    u = 0u;
    for (; u < uNumOverrideStates; u = u + 1) {
        xStream >> xData;
        Asura_Container_OverrideFlags xFlags(xData.m_uStateOverrideFlags);
        xFlags.SetSticky();

        // unrec +0x0077: call 0xaf279a
        // unrec +0x007C: movzx eax, al
        // unrec +0x007F: test eax, eax
        // unrec +0x0081: je 0xece247
        bChanged = true;
    }
    if (bChanged) {
        // unrec +0x0094: mov ecx, dword ptr [eax + 4]
        // unrec +0x0097: mov edx, dword ptr [ecx + 4]
        // unrec +0x009D: lea ecx, [eax + edx + 4]
        // unrec +0x00A1: call 0xae9578
        // unrec +0x00A6: movzx ecx, al
        // unrec +0x00A9: test ecx, ecx
        // unrec +0x00AB: je 0xece289
        if (m_pxInstance != NULL) {
            CreateInstance();
            ProcessStateChange();
        }
    }
} // pdbx: the closing brace's line entry is line 1499
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::ProcessOverrideState is line 1504, but line 1505 is the first free one
// match: 0x00ECE430
// Asura_ClientEntity_Container::ProcessOverrideState
void Asura_ClientEntity_Container::ProcessOverrideState(const Asura_Message_Container_OverrideState *pxOverrideData, float fServerTime)
{
    // pdbx: partial lift (7 of 48 instructions unrecognised)
    bool bChanged;
    const Asura_Message_Container_OverrideState &xData;
    if (pxOverrideData == NULL) {
        return;
    }
    if (m_pxInstance == NULL) {
        return;
    }
    bChanged = false;
    xData = *pxOverrideData;
    Asura_Container_OverrideFlags xFlags(xData.m_uStateOverrideFlags);
    if (OverrideInputState(xData.m_uUniqueID, &xData.m_auStateHash, xFlags, fServerTime)) {
        bChanged = true;
    }
    if (bChanged) {
        // unrec +0x008B: mov ecx, dword ptr [eax + 4]
        // unrec +0x008E: mov edx, dword ptr [ecx + 4]
        // unrec +0x0094: lea ecx, [eax + edx + 4]
        // unrec +0x0098: call 0xae9578
        // unrec +0x009D: movzx ecx, al
        // unrec +0x00A0: test ecx, ecx
        // unrec +0x00A2: je 0xece4e4
        CreateInstance();
        ProcessStateChange();
    }
} // pdbx: the closing brace's line entry is line 1524
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::OverrideInputState is line 1536, but line 1537 is the first free one
// match: 0x00ECE570
// Asura_ClientEntity_Container::OverrideInputState
bool Asura_ClientEntity_Container::OverrideInputState(const unsigned int uUniqueID, const unsigned int *puStateHash, const Asura_Container_OverrideFlags &xStateOverrideFlags, const float fServerTime)
{
    const bool bChanged;
    Asura_ClientContainerInstance_Collection *const pxCollection;
    const unsigned int uNumInputs;
    const Asura_Container_InputState &xOldInputState;
    unsigned int u;
    if (uUniqueID == -1) {
        return false;
    }
    if (m_pxInstance == NULL) {
        return false;
    }
    pxCollection = m_pxInstance->FindFromUniqueID_Collection(uUniqueID);
    ASURA_ASSERT(pxCollection, "Null container collection pointer in OverrideInputState");
    if (pxCollection == NULL) {
        return false;
    }
    xOldInputState = pxCollection->GetCurrentState();
    uNumInputs = xOldInputState.GetNumInputs();
    Asura_Container_InputState xNewInputState;
    xNewInputState.SetNumInputs(uNumInputs);
    u = 0u;
    for (; u < 8u; u = u + 1) {
        xNewInputState.SetStateHash(u, puStateHash[u]);
    }
    Asura_Container_InputStateWithOverride xNewOverrideState(pxCollection->GetCurrentState(), pxCollection->GetInputStateOverrideFlags());
    bChanged = xNewOverrideState.MergeOverride(xNewInputState, xStateOverrideFlags);
    if (bChanged) {
        pxCollection->SetInputStateOverride(xNewOverrideState);
    }
    return bChanged;
} // pdbx: the closing brace's line entry is line 1568
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::SetHealth is line 1575, but line 1573 is the first free one
// match: 0x00ECE930
// Asura_ClientEntity_Container::SetHealth
void Asura_ClientEntity_Container::SetHealth(unsigned int uUniqueID, float fHealth, float fServerTime)
{
    // pdbx: partial lift (1 of 75 instructions unrecognised)
    Asura_ClientContainerInstance_Health *pxHealthInstance;
    const float fOldHealthPercent;
    const float fNewHealthPercent;
    Asura_ClientContainerInstance_Collection *pxParent;
    if (!m_xFloatParamStorage.Add(uUniqueID, fHealth, fServerTime)) {
        return;
    }
    if (m_pxInstance == NULL) {
        return;
    }
    pxHealthInstance = m_pxInstance->FindFromUniqueID_Health(uUniqueID);
    if (pxHealthInstance != NULL) {
        fOldHealthPercent = pxHealthInstance->GetHealthPercent();
        pxHealthInstance->SetParam(fHealth);
        fNewHealthPercent = pxHealthInstance->GetHealthPercent();
        if (pxHealthInstance->HasDamageOverrideChanged(fOldHealthPercent, fNewHealthPercent)) {
            Asura_Container_System::SetDoingDamageOverrideChange(true);
            pxParent = pxHealthInstance->GetParentCollection();
            if (pxParent != NULL) {

                pxParent->SetInputStateOverrideStickyFlag();
            }


            CreateInstance();


            ProcessStateChange();

            Asura_Container_System::SetDoingDamageOverrideChange(false);
        }
    }

    // unrec +0x0106: je 0xecea4d

    m_uFlags = m_uFlags & 0xFFFFFFF7;

}









// match: 0x00ECEE40
// Asura_Container_ClientFunctor_RestoreHealth::Asura_Container_ClientFunctor_RestoreHealth
Asura_Container_ClientFunctor_RestoreHealth::Asura_Container_ClientFunctor_RestoreHealth(Asura_Container_StorageArray<float> &xFloatStorage, float fServerTime)
    : m_xFloatStorage(xFloatStorage)
{
    m_fServerTime = fServerTime;
    m_bDataChanged = false;
}
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RestoreHealth::Process is line 1636, but line 1634 is the first free one
// match: 0x00ECEED0
// Asura_Container_ClientFunctor_RestoreHealth::Process
void Asura_Container_ClientFunctor_RestoreHealth::Process(Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == 12u) {
        ProcessHealth(pxEntry);
        return;
    }
    if (pxEntry->GetClassification() == 3u) {
        ProcessCollection(pxEntry);
    }
} // pdbx: the closing brace's line entry is line 1645
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RestoreHealth::GetTraversalFlags is line 1648, but line 1647 is the first free one
// match: 0x00ECEF60
// Asura_Container_ClientFunctor_RestoreHealth::GetTraversalFlags
void Asura_Container_ClientFunctor_RestoreHealth::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Health);
    xFlags.AddClassification(AsuraContainerClass_Collection);
} // pdbx: the closing brace's line entry is line 1651
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RestoreHealth::ProcessHealth is line 1655, but line 1655 is the first free one
// match: 0x00ECF030
// Asura_Container_ClientFunctor_RestoreHealth::ProcessHealth
void Asura_Container_ClientFunctor_RestoreHealth::ProcessHealth(Asura_ClientContainerInstance_Health *const pxHealth)
{
    const float fInitialHealth;
    const float fCurrentHealth;
    const unsigned int uUniqueID;
    fCurrentHealth = pxHealth->GetHealth();
    fInitialHealth = pxHealth->GetInitialHealth();
    if (fCurrentHealth != fInitialHealth) {
        uUniqueID = pxHealth->GetUniqueID();
        if (m_xFloatStorage.Add(uUniqueID, fInitialHealth, m_fServerTime)) {
            pxHealth->SetHealth(fInitialHealth);
            m_bDataChanged = true;
        }
    }
} // pdbx: the closing brace's line entry is line 1668
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RestoreHealth::ProcessCollection is line 1671, but line 1673 is the first free one
// match: 0x00ECF180
// Asura_Container_ClientFunctor_RestoreHealth::ProcessCollection
void Asura_Container_ClientFunctor_RestoreHealth::ProcessCollection(Asura_ClientContainerInstance_Collection *const pxCollection)
{
    if (pxCollection->HasInputStateOverrides()) {
        pxCollection->ResetInputStateOverride();
        m_bDataChanged = true;
    }
} // pdbx: the closing brace's line entry is line 1678










// match: 0x00ECEBC0
// Asura_ClientEntity_Container::RestoreHealth
void Asura_ClientEntity_Container::RestoreHealth(float fServerTime)
{
    // pdbx: partial lift (1 of 86 instructions unrecognised)
    static unsigned char ucIgnore;
    if (m_pxInstance == NULL) {

        m_pxInstance = Asura_Container_System::CreateClientInstance(m_uContainerHash, m_xInterface, NULL);
        ASURA_ASSERT(m_pxInstance, "Failed to create client instance!");
        if (m_pxInstance == NULL) {
            return;
        }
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

    // unrec +0x0144: je 0xeced1b

    m_uFlags = m_uFlags & 0xFFFFFFF7;

}


// match: 0x00ECF400
// Asura_ClientEntity_Container::CopyFloatParamToInstance
void Asura_ClientEntity_Container::CopyFloatParamToInstance()
{
    m_xFloatParamStorage.CopyToInstance(m_pxInstance);
}


// match: 0x00ECF470
// Asura_ClientEntity_Container::CopySharedMeshCachedDataToInstance
void Asura_ClientEntity_Container::CopySharedMeshCachedDataToInstance()
{
    m_xSharedMeshCachedDataStorage.CopyToInstance(m_pxInstance);
}




// match: 0x00ECF4E0
// Asura_ClientEntity_Container::FindUniqueIDFromRigidBodyHandle
unsigned int Asura_ClientEntity_Container::FindUniqueIDFromRigidBodyHandle(int iHandle)
{
    // pdbx: partial lift (1 of 15 instructions unrecognised)
    Asura_ClientContainerInstance *pxFound;
    if (m_pxInstance != NULL) {
        pxFound = m_xInterface.FindFromRigidBodyHandle(iHandle);
        if (pxFound != NULL) {
            return pxFound->GetUniqueID();
        }
    }
    // unrec +0x0051: or eax, 0xffffffff
}




// match: 0x00ECF570
// Asura_ClientEntity_Container::FindFromUniqueID
Asura_ClientContainerInstance *Asura_ClientEntity_Container::FindFromUniqueID(unsigned int uUniqueID)
{
    if (m_pxInstance != NULL) {

        return m_pxInstance->FindFromUniqueID(uUniqueID);
    }
    return NULL;
}
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::FindFromUniqueID is line 1792, but line 1789 is the first free one
// match: 0x00ECF5F0
// Asura_ClientEntity_Container::FindFromUniqueID
const Asura_ClientContainerInstance *Asura_ClientEntity_Container::FindFromUniqueID(unsigned int uUniqueID) const
{
    if (m_pxInstance != NULL) {
        return m_pxInstance->FindFromUniqueID(uUniqueID);
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1798


// match: 0x00ECF670
// Asura_ClientEntity_Container::ForceOff
bool Asura_ClientEntity_Container::ForceOff(const unsigned int uUniqueID)
{
    // pdbx: partial lift (7 of 37 instructions unrecognised)
    Asura_ClientContainerInstance *pxInstance;
    if (m_pxInstance == NULL) {
        return false;
    }
    pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
    if (pxInstance != NULL) {
        if (pxInstance->IsForcedOff()) {
            return false;
        }


        pxInstance->SetFlag(128u);

        // unrec +0x0071: mov ecx, dword ptr [eax + 4]
        // unrec +0x0074: mov edx, dword ptr [ecx + 4]
        // unrec +0x007A: lea ecx, [eax + edx + 4]
        // unrec +0x007E: call 0xae9578
        // unrec +0x0083: movzx ecx, al
        // unrec +0x0086: test ecx, ecx
        // unrec +0x0088: je 0xecf70a
        CreateInstance();
        ProcessStateChange();
    }
    return true;
} // pdbx: the closing brace's line entry is line 1829



// match: 0x00ECF750
// Asura_ClientEntity_Container::GetAnimationFromUniqueID
Asura_Animation *Asura_ClientEntity_Container::GetAnimationFromUniqueID(unsigned int uUniqueID)
{
    Asura_ClientContainerInstance *pxInstance;
    if (m_pxInstance != NULL) {
        pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
        if (pxInstance != NULL) {

            return pxInstance->GetAnimation();
        }
    }
    return NULL;
}







// match: 0x00ECF7F0
// Asura_ClientEntity_Container::FindBlueprint
const Asura_Container_Blueprint *Asura_ClientEntity_Container::FindBlueprint(unsigned int uBlueprintTypeHash, bool bIncludeDisabled) const
{
    const Asura_Container *pxContainer;
    const Asura_Container_Collection *const pxCollection;
    if (m_pxInstance != NULL) {
        if (m_pxInstance->GetClassification() == 3u) {
            return m_pxInstance->FindBlueprint(uBlueprintTypeHash, bIncludeDisabled);
        } else {
            if (bIncludeDisabled) {
                pxContainer = Asura_Container_System::FindContainer(m_uContainerHash);
                if (pxContainer != NULL) {
                    if (pxContainer->GetClassification() == 3u) {
                        pxCollection = pxContainer;
                        return pxCollection->FindBlueprintContainer(uBlueprintTypeHash);
                    }
                }
            }
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 1875

// match: 0x00ECFAA0
// Asura_Container_ClientFunctor_IsDamageable::Asura_Container_ClientFunctor_IsDamageable
Asura_Container_ClientFunctor_IsDamageable::Asura_Container_ClientFunctor_IsDamageable()
    : m_bDamageable(false)
{ }
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_IsDamageable::IsDamageable is line 1886, but line 1884 is the first free one
// match: 0x00ECFB10
// Asura_Container_ClientFunctor_IsDamageable::IsDamageable
bool Asura_Container_ClientFunctor_IsDamageable::IsDamageable() const
{ return m_bDamageable; }
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_IsDamageable::Process is line 1889, but line 1889 is the first free one
// match: 0x00ECFB50
// Asura_Container_ClientFunctor_IsDamageable::Process
void Asura_Container_ClientFunctor_IsDamageable::Process(const Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == 12u) {
        ProcessHealth(pxEntry);
    }
} // pdbx: the closing brace's line entry is line 1894
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_IsDamageable::GetTraversalFlags is line 1897, but line 1898 is the first free one
// match: 0x00ECFBC0
// Asura_Container_ClientFunctor_IsDamageable::GetTraversalFlags
void Asura_Container_ClientFunctor_IsDamageable::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Health);
} // pdbx: the closing brace's line entry is line 1899
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_IsDamageable::ProcessHealth is line 1903, but line 1905 is the first free one
// match: 0x00ECFC20
// Asura_Container_ClientFunctor_IsDamageable::ProcessHealth
void Asura_Container_ClientFunctor_IsDamageable::ProcessHealth(const Asura_ClientContainerInstance_Health *const pxHealth)
{
    // pdbx: partial lift (4 of 16 instructions unrecognised)
    // unrec +0x002D: fxch st(1)
    // unrec +0x002F: fcompi st(1)
    // unrec +0x0031: fstp st(0)
    // unrec +0x0033: jbe 0xecfc73
    if (!pxHealth->IsOff()) {
        m_bDamageable = true;
        SetDone();
    }
} // pdbx: the closing brace's line entry is line 1909
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::IsDamageable is line 1920, but line 1920 is the first free one
// match: 0x00ECF8E0
// Asura_ClientEntity_Container::IsDamageable
bool Asura_ClientEntity_Container::IsDamageable() const
{
    // pdbx: partial lift (1 of 64 instructions unrecognised)
    // unrec +0x0032: jne 0xecf9f2
    m_uFlags = m_uFlags | 8;
    m_uFlags = m_uFlags & 0xFFFFFFFB;
    ASURA_ASSERT(m_pxInstance, "Null client instance");
    if (m_pxInstance != NULL) {
        Asura_Container_ClientFunctor_IsDamageable xFunctor;
        m_pxInstance->Traverse(xFunctor);
        m_uFlags = m_uFlags & 0xFFFFFFFB | (xFunctor.IsDamageable() & 1) << 2;
    }
    return m_uFlags >> 2 & 1;
} // pdbx: the closing brace's line entry is line 1936
// match: 0x00ECFD70
// Asura_ClientEntity_Container::GetHealthInstance
const Asura_ClientContainerInstance_Health *Asura_ClientEntity_Container::GetHealthInstance(unsigned int uUniqueID, bool *pbIsDamageable) const
{
    // pdbx: partial lift (14 of 103 instructions unrecognised)
    Asura_ClientContainerInstance_Collection *const pxCollection;
    const unsigned int uParentUniqueID;
    const Asura_ClientContainerInstance_Health *const pxHealth;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    const Asura_ClientContainerInstance_Mesh *const pxHitMesh;
    if (pbIsDamageable != NULL) {
        *pbIsDamageable = false;
    }
    if (m_pxInstance == NULL) {
        return NULL;
    }
    if (uUniqueID == -1) {
        return NULL;
    }
    uParentUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
    pxCollection = m_pxInstance->FindFromUniqueID_Collection(uParentUniqueID);
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && pxCollection == NULL) {
        bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 1941 + 17, "pxCollection", &ucIgnore);
        if (bSetupOK) {
            // unrec +0x00BE: mov ecx, dword ptr [eax + 4]
            // unrec +0x00C1: mov edx, dword ptr [ecx + 4]
            // unrec +0x00C7: lea ecx, [eax + edx + 4]
            // unrec +0x00CB: call 0xb249d4
            // unrec +0x00D0: push eax
            // unrec +0x00DA: call 0xaff8c8
            // unrec +0x00E2: movzx edx, al
            // unrec +0x00E5: test edx, edx
            // unrec +0x00E7: je 0xecfe5a
            // unrec +0x00E9: int3
        }
    }
    if (pxCollection == NULL) {
        return NULL;
    }
    pxHealth = pxCollection->FindHealth(false);
    if (pxHealth == NULL) {
        return NULL;
    }
    if (pbIsDamageable != NULL) {
        pxHitMesh = m_pxInstance->FindFromUniqueID_Mesh(uUniqueID);
        if (pxHitMesh != NULL) {
            if (pxHitMesh->IsIgnoreForDamage()) {
                return pxHealth;
            }
            if (!pxHealth->IsOff()) {
                // unrec +0x0159: fxch st(1)
                // unrec +0x015B: fcompi st(1)
                // unrec +0x015D: fstp st(0)
                // unrec +0x015F: jbe 0xecfed7
                *pbIsDamageable = true;
            }
        }
    }
    return pxHealth;
} // pdbx: the closing brace's line entry is line 1986
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::IsDamageable is line 1991, but line 1999 is the first free one
// match: 0x00ECFF50
// Asura_ClientEntity_Container::IsDamageable
bool Asura_ClientEntity_Container::IsDamageable(unsigned int uUniqueID) const
{
    bool bIsDamageable;
    bIsDamageable = false;
    GetHealthInstance(uUniqueID, &bIsDamageable);
    return bIsDamageable;
} // pdbx: the closing brace's line entry is line 1995
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetHealth is line 1998, but line 2009 is the first free one
// match: 0x00ED0000
// Asura_ClientEntity_Container::GetHealth
float Asura_ClientEntity_Container::GetHealth(unsigned int uUniqueID) const
{
    const Asura_ClientContainerInstance_Health *pxHealth;
    pxHealth = GetHealthInstance(uUniqueID, NULL);
    if (pxHealth != NULL) {
    } else {
    }
    return 0.0f;
} // pdbx: the closing brace's line entry is line 2001
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetMaxHealth is line 2004, but line 2021 is the first free one
// match: 0x00ED00A0
// Asura_ClientEntity_Container::GetMaxHealth
float Asura_ClientEntity_Container::GetMaxHealth(unsigned int uUniqueID) const
{
    const Asura_ClientContainerInstance_Health *pxHealth;
    pxHealth = GetHealthInstance(uUniqueID, NULL);
    if (pxHealth != NULL) {
    } else {
    }
    return 0.0f;
} // pdbx: the closing brace's line entry is line 2007
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetHealthPercent is line 2010, but line 2033 is the first free one
// match: 0x00ED0140
// Asura_ClientEntity_Container::GetHealthPercent
float Asura_ClientEntity_Container::GetHealthPercent(unsigned int uUniqueID) const
{
    const Asura_ClientContainerInstance_Health *pxHealth;
    pxHealth = GetHealthInstance(uUniqueID, NULL);
    if (pxHealth != NULL) {
    } else {
    }
    return 100.0f;
} // pdbx: the closing brace's line entry is line 2013
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_ApplyImpulse::Asura_Container_ClientFunctor_ApplyImpulse is line 2029, but line 2045 is the first free one
// match: 0x00ED01E0
// Asura_Container_ClientFunctor_ApplyImpulse::Asura_Container_ClientFunctor_ApplyImpulse
Asura_Container_ClientFunctor_ApplyImpulse::Asura_Container_ClientFunctor_ApplyImpulse(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirectionFromMsg, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, int iRigidBodyHandle)
    : m_xSourcePos(xSourcePos), m_xDirectionFromMsg(xDirectionFromMsg), m_xOffsetFromCentreOfMass(xOffsetFromCentreOfMass), m_xImpulseData(xImpulseData), m_iRigidBodyHandle(iRigidBodyHandle)
{ }
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_ApplyImpulse::Process is line 2032, but line 2051 is the first free one
// match: 0x00ED02F0
// Asura_Container_ClientFunctor_ApplyImpulse::Process
void Asura_Container_ClientFunctor_ApplyImpulse::Process(Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == 1u) {
        ProcessMesh(pxEntry);
    }
} // pdbx: the closing brace's line entry is line 2037
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_ApplyImpulse::GetTraversalFlags is line 2040, but line 2060 is the first free one
// match: 0x00ED0360
// Asura_Container_ClientFunctor_ApplyImpulse::GetTraversalFlags
void Asura_Container_ClientFunctor_ApplyImpulse::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Mesh);
} // pdbx: the closing brace's line entry is line 2042
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_ApplyImpulse::ProcessMesh is line 2045, but line 2067 is the first free one
// match: 0x00ED03C0
// Asura_Container_ClientFunctor_ApplyImpulse::ProcessMesh
void Asura_Container_ClientFunctor_ApplyImpulse::ProcessMesh(Asura_ClientContainerInstance_Mesh *pxEntry)
{
    Asura_Physics_Object *pxPhysics;
    const float fLength;
    const float fImpulsePower;
    static unsigned char ucIgnore;
    pxPhysics = pxEntry->GetPhysicsObject();
    if (pxPhysics != NULL) {
        if (pxPhysics->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC) {
            if (m_iRigidBodyHandle != -1) {
                if (pxPhysics->GetHandle() != m_iRigidBodyHandle) {
                    return;
                }
            }
            Asura_Vector_3 xDestPos(pxPhysics->GetCentreOfMass());
            Asura_Vector_3 xDirection;
            if (m_xDirectionFromMsg == Asura_Maths::ZeroVector3) {
                xDirection = xDestPos - m_xSourcePos;
            } else {
                xDirection = m_xDirectionFromMsg;
            }
            fLength = xDirection.Normalise();
            ASURA_ASSERT(fLength < 1.0e8f, "Very large length, probably due to bad data.");
            if (fLength > m_xImpulseData.GetFarRange()) {
                return;
            }
            fImpulsePower = m_xImpulseData.CalculateImpulsePower(fLength);
            if (fImpulsePower != 0.0f) {
                if (fLength == 0.0f) {
                    xDirection = Asura_Vector_3(0.0f, 1.0f, 0.0f);
                }
                ApplyImpulse(pxEntry, xDirection * fImpulsePower, m_xOffsetFromCentreOfMass + xDestPos, m_xImpulseData.GetIgnoreMass());
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2089
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_ApplyImpulse::ApplyImpulse is line 2092, but line 2106 is the first free one
// match: 0x00ED0790
// Asura_Container_ClientFunctor_ApplyImpulse::ApplyImpulse
void Asura_Container_ClientFunctor_ApplyImpulse::ApplyImpulse(Asura_ClientContainerInstance_Mesh *pxEntry, const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass)
{
    if (pxEntry != NULL) {
        pxEntry->ApplyImpulse(xImpulse, xPosition, bIgnoreMass);
    }
} // pdbx: the closing brace's line entry is line 2097
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::ApplyLinearImpulseFromMsg is line 2107, but line 2115 is the first free one
// match: 0x00ED0810
// Asura_ClientEntity_Container::ApplyLinearImpulseFromMsg
void Asura_ClientEntity_Container::ApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirectionFromMsg, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, int iRigidBodyHandle)
{
    if (!Asura_Network::IsServer()) {
        ASURA_ASSERT(0, "Only server can call ApplyLinearImpulseFromMsg!");
        return;
    }
    if (m_pxInstance != NULL) {
        Asura_Container_ClientFunctor_ApplyImpulse xFunctor(xSourcePos, xDirectionFromMsg, xOffsetFromCentreOfMass, xImpulseData, iRigidBodyHandle);
        m_pxInstance->Traverse(xFunctor);
    }
} // pdbx: the closing brace's line entry is line 2119




// match: 0x00ED0960
// Asura_ClientEntity_Container::ApplyLinearImpulse
void Asura_ClientEntity_Container::ApplyLinearImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, unsigned int uUniqueID, bool bIgnoreMass, bool bCanTransfer)
{
    Asura_ClientContainerInstance *pxInstance;
    Asura_ClientContainerInstance *pxParent;
    Asura_ClientContainerInstance_Attachment *pxAttachment;
    Asura_ClientContainerInstance_Collection *pxGrandParent;
    Asura_ClientContainerInstance_Mesh *pxParentMesh;
    const Asura_Container_Mesh *pxMesh;
    const unsigned int uUniqueIDParent;
    const unsigned int uChildNum;
    const Asura_Container_Collection &xCollectionContainer;
    Asura_ClientContainerInstance_Collection *pxCollectionInstance;
    if (!Asura_Network::IsServer()) {
        ASURA_ASSERT(0, "Only server can call ApplyLinearImpulse!");
        return;
    }
    if (m_pxInstance == NULL) {
        return;
    }
    pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
    if (bCanTransfer && pxInstance != NULL) {
        while (pxInstance->IsAttachedToMarker()) {
            bCanTransfer = false;

            pxParent = pxInstance->GetParent();
            if (pxParent != NULL) {
                if (pxParent->GetClassification() == 4u) {
                    pxAttachment = pxParent;
                    if (pxAttachment->ShouldAttachToPhysicsObject()) {


                        pxGrandParent = pxInstance->GetParentCollection();
                        if (pxGrandParent != NULL) {

                            pxInstance = pxGrandParent->FindSharedPhysicsMesh();
                            break;
                        }

                    } else {

                        pxParentMesh = pxAttachment->GetParentMeshForMarker();
                        if (pxParentMesh != NULL) {


                            ASURA_ASSERT(pxParentMesh != pxInstance, "Attached to self in infinite loop!");
                            pxInstance = pxParentMesh;
                            continue;
                        }
                    }
                }
            }

            pxInstance = pxInstance->GetParentCollection();
        }
    }



    if (pxInstance == NULL && bCanTransfer) {


        uUniqueIDParent = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);

        pxCollectionInstance = m_pxInstance->FindFromUniqueID_Collection(uUniqueIDParent);
        if (pxCollectionInstance == NULL) {


            return;
        }

        if (pxCollectionInstance->IsAttachedToMarker()) {



            return;
        }


        xCollectionContainer = pxCollectionInstance->GetContainer();
        uChildNum = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(uUniqueID);

        pxAttachment = NULL;
        pxMesh = NULL;

        if (!xCollectionContainer.GetChildMesh(uChildNum, pxAttachment, pxMesh)) {

            return;
        }

        if (pxAttachment != NULL) {
            if (pxAttachment->ShouldAttachToPhysicsObject()) {
            } else {


                if (pxAttachment != NULL) {
                    if (pxAttachment->GetMarkerPointHash()) {
                        return;

                    } else {

                        if (pxMesh != NULL) {
                            if (!pxMesh->IsUsingSharedPhysics()) {
                                return;
                            }


                            pxInstance = pxCollectionInstance->FindSharedPhysicsMesh();



                            if (pxInstance != NULL) {
                                if (pxInstance->GetClassification() == 1u) {
                                    pxMesh = pxInstance;
                                    pxMesh->ApplyImpulse(xImpulse, xPosition, bIgnoreMass);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2251

// match: 0x00ED0E60
// Asura_ClientEntity_Container::ApplyRotationalImpulse
void Asura_ClientEntity_Container::ApplyRotationalImpulse(const Asura_Euler_3 &xImpulse, unsigned int uUniqueID, bool bIgnoreMass)
{
    Asura_ClientContainerInstance *pxInstance;
    Asura_ClientContainerInstance_Mesh *pxMesh;
    if (!Asura_Network::IsServer()) {
        ASURA_ASSERT(0, "Only server can call ApplyRotationalImpulse!");
        return;
    }
    if (m_pxInstance == NULL) {

        return;
    }


    pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);


    if (pxInstance != NULL) {
        if (pxInstance->GetClassification() == 1u) {
            pxMesh = pxInstance;
            pxMesh->ApplyRotationalImpulse(xImpulse, bIgnoreMass);
        }
    }
} // pdbx: the closing brace's line entry is line 2284










// match: 0x00ED0F90
// Asura_ClientEntity_Container::LinkAnimation_BoneRelativeObjectSpace
bool Asura_ClientEntity_Container::LinkAnimation_BoneRelativeObjectSpace(Asura_Animation *pxChildAnimation, const Asura_Vector_3 &xObjectSpacePos, const Asura_Quat &xObjectSpaceOri, int iBoneID, unsigned int uUniqueID, bool bDeleteWithParent)
{
    // pdbx: partial lift (34 of 202 instructions unrecognised)
    static unsigned char ucIgnore;
    const bool bSetupOK;
    Asura_ClientContainerInstance *pxInstance;
    Asura_Animation *pxParentAnimation;
    const bool bOk;
    Asura_Container_LinkedAnim_Data xTemp;
    ASURA_ASSERT(pxChildAnimation, "Child animation is null, can't link.");
    if (pxChildAnimation == NULL) {
        return false;
    }
    if (uUniqueID == -1) {
        AsuraAssert_CheckForInitialise();
        if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 2299 + 6, "0", &ucIgnore);
            if (bSetupOK) {
                // unrec +0x00CE: mov ecx, dword ptr [eax + 4]
                // unrec +0x00D1: mov edx, dword ptr [ecx + 4]
                // unrec +0x00D7: lea ecx, [eax + edx + 4]
                // unrec +0x00DB: call 0xb249d4
                // unrec +0x00E0: push eax
                // unrec +0x00E6: call 0xaff8c8
                // unrec +0x00EE: movzx ecx, al
                // unrec +0x00F1: test ecx, ecx
                // unrec +0x00F3: je 0xed1086
                // unrec +0x00F5: int3
            }
        }
        return false;
    }
    ASURA_ASSERT(!bDeleteWithParent, "bDeleteWithParent is not fully supported!");
    if (m_pxInstance != NULL) {
        pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
        if (pxInstance != NULL) {
            pxParentAnimation = pxInstance->GetAnimation();
            if (pxParentAnimation != NULL) {
                if (pxParentAnimation->GetSkin(0u)) {
                    pxParentAnimation->GetSkin(0u);
                    if (pxParentAnimation->GetSkin(0u)->NumberOfBones > iBoneID) {
                        bOk = pxParentAnimation->LinkAnimation_BoneRelativeObjectSpace(pxChildAnimation, xObjectSpacePos, xObjectSpaceOri, iBoneID, bDeleteWithParent, 0);
                        if (bOk && !bDeleteWithParent) {
                            // unrec +0x0200: sub esp, 0x10
                            // unrec +0x0203: mov eax, esp
                            // unrec +0x0205: mov ecx, dword ptr [edx]
                            // unrec +0x0207: mov dword ptr [eax], ecx
                            // unrec +0x0209: mov ecx, dword ptr [edx + 4]
                            // unrec +0x020C: mov dword ptr [eax + 4], ecx
                            // unrec +0x020F: mov ecx, dword ptr [edx + 8]
                            // unrec +0x0212: mov dword ptr [eax + 8], ecx
                            // unrec +0x0215: mov edx, dword ptr [edx + 0xc]
                            // unrec +0x0218: mov dword ptr [eax + 0xc], edx
                            // unrec +0x021B: sub esp, 0xc
                            // unrec +0x021E: mov ecx, esp
                            // unrec +0x0224: call 0xb0a4b2
                            // unrec +0x0230: call 0xae372c
                            m_xLinkedAnimStorage.Push_Front(xTemp);
                        }
                        return bOk;
                    }
                }
            }
        }
    }
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
        bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 2299 + 45, "false", &ucIgnore);
        if (bSetupOK) {
            // unrec +0x029A: mov ecx, dword ptr [eax + 4]
            // unrec +0x029D: mov edx, dword ptr [ecx + 4]
            // unrec +0x02A3: lea ecx, [eax + edx + 4]
            // unrec +0x02A7: call 0xb249d4
            // unrec +0x02AC: push eax
            // unrec +0x02B2: call 0xaff8c8
            // unrec +0x02BA: movzx ecx, al
            // unrec +0x02BD: test ecx, ecx
            // unrec +0x02BF: je 0xed1252
            // unrec +0x02C1: int3
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2346
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::LinkAnimation is line 2350, but line 2380 is the first free one
// match: 0x00ED1420
// Asura_ClientEntity_Container::LinkAnimation
Asura_AnimationAttachment_Animation *Asura_ClientEntity_Container::LinkAnimation(Asura_Animation *pxChildAnimation, unsigned int uMarker)
{
    // pdbx: partial lift (10 of 167 instructions unrecognised)
    Asura_ClientContainerInstance *pxInstance;
    Asura_Animation *pxParentAnimation;
    Asura_AnimationAttachment_Animation *pxAttachment;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    ASURA_ASSERT(pxChildAnimation, "Child animation is null, can't link.");
    if (pxChildAnimation == NULL) {
        return NULL;
    }
    if (m_pxInstance != NULL) {
        pxInstance = m_pxInstance->FindByMarker(uMarker);
        if (pxInstance != NULL) {
            pxParentAnimation = pxInstance->GetAnimation();
            if (pxParentAnimation != NULL) {
                pxAttachment = new Asura_AnimationAttachment_Animation(pxChildAnimation, false);
                if (pxAttachment->LinkAttachment(pxParentAnimation, uMarker, false)) {
                    pxInstance->OnAttachedTo();
                    Asura_Container_LinkedAnim_Data xTemp(pxChildAnimation, uMarker, pxAttachment);
                    m_xLinkedAnimStorage.Push_Front(xTemp);
                    return pxAttachment;
                } else {
                    if (pxAttachment != NULL) {
                    } else {
                    }
                }
            }
        }
    }
    AsuraAssert_CheckForInitialise();
    if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
        bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 2350 + 30, "false", &ucIgnore);
        if (bSetupOK) {
            // unrec +0x023D: mov ecx, dword ptr [eax + 4]
            // unrec +0x0240: mov edx, dword ptr [ecx + 4]
            // unrec +0x0246: lea ecx, [eax + edx + 4]
            // unrec +0x024A: call 0xb249d4
            // unrec +0x024F: push eax
            // unrec +0x0255: call 0xaff8c8
            // unrec +0x025D: movzx ecx, al
            // unrec +0x0260: test ecx, ecx
            // unrec +0x0262: je 0xed1685
            // unrec +0x0264: int3
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 2382
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_UnlinkAnimation::Asura_Container_ClientFunctor_UnlinkAnimation is line 2391, but line 2432 is the first free one
// match: 0x00ED1A50
// Asura_Container_ClientFunctor_UnlinkAnimation::Asura_Container_ClientFunctor_UnlinkAnimation
Asura_Container_ClientFunctor_UnlinkAnimation::Asura_Container_ClientFunctor_UnlinkAnimation(Asura_Animation *pxAnimationToUnlink)
    : m_pxAnimationToUnlink(pxAnimationToUnlink), m_bUnlinked(false)
{ }
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_UnlinkAnimation::Process is line 2394, but line 2438 is the first free one
// match: 0x00ED1AD0
// Asura_Container_ClientFunctor_UnlinkAnimation::Process
void Asura_Container_ClientFunctor_UnlinkAnimation::Process(Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == 1u) {
        ProcessMesh(pxEntry);
    }
} // pdbx: the closing brace's line entry is line 2399
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_UnlinkAnimation::GetTraversalFlags is line 2402, but line 2447 is the first free one
// match: 0x00ED1B40
// Asura_Container_ClientFunctor_UnlinkAnimation::GetTraversalFlags
void Asura_Container_ClientFunctor_UnlinkAnimation::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Mesh);
} // pdbx: the closing brace's line entry is line 2404
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_UnlinkAnimation::WasUnlinkedSuccessfully is line 2406, but line 2454 is the first free one
// match: 0x00ED1BA0
// Asura_Container_ClientFunctor_UnlinkAnimation::WasUnlinkedSuccessfully
bool Asura_Container_ClientFunctor_UnlinkAnimation::WasUnlinkedSuccessfully() const
{ return m_bUnlinked; }
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_UnlinkAnimation::ProcessMesh is line 2410, but line 2459 is the first free one
// match: 0x00ED1BE0
// Asura_Container_ClientFunctor_UnlinkAnimation::ProcessMesh
void Asura_Container_ClientFunctor_UnlinkAnimation::ProcessMesh(Asura_ClientContainerInstance_Mesh *pxMesh)
{
    Asura_Animation *pxAnimation;
    pxAnimation = pxMesh->GetAnimation();
    if (pxAnimation != NULL) {
        if (pxAnimation->UnlinkAnimation(m_pxAnimationToUnlink)) {
            m_bUnlinked = true;
            SetDone();
        }
    }
} // pdbx: the closing brace's line entry is line 2420
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::UnlinkAnimation is line 2431, but line 2473 is the first free one
// match: 0x00ED1850
// Asura_ClientEntity_Container::UnlinkAnimation
bool Asura_ClientEntity_Container::UnlinkAnimation(Asura_Animation *pxAnimationToUnlink)
{
    if (pxAnimationToUnlink == NULL) {
        return false;
    }
    Asura_Container_LinkedAnim_Data xTemp(pxAnimationToUnlink);
    m_xLinkedAnimStorage.Remove(xTemp);
    if (m_pxInstance != NULL) {
        Asura_Container_ClientFunctor_UnlinkAnimation xFunctor(pxAnimationToUnlink);
        m_pxInstance->Traverse(xFunctor);
        return xFunctor.WasUnlinkedSuccessfully();
    }
    return false;
} // pdbx: the closing brace's line entry is line 2446
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RelinkAnimation::Asura_Container_ClientFunctor_RelinkAnimation is line 2458, but line 2490 is the first free one
// match: 0x00ED2470
// Asura_Container_ClientFunctor_RelinkAnimation::Asura_Container_ClientFunctor_RelinkAnimation
Asura_Container_ClientFunctor_RelinkAnimation::Asura_Container_ClientFunctor_RelinkAnimation(Asura_Container_LinkedAnim_Data *pxData, bool bCanChangeBoneID)
    : m_pxData(pxData), m_bRelinked(false), m_bCanChangeBoneID(bCanChangeBoneID)
{ }
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RelinkAnimation::Process is line 2461, but line 2496 is the first free one
// match: 0x00ED24F0
// Asura_Container_ClientFunctor_RelinkAnimation::Process
void Asura_Container_ClientFunctor_RelinkAnimation::Process(Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == 1u) {
        ProcessMesh(pxEntry);
    }
} // pdbx: the closing brace's line entry is line 2466
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RelinkAnimation::GetTraversalFlags is line 2469, but line 2505 is the first free one
// match: 0x00ED2560
// Asura_Container_ClientFunctor_RelinkAnimation::GetTraversalFlags
void Asura_Container_ClientFunctor_RelinkAnimation::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Mesh);
} // pdbx: the closing brace's line entry is line 2471
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RelinkAnimation::WasRelinkedSuccessfully is line 2473, but line 2512 is the first free one
// match: 0x00ED25C0
// Asura_Container_ClientFunctor_RelinkAnimation::WasRelinkedSuccessfully
bool Asura_Container_ClientFunctor_RelinkAnimation::WasRelinkedSuccessfully() const
{ return m_bRelinked; }
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_RelinkAnimation::ProcessMesh is line 2477, but line 2517 is the first free one
// match: 0x00ED2600
// Asura_Container_ClientFunctor_RelinkAnimation::ProcessMesh
void Asura_Container_ClientFunctor_RelinkAnimation::ProcessMesh(Asura_ClientContainerInstance_Mesh *pxMesh)
{
    Asura_Animation *pxParentAnimation;
    const bool bOk;
    int iBone;
    pxParentAnimation = pxMesh->GetAnimation();
    if (pxParentAnimation == NULL) {
        return;
    }
    if (!pxParentAnimation->GetSkin(0u)) {
        return;
    }
    iBone = m_pxData->m_iBoneID;
    if (iBone >= pxParentAnimation->GetSkin(0u)->NumberOfBones) {
        if (!m_bCanChangeBoneID) {
            return;
        }
        iBone = 0;
    }
    bOk = pxParentAnimation->LinkAnimation_BoneRelativeObjectSpace(m_pxData->m_pxLinkedAnimation, m_pxData->m_xObjectSpacePos, m_pxData->m_xObjectSpaceOri, iBone, false, 0);
    ASURA_ASSERT(bOk, "Failed to relink animation.");
    if (bOk) {
        m_pxData->m_uUniqueID = pxMesh->GetUniqueID();
        m_pxData->m_iBoneID = iBone;
        m_bRelinked = true;
        SetDone();
    }
} // pdbx: the closing brace's line entry is line 2511
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::RestoreLinkedAnim is line 2525, but line 2548 is the first free one
// match: 0x00ED1D40
// Asura_ClientEntity_Container::RestoreLinkedAnim
void Asura_ClientEntity_Container::RestoreLinkedAnim(Asura_Container_LinkedAnim_Data *pxData)
{
    // pdbx: partial lift (45 of 372 instructions unrecognised)
    const unsigned int uUniqueID;
    Asura_ClientContainerInstance *pxInstance;
    bool bRelinked;
    Asura_Animation *pxParentAnimation;
    Asura_ServerEntity_PhysicalObject *pxServerAttached;
    static unsigned char ucIgnore;
    const bool bSetupOK;
    Asura_AnimationAttachment *pxAttach;
    Asura_Animation *pxAttachedAnim;
    const unsigned int uParentUniqueID;
    Asura_ClientContainerInstance *pxCollectionInstance;
    if (pxData != NULL) {
        if (pxData->m_pxLinkedAnimation == NULL) {
            return;
        }
        if (pxData->m_uMarker != 0u && pxData->m_pxAttachment != NULL) {
            if (pxData->m_pxLinkedAnimation->GetParent()) {
                return;
            }
            bRelinked = false;
            if (m_pxInstance != NULL) {
                pxInstance = m_pxInstance->FindByMarker(pxData->m_uMarker);
                if (pxInstance != NULL) {
                    pxParentAnimation = pxInstance->GetAnimation();
                    if (pxParentAnimation != NULL) {
                        bRelinked = pxData->m_pxAttachment->LinkAttachment(pxParentAnimation, pxData->m_uMarker, false);
                        if (bRelinked) {
                            if (Asura_Network::IsServer()) {
                                pxServerAttached = Asura_ServerEntity_PhysicalObject::FindEntity(pxData->m_pxLinkedAnimation->GetParentEntityGUID());
                                if (pxServerAttached != NULL) {
                                    // unrec +0x013B: mov ecx, dword ptr [eax + 4]
                                    // unrec +0x013E: mov edx, dword ptr [ecx + 4]
                                    // unrec +0x0144: lea ecx, [eax + edx + 4]
                                    // unrec +0x0148: call 0xb249d4
                                    // unrec +0x014D: cmp esi, eax
                                    // unrec +0x014F: jne 0xed1eb8
                                    if (pxServerAttached->HasAttachedWithPhysicsFlag()) {
                                        pxServerAttached->SetPhysicsObjectHandleToIgnore(GetPhysicsObjectHandleByMarker(pxData->m_uMarker));
                                    }
                                }
                            }
                        }
                    }
                }
            }
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && !bRelinked) {
                bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 2525 + 36, "bRelinked", &ucIgnore);
                if (bSetupOK) {
                    // unrec +0x01C5: mov ecx, dword ptr [eax + 4]
                    // unrec +0x01C8: mov edx, dword ptr [ecx + 4]
                    // unrec +0x01CE: lea ecx, [eax + edx + 4]
                    // unrec +0x01D2: call 0xb249d4
                    // unrec +0x01D7: push eax
                    // unrec +0x01DD: call 0xaff8c8
                    // unrec +0x01E5: movzx ecx, al
                    // unrec +0x01E8: test ecx, ecx
                    // unrec +0x01EA: je 0xed1f2d
                    // unrec +0x01EC: int3
                }
            }
            return;
        }
        uUniqueID = pxData->m_uUniqueID;
        if (uUniqueID == -1) {
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && (1 & 1) != 0) {
                bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 2525 + 43, "0", &ucIgnore);
                if (bSetupOK) {
                    // unrec +0x024F: mov ecx, dword ptr [eax + 4]
                    // unrec +0x0252: mov edx, dword ptr [ecx + 4]
                    // unrec +0x0258: lea ecx, [eax + edx + 4]
                    // unrec +0x025C: call 0xb249d4
                    // unrec +0x0261: push eax
                    // unrec +0x0267: call 0xaff8c8
                    // unrec +0x026F: movzx ecx, al
                    // unrec +0x0272: test ecx, ecx
                    // unrec +0x0274: je 0xed1fb7
                    // unrec +0x0276: int3
                }
            }
            return;
        }
        bRelinked = false;
        pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
        if (pxInstance != NULL) {
            pxParentAnimation = pxInstance->GetAnimation();
            AsuraAssert_CheckForInitialise();
            if (ucIgnore != g_ucAssertIgnoreCounter && pxParentAnimation == NULL) {
                bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 2525 + 55, "pxParentAnimation", &ucIgnore);
                if (bSetupOK) {
                    // unrec +0x030D: mov edx, dword ptr [ecx + 4]
                    // unrec +0x0310: mov eax, dword ptr [edx + 4]
                    // unrec +0x0316: lea ecx, [ecx + eax + 4]
                    // unrec +0x031A: call 0xb249d4
                    // unrec +0x031F: push eax
                    // unrec +0x0325: call 0xaff8c8
                    // unrec +0x032D: movzx edx, al
                    // unrec +0x0330: test edx, edx
                    // unrec +0x0332: je 0xed2075
                    // unrec +0x0334: int3
                }
            }
            if (pxParentAnimation != NULL) {
                pxAttach = pxParentAnimation->GetFirstAttachment();
                for (; pxAttach != NULL; pxAttach = pxAttach->GetNextAttachment()) {
                    pxAttachedAnim = pxAttach->GetAttachedAnimation();
                    if (pxAttachedAnim == pxData->m_pxLinkedAnimation) {
                        return;
                    }
                }
                if (pxParentAnimation->GetSkin(0u)) {
                    if (pxParentAnimation->GetSkin(0u)->NumberOfBones > pxData->m_iBoneID) {
                        bRelinked = pxParentAnimation->LinkAnimation_BoneRelativeObjectSpace(pxData->m_pxLinkedAnimation, pxData->m_xObjectSpacePos, pxData->m_xObjectSpaceOri, pxData->m_iBoneID, false, 0);
                    }
                }
            }
        }
        if (!bRelinked) {
            uParentUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
            pxCollectionInstance = m_pxInstance->FindFromUniqueID(uParentUniqueID);
            if (pxCollectionInstance != NULL) {
                Asura_Container_ClientFunctor_RelinkAnimation xFunctor(pxData, false);
                pxCollectionInstance->Traverse(xFunctor);
                bRelinked = xFunctor.WasRelinkedSuccessfully();
                if (!bRelinked) {
                    Asura_Container_ClientFunctor_RelinkAnimation xFunctor(pxData, true);
                    pxCollectionInstance->Traverse(xFunctor);
                    bRelinked = xFunctor.WasRelinkedSuccessfully();
                }
            }
        }
        AsuraAssert_CheckForInitialise();
        if (ucIgnore != g_ucAssertIgnoreCounter && !bRelinked) {
            bSetupOK = Asura_AssertfSetup("c:\\sourcecode\\asura_root\\asura\\independent\\entity\\container\\asura_cliententity_container.cpp", 2525 + 112, "bRelinked", &ucIgnore);
            if (bSetupOK) {
                // unrec +0x0509: mov edx, dword ptr [ecx + 4]
                // unrec +0x050C: mov eax, dword ptr [edx + 4]
                // unrec +0x0512: lea ecx, [ecx + eax + 4]
                // unrec +0x0516: call 0xb249d4
                // unrec +0x051B: push eax
                // unrec +0x0521: call 0xaff8c8
                // unrec +0x0529: movzx edx, al
                // unrec +0x052C: test edx, edx
                // unrec +0x052E: je 0xed2271
            }
        }
    }
} // pdbx: the closing brace's line entry is line 2638
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetContainerStateMachine is line 2644, but line 2703 is the first free one
// match: 0x00ED2870
// Asura_ClientEntity_Container::GetContainerStateMachine
const Asura_ContainerStateMachine *Asura_ClientEntity_Container::GetContainerStateMachine() const
{
    const Asura_Container *pxContainer;
    const Asura_Container_Collection *pxCollection;
    pxContainer = Asura_Container_System::FindContainer(m_uContainerHash);
    if (pxContainer != NULL) {
        if (pxContainer->GetClassification() == 3u) {
            pxCollection = pxContainer;
            return &pxCollection->GetStateMachine();
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 2653
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetPhysicsObject_Internal is line 2666, but line 2719 is the first free one
// match: 0x00ED2900
// Asura_ClientEntity_Container::GetPhysicsObject_Internal
Asura_Physics_Object *Asura_ClientEntity_Container::GetPhysicsObject_Internal(unsigned int uUniqueID) const
{
    Asura_ClientContainerInstance_Mesh *pxMeshInstance;
    if (uUniqueID == -1) {
        return NULL;
    }
    if (m_pxInstance != NULL) {
        pxMeshInstance = m_pxInstance->FindFromUniqueID_Mesh(uUniqueID);
        if (pxMeshInstance != NULL) {
            return pxMeshInstance->GetPhysicsObject();
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 2682
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetStoredPhysicsData is line 2689, but line 2736 is the first free one
// match: 0x00ED29A0
// Asura_ClientEntity_Container::GetStoredPhysicsData
const Asura_Container_PhysicsBlock *Asura_ClientEntity_Container::GetStoredPhysicsData(unsigned int uUniqueID) const
{
    const unsigned int uParentID;
    const Asura_Container_PhysicsBlock *const pxStoredParent;
    const Asura_Container_PhysicsBlock *pxStored;
    pxStored = m_xPhysicsBlockStorage.Find(uUniqueID);
    if (pxStored != NULL) {
        return pxStored;
    }
    if (m_pxInstance == NULL) {
        return NULL;
    }
    if (uUniqueID == 0u) {
        return NULL;
    }
    uParentID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
    pxStoredParent = m_xPhysicsBlockStorage.Find(uParentID);
    if (pxStoredParent != NULL) {
        if (UsesParentStoredPhysicsData(uUniqueID)) {
            return pxStoredParent;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 2711
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetStoredPhysicsData is line 2718, but line 2763 is the first free one
// match: 0x00ED2A90
// Asura_ClientEntity_Container::GetStoredPhysicsData
Asura_Container_PhysicsBlock *Asura_ClientEntity_Container::GetStoredPhysicsData(unsigned int uUniqueID)
{
    const unsigned int uParentID;
    Asura_Container_PhysicsBlock *const pxStoredParent;
    Asura_Container_PhysicsBlock *pxStored;
    pxStored = m_xPhysicsBlockStorage.Find(uUniqueID);
    if (pxStored != NULL) {
        return pxStored;
    }
    if (m_pxInstance == NULL) {
        return NULL;
    }
    if (uUniqueID == 0u) {
        return NULL;
    }
    uParentID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
    pxStoredParent = m_xPhysicsBlockStorage.Find(uParentID);
    if (pxStoredParent != NULL) {
        if (UsesParentStoredPhysicsData(uUniqueID)) {
            return pxStoredParent;
        }
    }
    return NULL;
} // pdbx: the closing brace's line entry is line 2740
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetCentreOfMass is line 2745, but line 2790 is the first free one
// match: 0x00ED2B80
// Asura_ClientEntity_Container::GetCentreOfMass
Asura_AVector3 Asura_ClientEntity_Container::GetCentreOfMass(unsigned int uUniqueID) const
{
    // pdbx: partial lift (1 of 32 instructions unrecognised)
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        *(null) = pxPhysics->GetCentreOfMass();
        pxPhysics->GetCentreOfMass();
        // unrec +0x005C: jmp 0xed2c02
    }
    Asura_Vector_3 xPosition(GetPosition(uUniqueID));
    return Asura_AVector3(xPosition);
} // pdbx: the closing brace's line entry is line 2756
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetPosition is line 2760, but line 2806 is the first free one
// match: 0x00ED2DF0
// Asura_ClientEntity_Container::GetPosition
const Asura_Vector_3 &Asura_ClientEntity_Container::GetPosition(unsigned int uUniqueID) const
{
    const Asura_Container_PhysicsBlock *pxStored;
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        return pxPhysics->GetPosition();
    }
    pxStored = GetStoredPhysicsData(uUniqueID);
    if (pxStored != NULL) {
        if (pxStored->m_pxPosOri != NULL) {
            return *pxStored->m_pxPosOri;
        }
        if (pxStored->m_pxInterpolator != NULL) {
            return pxStored->m_pxInterpolator->GetLastReportedPosition();
        }
    }
    return GetCurrentPosition();
} // pdbx: the closing brace's line entry is line 2785
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetOrientation is line 2788, but line 2828 is the first free one
// match: 0x00ED2ED0
// Asura_ClientEntity_Container::GetOrientation
const Asura_Matrix_3x3 &Asura_ClientEntity_Container::GetOrientation(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
    } else {
    }
    return Asura_Maths::IdentityMatrix3x3;
} // pdbx: the closing brace's line entry is line 2791
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetImpulse is line 2794, but line 2840 is the first free one
// match: 0x00ED2F70
// Asura_ClientEntity_Container::GetImpulse
const Asura_Vector_3 &Asura_ClientEntity_Container::GetImpulse(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
    } else {
    }
    return Asura_Maths::ZeroVector3;
} // pdbx: the closing brace's line entry is line 2797
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetVelocity is line 2800, but line 2852 is the first free one
// match: 0x00ED3010
// Asura_ClientEntity_Container::GetVelocity
const Asura_Vector_3 &Asura_ClientEntity_Container::GetVelocity(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        return pxPhysics->GetLinVelocity();
    }
    return Asura_Maths::ZeroVector3;
} // pdbx: the closing brace's line entry is line 2808
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetAngVelocity is line 2811, but line 2864 is the first free one
// match: 0x00ED3090
// Asura_ClientEntity_Container::GetAngVelocity
void Asura_ClientEntity_Container::GetAngVelocity(unsigned int uUniqueID, Asura_Vector_3 &xAng) const
{
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        Asura_Vector_3 xLin;
        pxPhysics->GetVelocities(xLin, xAng);
        return;
    }
    xAng = Asura_Maths::ZeroVector3;
} // pdbx: the closing brace's line entry is line 2820
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::IsPhysicsObjectIgnored is line 2823, but line 2878 is the first free one
// match: 0x00ED3160
// Asura_ClientEntity_Container::IsPhysicsObjectIgnored
bool Asura_ClientEntity_Container::IsPhysicsObjectIgnored(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
    } else {
    }
    return true;
} // pdbx: the closing brace's line entry is line 2826
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetPhysicsObjectHandle is line 2829, but line 2890 is the first free one
// match: 0x00ED31F0
// Asura_ClientEntity_Container::GetPhysicsObjectHandle
int Asura_ClientEntity_Container::GetPhysicsObjectHandle(unsigned int uUniqueID) const
{
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
    } else {
    }
    return -1;
} // pdbx: the closing brace's line entry is line 2832
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetPhysicsObjectHandleByMarker is line 2835, but line 2902 is the first free one
// match: 0x00ED3280
// Asura_ClientEntity_Container::GetPhysicsObjectHandleByMarker
int Asura_ClientEntity_Container::GetPhysicsObjectHandleByMarker(unsigned int uMarker) const
{
    // pdbx: partial lift (1 of 22 instructions unrecognised)
    Asura_ClientContainerInstance *pxInstance;
    pxInstance = m_pxInstance->FindByMarker(uMarker);
    if (pxInstance != NULL) {
        return GetPhysicsObjectHandle(pxInstance->GetUniqueID());
    }
    // unrec +0x0065: or eax, 0xffffffff
} // pdbx: the closing brace's line entry is line 2842
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetInvMass is line 2846, but line 2915 is the first free one
// match: 0x00ED3320
// Asura_ClientEntity_Container::GetInvMass
float Asura_ClientEntity_Container::GetInvMass(unsigned int uUniqueID, bool bReturnEffectiveValue) const
{
    const Asura_Physics_Object *const pxPhysics;
    pxPhysics = GetPhysicsObject(uUniqueID);
    if (pxPhysics != NULL) {
        return pxPhysics->GetInvMass(bReturnEffectiveValue);
    }
    if (bReturnEffectiveValue) {
    } else {
    }
    return 1.0f;
} // pdbx: the closing brace's line entry is line 2855
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::GetMarkerLocationFromHash is line 2863, but line 2930 is the first free one
// match: 0x00ED33D0
// Asura_ClientEntity_Container::GetMarkerLocationFromHash
bool Asura_ClientEntity_Container::GetMarkerLocationFromHash(unsigned int uUniqueID, unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient, bool bWorldSpace) const
{
    const Asura_ClientContainerInstance *pxInstance;
    Asura_Animation *pxAnim;
    if (m_pxInstance != NULL) {
        pxInstance = m_pxInstance->FindFromUniqueID(uUniqueID);
        if (pxInstance != NULL) {
            pxAnim = pxInstance->GetAnimation();
            if (pxAnim != NULL) {
                return pxAnim->GetMarkerLocationFromHash(uMarkerHash, pxOutputPosition, pxOutputOrient, bWorldSpace, -1);
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2878
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::HandleEvents is line 2887, but line 2948 is the first free one
// match: 0x00ED34A0
// Asura_ClientEntity_Container::HandleEvents
void Asura_ClientEntity_Container::HandleEvents()
{
    if (m_pxInstance != NULL) {
        InitialiseEventContext();
        m_xInterface.HandleEvents(m_xHandleEventContexts);
    }
} // pdbx: the closing brace's line entry is line 2896
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::InitialiseEventContext is line 2902, but line 2958 is the first free one
// match: 0x00ED3520
// Asura_ClientEntity_Container::InitialiseEventContext
void Asura_ClientEntity_Container::InitialiseEventContext()
{
    Asura_EventContext_Container_MeshAnimFinished *pxContext_MeshContainerHash;
    Asura_EventContext_ClientContainerInstance_Collection *pxNewContext_ClientContainerInstance_Collection;
    Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID;
    Asura_EventContext_ClientEntityContainer *pxNewContext_ClientEntityContainer;
    if (m_xHandleEventContexts.IsEmpty()) {
        if (m_xHandleEventContexts.Create<Asura_EventContext_ClientEntityContainer>(pxNewContext_ClientEntityContainer)) {
            pxNewContext_ClientEntityContainer->SetEntity(*this);
        }
        if (m_xHandleEventContexts.Create<Asura_EventContext_ClientContainerInstance_Collection>(pxNewContext_ClientContainerInstance_Collection)) {
            pxNewContext_ClientContainerInstance_Collection->SetInstance(m_pxInstance);
        }
        pxContext_UniqueID = NULL;
        m_xHandleEventContexts.Create<Asura_EventContext_ContainerInstance_UniqueID>(pxContext_UniqueID);
        pxContext_MeshContainerHash = NULL;
        m_xHandleEventContexts.Create<Asura_EventContext_Container_MeshAnimFinished>(pxContext_MeshContainerHash);
    }
} // pdbx: the closing brace's line entry is line 2928
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::UsesParentStoredPhysicsData is line 2934, but line 2980 is the first free one
// match: 0x00ED3730
// Asura_ClientEntity_Container::UsesParentStoredPhysicsData
bool Asura_ClientEntity_Container::UsesParentStoredPhysicsData(unsigned int uUniqueID) const
{
    const unsigned int uParentID;
    const Asura_Container_Collection &xCollection;
    const Asura_Container_Mesh *pxMesh;
    const Asura_Container_Attachment *pxAttachment;
    const unsigned int uChildNum;
    const Asura_ClientContainerInstance_Collection *pxCollectionInstance;
    uParentID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
    pxCollectionInstance = m_pxInstance->FindFromUniqueID_Collection(uParentID);
    if (pxCollectionInstance == NULL) {
        return false;
    }
    xCollection = pxCollectionInstance->GetContainer();
    pxAttachment = NULL;
    pxMesh = NULL;
    uChildNum = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(uUniqueID);
    if (xCollection.GetChildMesh(uChildNum, pxAttachment, pxMesh)) {
        if (pxAttachment != NULL) {
            if (pxAttachment->GetMarkerPointHash()) {
                return false;
            }
        }
        if (pxMesh != NULL) {
            if (pxMesh->IsUsingSharedPhysics()) {
                return true;
            }
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 2960
// pdbx: overlap: the first line entry of AnyMeshRendered_Functor::AnyMeshRendered_Functor is line 2966, but line 3014 is the first free one
// match: 0x00ED39E0
// AnyMeshRendered_Functor::AnyMeshRendered_Functor
AnyMeshRendered_Functor::AnyMeshRendered_Functor()
    : m_bResult(false)
{ }
// pdbx: overlap: the first line entry of AnyMeshRendered_Functor::Process is line 2969, but line 3020 is the first free one
// match: 0x00ED3A50
// AnyMeshRendered_Functor::Process
void AnyMeshRendered_Functor::Process(const Asura_ClientContainerInstance *pxEntry)
{
    Asura_Animation *pxAnim;
    pxAnim = pxEntry->GetAnimation();
    if (pxAnim != NULL) {
        if (pxAnim->GetLastRenderedFrameStamp() == Asura_Timers::GetFrameNumber()) {
            m_bResult = true;
        }
    }
} // pdbx: the closing brace's line entry is line 2978
// pdbx: overlap: the first line entry of AnyMeshRendered_Functor::GetResult is line 2980, but line 3033 is the first free one
// match: 0x00ED3AE0
// AnyMeshRendered_Functor::GetResult
bool AnyMeshRendered_Functor::GetResult() const
{ return m_bResult; }
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::WasRenderedThisFrame is line 2985, but line 3038 is the first free one
// match: 0x00ED38A0
// Asura_ClientEntity_Container::WasRenderedThisFrame
bool Asura_ClientEntity_Container::WasRenderedThisFrame() const
{
    AnyMeshRendered_Functor xFunctor;
    if (GetClientInstanceRoot()) {
        GetClientInstanceRoot()->Traverse(xFunctor);
        return xFunctor.GetResult();
    }
    return Asura_Entity_Renderable::WasRenderedThisFrame();
} // pdbx: the closing brace's line entry is line 2993
// pdbx: overlap: the first line entry of Asura_Container_ClientFunctor_FindPhysicsHandle::ProcessMesh is line 3001, but line 3050 is the first free one
// match: 0x00ED3BE0
// Asura_Container_ClientFunctor_FindPhysicsHandle::ProcessMesh
void Asura_Container_ClientFunctor_FindPhysicsHandle::ProcessMesh(const Asura_ClientContainerInstance_Mesh *pxEntry)
{
    const Asura_Container_Mesh &xMesh;
    const Asura_Physics_Object *pxPhysics;
    xMesh = pxEntry->GetContainer();
    if (xMesh.GetMeshGroupHash() == m_uMeshGroupHash) {
        pxPhysics = pxEntry->GetPhysicsObject();
        if (pxPhysics != NULL) {
            if (!pxPhysics->IsIgnore()) {
                if (pxPhysics->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC) {
                    m_iHandle = pxPhysics->GetHandle();
                    if (m_iFirstHandle == -1) {
                        m_iFirstHandle = m_iHandle;
                    }
                }
            }
        }
    }
} // pdbx: the closing brace's line entry is line 3019
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::SetDisableShadows is line 3026, but line 3072 is the first free one
// match: 0x00ED3CB0
// Asura_ClientEntity_Container::SetDisableShadows
void Asura_ClientEntity_Container::SetDisableShadows(bool bSet)
{
    if (bSet) {
        m_uOverallRenderFlags = m_uOverallRenderFlags | 0x40000000;
        return;
    }
    m_uOverallRenderFlags = m_uOverallRenderFlags & 0xBFFFFFFF;
} // pdbx: the closing brace's line entry is line 3035
// pdbx: overlap: the first line entry of Asura_ClientEntity_Container::SetDisableCSMShadows is line 3038, but line 3083 is the first free one
// match: 0x00ED3D30
// Asura_ClientEntity_Container::SetDisableCSMShadows
void Asura_ClientEntity_Container::SetDisableCSMShadows(bool bSet)
{
    if (bSet) {
        m_uOverallRenderFlags = m_uOverallRenderFlags | 0x20000000;
        return;
    }
    m_uOverallRenderFlags = m_uOverallRenderFlags & 0xDFFFFFFF;
} // pdbx: the closing brace's line entry is line 3047

// pdbx: globals the PDB places in Asura_ClientEntity_Container.obj (their lines are not recorded):
//   0x0195D068  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x0195D06C  const float LargeFloat;
//   0x0195D070  const float Pi;
//   0x0195D074  const float fSQRT_2;
//   0x01BA4923  bool dbg_bResetAllPositions;
//   0x01BA4936  unsigned char ucIgnore;
//   0x01BA4937  unsigned char ucIgnore;
//   0x01BA4938  const float fONE_OVER_SQRT_2;
//   0x01BA497C  void (__cdecl *Asura_LinkList<Asura_Container_LinkedAnim_Data>::s_pMemReturnFuncPtr)(void *);
//   0x01BA4980  void *(__cdecl *Asura_LinkList<Asura_Container_LinkedAnim_Data>::s_pMemSupplyFuncPtr)();

// pdbx: functions the PDB places in Asura_ClientEntity_Container.obj whose lines are in other files (or that have none):
//   0x00ED2430  Asura_Animation::GetParent  c:\sourcecode\asura_root\asura\independent\animation\asura_animation.h:224
//   0x00ED3EA0  Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>::Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:130
//   0x00ED9FE0  Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>::Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:131
//   0x00ED3DB0  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::~Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:93
//   0x00EDAFA0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::~Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:93
//   0x00ED3E10  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:134
//   0x00ED3E50  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:135
//   0x00EDB6F0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::IsEmpty  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:135
//   0x00ED77F0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:225
//   0x00ED8D70  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:225
//   0x00ED6090  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:233
//   0x00ED60F0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:234
//   0x00ED7710  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetLowerNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:238
//   0x00EDBA60  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetLowerNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:238
//   0x00ED7750  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetHigherNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:240
//   0x00EDBAA0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::GetHigherNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:240
//   0x00ED9210  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:297
//   0x00ED9A80  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:297
//   0x00ED92A0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::UpdateBalanceFactorAndDepth  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:326
//   0x00ED9B10  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::UpdateBalanceFactorAndDepth  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:326
//   0x00EDA030  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::RotateOnceLeft  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:362
//   0x00EDA590  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::RotateOnceLeft  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:362
//   0x00EDA130  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::RotateOnceRight  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:386
//   0x00EDA690  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::RotateOnceRight  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:386
//   0x00EDA230  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::RotateTwiceLeft  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:414
//   0x00EDA790  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::RotateTwiceLeft  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:414
//   0x00EDA3E0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::RotateTwiceRight  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:448
//   0x00EDA940  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::RotateTwiceRight  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:448
//   0x00ED98C0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::ReBalance  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:485
//   0x00ED9DB0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::ReBalance  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:485
//   0x00ED9470  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Compare  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:528
//   0x00ED9C70  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Compare  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:528
//   0x00ED95B0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Compare  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:558
//   0x00ED8390  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Find  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:571
//   0x00ED84D0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:617
//   0x00ED8C10  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:617
//   0x00ED8E10  Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Unlink  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:691
//   0x00ED9630  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Unlink  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:691
//   0x00ED6750  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:824
//   0x00EDADC0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:824
//   0x00ED6BB0  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:866
//   0x00EDB1F0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:866
//   0x00ED6B50  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:872
//   0x00ED7B40  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::InsertReturningNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:912
//   0x00ED7E80  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::InsertReturningNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:912
//   0x00ED6C10  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Insert  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:941
//   0x00ED67D0  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::InsertReturningIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:950
//   0x00ED7F50  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::UnlinkNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:979
//   0x00ED82F0  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::UnlinkNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:979
//   0x00ED6C80  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:997
//   0x00ED7980  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:997
//   0x00ED6960  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1013
//   0x00EDB160  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Erase  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1013
//   0x00ED6850  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1029
//   0x00EDB000  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::Clear  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1029
//   0x00ED7AE0  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::FindNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1051
//   0x00ED6AA0  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1057
//   0x00ED69F0  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::FindIterator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1066
//   0x00ED7A00  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::SetAutoBalancing  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1086
//   0x00EDB250  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::SetAutoBalancing  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1086
//   0x00ED80B0  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1103
//   0x00ED8A20  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::AllocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1103
//   0x00ED7DF0  Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1127
//   0x00ED8220  Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::DeallocateNode  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_binarytree.h:1127
//   0x00ED9990  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00ED9E80  Asura_CollectionHelper_Allocation::Allocate<Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:48
//   0x00ED8B90  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x00ED9A00  Asura_CollectionHelper_Allocation::Deallocate<Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:49
//   0x00ED7D10  Asura_CollectionIterator_Factory<Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock> >::Create<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00ED7D80  Asura_CollectionIterator_Factory<Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock> >::Create<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00EDB680  Asura_CollectionIterator_Factory<Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> > >::Create<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00ED7C10  Asura_CollectionIterator_Factory<Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock> >::Create<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00ED7C90  Asura_CollectionIterator_Factory<Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock> >::Create<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > const ,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:83
//   0x00ED91C0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:60
//   0x00EDBC50  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:60
//   0x00ED7450  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:61
//   0x00EDB7A0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:61
//   0x00ED74B0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:65
//   0x00EDB800  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:65
//   0x00ED7510  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::VisitLowerNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:68
//   0x00EDB860  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::VisitLowerNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:68
//   0x00ED7570  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::VisitNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:69
//   0x00EDB8C0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::VisitNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:69
//   0x00ED75C0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::VisitHigherNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:70
//   0x00EDB910  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::VisitHigherNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:70
//   0x00ED7790  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:76
//   0x00EDB3E0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:76
//   0x00ED5D20  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:77
//   0x00ED5D80  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:78
//   0x00ED7620  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::HasVisitedLowerNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:81
//   0x00EDB970  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::HasVisitedLowerNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:81
//   0x00ED7670  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::HasVisitedNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:82
//   0x00EDB9C0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::HasVisitedNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:82
//   0x00ED76C0  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_Container_PhysicsBlock,Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::HasVisitedHigherNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:83
//   0x00EDBA10  Asura_CollectionHelper_Algorithms::Implementation::BinaryTree_StackElement<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_CollectionNode_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > >::HasVisitedHigherNode  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:83
//   0x00ED73F0  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:140
//   0x00EDB330  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >::GetKey  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:140
//   0x00ED4DE0  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:143
//   0x00ED4E80  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:145
//   0x00EDB110  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >::IsIterating  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:145
//   0x00ED4ED0  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:147
//   0x00EDB390  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >::IsValid  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:147
//   0x00ED4C40  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:205
//   0x00ED4CA0  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:215
//   0x00ED4D40  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::GetDataPointer  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:216
//   0x00ED7FF0  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:226
//   0x00EDB740  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >::Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:226
//   0x00ED8050  Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:227
//   0x00ED88B0  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:251
//   0x00EDBAE0  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >::Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:251
//   0x00ED8630  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:295
//   0x00ED6D00  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:368
//   0x00ED6E00  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_Container_PhysicsBlock>::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:389
//   0x00EDB440  Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >::Next  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_binarytreedata.h:389
//   0x00ED9EF0  Asura_Pair<unsigned int,Asura_Container_PhysicsBlock>::Asura_Pair<unsigned int,Asura_Container_PhysicsBlock>  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00ED9F70  Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >::Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:50
//   0x00ED7850  Asura_Pair<unsigned int,Asura_Container_PhysicsBlock>::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x00ED8DD0  Asura_Pair<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage> >::GetValue1  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x00ED6660  Asura_Pair<unsigned int,Asura_Container_PhysicsBlock>::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:84
//   0x00ED66A0  Asura_Pair<unsigned int,Asura_Container_PhysicsBlock>::GetPointer2  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:85
//   0x00ED6290  Asura_ListElt<Asura_Container_LinkedAnim_Data>::Asura_ListElt<Asura_Container_LinkedAnim_Data>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:47
//   0x00ED5FA0  Asura_ListElt<Asura_Container_LinkedAnim_Data>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:53
//   0x00ED5FE0  Asura_ListElt<Asura_Container_LinkedAnim_Data>::Data  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:56
//   0x00ED6340  Asura_ListElt<Asura_Container_LinkedAnim_Data>::SetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:59
//   0x00ED6480  Asura_ListElt<Asura_Container_LinkedAnim_Data>::~Asura_ListElt<Asura_Container_LinkedAnim_Data>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:62
//   0x00ED64C0  Asura_ListElt<Asura_Container_LinkedAnim_Data>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:68
//   0x00ED6520  Asura_ListElt<Asura_Container_LinkedAnim_Data>::SetPrev  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:73
//   0x00ED4800  Asura_LinkList<Asura_Container_LinkedAnim_Data>::Asura_LinkList<Asura_Container_LinkedAnim_Data>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:101
//   0x00ED4860  Asura_LinkList<Asura_Container_LinkedAnim_Data>::~Asura_LinkList<Asura_Container_LinkedAnim_Data>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:113
//   0x00ED55F0  Asura_LinkList<Asura_Container_LinkedAnim_Data>::Clear  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:126
//   0x00ED48B0  Asura_LinkList<Asura_Container_LinkedAnim_Data>::Push_Front  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:139
//   0x00ED5700  Asura_LinkList<Asura_Container_LinkedAnim_Data>::PushFront  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:141
//   0x00ED5850  Asura_LinkList<Asura_Container_LinkedAnim_Data>::Front  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:181
//   0x00ED5890  Asura_LinkList<Asura_Container_LinkedAnim_Data>::Find  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:188
//   0x00ED4910  Asura_LinkList<Asura_Container_LinkedAnim_Data>::Remove  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:242
//   0x00ED5980  Asura_LinkList<Asura_Container_LinkedAnim_Data>::Remove  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:247
//   0x00ED4980  Asura_LinkList<Asura_Container_LinkedAnim_Data>::Size  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:359
//   0x00ED4F20  Asura_LinkList_It<Asura_Container_LinkedAnim_Data>::Asura_LinkList_It<Asura_Container_LinkedAnim_Data>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:397
//   0x00ED4FA0  Asura_LinkList_It<Asura_Container_LinkedAnim_Data>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:426
//   0x00ED5000  Asura_LinkList_It<Asura_Container_LinkedAnim_Data>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:461
//   0x00ED5090  Asura_LinkList_It<Asura_Container_LinkedAnim_Data>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:482
//   0x00ED5DE0  Asura_LinkList_It<Asura_Container_LinkedAnim_Data>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:488
//   0x00EDAE40  Asura_Hashed_List<Asura_ClientEntity_Container>::Asura_Hashed_List<Asura_ClientEntity_Container>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:69
//   0x00EDBCA0  Asura_Hashed_List<Asura_ClientEntity_Container>::~Asura_Hashed_List<Asura_ClientEntity_Container>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:84
//   0x00EDBE00  Asura_Hashed_List<Asura_ClientEntity_Container>::Clear  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:100
//   0x00ED49C0  Asura_Hashed_List<Asura_ClientEntity_Container>::AddToList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:121
//   0x00ED5AC0  Asura_Hashed_List<Asura_ClientEntity_Container>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:144
//   0x00ED4B80  Asura_Hashed_List<Asura_ClientEntity_Container>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:186
//   0x00ED6150  Asura_Hashed_List<Asura_ClientEntity_Container>::FlushDeletedNodes  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:235
//   0x00ED5C00  Asura_Hashed_List<Asura_ClientEntity_Container>::StartIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:273
//   0x00ED5C50  Asura_Hashed_List<Asura_ClientEntity_Container>::FinishIteration  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:278
//   0x00ED50E0  Asura_Hashed_List_It<Asura_ClientEntity_Container>::Asura_Hashed_List_It<Asura_ClientEntity_Container>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:310
//   0x00ED51B0  Asura_Hashed_List_It<Asura_ClientEntity_Container>::~Asura_Hashed_List_It<Asura_ClientEntity_Container>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:332
//   0x00ED5210  Asura_Hashed_List_It<Asura_ClientEntity_Container>::GetCurrent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:338
//   0x00ED52C0  Asura_Hashed_List_It<Asura_ClientEntity_Container>::Next  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:347
//   0x00ED53F0  Asura_Hashed_List_It<Asura_ClientEntity_Container>::Done  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:370
//   0x00ED5E40  Asura_Hashed_List_It<Asura_ClientEntity_Container>::Restart  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:374
//   0x00ED7890  Asura_Maths::IsPowerOf2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:360
//   0x00ED7040  Asura_EventContextCollection::Create<Asura_EventContext_ClientEntityContainer>  c:\sourcecode\asura_root\asura\independent\core\events\asura_eventcontext.h:129
//   0x00ED7180  Asura_EventContextCollection::Create<Asura_EventContext_ContainerInstance_UniqueID>  c:\sourcecode\asura_root\asura\independent\core\events\asura_eventcontext.h:129
//   0x00ED7280  Asura_EventContextCollection::Create<Asura_EventContext_Container_MeshAnimFinished>  c:\sourcecode\asura_root\asura\independent\core\events\asura_eventcontext.h:129
//   0x00EC9320  Asura_PosAndOriInterpolator::SetCollisionObject  c:\sourcecode\asura_root\asura\independent\entity\asura_posandoriinterpolator.h:65
//   0x00ECCB40  Asura_PosAndOriInterpolator::GetProcessNewDataIncrement  c:\sourcecode\asura_root\asura\independent\entity\asura_posandoriinterpolator.h:74
//   0x00EC9370  Asura_PosAndOriInterpolator::SetUseCentreOfMassOffset  c:\sourcecode\asura_root\asura\independent\entity\asura_posandoriinterpolator.h:81
//   0x00ECEAB0  Asura_ClientContainerInstance::SetParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:298
//   0x00ED4790  Asura_ClientContainerInstance::SetParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:299
//   0x00ECE860  Asura_ClientContainerInstance_Collection::GetCurrentState  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:777
//   0x00ECEB20  Asura_ClientContainerInstance_Collection::SetInputStateOverrideStickyFlag  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:782
//   0x00ECF1F0  Asura_ClientContainerInstance_Collection::ResetInputStateOverride  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:783
//   0x00ECE8A0  Asura_ClientContainerInstance_Collection::GetInputStateOverrideFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:784
//   0x00ECF290  Asura_ClientContainerInstance_Collection::HasInputStateOverrides  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:785
//   0x00ED0E20  Asura_ClientContainerInstance_Attachment::GetParentMeshForMarker  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:1127
//   0x00ECF140  Asura_ClientContainerInstance_Health::GetHealth  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:1646
//   0x00ECAC20  Asura_ContainerInterface_ClientInstance::SetEventContext  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2047
//   0x00ECAC70  Asura_ContainerInterface_ClientInstance::SetClientEntity  c:\sourcecode\asura_root\asura\independent\entity\container\asura_clientcontainerinstance.h:2051
//   0x00EC9670  Asura_Container_PhysicsBlock::GetPhysics  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:55
//   0x00ECC640  Asura_Container_PhysicsBlock::SetPhysicsObjectCullingAllowed  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:61
//   0x00ECEDE0  Asura_Container_PhysicsBlock_Storage::ResetAll  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:91
//   0x00ECA170  Asura_Container_PhysicsBlock_Storage::GetOwner  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:103
//   0x00ECACC0  Asura_Container_PhysicsBlock_Storage::SetInterfaceHandle  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:106
//   0x00ECD730  Asura_Container_PhysicsBlock_Storage::GetNumber  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:109
//   0x00ECD780  Asura_Container_PhysicsBlock_Storage::GetNumDynamic  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:110
//   0x00ED5EB0  Asura_Container_Storage<float>::Asura_Container_Storage<float>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:173
//   0x00ED5F20  Asura_Container_Storage<Asura_Container_SharedMeshCachedData>::Asura_Container_Storage<Asura_Container_SharedMeshCachedData>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:173
//   0x00ED3EF0  Asura_Container_StorageArray<float>::Asura_Container_StorageArray<float>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:184
//   0x00ED4340  Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>::Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:184
//   0x00ED3F40  Asura_Container_StorageArray<float>::~Asura_Container_StorageArray<float>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:186
//   0x00ED4390  Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>::~Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:186
//   0x00ED3F90  Asura_Container_StorageArray<float>::GetSize  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:188
//   0x00ED43E0  Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>::GetSize  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:188
//   0x00ED3FD0  Asura_Container_StorageArray<float>::Allocate  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:191
//   0x00ED4420  Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>::Allocate  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:191
//   0x00ED40E0  Asura_Container_StorageArray<float>::Add  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:203
//   0x00ED4530  Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>::Add  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:203
//   0x00ED4260  Asura_Container_StorageArray<float>::CopyToInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:234
//   0x00ED46C0  Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>::CopyToInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:234
//   0x00ED54F0  Asura_Container_StorageArray<float>::Clear  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:255
//   0x00ED5570  Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData>::Clear  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:255
//   0x00ED1980  Asura_Container_LinkedAnim_Data::Asura_Container_LinkedAnim_Data  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:281
//   0x00ED1360  Asura_Container_LinkedAnim_Data::Asura_Container_LinkedAnim_Data  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:295
//   0x00ED1780  Asura_Container_LinkedAnim_Data::Asura_Container_LinkedAnim_Data  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:306
//   0x00ED5930  Asura_Container_LinkedAnim_Data::operator==  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:310
//   0x00ED63A0  Asura_Container_LinkedAnim_Data::operator=  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:315
//   0x00ED39A0  Asura_ClientEntity_Container::GetClientInstanceRoot  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:412
//   0x00ECAD20  Asura_ClientEntity_Container::ProcessProjectCreateMessageData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:445
//   0x00ECAD60  Asura_ClientEntity_Container::PostChangeInitialisation  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:449
//   0x00ED2D90  Asura_ClientEntity_Container::GetPhysicsObject  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:517
//   0x00ECD910  Asura_ClientEntity_Container::GetList  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:551
//   0x00ECADA0  Asura_ClientEntity_Container::PostCreateOrDestroyInstance  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:569
//   0x00ECB980  Asura_ClientEntity_Container::SetExternallyControlled  c:\sourcecode\asura_root\asura\independent\entity\container\asura_cliententity_container.h:592
//   0x00ED0D80  Asura_Container_Mesh::IsUsingSharedPhysics  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container.h:306
//   0x00ECC820  Asura_Container_PhysicsParam::Asura_Container_PhysicsParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:119
//   0x00ECCE90  Asura_Container_FloatParam::Asura_Container_FloatParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:141
//   0x00ECD060  Asura_Container_ForcedOffInstanceParam::Asura_Container_ForcedOffInstanceParam  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:159
//   0x00ECD1C0  Asura_Container_SharedMeshCachedData::Asura_Container_SharedMeshCachedData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:183
//   0x00ECD240  Asura_Container_SharedMeshCachedData::Reset  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:186
//   0x00ECB840  Asura_Container_Create_Stream::Asura_Container_Create_Stream  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_messages.h:217
//   0x00ECDCF0  Asura_Container_System::SetDoingActivate  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_system.h:274
//   0x00ECDDF0  Asura_Container_System::SetDoingDeactivate  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_system.h:278
//   0x00ECEB80  Asura_Container_System::SetDoingDamageOverrideChange  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_system.h:291
//   0x00ECD7C0  Asura_Container_System::GetClientEntityDebugRenderGuid  c:\sourcecode\asura_root\asura\independent\entity\container\asura_container_system.h:313
//   0x00ED7140  Asura_EventContext_ClientEntityContainer::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containereventcontext.h:95
//   0x00ECEFC0  Asura_ContainerTraversalFlags::AddClassification  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerinstance.h:80
//   0x00EDACB0  Asura_ContainerRegisterClientEntity<Asura_ClientEntity_Container>::Asura_ContainerRegisterClientEntity<Asura_ClientEntity_Container>  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:121
//   0x00EDAD20  Asura_ContainerRegisterClientEntity<Asura_ClientEntity_Container>::Create  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerregistry.h:126
//   0x00ECE330  Asura_Container_OverrideFlags::Asura_Container_OverrideFlags  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:358
//   0x00ECF250  Asura_Container_OverrideFlags::Reset  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:361
//   0x00ECF2F0  Asura_Container_OverrideFlags::HasOverrides  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:364
//   0x00ECE380  Asura_Container_OverrideFlags::SetSticky  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:410
//   0x00ECE3E0  Asura_Container_OverrideFlags::SetBit  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:415
//   0x00ECE7E0  Asura_Container_InputStateWithOverride::Asura_Container_InputStateWithOverride  c:\sourcecode\asura_root\asura\independent\entity\container\asura_containerstate.h:441
//   0x00ECA0D0  Asura_ServerEntity_Container::ClearPendingVelocity  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:228
//   0x00ECA120  Asura_ServerEntity_Container::HasPendingVelocityData  c:\sourcecode\asura_root\asura\independent\entity\container\asura_serverentity_container.h:268
//   0x00ED0750  ApplyForceMsg_ImpulseData::GetIgnoreMass  c:\sourcecode\asura_root\asura\independent\entity\physicalobject\asura_applyforce_messages.h:43
//   0x00ED2C80  _mm_asura_loadu3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:99
//   0x00ED66E0  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00ED9400  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00ED7380  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00ECCAE0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x00ED78E0  Asura_Maths::GetCeilPow2  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:166
//   0x00ED06B0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x018C3480  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x00ECB8C0  Asura_Container_Create_Stream::`scalar deleting destructor'  (no line entries)
//   0x00ECB930  Asura_Container_Create_Stream::~Asura_Container_Create_Stream  (no line entries)
//   0x00ECE8E0  Asura_Container_InputStateWithOverride::~Asura_Container_InputStateWithOverride  (no line entries)
//   0x00ECF340  Asura_Container_ClientFunctor_RestoreHealth::`scalar deleting destructor'  (no line entries)
//   0x00ECF3B0  Asura_Container_ClientFunctor_RestoreHealth::~Asura_Container_ClientFunctor_RestoreHealth  (no line entries)
//   0x00ECFCB0  Asura_Container_ClientFunctor_IsDamageable::`scalar deleting destructor'  (no line entries)
//   0x00ECFD20  Asura_Container_ClientFunctor_IsDamageable::~Asura_Container_ClientFunctor_IsDamageable  (no line entries)
//   0x00ED0280  Asura_Container_ClientFunctor_ApplyImpulse::`scalar deleting destructor'  (no line entries)
//   0x00ED1C80  Asura_Container_ClientFunctor_UnlinkAnimation::`scalar deleting destructor'  (no line entries)
//   0x00ED1CF0  Asura_Container_ClientFunctor_UnlinkAnimation::~Asura_Container_ClientFunctor_UnlinkAnimation  (no line entries)
//   0x00ED27B0  Asura_Container_ClientFunctor_RelinkAnimation::`scalar deleting destructor'  (no line entries)
//   0x00ED2820  Asura_Container_ClientFunctor_RelinkAnimation::~Asura_Container_ClientFunctor_RelinkAnimation  (no line entries)
//   0x00ED3B20  AnyMeshRendered_Functor::`scalar deleting destructor'  (no line entries)
//   0x00ED3B90  AnyMeshRendered_Functor::~AnyMeshRendered_Functor  (no line entries)
//   0x00ED5440  Asura_Container_SharedMeshCachedData::operator=  (no line entries)
//   0x00ED6020  Asura_ListElt<Asura_Container_LinkedAnim_Data>::`scalar deleting destructor'  (no line entries)
//   0x00ED6580  Asura_Container_LinkedAnim_Data::Asura_Container_LinkedAnim_Data  (no line entries)
//   0x00ED90A0  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::`scalar deleting destructor'  (no line entries)
//   0x00ED9110  Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >::~Asura_CollectionNode_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >  (no line entries)
//   0x00ED9160  Asura_Pair<unsigned int,Asura_Container_PhysicsBlock>::~Asura_Pair<unsigned int,Asura_Container_PhysicsBlock>  (no line entries)
//   0x00EDAB20  Asura_ClientEntity_Container::`scalar deleting destructor'  (no line entries)
//   0x00EDABB0  Asura_ClientEntity_Container::`vbase destructor'  (no line entries)
//   0x018FDF00  `dynamic atexit destructor for 'Asura_Container_PhysicsBlock_Storage::s_xPhysicsBlockStorageCollection''  (no line entries)
//   0x018FDF50  `dynamic atexit destructor for 'Asura_ClientEntity_Container::s_xList''  (no line entries)
#endif
