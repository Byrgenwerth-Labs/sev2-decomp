#include "Sniper2_ChooseNode_ScoreItems.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Actions/Axon_ChooseNode_PickItems.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Handle.h"
#include "Core/Asura_KDTree.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/AnchorPoint/Sniper2_ServerNode_AnchorPoint.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Intangible/Squad/Sniper2_ServerEntity_Squad_Infantry.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Sniper2_ServerNode_CoverpointNode.h"
#include "Entity/Locations/OrientedNode/SniperPoint/Sniper2_ServerNode_SniperPoint.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Entity/Sniper2_Entity_Property.h"
#include "Physics/Asura_Physics.h"
// data: 0x01A3270C
static float dbg_fOverLoadTimeout = 3.0f;





























// match: 0x01499BC0
Sniper2_ChooseNode_ScoreItem_NodeType::Sniper2_ChooseNode_ScoreItem_NodeType()
{
}
// match: 0x01499F00
Sniper2_ChooseNode_ScoreItem_NodeType::Sniper2_ChooseNode_ScoreItem_NodeType(const Sniper2_ChooseNode_ScoreItem_NodeType &xRHS)
    : Axon_ChooseNode_ScoreItem_NodeType(xRHS)
{
}
// match: 0x01499F70
void Sniper2_ChooseNode_ScoreItem_NodeType::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_NodeType::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem_NodeType::ReadFromChunkStream(xStream);
}

// match: 0x0149A0A0
void Sniper2_ChooseNode_ScoreItem_NodeType::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem_NodeType::WriteToChunkStream(xStream);
}













// match: 0x0149A110
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_ChooseNode_ScoreItem *Axon_ChooseNode_ScoreItem::Project_Create(const unsigned int uScoreItemType)
{
    switch (uScoreItemType) {

    case AXON_CN_SIT_NODE_TYPE: return new Sniper2_ChooseNode_ScoreItem_NodeType;
    case AXON_CN_SIT_OBJECT_TYPE: return new Sniper2_ChooseNode_ScoreItem_ObjectType;
    case SNIPER2_CN_SIT_SNIPERPOINT_EXPOSURE: return new Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure;
    case SNIPER2_CN_SIT_SNIPERPOINT_SCORE: return new Sniper2_ChooseNode_ScoreItem_SniperPoint_Score;
    case SNIPER2_CN_SIT_IS_CONNECTED_TO: return new Sniper2_ChooseNode_ScoreItem_IsConnectedTo;
    case SNIPER2_CN_SIT_FACES_TOWARDS: return new Sniper2_ChooseNode_ScoreItem_FacesTowards;
    case SNIPER2_CN_SIT_COVERPOINT_DROPBODY_OK: return new Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk;
    case SNIPER2_CN_SIT_SET_FOR_SEARCH: return new Sniper2_ChooseNode_ScoreItem_Set_For_Search;
    case SNIPER2_CN_SIT_SNIPERPOINT_EXCLUDE_CURRENT: return new Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent;
    case SNIPER2_CN_SIT_IS_DEAD: return new Sniper2_ChooseNode_ScoreItem_IsDead;
    default: return NULL;
    }
}



















































// match: 0x0149A880
Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure::Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure()
    : Axon_ChooseNode_ScoreItem(SNIPER2_CN_SIT_SNIPERPOINT_EXPOSURE)
{
}
// match: 0x0149AA50
Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure::Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure(const Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS)
{
}
// match: 0x0149AAC0
void Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);
}

// match: 0x0149ABF0
void Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);
}

// match: 0x0149AC60
bool Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) {
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    return true;
}

// match: 0x0149ACD0
float Sniper2_ChooseNode_ScoreItem_SniperPoint_Exposure::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const {
    const Sniper2_ServerNode_SniperPoint *pxSniperPoint = Sniper2_ServerNode_SniperPoint::FindEntity(xOD.GetServerEntity()->GetGuid());
    if (pxSniperPoint != NULL) {

        return 1.0f - pxSniperPoint->GetExposure() / 100.0f;

    } else {

        return 0.0f;
    }
}










































