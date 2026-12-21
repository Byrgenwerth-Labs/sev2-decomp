#include "Entity/Intangible/Asura_ServerEntity_Physics_Constraint.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Core/Asura_HashedList.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Network/Asura_Message.h"
#include "Entity/Asura_Entity_Classification.h"















// data: 0x01BA2BD8
Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint> Asura_ServerEntity_Physics_Constraint::s_xList(4);
// match: 0x00DCB640
// Asura_ServerEntity_Physics_Constraint::Asura_ServerEntity_Physics_Constraint
Asura_ServerEntity_Physics_Constraint::Asura_ServerEntity_Physics_Constraint(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid), m_uConstraintHandle(ASURA_INVALID_HANDLE)
{
    SetNeverUpdateClient();

    Asura_ServerEntity_Physics_Constraint::s_xList.AddToList(this, true);
}

// match: 0x00DCB7D0
// Asura_ServerEntity_Physics_Constraint::~Asura_ServerEntity_Physics_Constraint
Asura_ServerEntity_Physics_Constraint::~Asura_ServerEntity_Physics_Constraint()
{
    Asura_ServerEntity_Physics_Constraint::s_xList.RemoveFromList(this);
}

// match: 0x00DCB840
// Asura_ServerEntity_Physics_Constraint::Update
void Asura_ServerEntity_Physics_Constraint::Update()
{

}

// match: 0x00DCB880
// Asura_ServerEntity_Physics_Constraint::HandleMessage
bool Asura_ServerEntity_Physics_Constraint::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) {

        return false;
    }

    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_DESTRUCT:


        DestroyConstraint();
        SetAsDestroyed();

        return true;
    }


    return false;
}

// match: 0x00DCB930
// Asura_ServerEntity_Physics_Constraint::DestroyConstraint
bool Asura_ServerEntity_Physics_Constraint::DestroyConstraint()
{
    if (Asura_Physics_Constraint_System::Erase(m_uConstraintHandle)) {

        m_uConstraintHandle = ASURA_INVALID_HANDLE;

        return true;
    }

    return false;
}
// match: 0x00DCBA30
void Asura_ServerEntity_Physics_Constraint::PostLoadInitialise()
{
    Asura_Entity_Server::PostLoadInitialise();

    InitialiseConstraint();
}



// match: 0x00DCBAA0
// Asura_ServerEntity_Physics_Constraint::GetPhysicsHandle
int Asura_ServerEntity_Physics_Constraint::GetPhysicsHandle(unsigned int uBodyGuid, unsigned int uMeshGroupHash, unsigned int uIndex) const
{
    const Asura_ServerEntity_PhysicalObject *const pxPhysicsObject = Asura_ServerEntity_PhysicalObject::FindEntity(uBodyGuid);
    if (pxPhysicsObject != NULL) {

        ASURA_ASSERT(pxPhysicsObject->GetPhysicsObjectHandle() != ASURA_INVALID_HANDLE, "Unexpected Physical object with invalid physics handle");
        return pxPhysicsObject->GetPhysicsObjectHandle();
    }

    Asura_ServerEntity_Container *const pxContainerEntity = Asura_ServerEntity_Container::FindEntity(uBodyGuid, true);
    if (pxContainerEntity != NULL) {



        pxContainerEntity->AddConstraint(GetGuid());



        return pxContainerEntity->GetDynamicPhysicsObjectHandleForMeshGroup(uMeshGroupHash, uIndex);
    }

    ASURA_ASSERTF(0, "Failed to find physical object or container entity with GUID %u", uBodyGuid);
    return -1;
}


// data: 0x01BA2BEC
Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint_OneBody> Asura_ServerEntity_Physics_Constraint_OneBody::s_xList(4);
// match: 0x00DCBD00
Asura_ServerEntity_Physics_Constraint_OneBody::Asura_ServerEntity_Physics_Constraint_OneBody(unsigned int uGuid)
    : Asura_ServerEntity_Physics_Constraint(AsuraEntityClass_Physics_OneBodyConstraint, uGuid)
    , m_uBodyGuid(ASURA_GUID_UNREGISTERED)
    , m_uMeshGroupHash(0u)
{
    CreateConstraint();

    Asura_ServerEntity_Physics_Constraint_OneBody::s_xList.AddToList(this, true);
}

