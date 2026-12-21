#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Message.h"
#include "Physics/Asura_Physics_Object.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_BitPacker.h"
#include "Debugging/Asura_Assert.h"
#include "Core/Asura_Timers.h"

// data: 0x01A2DFBC
static float dbg_fAsura_Container_PositionThreshold = 0.0075f;
// data: 0x01A2DFC0
static float dbg_fAsura_Container_OrientationThreshold = 0.0001f;





















// match: 0x00EE8C00
// Asura_Container_PosOrientVel::SetDataFromPhysics
void Asura_Container_PosOrientVel::SetDataFromPhysics(const Asura_Physics_Object *pxPhysics)
{
    ASURA_ASSERT(pxPhysics, "Null physics pointer");
    if (pxPhysics == NULL) {
        return;
    }
    m_xPosition = pxPhysics->GetPosition();
    m_xOrient.FromMatrix(pxPhysics->GetOrientation());
    if (pxPhysics->IsAsleep() || pxPhysics->GetType() != ASURA_PHYSICS_OBJECT_DYNAMIC) {
        m_xLinVelocity.Zero();
        m_xAngVelocity.Zero();
        return;
    }
    pxPhysics->GetVelocities(m_xLinVelocity, m_xAngVelocity);
}






// match: 0x00EE8DE0
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator<<(const Asura_Container_SharedMeshCachedData &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    const unsigned int uUniqueID = xParam.m_uUniqueID;
    xStream << uUniqueID;
    xStream << xParam.m_xSharedOrientQuat;
    xStream << xParam.m_xSharedPosition_Centre;
    xStream << xParam.m_xSharedPosition_Pivot;
    IncrementNumWritten();
    return *this;
}
// match: 0x00EE8EE0
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator>>(Asura_Container_SharedMeshCachedData &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    unsigned int uUniqueID;
    xStream >> uUniqueID;
    xParam.m_uUniqueID = uUniqueID;
    xStream >> xParam.m_xSharedOrientQuat;
    xStream >> xParam.m_xSharedPosition_Centre;
    xStream >> xParam.m_xSharedPosition_Pivot;
    return *this;
}

// match: 0x00EE8FC0
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator<<(const Asura_Container_FloatParam &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    const unsigned int uUniqueID = xParam.m_uUniqueID;
    xStream << uUniqueID;
    xStream << xParam.m_fFloatValue;
    IncrementNumWritten();
    return *this;
}
// match: 0x00EE9050
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator>>(Asura_Container_FloatParam &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    unsigned int uUniqueID;
    xStream >> uUniqueID;
    xParam.m_uUniqueID = uUniqueID;
    xStream >> xParam.m_fFloatValue;
    return *this;
}

// match: 0x00EE9110
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator<<(const Asura_Container_PhysicsParam &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    const unsigned int uUniqueID = xParam.m_uUniqueID;
    xStream << uUniqueID;
    xStream << xParam.m_xPosition;
    xStream << xParam.m_xOrient;
    IncrementNumWritten();
    return *this;
}
// match: 0x00EE91B0
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator>>(Asura_Container_PhysicsParam &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    unsigned int uUniqueID;
    xStream >> uUniqueID;
    xParam.m_uUniqueID = uUniqueID;
    xStream >> xParam.m_xPosition;
    xStream >> xParam.m_xOrient;
    return *this;
}

// match: 0x00EE9280
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator<<(const Asura_Message_Container_OverrideState &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    const unsigned int uUniqueID = xParam.m_uUniqueID;
    unsigned int u;
    xStream << uUniqueID;
    xStream << xParam.m_uStateOverrideFlags;
    u = 0u;
    for (; u < 8u; u = u + 1) {
        xStream << xParam.m_auStateHash[u];
    }
    IncrementNumWritten();
    return *this;
}

// match: 0x00EE9340
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator>>(Asura_Message_Container_OverrideState &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    unsigned int uUniqueID;
    unsigned int u;
    xStream >> uUniqueID;
    xParam.m_uUniqueID = uUniqueID;
    xStream >> xParam.m_uStateOverrideFlags;
    u = 0u;
    for (; u < 8u; u = u + 1) {
        xStream >> xParam.m_auStateHash[u];
    }
    return *this;
}


