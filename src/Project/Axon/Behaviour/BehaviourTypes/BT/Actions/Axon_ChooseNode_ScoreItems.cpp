#include "Axon_ChooseNode_ScoreItems.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Blackboard/Asura_Blackboard.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_KDTree.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Locations/OrientedNode/CoverpointNode/Asura_ServerNode_Coverpoint.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"










































// match: 0x0182A450
Axon_ChooseNode_ScoreItem::Axon_ChooseNode_ScoreItem(const unsigned int uType)
    : m_uType(uType), m_fWeight(1.0f)
{
}




// match: 0x0182A4C0
Axon_ChooseNode_ScoreItem::Axon_ChooseNode_ScoreItem(const Axon_ChooseNode_ScoreItem &xRHS)
    : m_uType(xRHS.m_uType), m_fWeight(xRHS.m_fWeight)
{
}
// match: 0x0182A530
void Axon_ChooseNode_ScoreItem::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    if (uVersion == 0u) {

        xStream >> m_uType;
        xStream >> m_fWeight;




        Asura_String xName;
        xStream >> xName;

    }
}
// match: 0x0182A6B0
void Axon_ChooseNode_ScoreItem::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    xStream << m_uType;
    xStream << m_fWeight;




    Asura_String xName;
    xStream << xName;

}
// match: 0x0182A790
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_ChooseNode_ScoreItem *Axon_ChooseNode_ScoreItem::Create(const unsigned int uScoreItemType) {
    Axon_ChooseNode_ScoreItem *pxScoreItem = Axon_ChooseNode_ScoreItem::Project_Create(uScoreItemType);
    if (pxScoreItem != NULL) {

        return pxScoreItem;
    }

    switch (uScoreItemType) {

    case AXON_CN_SIT_NODE_TYPE:
    {
        return new Axon_ChooseNode_ScoreItem_NodeType;
    }

    case AXON_CN_SIT_BLUEPRINT:
    {
        return new Axon_ChooseNode_ScoreItem_Blueprint;
    }

    case AXON_CN_SIT_SET:
    {
        return new Axon_ChooseNode_ScoreItem_Set;
    }

    case AXON_CN_SIT_RANGE:
    {
        return new Axon_ChooseNode_ScoreItem_Range;
    }

    case AXON_CN_SIT_LOF:
    {
        return new Axon_ChooseNode_ScoreItem_LOF;
    }

    case AXON_CN_SIT_COVERFROM:
    {
        return new Axon_ChooseNode_ScoreItem_CoverFrom;
    }

    case AXON_CN_SIT_DIRECTION:
    {
        return new Axon_ChooseNode_ScoreItem_Direction;
    }

    case AXON_CN_SIT_RANDOM_REJECTION:
    {
        return new Axon_ChooseNode_ScoreItem_RandomRejection;
    }

    case AXON_CN_SIT_OBJECT_TYPE:
    {
        return new Axon_ChooseNode_ScoreItem_ObjectType;
    }

    case AXON_CN_SIT_WAYPOINT_ZONE:
    {
        return new Axon_ChooseNode_ScoreItem_WaypointZone;
    }

    default:
    {
        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem::Create - unhandled score item type (%u)", uScoreItemType);
        return NULL;
    }
    }
}
// match: 0x0182ACD0
void Axon_ChooseNode_ScoreItem::Destroy(Axon_ChooseNode_ScoreItem *pxScoreItem)
{
    delete pxScoreItem;
}




































































// match: 0x0182AD70
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Axon_ChooseNode_ScoreItem &xValue)
{
    xValue.ReadFromChunkStream(xStream);
    return xStream;
}
// match: 0x0182ADE0
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Axon_ChooseNode_ScoreItem &xValue)
{
    xValue.WriteToChunkStream(xStream);
    return xStream;
}







// match: 0x0182AE50
Axon_ChooseNode_ScoreItem_NodeType::Axon_ChooseNode_ScoreItem_NodeType()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_NODE_TYPE), m_uClassification(AsuraEntityClass_CoverpointNode)
{
}