// match: 0x0149ADE0
Sniper2_ChooseNode_ScoreItem_SniperPoint_Score::Sniper2_ChooseNode_ScoreItem_SniperPoint_Score()
    : Axon_ChooseNode_ScoreItem(SNIPER2_CN_SIT_SNIPERPOINT_SCORE)
{
}
// match: 0x0149AFC0
Sniper2_ChooseNode_ScoreItem_SniperPoint_Score::Sniper2_ChooseNode_ScoreItem_SniperPoint_Score(const Sniper2_ChooseNode_ScoreItem_SniperPoint_Score &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS)
{
}
// match: 0x0149B030
void Sniper2_ChooseNode_ScoreItem_SniperPoint_Score::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_SniperPoint_Score::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);
}

// match: 0x0149B160
void Sniper2_ChooseNode_ScoreItem_SniperPoint_Score::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);
}

// match: 0x0149B1D0
bool Sniper2_ChooseNode_ScoreItem_SniperPoint_Score::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) {
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    return true;
}
// match: 0x0149B240
float Sniper2_ChooseNode_ScoreItem_SniperPoint_Score::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const {
    const Sniper2_ServerNode_SniperPoint *pxSniperPoint = Sniper2_ServerNode_SniperPoint::FindEntity(xOD.GetServerEntity()->GetGuid());
    if (pxSniperPoint != NULL) {

        const float fScore = pxSniperPoint->GetScore() / 100.0f * 0.5f + 0.5f;

        return fScore;

    } else {

        return 0.0f;
    }
}












































// match: 0x0149B2E0
Sniper2_ChooseNode_ScoreItem_IsConnectedTo::Sniper2_ChooseNode_ScoreItem_IsConnectedTo()
    : Axon_ChooseNode_ScoreItem(SNIPER2_CN_SIT_IS_CONNECTED_TO), m_uObjectType(SNIPER2_ENTITYCLASS_TACTICALNODE), m_uObjectGuid(ASURA_GUID_UNREGISTERED), m_xObject(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_Node), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_pxSearchEntity(NULL)
{

}





// match: 0x0149B540
Sniper2_ChooseNode_ScoreItem_IsConnectedTo::Sniper2_ChooseNode_ScoreItem_IsConnectedTo(const Sniper2_ChooseNode_ScoreItem_IsConnectedTo &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_uObjectType(SNIPER2_ENTITYCLASS_TACTICALNODE), m_uObjectGuid(ASURA_GUID_UNREGISTERED), m_xObject(xRHS.m_xObject), m_pxSearchEntity(NULL)
{

}

// match: 0x0149B5F0
void Sniper2_ChooseNode_ScoreItem_IsConnectedTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_IsConnectedTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    xStream >> m_uObjectType;
    xStream >> m_uObjectGuid;
    m_xObject.ReadFromChunkStream(xStream);


}


// match: 0x0149B750
void Sniper2_ChooseNode_ScoreItem_IsConnectedTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    xStream << m_uObjectType;
    xStream << m_uObjectGuid;
    m_xObject.WriteToChunkStream(xStream);
}


// match: 0x0149B7F0
bool Sniper2_ChooseNode_ScoreItem_IsConnectedTo::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) {
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    Asura_Any_Type xAnyType;

    Asura_GuidAndUserData xObject;

    if (m_xObject.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_GuidAndUserData>(xObject)) {

        m_uObjectType = xObject.m_usClassification;
        m_uObjectGuid = xObject.m_uGuid;

        switch (m_uObjectType) {

        case SNIPER2_ENTITYCLASS_TACTICALNODE:

            m_pxSearchEntity = Sniper2_ServerEntity_TacticalNode::FindEntity(m_uObjectGuid);

            break;


        default:
            return false;
        }


        return true;

    } else {


        return false;
    }

}