// match: 0x00EE9440
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator<<(const Asura_Container_ForcedOffInstanceParam &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    const unsigned int uUniqueID = xParam.m_uUniqueID;
    xStream << uUniqueID;
    IncrementNumWritten();
    return *this;
}
// match: 0x00EE94C0
Asura_Container_Create_Stream &Asura_Container_Create_Stream::operator>>(Asura_Container_ForcedOffInstanceParam &xParam)
{
    Asura_Chunk_Memory_Stream &xStream = *this;
    unsigned int uUniqueID;
    xStream >> uUniqueID;
    xParam.m_uUniqueID = uUniqueID;
    return *this;
}









// match: 0x00EE9CD0
static unsigned char ConvertToUChar(unsigned int uValue)
{
    ASURA_ASSERTF(uValue <= 0xff, "Parameter value (%u) too large!", uValue);
    return static_cast<unsigned char>(uValue);
}
// match: 0x00EE9570
// Asura_Message_Container_Create::FillIn
void Asura_Message_Container_Create::FillIn(Asura_Container_Create_Stream &xStream, const Asura_ServerEntity_Container *pxServer)
{
    ASURA_ASSERT(pxServer, "Null server pointer");
    if (pxServer == NULL) {
        return;
    }
    m_uContainerHash = pxServer->GetContainerHash();
    m_xOriginPosOri.m_xPosition = pxServer->GetPosition();
    m_xOriginPosOri.m_xOrient = pxServer->GetOrientationQuat();
    Asura_BitPacker xPacker(&m_acPFXCollisionData, 4u);
    xPacker.PackUnitVector3(pxServer->GetPFXCollisionPlaneNormal(), 17u);
    m_fPFXCollisionOffset = pxServer->GetPFXCollisionPlaneNormal() * pxServer->GetPFXCollisionPlaneOffset();
    m_bExternallyControlled = pxServer->IsExternallyControlled();
    m_bDisableShadows = pxServer->GetDisableShadows();
    m_bDisableCSMShadows = pxServer->GetDisableCSMShadows();
    const unsigned int uNumInputs = pxServer->GetNumInputs();
    m_ucNumInputStates = static_cast<unsigned char>(ConvertToUChar(uNumInputs));
    if (m_ucNumInputStates > 0) {
        for (unsigned int u = 0u; u < m_ucNumInputStates; u = u + 1) {
            const unsigned int uStateHash = pxServer->GetInputState().GetStateHash(u);
            xStream << uStateHash;
        }
    }
    const unsigned int uNumPhysicsParam = pxServer->FillPhysicsParam(xStream);
    m_ucNumPhysicsParam = static_cast<unsigned char>(ConvertToUChar(uNumPhysicsParam));
    const unsigned int uMaxNumFloatParam = pxServer->GetNumFloatParamTotal();
    m_ucMaxNumFloatParam = static_cast<unsigned char>(ConvertToUChar(uMaxNumFloatParam));
    const unsigned int uNumFloatParam = pxServer->FillFloatParam(xStream);
    m_ucNumFloatParam = static_cast<unsigned char>(ConvertToUChar(uNumFloatParam));
    const unsigned int uNumSharedMeshCachedData = pxServer->FillSharedMeshCachedData(xStream);
    m_ucNumSharedMeshCachedData = static_cast<unsigned char>(ConvertToUChar(uNumSharedMeshCachedData));
    const unsigned int uNumProjectBytes = pxServer->GetNumBytesForProjectCreateMessageData();
    m_ucNumProjectBytes = static_cast<unsigned char>(ConvertToUChar(uNumProjectBytes));
    if (m_ucNumProjectBytes > 0) {
        char szBuffer[256];
        pxServer->FillProjectCreateMessageData(szBuffer);
        xStream.Write(m_ucNumProjectBytes, szBuffer);
    }
    const unsigned int uNumOverrideStates = pxServer->FillOverrideStates(xStream);
    m_ucNumOverrideStates = static_cast<unsigned char>(ConvertToUChar(uNumOverrideStates));
    const unsigned int uNumForceOffInstances = pxServer->FillForcedOffInstanceParam(xStream);
    m_ucNumForcedOffInstances = static_cast<unsigned char>(ConvertToUChar(uNumForceOffInstances));
}






