// match: 0x0182AFE0
Axon_ChooseNode_ScoreItem_NodeType::Axon_ChooseNode_ScoreItem_NodeType(const Axon_ChooseNode_ScoreItem_NodeType &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_uClassification(xRHS.m_uClassification)
{
}
// match: 0x0182B060
void Axon_ChooseNode_ScoreItem_NodeType::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_NodeType::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        xStream >> m_uClassification;
    }
}
// match: 0x0182B1B0
void Axon_ChooseNode_ScoreItem_NodeType::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    xStream << m_uClassification;
}
// match: 0x0182B230
float Axon_ChooseNode_ScoreItem_NodeType::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{
    if (xOD.GetServerEntity()->IsBaseOrDerivativeOf(static_cast<unsigned short>(m_uClassification))) {

        return 1.0f;

    } else {

        return -1.0f;
    }
}
















































































































// match: 0x0182B2D0
Axon_ChooseNode_ScoreItem_Blueprint::Axon_ChooseNode_ScoreItem_Blueprint()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_BLUEPRINT), m_xBlueprint(Asura_Blueprint_Reference(), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}





// match: 0x0182B510
Axon_ChooseNode_ScoreItem_Blueprint::Axon_ChooseNode_ScoreItem_Blueprint(const Axon_ChooseNode_ScoreItem_Blueprint &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_xBlueprint(xRHS.m_xBlueprint), m_xBPRef(xRHS.m_xBPRef)
{
}
// match: 0x0182B5B0
void Axon_ChooseNode_ScoreItem_Blueprint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_Blueprint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        m_xBlueprint.ReadFromChunkStream(xStream);
    }
}
// match: 0x0182B700
void Axon_ChooseNode_ScoreItem_Blueprint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    m_xBlueprint.WriteToChunkStream(xStream);
}
// match: 0x0182B780
bool Axon_ChooseNode_ScoreItem_Blueprint::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    Asura_Any_Type xAnyType;
    if (m_xBlueprint.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Blueprint_Reference>(m_xBPRef)) {

        return true;

    } else {





        return false;
    }
}
// match: 0x0182B8C0
float Axon_ChooseNode_ScoreItem_Blueprint::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{

    if (xOD.GetServerEntity()->GetBlueprintTypeHashID() == m_xBPRef.m_uBPTypeHashID && xOD.GetServerEntity()->GetBlueprintHashID() == m_xBPRef.m_uBPHashID) {

        return 1.0f;

    } else {

        return -1.0f;
    }
}













































































































// match: 0x0182B950
Axon_ChooseNode_ScoreItem_Set::Axon_ChooseNode_ScoreItem_Set()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_SET), m_bInSet(true), m_xNode(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_Node), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_uNodeGuid(ASURA_GUID_UNREGISTERED)
{
}



// match: 0x0182BBA0
Axon_ChooseNode_ScoreItem_Set::Axon_ChooseNode_ScoreItem_Set(const Axon_ChooseNode_ScoreItem_Set &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_bInSet(xRHS.m_bInSet), m_xNode(xRHS.m_xNode), m_uNodeGuid(xRHS.m_uNodeGuid)
{
}
// match: 0x0182BC40
void Axon_ChooseNode_ScoreItem_Set::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_Set::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        xStream >> m_bInSet;
        m_xNode.ReadFromChunkStream(xStream);
    }
}
// match: 0x0182BD90
void Axon_ChooseNode_ScoreItem_Set::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    xStream << m_bInSet;
    m_xNode.WriteToChunkStream(xStream);
}
// match: 0x0182BE20
bool Axon_ChooseNode_ScoreItem_Set::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xGnT;
    if (m_xNode.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_GuidAndUserData>(xGnT)) {

        m_uNodeGuid = xGnT.m_uGuid;
        return true;

    } else {





        return false;
    }
}
// match: 0x0182BF80
float Axon_ChooseNode_ScoreItem_Set::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{
    if (m_bInSet) {

        return (xOD.GetServerEntity()->GetGuid() == m_uNodeGuid) ? 1.0f : -1.0f;

    } else {

        return (xOD.GetServerEntity()->GetGuid() == m_uNodeGuid) ? -1.0f : 1.0f;
    }
}















































