// match: 0x0149B9C0
float Sniper2_ChooseNode_ScoreItem_IsConnectedTo::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const {
    switch (m_uObjectType) {

    case SNIPER2_ENTITYCLASS_TACTICALNODE: {

        Sniper2_ServerEntity_TacticalNode *pxTacNode = static_cast<Sniper2_ServerEntity_TacticalNode *>(m_pxSearchEntity);

        if (pxTacNode != NULL) {

            Asura_List<unsigned int> &xObsNodeList = pxTacNode->GetObservationNodeList();

            for (Asura_List_It<unsigned int> xObsNodeListIt(xObsNodeList); !xObsNodeListIt.Done(); xObsNodeListIt.Next()) {

                unsigned int *pGuid = xObsNodeListIt.GetCurrent();

                if (*pGuid == xOD.GetServerEntity()->GetGuid()) {

                    return 1.0f;
                }
            }
        }

        break;
    }

    default:

        break;
    }

    return -1.0f;
}










































// match: 0x0149BB30
Sniper2_ChooseNode_ScoreItem_FacesTowards::Sniper2_ChooseNode_ScoreItem_FacesTowards()
    : Axon_ChooseNode_ScoreItem(SNIPER2_CN_SIT_FACES_TOWARDS), m_xTargetPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xTargetPositionVec(Asura_Maths::ZeroVector3)
{

}






// match: 0x0149BD10
Sniper2_ChooseNode_ScoreItem_FacesTowards::Sniper2_ChooseNode_ScoreItem_FacesTowards(const Sniper2_ChooseNode_ScoreItem_FacesTowards &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_xTargetPosition(xRHS.m_xTargetPosition), m_xTargetPositionVec(xRHS.m_xTargetPositionVec)
{

}
// match: 0x0149BDB0
Sniper2_ChooseNode_ScoreItem_FacesTowards::~Sniper2_ChooseNode_ScoreItem_FacesTowards()
{



}

// match: 0x0149BE20
void Sniper2_ChooseNode_ScoreItem_FacesTowards::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_FacesTowards::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    m_xTargetPosition.ReadFromChunkStream(xStream);
}


// match: 0x0149BF60
void Sniper2_ChooseNode_ScoreItem_FacesTowards::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    m_xTargetPosition.WriteToChunkStream(xStream);
}


// match: 0x0149BFE0
bool Sniper2_ChooseNode_ScoreItem_FacesTowards::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) {
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    Asura_Any_Type xAnyType;
    if (m_xTargetPosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(m_xTargetPositionVec)) {

        return true;

    } else {





        return false;
    }
}


// match: 0x0149C120
float Sniper2_ChooseNode_ScoreItem_FacesTowards::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const {
    const Asura_ServerNode_OrientedNode *pxServerEnt = static_cast<const Asura_ServerNode_OrientedNode *>(Asura_ServerEntity_Node::FindEntity(xOD.GetServerEntity()->GetGuid()));

    Asura_Matrix_3x3 xNodeOri;
    pxServerEnt->GetOrientation(xNodeOri);
    Asura_Vector_3 xFwd(xNodeOri.e13, xNodeOri.e23, xNodeOri.e33);

    Asura_Vector_3 xDirFromNode = m_xTargetPositionVec - pxServerEnt->GetPosition();

    xDirFromNode.y = 0.0f;
    xDirFromNode.Normalise();

    float fDot = xDirFromNode * xFwd;

    if (fDot > 0.0f) {

        return fDot;

    } else {

        return 0.0f;
    }
}






























































































































// match: 0x0149C340
Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk::Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk()
    : Axon_ChooseNode_ScoreItem(SNIPER2_CN_SIT_COVERPOINT_DROPBODY_OK)
{
}
// match: 0x0149C520
Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk::Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk(const Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS)
{
}
// match: 0x0149C590
void Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);
}

// match: 0x0149C6C0
void Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);
}

// match: 0x0149C730
bool Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) {
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    return true;
}