// match: 0x00DCBE60
// Asura_ServerEntity_Physics_Constraint_OneBody::~Asura_ServerEntity_Physics_Constraint_OneBody
Asura_ServerEntity_Physics_Constraint_OneBody::~Asura_ServerEntity_Physics_Constraint_OneBody()
{
    Asura_ServerEntity_Physics_Constraint_OneBody::s_xList.RemoveFromList(this);

    DestroyConstraint();
}

// match: 0x00DCBEE0
// Asura_ServerEntity_Physics_Constraint_OneBody::DebugRender
void Asura_ServerEntity_Physics_Constraint_OneBody::DebugRender() const
{
    const Asura_Physics_Constraint_OneBody *const pxConstraint = FindConstraint();

    if (pxConstraint != NULL) {

        pxConstraint->DebugRender();
    }
}


// match: 0x00DCBF60
Asura_Physics_Constraint_OneBody *Asura_ServerEntity_Physics_Constraint_OneBody::FindConstraint() const
{
    return Asura_Physics_Constraint_System::FindOneBodyConstraint(m_uConstraintHandle);
}

// match: 0x00DCC010
// Asura_ServerEntity_Physics_Constraint_OneBody::InitialiseConstraint
void Asura_ServerEntity_Physics_Constraint_OneBody::InitialiseConstraint()
{
    if (HasValidBodyConfiguration()) {

        Asura_Physics_Constraint_OneBody *const pxConstraint = FindConstraint();

        ASURA_ASSERT(pxConstraint, "Failed to find physics constraint for initialisation");

        if (pxConstraint != NULL) {



            const int iHandle = GetPhysicsHandle(m_uBodyGuid, m_uMeshGroupHash, 0u);
            if (pxConstraint->IsValid() || iHandle != ASURA_INVALID_HANDLE) {

                pxConstraint->SetHandle(iHandle);
            }
        }
    }
}

// match: 0x00DCC1B0
// Asura_ServerEntity_Physics_Constraint_OneBody::IsConnectedToEntity
bool Asura_ServerEntity_Physics_Constraint_OneBody::IsConnectedToEntity(const unsigned int uGuid) const
{
    return uGuid == m_uBodyGuid;
}

// match: 0x00DCC200
// Asura_ServerEntity_Physics_Constraint_OneBody::SetBodyGuid
void Asura_ServerEntity_Physics_Constraint_OneBody::SetBodyGuid(const unsigned int uGuid)
{
    m_uBodyGuid = uGuid;

    InitialiseConstraint();
}


// match: 0x00DCC280
void Asura_ServerEntity_Physics_Constraint_OneBody::SetPosAndOri(const Asura_AVector3 &xWorldPosition, const Asura_AMatrix3x3 &xWorldOrientation)
{
    Asura_Physics_Constraint_OneBody *pxConstraint = FindConstraint();

    if (pxConstraint != NULL) {

        pxConstraint->SetWorldSpacePosAndOri(xWorldPosition, xWorldOrientation);
    }
}


// match: 0x00DCC310
void Asura_ServerEntity_Physics_Constraint_OneBody::CreateConstraint()
{
    DestroyConstraint();

    ASURA_ASSERT(m_uConstraintHandle == ASURA_INVALID_HANDLE, "Failed to destroy existing constraint");

    if (m_uConstraintHandle == ASURA_INVALID_HANDLE) {

        m_uConstraintHandle = Asura_Physics_Constraint_System::Insert(Asura_Physics_Constraint_OneBody());
    }
}

// match: 0x00DCC490
// Asura_ServerEntity_Physics_Constraint_OneBody::WriteToChunkStream
void Asura_ServerEntity_Physics_Constraint_OneBody::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_CHUNK_VERSION;

    xStream << m_uBodyGuid;
    xStream << m_uMeshGroupHash;

    Asura_Physics_Constraint_OneBody *pxConstraint = Asura_Physics_Constraint_System::FindOneBodyConstraint(m_uConstraintHandle);

    if (pxConstraint != NULL) {

        pxConstraint->WriteToChunkStream(xStream);
    }
}