// match: 0x0182C080
Axon_ChooseNode_ScoreItem_Range::Axon_ChooseNode_ScoreItem_Range()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_RANGE), m_uPref(PREF_NONE), m_xMinRange(0.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xMaxRange(20.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xBasePosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_fMinRange(0.0f), m_fMaxRange(20.0f), m_xBasePositionVec(Asura_Maths::ZeroVector3)
{
}










// match: 0x0182C330
Axon_ChooseNode_ScoreItem_Range::Axon_ChooseNode_ScoreItem_Range(const Axon_ChooseNode_ScoreItem_Range &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_uPref(xRHS.m_uPref), m_xMinRange(xRHS.m_xMinRange), m_xMaxRange(xRHS.m_xMaxRange), m_xBasePosition(xRHS.m_xBasePosition), m_fMinRange(xRHS.m_fMinRange), m_fMaxRange(xRHS.m_fMaxRange), m_xBasePositionVec(xRHS.m_xBasePositionVec)
{
}
// match: 0x0182C420
Axon_ChooseNode_ScoreItem_Range::~Axon_ChooseNode_ScoreItem_Range()
{



}
// match: 0x0182C4B0
void Axon_ChooseNode_ScoreItem_Range::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_Range::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        xStream >> m_uPref;
        m_xMinRange.ReadFromChunkStream(xStream);
        m_xMaxRange.ReadFromChunkStream(xStream);
        m_xBasePosition.ReadFromChunkStream(xStream);
    }
}
// match: 0x0182C630
void Axon_ChooseNode_ScoreItem_Range::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    xStream << m_uPref;
    m_xMinRange.WriteToChunkStream(xStream);
    m_xMaxRange.WriteToChunkStream(xStream);
    m_xBasePosition.WriteToChunkStream(xStream);
}
// match: 0x0182C6E0
bool Axon_ChooseNode_ScoreItem_Range::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    bool bInitialisedOk = true;

    Asura_Any_Type xAnyType;
    if (!m_xMinRange.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(m_fMinRange)) {

        bInitialisedOk = false;
    }






    if (!m_xMaxRange.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(m_fMaxRange)) {

        bInitialisedOk = false;
    }






    if (bInitialisedOk) {

        m_fMinRange = Asura_Maths::Min(m_fMinRange, m_fMaxRange);
        m_fMaxRange = Asura_Maths::Max(m_fMinRange, m_fMaxRange); // BUG: takes the already updated minimum
    }

    if (!m_xBasePosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(m_xBasePositionVec)) {

        bInitialisedOk = false;
    }






    return bInitialisedOk;
}
// match: 0x0182C9C0
float Axon_ChooseNode_ScoreItem_Range::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{
    return ScoreNodeInternal(xOD.GetPosition());
}
// match: 0x0182CA60
float Axon_ChooseNode_ScoreItem_Range::ScoreNodeInternal(const Asura_Vector_3 &xObjectPosition) const
{
    const float fToNode = (xObjectPosition - m_xBasePositionVec).Magnitude();

    switch (m_uPref) {

    default:
        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_Range::ScoreNodeInternal - unhandled scheme (%u)", m_uPref);

    case PREF_NONE:
    {
        if (fToNode >= m_fMinRange && m_fMaxRange >= fToNode) {

            return 1.0f;

        } else {

            return -1.0f;
        }
    }

    case PREF_NEAREST:
    {
        const float fRange = m_fMaxRange - m_fMinRange;
        if (fRange > 0.0f) {

            const float fFraction = (fToNode - m_fMinRange) / fRange;
            if (fFraction >= 0.0f && 1.0f >= fFraction) {

                return 1.0f - fFraction;

            } else {

                return -1.0f;
            }

        } else {

            if (fToNode == fRange) {

                return 1.0f;

            } else {

                return -1.0f;
            }
        }
    }

    case PREF_FURTHEST:
    {
        const float fRange = m_fMaxRange - m_fMinRange;
        if (fRange > 0.0f) {

            const float fFraction = (fToNode - m_fMinRange) / fRange;
            if (fFraction >= 0.0f && 1.0f >= fFraction) {

                return fFraction;

            } else {

                return -1.0f;
            }

        } else {

            if (fToNode == fRange) {

                return 1.0f;

            } else {

                return -1.0f;
            }
        }
    }

    case PREF_CENTRAL:
    {
        const float fRange = m_fMaxRange - m_fMinRange;
        if (fRange > 0.0f) {

            const float fFraction = (fToNode - m_fMinRange) / fRange;
            if (fFraction >= 0.0f && 1.0f >= fFraction) {

                return 1.0f - 2.0f * Asura_Maths::Abs(fFraction - 0.5f);

            } else {

                return -1.0f;
            }

        } else {

            if (fToNode == fRange) {

                return 1.0f;

            } else {

                return -1.0f;
            }
        }
    }
    }
}



















































































































































































































