// match: 0x0149C7A0
float Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const {
    const Sniper2_ServerNode_Coverpoint *pxCoverpointNode = static_cast<const Sniper2_ServerNode_Coverpoint *>(Asura_ServerNode_Coverpoint::FindEntity(xOD.GetServerEntity()->GetGuid()));
    if (pxCoverpointNode != NULL) {

        Asura_Matrix_3x3 xOriMat;
        pxCoverpointNode->GetOrientation(xOriMat);
        Asura_Vector_3 xFwd = xOriMat.GetColumn2();

        Asura_Blueprint *pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_CONTEXT_MOVES, uSNIPER2_BP_NAME_CONTEXT_MOVES_PARAMS);

        float fDistBehindCoverpointToTestDropAI = 1.5f;
        if (pxBlue != NULL) {

            fDistBehindCoverpointToTestDropAI = pxBlue->GetParameterAsFloat(uSNIPER2_BP_PARAM_DIST_BEHIND_COVERPOINT_DROP_AI, 1.5f);
        }

        Asura_Vector_3 xPosToCheckCanDropBody;
        xPosToCheckCanDropBody = pxCoverpointNode->GetPosition() - xFwd * fDistBehindCoverpointToTestDropAI;

        Asura_Bounding_Box xDropTestBB;
        if (!SetBoxSizeFromBlueprint(xDropTestBB, uSNIPER2_BP_NAME_DROP_INCAPACITATEDAI_TEST)) {

            return -1.0f;
        }

        Asura_Collision_Box xCollBoxForTest(xDropTestBB);
        if (Asura_Physics_System::CanPlaceObjectAt(xPosToCheckCanDropBody, xCollBoxForTest, 0, ASURA_INVALID_HANDLE, 65535, true, true)) {

            return 1.0f;
        }
    }

    return -1.0f;
}

// match: 0x0149CA50
bool Sniper2_ChooseNode_ScoreItem_Coverpoint_DropBodyOk::SetBoxSizeFromBlueprint(Asura_Bounding_Box &xVolumeBox, const unsigned int uBPHash) const {
    Asura_Blueprint *pxBlue = Asura_Blueprint_System::GetBlueprintByHashID(uSNIPER2_BP_TYPE_CONTEXT_MOVES, uBPHash);
    if (pxBlue != NULL) {

        xVolumeBox.MinX = pxBlue->GetParameterAsFloat(uSNIPER2_BP_PARAM_COLLISION_OBJ_X_MIN, 0.0f);
        xVolumeBox.MaxX = pxBlue->GetParameterAsFloat(uSNIPER2_BP_PARAM_COLLISION_OBJ_X_MAX, 0.0f);
        xVolumeBox.MinY = pxBlue->GetParameterAsFloat(uSNIPER2_BP_PARAM_COLLISION_OBJ_Y_MIN, 0.0f);
        xVolumeBox.MaxY = pxBlue->GetParameterAsFloat(uSNIPER2_BP_PARAM_COLLISION_OBJ_Y_MAX, 0.0f);
        xVolumeBox.MinZ = pxBlue->GetParameterAsFloat(uSNIPER2_BP_PARAM_COLLISION_OBJ_Z_MIN, 0.0f);
        xVolumeBox.MaxZ = pxBlue->GetParameterAsFloat(uSNIPER2_BP_PARAM_COLLISION_OBJ_Z_MAX, 0.0f);



        if ((xVolumeBox.MinX == 0.0f && xVolumeBox.MaxX == 0.0f) || (xVolumeBox.MinY == 0.0f && xVolumeBox.MaxY == 0.0f) || (xVolumeBox.MinZ == 0.0f && xVolumeBox.MaxZ == 0.0f)) {

            ASURA_ASSERT(false, "Width and/or height and/or depth of volume test is Zero!!, test will fail");
            return false;
        }


        ASURA_ASSERTF(xVolumeBox.MinX < xVolumeBox.MaxX && xVolumeBox.MinY < xVolumeBox.MaxY && xVolumeBox.MinZ < xVolumeBox.MaxZ, "Volume Box %08X, has its dimensions incorrectly set up, this is likely to cause volume tests errors", uBPHash);

        return true;

    } else {

        ASURA_ASSERT(false, "Could not load volume test params from blueprint, test will fail");
        return false;
    }
}







































































// match: 0x0149CDA0
void Sniper2_ChooseNode_ScoreItem_ObjectType::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_ObjectType::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem_ObjectType::ReadFromChunkStream(xStream);
}

// match: 0x0149CED0
void Sniper2_ChooseNode_ScoreItem_ObjectType::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem_ObjectType::WriteToChunkStream(xStream);
}