// match: 0x00EE9D90
// Asura_Message_Container_Create::FillOut
void Asura_Message_Container_Create::FillOut(Asura_Container_Create_Stream &xStream, Asura_ClientEntity_Container *pxClient, float fServerTime) const
{
    ASURA_ASSERT(pxClient, "Null client pointer");
    if (pxClient == NULL) {
        return;
    }
    pxClient->m_uContainerHash = m_uContainerHash;
    pxClient->ProcessNewPositionAndOrientationData(m_xOriginPosOri.m_xPosition, m_xOriginPosOri.m_xOrient, fServerTime);
    pxClient->ProcessPFXCollisionPlane(m_acPFXCollisionData, m_fPFXCollisionOffset);
    pxClient->SetDisableShadows(m_bDisableShadows);
    pxClient->SetDisableCSMShadows(m_bDisableCSMShadows);
    Asura_Container_InputState xInputState;
    xInputState.SetNumInputs(m_ucNumInputStates);
    for (unsigned int u = 0u; u < m_ucNumInputStates; u = u + 1) {
        unsigned int uStateHash;
        xStream >> uStateHash;
        if (u < xInputState.GetNumInputs()) {
            xInputState.SetStateHash(u, uStateHash);
        }
    }
    pxClient->ProcessPhysicsParam(m_ucNumPhysicsParam, xStream, fServerTime);
    pxClient->ProcessFloatParam(m_ucMaxNumFloatParam, m_ucNumFloatParam, xStream, fServerTime);
    pxClient->ProcessSharedMeshCachedData(m_ucNumSharedMeshCachedData, xStream, fServerTime);
    if (m_ucNumProjectBytes > 0) {
        char szBuffer[256];
        xStream.Read(m_ucNumProjectBytes, szBuffer);
        pxClient->ProcessProjectCreateMessageData(m_ucNumProjectBytes, szBuffer);
    }
    Asura_Container_System::SetDoingCreate(true);
    const bool bChanged = pxClient->SetInputState(xInputState, fServerTime);
    if (bChanged) {
        pxClient->ProcessStateChange();
    }
    if (m_ucNumOverrideStates > 0) {
        pxClient->ProcessOverrideStates(m_ucNumOverrideStates, xStream, fServerTime);
    }
    if (m_ucNumForcedOffInstances > 0) {
        pxClient->ProcessForcedOffInstanceParam(m_ucNumForcedOffInstances, xStream, fServerTime);
    }
    Asura_Container_System::SetDoingCreate(false);
    pxClient->SetExternallyControlled(m_bExternallyControlled);
}












































// match: 0x00EEA240
// Asura_Message_Container_ClientUpdate::FillInInputState
void Asura_Message_Container_ClientUpdate::FillInInputState(const Asura_ServerEntity_Container *pxServer)
{
    ASURA_ASSERT(pxServer, "Null server pointer");
    const Asura_Container_InputState &xInputState = pxServer->GetInputState();



    Asura_Container_InputState_Index xIndex(xInputState, pxServer->GetContainerStateMachine());
    for (unsigned int u = 0u; u < 8u; u = u + 1) {

        const unsigned int uIndex = xIndex.GetStateIndex(u);
        ASURA_ASSERTF(uIndex <= 0xff, "Container state index is %u. Too big to compress!", uIndex);
        m_aucStateIndex[u] = static_cast<unsigned char>(uIndex);
    }






}


// match: 0x00EEA4E0
// Asura_Message_Container_ClientUpdate::FillIn
void Asura_Message_Container_ClientUpdate::FillIn(const Asura_ServerEntity_Container *pxServer)
{
    ASURA_ASSERT(pxServer, "Null server pointer");
    if (pxServer == NULL) return;

    ASURA_ASSERTF(pxServer->GetNumPhysicsParam() == 0, "Container entity (%u) using wrong update message!", pxServer->GetGuid());

    FillInInputState(pxServer);
}



// match: 0x00EEA670
// Asura_Message_Container_ClientUpdate::FillOutInputState
void Asura_Message_Container_ClientUpdate::FillOutInputState(const Asura_ClientEntity_Container *pxClient, Asura_Container_InputState &xInputState) const
{
    ASURA_ASSERT(pxClient, "Null client pointer");
    Asura_Container_InputState_Index xIndexInput(pxClient->GetNumInputs(), m_aucStateIndex, 8u);
    xInputState.Set(xIndexInput, pxClient->GetContainerStateMachine());
}








// match: 0x00EEA800
// Asura_Message_Container_ClientUpdate::FillOut
void Asura_Message_Container_ClientUpdate::FillOut(Asura_ClientEntity_Container *pxClient, float fServerTime) const
{
    ASURA_ASSERT(pxClient, "Null client pointer");
    if (pxClient == NULL) {
        return;
    }
    Asura_Container_InputState xInputState;
    FillOutInputState(pxClient, xInputState);
    const bool bChanged = pxClient->SetInputState(xInputState, fServerTime);
    if (bChanged) {
        pxClient->ProcessStateChange();
    }
}