// match: 0x0182CF10
Axon_ChooseNode_ScoreItem_LOF::Axon_ChooseNode_ScoreItem_LOF()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_LOF), m_bShouldHaveLOF(false), m_xTargetPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_uTargetWPID(ASURA_INVALID_WAYPOINT_ID)
{
}







// match: 0x0182D0E0
Axon_ChooseNode_ScoreItem_LOF::Axon_ChooseNode_ScoreItem_LOF(const Axon_ChooseNode_ScoreItem_LOF &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_bShouldHaveLOF(xRHS.m_bShouldHaveLOF), m_xTargetPosition(xRHS.m_xTargetPosition), m_uTargetWPID(xRHS.m_uTargetWPID)
{
}
// match: 0x0182D180
Axon_ChooseNode_ScoreItem_LOF::~Axon_ChooseNode_ScoreItem_LOF()
{



}
// match: 0x0182D1F0
void Axon_ChooseNode_ScoreItem_LOF::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_LOF::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        xStream >> m_bShouldHaveLOF;
        m_xTargetPosition.ReadFromChunkStream(xStream);
    }
}
// match: 0x0182D340
void Axon_ChooseNode_ScoreItem_LOF::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    xStream << m_bShouldHaveLOF;
    m_xTargetPosition.WriteToChunkStream(xStream);
}
// match: 0x0182D3D0
bool Axon_ChooseNode_ScoreItem_LOF::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    bool bInitialisedOk = true;

    Asura_Any_Type xAnyType;
    Asura_Vector_3 xBasePositionVec;
    if (m_xTargetPosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xBasePositionVec)) {

        m_uTargetWPID = Asura_AI_Navigation_System::GetNearestWaypointID(xBasePositionVec, Asura_Navigation::s_xDefaultTestParams);

        if (m_uTargetWPID == ASURA_INVALID_WAYPOINT_ID) {

            bInitialisedOk = false;
        }






    } else {

        bInitialisedOk = false;
    }






    return bInitialisedOk;
}
// match: 0x0182D550
float Axon_ChooseNode_ScoreItem_LOF::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{
    const unsigned int uBaseWPID = Asura_AI_Navigation_System::GetNearestWaypointID(xOD.GetPosition(), Asura_Navigation::s_xDefaultTestParams);
    if (uBaseWPID == ASURA_INVALID_WAYPOINT_ID) {

        return -1.0f;
    }



    const bool bHasLOF = !Asura_AI_Navigation_System::GetLOFData() || !Asura_AI_Navigation_System::GetLOFData()->HasCoverFrom(uBaseWPID, m_uTargetWPID);
    return (m_bShouldHaveLOF == bHasLOF) ? 1.0f : -1.0f;
}




















































































































































// match: 0x0182D660
Axon_ChooseNode_ScoreItem_CoverFrom::Axon_ChooseNode_ScoreItem_CoverFrom()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_COVERFROM), m_xTargetPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_bMustSeePositionFromEmerge(false), m_xTargetPositionVec(Asura_Maths::ZeroVector3)
{
}