// match: 0x0149CF40
unsigned short Sniper2_ChooseNode_ScoreItem_ObjectType::GetObjectClassification() const {
    if (GetObjectType() == AX_OVT_PLAYER_OBJECT) {

        return SNIPER2_ENTITYCLASS_ACTOR;

    } else if (GetObjectType() == SNIPER2_OVT_ACTOR_OBJECT) {

        return SNIPER2_ENTITYCLASS_ACTOR;

    } else if (GetObjectType() == SNIPER2_OVT_TACTICAL_NODE) {

        return SNIPER2_ENTITYCLASS_TACTICALNODE;

    } else if (GetObjectType() == AX_OVT_NODE_OBJECT) {

        return AsuraEntityClass_Node;

    } else {

        return Axon_ChooseNode_ScoreItem_ObjectType::GetObjectClassification();
    }
}

// match: 0x0149D050
unsigned int Sniper2_ChooseNode_ScoreItem_ObjectType::GetMaxObjectCount() const {
    if (GetObjectType() == AX_OVT_PLAYER_OBJECT) {

        return Sniper2_ServerEntity_Actor::GetList()->GetNumEntries();

    } else if (GetObjectType() == SNIPER2_OVT_ACTOR_OBJECT) {

        return Sniper2_ServerEntity_Actor::GetList()->GetNumEntries();

    } else if (GetObjectType() == SNIPER2_OVT_TACTICAL_NODE) {

        return Sniper2_ServerEntity_TacticalNode::GetList()->GetNumEntries();

    } else if (GetObjectType() == AX_OVT_NODE_OBJECT) {

        return Asura_ServerEntity_Node::GetList()->GetNumEntries();

    } else {

        return Axon_ChooseNode_ScoreItem_ObjectType::GetMaxObjectCount();
    }
}





class Sniper2NodeResultFunctor {
public:


    // match: 0x0149D9C0
    Sniper2NodeResultFunctor(Axon_ChooseNode_ObjectData *pxODs, unsigned int &uNumODs, const unsigned int uMaxNumODs, const bool bIncludeOccupiedNodes, const Sniper2_ServerEntity_AnchorPoint *pxAnchorPoint)
        : m_pxODs(pxODs), m_uNumODs(uNumODs), m_uMaxNumODs(uMaxNumODs), m_bIncludeOccupiedNodes(bIncludeOccupiedNodes), m_pxAnchorPoint(pxAnchorPoint)
    {
    }
    // match: 0x0149F3A0
    void Result(const Asura_ServerEntity_Node *pxNode) {
        if (!pxNode->IsEntityActive() || pxNode->IsDestroyed()) {

            return;
        }


        if (!m_bIncludeOccupiedNodes && !pxNode->IsAvailable()) {

            return;
        }

        if (m_pxAnchorPoint != NULL && !m_pxAnchorPoint->Contains(pxNode->GetPosition())) {

            return;
        }

        if (m_uNumODs < m_uMaxNumODs) {

            m_pxODs[m_uNumODs].SetServerEntity(pxNode);
            m_pxODs[m_uNumODs].SetPosition(pxNode->GetPosition());
            m_pxODs[m_uNumODs].ResetScore();
            m_uNumODs++;
        }
    }
private:
    Axon_ChooseNode_ObjectData *m_pxODs;
    unsigned int &m_uNumODs;
    const unsigned int m_uMaxNumODs;
    const bool m_bIncludeOccupiedNodes;
    const Sniper2_ServerEntity_AnchorPoint *const m_pxAnchorPoint;
};