// match: 0x00DCC540
// Asura_ServerEntity_Physics_Constraint_OneBody::ReadFromChunkStream
void Asura_ServerEntity_Physics_Constraint_OneBody::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion = 0u;

    xStream >> uChunkVersion;

    ASURA_ASSERTF(uChunkVersion <= CURRENT_CHUNK_VERSION, "Asura_ServerEntity_Physics_Constraint_OneBody: Unknown chunk version (%d)", uChunkVersion);

    if (uChunkVersion == 1u) {

        xStream >> m_uBodyGuid;
        xStream >> m_uMeshGroupHash;

        DestroyConstraint();

        m_uConstraintHandle = Asura_Physics_Constraint_System::Insert(Asura_Physics_Constraint_OneBody::Create(xStream));

    } else if (uChunkVersion == 0u) {

        xStream >> m_uBodyGuid;

        DestroyConstraint();

        m_uConstraintHandle = Asura_Physics_Constraint_System::Insert(Asura_Physics_Constraint_OneBody::Create(xStream));
    }
}


// match: 0x00DCC740
void Asura_ServerEntity_Physics_Constraint_OneBody::PostLoadInitialise()
{
    Asura_ServerEntity_Physics_Constraint::PostLoadInitialise();

    InitialiseConstraint();
}





















// data: 0x01BA2C00
Asura_Hashed_List<Asura_ServerEntity_Physics_Constraint_TwoBody> Asura_ServerEntity_Physics_Constraint_TwoBody::s_xList(4);




// match: 0x00DCC7B0
// Asura_ServerEntity_Physics_Constraint_TwoBody::Asura_ServerEntity_Physics_Constraint_TwoBody
Asura_ServerEntity_Physics_Constraint_TwoBody::Asura_ServerEntity_Physics_Constraint_TwoBody(unsigned int uGuid)
    : Asura_ServerEntity_Physics_Constraint(AsuraEntityClass_Physics_TwoBodyConstraint, uGuid), m_uBodyAGuid(ASURA_GUID_UNREGISTERED)
    , m_uBodyBGuid(ASURA_GUID_UNREGISTERED), m_uMeshGroupAHash(0u), m_uMeshGroupBHash(0u)
{
    CreateConstraint();

    Asura_ServerEntity_Physics_Constraint_TwoBody::s_xList.AddToList(this, true);
}

// match: 0x00DCC960
// Asura_ServerEntity_Physics_Constraint_TwoBody::~Asura_ServerEntity_Physics_Constraint_TwoBody
Asura_ServerEntity_Physics_Constraint_TwoBody::~Asura_ServerEntity_Physics_Constraint_TwoBody()
{
    Asura_ServerEntity_Physics_Constraint_TwoBody::s_xList.RemoveFromList(this);

    DestroyConstraint();
}

// match: 0x00DCC9E0
// Asura_ServerEntity_Physics_Constraint_TwoBody::DebugRender
void Asura_ServerEntity_Physics_Constraint_TwoBody::DebugRender() const
{
    const Asura_Physics_Constraint_TwoBody *const pxConstraint = FindConstraint();

    if (pxConstraint != NULL) {

        pxConstraint->DebugRender();
    }
}

// match: 0x00DCCA60
// Asura_ServerEntity_Physics_Constraint_TwoBody::IsConnectedToEntity
bool Asura_ServerEntity_Physics_Constraint_TwoBody::IsConnectedToEntity(const unsigned int uGuid) const
{
    return uGuid == m_uBodyAGuid || uGuid == m_uBodyBGuid;
}


// match: 0x00DCCAE0
void Asura_ServerEntity_Physics_Constraint_TwoBody::PostLoadInitialise()
{
    Asura_ServerEntity_Physics_Constraint::PostLoadInitialise();

    InitialiseConstraint();
}











// match: 0x00DCCB50
// Asura_ServerEntity_Physics_Constraint_TwoBody::FindConstraint
Asura_Physics_Constraint_TwoBody *Asura_ServerEntity_Physics_Constraint_TwoBody::FindConstraint() const
{
    return Asura_Physics_Constraint_System::FindTwoBodyConstraint(m_uConstraintHandle);
}