// match: 0x0182D840
Axon_ChooseNode_ScoreItem_CoverFrom::Axon_ChooseNode_ScoreItem_CoverFrom(const Axon_ChooseNode_ScoreItem_CoverFrom &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_xTargetPosition(xRHS.m_xTargetPosition), m_bMustSeePositionFromEmerge(false), m_xTargetPositionVec(xRHS.m_xTargetPositionVec) // BUG: the copy drops m_bMustSeePositionFromEmerge
{
}
// match: 0x0182D8E0
Axon_ChooseNode_ScoreItem_CoverFrom::~Axon_ChooseNode_ScoreItem_CoverFrom()
{



}
// match: 0x0182D950
void Axon_ChooseNode_ScoreItem_CoverFrom::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_CoverFrom::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION) {

        m_xTargetPosition.ReadFromChunkStream(xStream);
        xStream >> m_bMustSeePositionFromEmerge;

    } else if (uVersion == 0u) {

        m_xTargetPosition.ReadFromChunkStream(xStream);
    }
}
// match: 0x0182DAC0
void Axon_ChooseNode_ScoreItem_CoverFrom::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    m_xTargetPosition.WriteToChunkStream(xStream);
    xStream << m_bMustSeePositionFromEmerge;
}
// match: 0x0182DB50
bool Axon_ChooseNode_ScoreItem_CoverFrom::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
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
// match: 0x0182DC90
float Axon_ChooseNode_ScoreItem_CoverFrom::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{
    const Asura_ServerNode_Coverpoint *pxCoverpoint = Asura_ServerNode_Coverpoint::FindEntity(xOD.GetServerEntity()->GetGuid());
    if (pxCoverpoint != NULL) {

        if (m_bMustSeePositionFromEmerge) {

            return pxCoverpoint->ProvidesCoverFromAndCanSeePosition(m_xTargetPositionVec) ? 1.0f : -1.0f;

        } else {

            return pxCoverpoint->ProvidesCoverFrom(m_xTargetPositionVec) ? 1.0f : -1.0f;
        }

    } else {

        return -1.0f;
    }
}





























































































































































// match: 0x0182DDF0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_ChooseNode_ScoreItem_Direction::Axon_ChooseNode_ScoreItem_Direction()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_DIRECTION), m_xStart1(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xStart2(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xEnd2(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xAngle(0.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xMaxAngle(180.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xStart1V(Asura_Maths::ZeroVector3), m_xDirection2(Asura_Maths::ZeroVector3), m_fIdealAngle(0.0f), m_fRangeScalar(0.0f), m_fMaximumAngle(180.0f)
{
    m_xMaxAngle.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
    m_xMaxAngle.ForceValue(180.0f);
}

















// match: 0x0182E1B0
Axon_ChooseNode_ScoreItem_Direction::Axon_ChooseNode_ScoreItem_Direction(const Axon_ChooseNode_ScoreItem_Direction &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_xStart1(xRHS.m_xStart1), m_xStart2(xRHS.m_xStart2), m_xEnd2(xRHS.m_xEnd2), m_xAngle(xRHS.m_xAngle), m_xMaxAngle(xRHS.m_xMaxAngle), m_xStart1V(Asura_Maths::ZeroVector3), m_xDirection2(xRHS.m_xDirection2), m_fIdealAngle(xRHS.m_fIdealAngle), m_fRangeScalar(xRHS.m_fRangeScalar), m_fMaximumAngle(xRHS.m_fMaximumAngle)
{
}
// match: 0x0182E310
Axon_ChooseNode_ScoreItem_Direction::~Axon_ChooseNode_ScoreItem_Direction()
{





}
// match: 0x0182E3C0
void Axon_ChooseNode_ScoreItem_Direction::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_Direction::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    xReadHelper.Read(0u, m_xStart1);
    xReadHelper.Read(0u, m_xStart2);
    xReadHelper.Read(0u, m_xEnd2);
    xReadHelper.Read(0u, m_xAngle);
    xReadHelper.Read(1u, m_xMaxAngle);
}
// match: 0x0182E570
void Axon_ChooseNode_ScoreItem_Direction::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    m_xStart1.WriteToChunkStream(xStream);
    m_xStart2.WriteToChunkStream(xStream);
    m_xEnd2.WriteToChunkStream(xStream);
    m_xAngle.WriteToChunkStream(xStream);
    m_xMaxAngle.WriteToChunkStream(xStream);
}
// match: 0x0182E640
// stop: relocation CRC only: the target's $LN labels run one higher; only a branch without code adds one (an empty else, or an if on a constant), and neither the lines nor the block records show which or where
bool Axon_ChooseNode_ScoreItem_Direction::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour) {
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    Asura_Any_Type xAnyType;


    m_xStart1V = Asura_Maths::ZeroVector3;
    if (!m_xStart1.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(m_xStart1V)) {





        return false;
    }


    Asura_Vector_3 xStart2(Asura_Maths::ZeroVector3);
    if (!m_xStart2.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xStart2)) {





        return false;
    }

    Asura_Vector_3 xEnd2(Asura_Maths::ZeroVector3);
    if (!m_xEnd2.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xEnd2)) {





        return false;
    }

    m_xDirection2 = xEnd2 - xStart2;
    if (m_xDirection2.Normalise() < 0.0001f) {





        return false;
    }


    m_fIdealAngle = 0.0f;
    if (!m_xAngle.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(m_fIdealAngle)) {





        return false;
    }

    m_fMaximumAngle = 180.0f;
    if (!m_xMaxAngle.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(m_fMaximumAngle)) {





        return false;
    }









    m_fMaximumAngle = Asura_Maths::ClampToRange(Asura_Maths::DegToRad(m_fMaximumAngle), 0.0f, Asura_Maths::Deg180);

    m_fIdealAngle = Asura_Maths::ClampToRange(Asura_Maths::DegToRad(m_fIdealAngle), 0.0f, m_fMaximumAngle);
    m_fRangeScalar = (m_fIdealAngle >= m_fMaximumAngle / 2.0f) ? m_fIdealAngle : m_fMaximumAngle - m_fIdealAngle;

    return true;
}
// match: 0x0182EB90
float Axon_ChooseNode_ScoreItem_Direction::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{

    Asura_Vector_3 xDirection1 = xOD.GetPosition() - m_xStart1V;
    if (xDirection1.Normalise() < 0.0001f) {

        return 0.0f;
    }


    const float fAngle = Asura_Maths::ArcCosine(xDirection1 * m_xDirection2);
    if (fAngle > m_fMaximumAngle) { return -1.0f; }

    const float fRes = 1.0f - Asura_Maths::Abs(m_fIdealAngle - fAngle) / m_fRangeScalar;
    return fRes;
}









































































































































































































































































































