// match: 0x00EEA950
// Asura_Message_Container_ClientUpdate::RegisterFields
void Asura_Message_Container_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    ASURA_ASSERT(usMsgID == ASURA_MSG_CLIENTUPDATE, "invalid msg ID");
    ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");
    unsigned char ucNumFields;
    ucNumFields = static_cast<unsigned char>(Asura_Message_Container_ClientUpdate::GetNumFields());
    Asura_NetMsg *pxNetMsg;
    pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 8);
    Asura_Message_Container_ClientUpdate::RegisterFields(pxNetMsg);
    pxNetMsg->EndRegistration();
}
// match: 0x00EEAB30
void Asura_Message_Container_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Asura_Message_Container_ClientUpdate xDummy;
    pxNetMsg->RegisterField("m_aucStateIndex", Asura_FieldType_uchar, reinterpret_cast<unsigned int>(&xDummy.m_aucStateIndex) - reinterpret_cast<unsigned int>(&xDummy), 8u, 8, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
}













// match: 0x00EEABF0
// Asura_Message_Container_ClientUpdate_Extended1::FillIn
void Asura_Message_Container_ClientUpdate_Extended1::FillIn(const Asura_ServerEntity_Container *pxServer)
{
    ASURA_ASSERT(pxServer, "Null server pointer");
    if (pxServer == NULL) return;

    FillInInputState(pxServer);

    const unsigned int uNumServerPhysicsParam = pxServer->GetNumPhysicsParam();
    ASURA_ASSERTF(uNumServerPhysicsParam == 1, "Container entity (%u) has wrong number of dynamic physics objects!", pxServer->GetGuid());

    m_xPhysicsParam.Reset();

    if (uNumServerPhysicsParam > 0u) {

        Asura_Container_PhysicsParam *pxPhysicsData = &m_xPhysicsParam;
        pxServer->FillPhysicsParam(pxPhysicsData, 1u);
    }
}


// match: 0x00EEAE20
// Asura_Message_Container_ClientUpdate_Extended1::FillOut
void Asura_Message_Container_ClientUpdate_Extended1::FillOut(Asura_ClientEntity_Container *pxClient, float fServerTime) const
{
    ASURA_ASSERT(pxClient, "Null client pointer");
    if (pxClient == NULL) {
        return;
    }
    Asura_Container_InputState xInputState;
    FillOutInputState(pxClient, xInputState);
    const bool bChanged = pxClient->SetInputState(xInputState, fServerTime);
    pxClient->ProcessPhysicsParam(1u, &m_xPhysicsParam, fServerTime);
    if (bChanged) {
        pxClient->ProcessStateChange();
    }
}





















// match: 0x00EEAF90
// Asura_Message_Container_ClientUpdate_Extended1::RegisterFields
void Asura_Message_Container_ClientUpdate_Extended1::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    ASURA_ASSERT(usMsgID == ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED1, "invalid msg ID");
    ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");
    unsigned char ucNumFields;
    ucNumFields = static_cast<unsigned char>(Asura_Message_Container_ClientUpdate_Extended1::GetNumFields());
    Asura_NetMsg *pxNetMsg;
    pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 40);
    Asura_Message_Container_ClientUpdate_Extended1::RegisterFields(pxNetMsg);
    pxNetMsg->EndRegistration();
}
// match: 0x00EEB190
void Asura_Message_Container_ClientUpdate_Extended1::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Asura_Message_Container_ClientUpdate_Extended1 xDummy;
    Asura_Message_Container_ClientUpdate::RegisterFields(pxNetMsg);
    pxNetMsg->RegisterField("m_xPhysicsParam.m_xPosition", Asura_FieldType_CompressedPosition, reinterpret_cast<unsigned int>(&xDummy.m_xPhysicsParam.m_xPosition) - reinterpret_cast<unsigned int>(&xDummy), 96u, 1, Asura_Threshold_Magnitude, dbg_fAsura_Container_PositionThreshold); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_xPhysicsParam.m_xOrient", Asura_FieldType_CompressedQuat, reinterpret_cast<unsigned int>(&xDummy.m_xPhysicsParam.m_xOrient) - reinterpret_cast<unsigned int>(&xDummy), 128u, 1, Asura_Threshold_Magnitude, dbg_fAsura_Container_OrientationThreshold); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    pxNetMsg->RegisterField("m_xPhysicsParam.m_uUniqueID", Asura_FieldType_ContainerUID, reinterpret_cast<unsigned int>(&xDummy.m_xPhysicsParam.m_uUniqueID) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
}