// match: 0x0149D140
void Sniper2_ChooseNode_ScoreItem_ObjectType::BuildObjectDataList(const Axon_Behaviour &xOwnerBehaviour, const float fRange, const Asura_Vector_3 &xBasePosition, Axon_ChooseNode_ObjectData *pxODs, unsigned int &uNumODs, const unsigned int uMaxNumODs) const {
    const float fRangeSq = fRange * fRange;

    if (GetObjectType() == AX_OVT_PLAYER_OBJECT) {

        for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_Actor> xActorIter(Sniper2_ServerEntity_Actor::GetList(), true);
             !xActorIter.Done();
             xActorIter.Next()) {

            const Sniper2_ServerEntity_Actor *pxActor = xActorIter.GetCurrent();
            if (!pxActor->IsEntityActive() || pxActor->IsDestroyed()) {

                continue;
            }

            if (!pxActor->IsPlayer()) {

                continue;
            }

            if ((pxActor->GetPosition() - xBasePosition).MagnitudeSquared() > fRangeSq) {

                continue;
            }

            if (uNumODs < uMaxNumODs) {

                pxODs[uNumODs].SetServerEntity(pxActor);
                pxODs[uNumODs].SetPosition(pxActor->GetPosition());
                pxODs[uNumODs].ResetScore();
                uNumODs++;
            }
        }

    } else if (GetObjectType() == SNIPER2_OVT_ACTOR_OBJECT) {

        for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_Actor> xActorIter(Sniper2_ServerEntity_Actor::GetList(), true);
             !xActorIter.Done();
             xActorIter.Next()) {

            const Sniper2_ServerEntity_Actor *pxActor = xActorIter.GetCurrent();
            if (!pxActor->IsEntityActive() || pxActor->IsDestroyed()) {

                continue;
            }


            if (pxActor->IsPlayer()) {

                continue;
            }

            if ((pxActor->GetPosition() - xBasePosition).MagnitudeSquared() > fRangeSq) {

                continue;
            }

            if (uNumODs < uMaxNumODs) {

                pxODs[uNumODs].SetServerEntity(pxActor);
                pxODs[uNumODs].SetPosition(pxActor->GetPosition());
                pxODs[uNumODs].ResetScore();
                uNumODs++;
            }
        }

    } else if (GetObjectType() == SNIPER2_OVT_TACTICAL_NODE) {

        for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_TacticalNode> xTacNodeIter(Sniper2_ServerEntity_TacticalNode::GetList(), true); !xTacNodeIter.Done(); xTacNodeIter.Next()) {

            const Sniper2_ServerEntity_TacticalNode *pxTacNode = xTacNodeIter.GetCurrent();

            if (!pxTacNode->IsEntityActive() || pxTacNode->IsDestroyed()) {

                continue;
            }

            if ((pxTacNode->GetPosition() - xBasePosition).MagnitudeSquared() > fRangeSq) {

                continue;
            }

            if (uNumODs < uMaxNumODs) {

                pxODs[uNumODs].SetServerEntity(pxTacNode);
                pxODs[uNumODs].SetPosition(pxTacNode->GetPosition());
                pxODs[uNumODs].ResetScore();
                uNumODs++;
            }
        }

    } else if (GetObjectType() == AX_OVT_NODE_OBJECT) {

        Axon_Project_Brain &xBrain = static_cast<Axon_Project_Brain &>(xOwnerBehaviour.GetBrain());


        const Sniper2_ServerEntity_AnchorPoint *pxAnchorPoint = Sniper2_ServerEntity_AnchorPoint::FindEntity(xBrain.GetActor().GetCurrentAnchor());

        Sniper2NodeResultFunctor xNRF(pxODs, uNumODs, uMaxNumODs, GetIncludeOccupiedNodes(), pxAnchorPoint);
        Asura_ServerEntity_Node::FindNodesInRange(xBasePosition, fRange, xNRF);

    } else {

        Axon_ChooseNode_ScoreItem_ObjectType::BuildObjectDataList(xOwnerBehaviour, fRange, xBasePosition, pxODs, uNumODs, uMaxNumODs);
    }
}





















// match: 0x0149DA40
Sniper2_ChooseNode_ScoreItem_Set_For_Search::Sniper2_ChooseNode_ScoreItem_Set_For_Search()
    : Axon_ChooseNode_ScoreItem(SNIPER2_CN_SIT_SET_FOR_SEARCH), m_bInSet(true)
{
}