// match: 0x0182ED40
Axon_ChooseNode_ScoreItem_RandomRejection::Axon_ChooseNode_ScoreItem_RandomRejection()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_RANDOM_REJECTION), m_xRejectionProbability(0.0f, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_fRejectionProbability(0.0f)
{
}


// match: 0x0182EF90
Axon_ChooseNode_ScoreItem_RandomRejection::Axon_ChooseNode_ScoreItem_RandomRejection(const Axon_ChooseNode_ScoreItem_RandomRejection &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_xRejectionProbability(xRHS.m_xRejectionProbability), m_fRejectionProbability(xRHS.m_fRejectionProbability)
{
}
// match: 0x0182F020
void Axon_ChooseNode_ScoreItem_RandomRejection::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_RandomRejection::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    if (uVersion == 0u) {

        m_xRejectionProbability.ReadFromChunkStream(xStream);
    }
}
// match: 0x0182F170
void Axon_ChooseNode_ScoreItem_RandomRejection::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    m_xRejectionProbability.WriteToChunkStream(xStream);
}
// match: 0x0182F1F0
bool Axon_ChooseNode_ScoreItem_RandomRejection::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    bool bInitialisedOk = true;

    Asura_Any_Type xAnyType;

    m_fRejectionProbability = 0.0f;
    if (!m_xRejectionProbability.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(m_fRejectionProbability)) {

        bInitialisedOk = false;
    }






    if (m_fRejectionProbability <= 0.0f || m_fRejectionProbability >= 1.0f) {

        m_fRejectionProbability = Asura_Maths::ClampToRange(m_fRejectionProbability, 0.0f, 1.0f);
    }






    return bInitialisedOk;
}
// match: 0x0182F3A0
float Axon_ChooseNode_ScoreItem_RandomRejection::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{
    const float fScore = (m_fRejectionProbability >= Asura_Random::GetFloat()) ? -1.0f : 1.0f;
    return fScore;
}




































































































// match: 0x0182F440
Axon_ChooseNode_ScoreItem_ObjectType::Axon_ChooseNode_ScoreItem_ObjectType()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_OBJECT_TYPE), m_uObjectType(AX_OVT_NODE_OBJECT), m_bIncludeOccupiedNodes(false)
{
}