// match: 0x00EEB330
// Asura_Message_Container_ClientUpdate_Extended::FillIn
void Asura_Message_Container_ClientUpdate_Extended::FillIn(const Asura_ServerEntity_Container *pxServer)
{
    ASURA_ASSERT(pxServer, "Null server pointer");
    if (pxServer == NULL) return;

    FillInInputState(pxServer);

    for (unsigned int u = 0u; u < 5u; u = u + 1) {

        m_axPhysicsParam[u].Reset();
    }

    const unsigned int uNumServerPhysicsParam = pxServer->GetNumPhysicsParam();
    m_uNumPhysicsParam = Asura_Maths::ClampToRange<unsigned int>(uNumServerPhysicsParam, 0, 5);
    ASURA_ASSERTF(m_uNumPhysicsParam == uNumServerPhysicsParam, "Container entity (%u) has too many dynamic physics objects!", pxServer->GetGuid());

    if (m_uNumPhysicsParam > 0u) {

        Asura_Container_PhysicsParam *pxPhysicsData = m_axPhysicsParam;
        pxServer->FillPhysicsParam(pxPhysicsData, m_uNumPhysicsParam);
    }
}


// match: 0x00EEB5A0
// Asura_Message_Container_ClientUpdate_Extended::FillOut
void Asura_Message_Container_ClientUpdate_Extended::FillOut(Asura_ClientEntity_Container *pxClient, float fServerTime) const
{
    ASURA_ASSERT(pxClient, "Null client pointer");
    if (pxClient == NULL) {
        return;
    }
    Asura_Container_InputState xInputState;
    FillOutInputState(pxClient, xInputState);
    const bool bChanged = pxClient->SetInputState(xInputState, fServerTime);
    const unsigned int uNum = Asura_Maths::ClampToRange<unsigned int>(m_uNumPhysicsParam, 0, 5);
    if (uNum > 0u) {
        pxClient->ProcessPhysicsParam(uNum, m_axPhysicsParam, fServerTime);
    }
    if (bChanged) {
        pxClient->ProcessStateChange();
    }
}












// match: 0x00EEB760
// Asura_Message_Container_ClientUpdate_Extended::RegisterFields
void Asura_Message_Container_ClientUpdate_Extended::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    ASURA_ASSERT(usMsgID == ASURA_MSG_CONTAINER_CLIENTUPDATE_EXTENDED, "invalid msg ID");
    ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");
    unsigned char ucNumFields;
    ucNumFields = static_cast<unsigned char>(Asura_Message_Container_ClientUpdate_Extended::GetNumFields());
    Asura_NetMsg *pxNetMsg;
    pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, 172);
    Asura_Message_Container_ClientUpdate_Extended::RegisterFields(pxNetMsg);
    pxNetMsg->EndRegistration();
}
// match: 0x00EEB960
void Asura_Message_Container_ClientUpdate_Extended::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Asura_Message_Container_ClientUpdate_Extended xDummy;
    Asura_Message_Container_ClientUpdate::RegisterFields(pxNetMsg);
    const unsigned int uNumBits = Asura_Maths::GetCeilLog2(5u);
    pxNetMsg->RegisterIntFieldBits("m_uNumPhysicsParam", Asura_FieldType_uint_bits, reinterpret_cast<unsigned int>(&xDummy.m_uNumPhysicsParam) - reinterpret_cast<unsigned int>(&xDummy), 32u, uNumBits, 1, Asura_Threshold_AnyChange); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    for (unsigned int u = 0u; u < 5u; u = u + 1) {
        pxNetMsg->RegisterField("m_axPhysicsParam[u].m_xPosition", Asura_FieldType_CompressedPositionOrZero, reinterpret_cast<unsigned int>(&xDummy.m_axPhysicsParam[u].m_xPosition) - reinterpret_cast<unsigned int>(&xDummy), 96u, 1, Asura_Threshold_Magnitude, dbg_fAsura_Container_PositionThreshold); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
        pxNetMsg->RegisterField("m_axPhysicsParam[u].m_xOrient", Asura_FieldType_CompressedQuatOrIdentity, reinterpret_cast<unsigned int>(&xDummy.m_axPhysicsParam[u].m_xOrient) - reinterpret_cast<unsigned int>(&xDummy), 128u, 1, Asura_Threshold_Magnitude, dbg_fAsura_Container_OrientationThreshold); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
        pxNetMsg->RegisterField("m_axPhysicsParam[u].m_uUniqueID", Asura_FieldType_ContainerUID, reinterpret_cast<unsigned int>(&xDummy.m_axPhysicsParam[u].m_uUniqueID) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, runtime member offset calculation from dummy instance
    }
}