// match: 0x00DCCC00
// Asura_ServerEntity_Physics_Constraint_TwoBody::InitialiseConstraint
void Asura_ServerEntity_Physics_Constraint_TwoBody::InitialiseConstraint()
{
    if (HasValidBodyConfiguration()) {

        Asura_Physics_Constraint_TwoBody *const pxConstraint = FindConstraint();

        ASURA_ASSERT(pxConstraint, "Failed to find physics constraint for initialisation");

        if (pxConstraint != NULL) {



            const int iHandleA = GetPhysicsHandle(m_uBodyAGuid, m_uMeshGroupAHash, 0u);
            const int iHandleB = GetPhysicsHandle(m_uBodyBGuid, m_uMeshGroupBHash, 1u);

            if (pxConstraint->IsValid() || (iHandleA != ASURA_INVALID_HANDLE && iHandleB != ASURA_INVALID_HANDLE)) {

                pxConstraint->SetHandleA(iHandleA);
                pxConstraint->SetHandleB(iHandleB);
            }
        }
    }
}


// match: 0x00DCCD80
void Asura_ServerEntity_Physics_Constraint_TwoBody::SetBodyAGuid(const unsigned int uGuid)
{
    m_uBodyAGuid = uGuid;

    InitialiseConstraint();
}


// match: 0x00DCCE00
void Asura_ServerEntity_Physics_Constraint_TwoBody::SetBodyBGuid(const unsigned int uGuid)
{
    m_uBodyBGuid = uGuid;

    InitialiseConstraint();
}


// match: 0x00DCCE80
void Asura_ServerEntity_Physics_Constraint_TwoBody::SetPosAndOri(const Asura_AVector3 &xWorldPosition, const Asura_AMatrix3x3 &xWorldOrientation)
{
    Asura_Physics_Constraint_TwoBody *pxConstraint = FindConstraint();

    if (pxConstraint != NULL) {

        pxConstraint->SetWorldSpacePosAndOri(xWorldPosition, xWorldOrientation);
    }
}


// match: 0x00DCCF10
void Asura_ServerEntity_Physics_Constraint_TwoBody::CreateConstraint()
{
    DestroyConstraint();

    ASURA_ASSERT(m_uConstraintHandle == ASURA_INVALID_HANDLE, "Failed to destroy existing constraint");

    if (m_uConstraintHandle == ASURA_INVALID_HANDLE) {

        m_uConstraintHandle = Asura_Physics_Constraint_System::Insert(Asura_Physics_Constraint_TwoBody());
    }
}
































// match: 0x00DCD090
void Asura_ServerEntity_Physics_Constraint_TwoBody::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CURRENT_CHUNK_VERSION;

    xStream << m_uBodyAGuid;
    xStream << m_uBodyBGuid;

    xStream << m_uMeshGroupAHash;
    xStream << m_uMeshGroupBHash;

    Asura_Physics_Constraint_TwoBody *pxConstraint = Asura_Physics_Constraint_System::FindTwoBodyConstraint(m_uConstraintHandle);

    if (pxConstraint != NULL) {

        pxConstraint->WriteToChunkStream(xStream);
    }
}


// match: 0x00DCD160
void Asura_ServerEntity_Physics_Constraint_TwoBody::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uChunkVersion = 0u;

    xStream >> uChunkVersion;

    ASURA_ASSERTF(uChunkVersion <= CURRENT_CHUNK_VERSION, "Asura_ServerEntity_Physics_Constraint_TwoBody: Unknown chunk version (%d)", uChunkVersion);

    if (uChunkVersion == 1u) {

        xStream >> m_uBodyAGuid;
        xStream >> m_uBodyBGuid;

        xStream >> m_uMeshGroupAHash;
        xStream >> m_uMeshGroupBHash;

        DestroyConstraint();

        m_uConstraintHandle = Asura_Physics_Constraint_System::Insert(Asura_Physics_Constraint_TwoBody::Create(xStream));

    } else if (uChunkVersion == 0u) {

        xStream >> m_uBodyAGuid;
        xStream >> m_uBodyBGuid;

        DestroyConstraint();

        m_uConstraintHandle = Asura_Physics_Constraint_System::Insert(Asura_Physics_Constraint_TwoBody::Create(xStream));
    }
}