// match: 0x0182F5E0
Axon_ChooseNode_ScoreItem_ObjectType::Axon_ChooseNode_ScoreItem_ObjectType(const Axon_ChooseNode_ScoreItem_ObjectType &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_uObjectType(xRHS.m_uObjectType), m_bIncludeOccupiedNodes(xRHS.m_bIncludeOccupiedNodes)
{
}
// match: 0x0182F670
void Axon_ChooseNode_ScoreItem_ObjectType::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_ObjectType::ReadFromChunkStream - unhandled chunk version (%u)", xHelper.GetVersion());
        return;
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    xHelper.Read(0u, m_uObjectType);
    xHelper.Read(2u, m_bIncludeOccupiedNodes, false);

    if (xHelper.GetVersion() == 0u) {





        if (m_uObjectType == AX_OVT_BASE_OBJECT) {

            m_uObjectType = AX_OVT_NODE_OBJECT;
        }
    }
}
// match: 0x0182F800
void Axon_ChooseNode_ScoreItem_ObjectType::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    xStream << m_uObjectType;
    xStream << m_bIncludeOccupiedNodes;
}
// match: 0x0182F890
unsigned short Axon_ChooseNode_ScoreItem_ObjectType::GetObjectClassification() const
{
    if (m_uObjectType == AX_OVT_NODE_OBJECT) {

        return AsuraEntityClass_Node;

    } else if (m_uObjectType == AX_OVT_PHYSICAL_OBJECT) {

        return AsuraEntityClass_PhysicalObject;
    }

    ASURA_ASSERT(false, "Axon_ChooseNode_ScoreItem_ObjectType::GetObjectClassification - unhandled object type");
    return 0;
}
// match: 0x0182F970
unsigned int Axon_ChooseNode_ScoreItem_ObjectType::GetMaxObjectCount() const
{
    if (m_uObjectType == AX_OVT_NODE_OBJECT) {

        return Asura_ServerEntity_Node::GetList()->GetNumEntries();

    } else if (m_uObjectType == AX_OVT_PHYSICAL_OBJECT) {

        return Asura_ServerEntity_PhysicalObject::GetList()->GetNumEntries();
    }

    ASURA_ASSERT(false, "Axon_ChooseNode_ScoreItem_ObjectType::GetMaxObjectCount - unhandled object type");
    return 0u;
}

class NodeResultFunctor {
public:




    // match: 0x0182FD80
    NodeResultFunctor(Axon_ChooseNode_ObjectData *pxODs, unsigned int &uNumODs, const unsigned int uMaxNumODs, const bool bIncludeOccupiedNodes)
        : m_pxODs(pxODs), m_uNumODs(uNumODs), m_uMaxNumODs(uMaxNumODs), m_bIncludeOccupiedNodes(bIncludeOccupiedNodes)
    {
    }
    // match: 0x01830B70
    void Result(const Asura_ServerEntity_Node *pxNode) {
        if (!pxNode->IsEntityActive() || pxNode->IsDestroyed()) {

            return;
        }


        if (!m_bIncludeOccupiedNodes && !pxNode->IsAvailable()) {

            return;
        }

        if (m_uNumODs < m_uMaxNumODs) {

            m_pxODs[m_uNumODs].SetServerEntity(pxNode);
            m_pxODs[m_uNumODs].SetPosition(pxNode->GetPosition());
            m_pxODs[m_uNumODs].ResetScore();
            ++m_uNumODs;
        }
    }
private:
    Axon_ChooseNode_ObjectData *m_pxODs;
    unsigned int &m_uNumODs;
    const unsigned int m_uMaxNumODs;
    const bool m_bIncludeOccupiedNodes;
};