// match: 0x0149DC20
Sniper2_ChooseNode_ScoreItem_Set_For_Search::Sniper2_ChooseNode_ScoreItem_Set_For_Search(const Sniper2_ChooseNode_ScoreItem_Set_For_Search &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_bInSet(xRHS.m_bInSet)
{
}
// match: 0x0149DCA0
void Sniper2_ChooseNode_ScoreItem_Set_For_Search::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_Set_For_Search::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        xStream >> m_bInSet;
    }
}

// match: 0x0149DDF0
void Sniper2_ChooseNode_ScoreItem_Set_For_Search::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    xStream << m_bInSet;
}

// match: 0x0149DE70
bool Sniper2_ChooseNode_ScoreItem_Set_For_Search::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) {
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    return true;
}

// match: 0x0149DEE0
float Sniper2_ChooseNode_ScoreItem_Set_For_Search::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const {
    const Axon_Project_Brain &xProjectBrain = static_cast<Axon_Project_Brain &>(xOwnerBehaviour.GetBrain());
    const Sniper2_ServerEntity_Squad_Infantry *pxSquad = xProjectBrain.GetSquad();

    if (pxSquad != NULL) {

        const bool bNodeInSquadSearchList = pxSquad->IsNodeInSearchedList(xOD.GetServerEntity()->GetGuid());

        if (m_bInSet) {

            return bNodeInSquadSearchList ? 1.0f : -1.0f;

        } else {

            return bNodeInSquadSearchList ? -1.0f : 1.0f;
        }
    }

    return -1.0f;
}





































// match: 0x0149E010
Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent::Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent()
    : Axon_ChooseNode_ScoreItem(SNIPER2_CN_SIT_SNIPERPOINT_EXCLUDE_CURRENT)
{
}
// match: 0x0149E1F0
Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent::Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent(const Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS)
{
}
// match: 0x0149E260
void Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);
}

// match: 0x0149E390
void Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);
}

// match: 0x0149E400
bool Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) {
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    return true;
}
// match: 0x0149E470
float Sniper2_ChooseNode_ScoreItem_SniperPoint_ExcludeCurrent::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const {
    const Axon_Project_Brain &xProjectBrain = static_cast<Axon_Project_Brain &>(xOwnerBehaviour.GetBrain());

    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xCurrentSniperPoint;
    if (xProjectBrain.GetProperty(SNIPER2_ENT_PROP_AI_CURRENT_SNIPERPOINT, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_GuidAndUserData>(xCurrentSniperPoint)) {

        return (xCurrentSniperPoint.m_uGuid == xOD.GetServerEntity()->GetGuid()) ? -1.0f : 1.0f;

    } else {

        return 0.0f;
    }
}




































// match: 0x0149E630
Sniper2_ChooseNode_ScoreItem_IsDead::Sniper2_ChooseNode_ScoreItem_IsDead()
    : Axon_ChooseNode_ScoreItem(SNIPER2_CN_SIT_IS_DEAD), m_bIsDead(true)
{
}

// match: 0x0149E810
Sniper2_ChooseNode_ScoreItem_IsDead::Sniper2_ChooseNode_ScoreItem_IsDead(const Sniper2_ChooseNode_ScoreItem_IsDead &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_bIsDead(xRHS.m_bIsDead)
{
}
// match: 0x0149E890
void Sniper2_ChooseNode_ScoreItem_IsDead::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_ChooseNode_ScoreItem_IsDead::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    xReadHelper.Read(0u, m_bIsDead);
}

// match: 0x0149E9F0
void Sniper2_ChooseNode_ScoreItem_IsDead::WriteToChunkStream(Asura_Chunk_Stream &xStream) const {
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    xStream << m_bIsDead;
}

// match: 0x0149EA70
float Sniper2_ChooseNode_ScoreItem_IsDead::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const {
    const Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(xOD.GetServerEntity()->GetGuid());
    if (pxActor != NULL) {

        if (m_bIsDead) {

            return pxActor->IsDead() ? 1.0f : -1.0f;

        } else {

            return pxActor->IsDead() ? -1.0f : 1.0f;
        }

    } else {

        return 0.0f;
    }
}





































// match: 0x0149EBB0
Axon_ChooseNode_PickItem *Axon_ChooseNode_PickItem::Project_Create(const unsigned int uType)
{
    return NULL;
}