// match: 0x0182FA60
void Axon_ChooseNode_ScoreItem_ObjectType::BuildObjectDataList(const Axon_Behaviour &xOwnerBehaviour, const float fRange, const Asura_Vector_3 &xBasePosition, Axon_ChooseNode_ObjectData *pxODs, unsigned int &uNumODs, const unsigned int uMaxNumODs) const
{
    if (m_uObjectType == AX_OVT_NODE_OBJECT) {

        NodeResultFunctor xNRF(pxODs, uNumODs, uMaxNumODs, m_bIncludeOccupiedNodes);
        Asura_ServerEntity_Node::FindNodesInRange(xBasePosition, fRange, xNRF);

    } else if (m_uObjectType == AX_OVT_PHYSICAL_OBJECT) {

        const float fRangeSq = fRange * fRange;


        for (Asura_Hashed_List_ConstIt<Asura_ServerEntity_PhysicalObject> xPOIter(Asura_ServerEntity_PhysicalObject::GetList(), true);
             !xPOIter.Done();
             xPOIter.Next()) {

            const Asura_ServerEntity_PhysicalObject *pxPhyObj = xPOIter.GetCurrent();
            if (!pxPhyObj->IsEntityActive() || pxPhyObj->IsDestroyed()) {

                continue;
            }

            if ((pxPhyObj->GetPosition() - xBasePosition).MagnitudeSquared() > fRangeSq) {

                continue;
            }

            if (uNumODs < uMaxNumODs) {

                pxODs[uNumODs].SetServerEntity(pxPhyObj);
                pxODs[uNumODs].SetPosition(pxPhyObj->GetPosition());
                pxODs[uNumODs].ResetScore();
                ++uNumODs;
            }
        }
    }
    else {

        ASURA_ASSERT(false, "Axon_ChooseNode_ScoreItem_ObjectType::BuildObjectDataList - unhandled object type");
    }
}
// match: 0x0182FDF0
float Axon_ChooseNode_ScoreItem_ObjectType::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{

    return 0.0f;
}


























































































// match: 0x0182FE30
Axon_ChooseNode_ScoreItem_WaypointZone::Axon_ChooseNode_ScoreItem_WaypointZone()
    : Axon_ChooseNode_ScoreItem(AXON_CN_SIT_WAYPOINT_ZONE), m_xPositionOfValidWaypointZone(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_uValidWaypointZone(65535)
{
}


// match: 0x01830060
Axon_ChooseNode_ScoreItem_WaypointZone::Axon_ChooseNode_ScoreItem_WaypointZone(const Axon_ChooseNode_ScoreItem_WaypointZone &xRHS)
    : Axon_ChooseNode_ScoreItem(xRHS), m_xPositionOfValidWaypointZone(xRHS.m_xPositionOfValidWaypointZone), m_uValidWaypointZone(xRHS.m_uValidWaypointZone)
{
}
// match: 0x018300F0
void Axon_ChooseNode_ScoreItem_WaypointZone::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_ChooseNode_ScoreItem_WaypointZone::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
    }

    Axon_ChooseNode_ScoreItem::ReadFromChunkStream(xStream);

    xReadHelper.Read(0u, m_xPositionOfValidWaypointZone);
}
// match: 0x01830250
void Axon_ChooseNode_ScoreItem_WaypointZone::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_ChooseNode_ScoreItem::WriteToChunkStream(xStream);

    m_xPositionOfValidWaypointZone.WriteToChunkStream(xStream);
}
// match: 0x018302D0
bool Axon_ChooseNode_ScoreItem_WaypointZone::PreScoreInitialise(const Axon_Behaviour &xOwnerBehaviour)
{
    if (!Axon_ChooseNode_ScoreItem::PreScoreInitialise(xOwnerBehaviour)) {

        return false;
    }

    bool bInitialisedOk = true;

    Asura_Any_Type xAnyType;

    m_uValidWaypointZone = 65535;
    Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);
    if (!m_xPositionOfValidWaypointZone.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xPosition)) {

        bInitialisedOk = false;
    }






    Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetNearestWaypoint(xPosition, xOwnerBehaviour.GetBrain().GetTestParams());

    if (pxWaypoint == NULL) {

        bInitialisedOk = false;






    } else {

        m_uValidWaypointZone = pxWaypoint->GetZone();
    }

    return bInitialisedOk;
}
// match: 0x01830490
float Axon_ChooseNode_ScoreItem_WaypointZone::ScoreNode(const Axon_Behaviour &xOwnerBehaviour, const Axon_ChooseNode_ObjectData &xOD) const
{
    Asura_AI_NavVertex *pxNearestWaypoint = Asura_AI_Navigation_System::GetNearestWaypoint(xOD.GetPosition(), xOwnerBehaviour.GetBrain().GetTestParams());

    const float fScore = (pxNearestWaypoint != NULL && pxNearestWaypoint->GetZone() == m_uValidWaypointZone) ? 1.0f : -1.0f;
    return fScore;
}
