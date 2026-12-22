#include "Asura_Nav_Types.h"
#include "Asura_Nav_Types_NFParams.h"
#include "AI/Asura_AI_Navigation.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Asura_MemPool.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

// data: 0x01A2C0D8
static float dbg_fExtraNearestPositionDistanceToLookAhead = 5.0f;
// data: 0x01A3D8C4
Asura_ResizingMempool *Asura_Navigation::s_pxPathPointsMempool = NULL;
// data: 0x01A3D8EC
const Asura_Navigation::TestParams Asura_Navigation::s_xDefaultTestParams;
// data: 0x01A3D928
const Asura_Navigation::APParams Asura_Navigation::s_xDefaultAPParams;



































// match: 0x00B59C10
void Asura_Navigation::Initialise()
{
    Asura_Navigation::s_pxPathPointsMempool = new Asura_ResizingMempool(
        500u,
        Asura_LinkList<Asura_Navigation::PathPoint>::GetMemoryElementSize(),
        __FILE__, __LINE__);
    Asura_LinkList<Asura_Navigation::PathPoint>::SetMemorySupplyFunction(Asura_Navigation::AllocatePathPointNode);
    Asura_LinkList<Asura_Navigation::PathPoint>::SetMemoryReturnFunction(Asura_Navigation::DeallocatePathPointNode);
}
// match: 0x00B59D00
void Asura_Navigation::Shutdown()
{
    ASURA_ASSERT(s_pxPathPointsMempool->IsEmpty(), "Asura_Navigation::Shutdown - s_pxPathPointsMempool not empty");
    delete Asura_Navigation::s_pxPathPointsMempool;
    Asura_Navigation::s_pxPathPointsMempool = NULL;
}





// pdbx: 0x018BB4B0 Asura_Navigation::`dynamic initializer for 's_xDefaultTestParams'' (compiler-generated, line 77)


// match: 0x00B59E60
Asura_Navigation::TestParams::TestParams()
    : m_uPathfinderFlags(11u)
    , m_fActorRadius(0.25f)
    , m_fActorHeight(2.0f)
    , m_bRejectIsolatedWPs(false)
    , m_bRejectNonalignedWPs(false)
    , m_bAllowLinearSearch(true)
    , m_xNormal(0.0f, -1.0f, 0.0f)
    , m_usZone(65535)
    , m_xNearestWaypointTestBB()
{
    m_xNearestWaypointTestBB.Zero();
    m_xNearestWaypointTestBB.Grow(10.0f);
}
// match: 0x00B5A0E0
Asura_Navigation::TestParams::TestParams(const Asura_Navigation::TestParams &xRHS)
    : m_uPathfinderFlags(xRHS.m_uPathfinderFlags)
    , m_fActorRadius(xRHS.m_fActorRadius)
    , m_fActorHeight(xRHS.m_fActorHeight)
    , m_bRejectIsolatedWPs(xRHS.m_bRejectIsolatedWPs)
    , m_bRejectNonalignedWPs(xRHS.m_bRejectNonalignedWPs)
    , m_bAllowLinearSearch(xRHS.m_bAllowLinearSearch)
    , m_xNormal(xRHS.m_xNormal)
    , m_usZone(xRHS.m_usZone)
    , m_xNearestWaypointTestBB(xRHS.m_xNearestWaypointTestBB)
{
}
// match: 0x00B5A200
Asura_Navigation::TestParams &Asura_Navigation::TestParams::operator=(const Asura_Navigation::TestParams &xRHS)
{
    if (this != &xRHS) {
        m_uPathfinderFlags = xRHS.m_uPathfinderFlags;
        m_fActorRadius = xRHS.m_fActorRadius;
        m_fActorHeight = xRHS.m_fActorHeight;
        m_bRejectIsolatedWPs = xRHS.m_bRejectIsolatedWPs;
        m_bRejectNonalignedWPs = xRHS.m_bRejectNonalignedWPs;
        m_bAllowLinearSearch = xRHS.m_bAllowLinearSearch;
        m_xNormal = xRHS.m_xNormal;
        m_usZone = xRHS.m_usZone;
        m_xNearestWaypointTestBB = xRHS.m_xNearestWaypointTestBB;
    }
    return *this;
} // pdbx: the closing brace's line entry is line 123


// match: 0x00B5A320
bool Asura_Navigation::TestParams::IsValidWaypoint(const Asura_AI_NavVertex &xWP) const
{
    // pdbx: partial lift (1 of 67 instructions unrecognised)
    bool bIsIsolated;
    unsigned int u;
    if (m_usZone != 65535) {
        if (xWP.GetZone() != m_usZone) {
            return false;
        }
    }
    if (xWP.GetFlags() & 0x20) {
        return false;
    }
    if (m_bRejectIsolatedWPs) {
        bIsIsolated = true;
        u = 0u;
        for (; u < xWP.GetNumLinks(); u = u + 1) {
            if (!xWP.GetLink(u).IsBlocked()) {
                bIsIsolated = false;
                break;
            }
        }
        if (bIsIsolated) {
            return false;
        }
    }
    if (m_bRejectNonalignedWPs) {
        if (0.98480773f > xWP.GetNormal() * m_xNormal) {
            return false;
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 169












// match: 0x00B5A500
bool Asura_Navigation::TestParams::IsValidLink(const Asura_AI_NavConnection &xLink) const
{
    return (xLink.GetFlags() & m_uPathfinderFlags) == 0;
} // pdbx: the closing brace's line entry is line 174



// pdbx: 0x018BB510 Asura_Navigation::`dynamic initializer for 's_xDefaultAPParams'' (compiler-generated, line 182)




// match: 0x00B5A570
Asura_Navigation::APParams::APParams()
    : m_bSphericalTestOnly(false)
    , m_fMaxCoplanarOffset(0.25f)
    , m_fMaxPerpendicularOffset(0.5f)
    , m_bUseNormal(false)
    , m_xNormal(0.0f, -1.0f, 0.0f)
{
}
// match: 0x00B5A780
Asura_Navigation::APParams::APParams(const Asura_Navigation::APParams &xRHS)
    : m_bSphericalTestOnly(xRHS.m_bSphericalTestOnly)
    , m_fMaxCoplanarOffset(xRHS.m_fMaxCoplanarOffset)
    , m_fMaxPerpendicularOffset(xRHS.m_fMaxPerpendicularOffset)
    , m_bUseNormal(xRHS.m_bUseNormal)
    , m_xNormal(xRHS.m_xNormal)
{
}
// match: 0x00B5A830
Asura_Navigation::APParams &Asura_Navigation::APParams::operator=(const Asura_Navigation::APParams &xRHS)
{
    if (this != &xRHS) {

        m_bSphericalTestOnly = xRHS.m_bSphericalTestOnly;
        m_fMaxCoplanarOffset = xRHS.m_fMaxCoplanarOffset;
        m_fMaxPerpendicularOffset = xRHS.m_fMaxPerpendicularOffset;
        m_bUseNormal = xRHS.m_bUseNormal;
        m_xNormal = xRHS.m_xNormal;
    }

    return *this;
} // pdbx: the closing brace's line entry is line 214






// match: 0x00B5A8E0
void Asura_Navigation::PathPoint::Initialise()
{
    m_usWPID = 65535;
    m_ucLinkIndex = 255;
    m_ucFlags = 0;
    m_xPosition = Asura_Maths::ZeroVector3;
}

// match: 0x00B5A960
void Asura_Navigation::PathPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 0u) {

        xStream >> m_usWPID;
        xStream >> m_ucLinkIndex;
        xStream >> m_ucFlags;
        xStream >> m_xPosition;

    } else {

        ASURA_ASSERTF(false, "Asura_Navigation::PathPoint::ReadConfigFromChunkStream - unhanded chunk version (%u)", uVersion);
    }
}
// match: 0x00B5AAC0
void Asura_Navigation::PathPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 0u;
    xStream << m_usWPID;
    xStream << m_ucLinkIndex;
    xStream << m_ucFlags;
    xStream << m_xPosition;
} // pdbx: the closing brace's line entry is line 256
// data: 0x01A3D948
Asura_LinkList<Asura_Navigation::AStarData> Asura_Navigation::AStarData::s_xAStarDataList; // dynamic initializer 0x018BB570







// match: 0x00B5AB70
void Asura_Navigation::AStarData::ShutdownAStarStorage()
{
    Asura_Navigation::AStarData::s_xAStarDataList.Clear();
} // pdbx: the closing brace's line entry is line 269
// match: 0x00B5ABC0
Asura_Navigation::AStarData *Asura_Navigation::AStarData::AllocateAStarData(const unsigned int uNumWPs)
{
    AStarData *pxASD = NULL;


    unsigned int uBestCountDiff = 0xFFFFFFFF;
    for (Asura_LinkList_It<AStarData> xASDIter(s_xAStarDataList); !xASDIter.Done(); xASDIter.Next()) {

        if (!xASDIter.GetCurrent()->m_bInUse && xASDIter.GetCurrent()->m_uArraySize >= uNumWPs) {

            const unsigned int uCountDiff = xASDIter.GetCurrent()->m_uArraySize - uNumWPs;
            if (uCountDiff < uBestCountDiff) {

                uBestCountDiff = uCountDiff;
                pxASD = xASDIter.GetCurrent();
            }
        }
    }

    if (pxASD != NULL) {

        pxASD->BeginSearch(uNumWPs);

    } else {


        {
            AStarData xASD;
            s_xAStarDataList.PushBack(xASD);
        }

        pxASD = &s_xAStarDataList.Back()->Data();
        pxASD->m_bInUse = false;
        if (pxASD->Initialise(uNumWPs)) {

            pxASD->BeginSearch(uNumWPs);

        } else {

            s_xAStarDataList.PopBack();
            pxASD = NULL;
        }
    }

    return pxASD;
}
// match: 0x00B5ADA0
void Asura_Navigation::AStarData::DeallocateAStarData(Asura_Navigation::AStarData *pxASD)
{
    pxASD->EndSearch();
} // pdbx: the closing brace's line entry is line 321





// match: 0x00B5ADF0
Asura_Navigation::AStarData::AStarData()
    : m_pxNodeList(NULL), m_xTouchedBitSet(0u, NULL), m_pxOpenList(NULL), m_uNumOpenListEntries(0u), m_uArraySize(0u), m_bInUse(false)
{
}





// match: 0x00B5B2F0
Asura_Navigation::AStarData::AStarData(const Asura_Navigation::AStarData &xRHS)
    : m_pxNodeList(NULL), m_xTouchedBitSet(0u, NULL), m_pxOpenList(NULL), m_uNumOpenListEntries(0u), m_uArraySize(0u), m_bInUse(false)
{
    operator=(xRHS);
}
// match: 0x00B5B3A0
Asura_Navigation::AStarData::~AStarData()
{
    delete[] m_pxNodeList;
    m_pxNodeList = NULL;
    m_xTouchedBitSet.Reset();
    delete[] m_pxOpenList;
    m_pxOpenList = NULL;
} // pdbx: the closing brace's line entry is line 351
// match: 0x00B5B4B0
void Asura_Navigation::AStarData::AddNodeToOpenList(Asura_Navigation::AStarData::AStarNode *pxNode)
{
    OpenListElement xNewElem;
    xNewElem.m_uTotalCost = Asura_Maths::FloatToSortableUInt(pxNode->m_fCostToHere + pxNode->m_fCostToGoal);
    xNewElem.m_uWPIndex = pxNode->m_uWPIndex;
    ++m_uNumOpenListEntries;
    unsigned int uHole = m_uNumOpenListEntries;
    unsigned int uParentIndex = uHole >> 1;
    while (uHole > 1u && m_pxOpenList[uParentIndex].m_uTotalCost >= xNewElem.m_uTotalCost) {
        m_pxOpenList[uHole] = m_pxOpenList[uParentIndex];
        m_pxNodeList[m_pxOpenList[uHole].m_uWPIndex].m_uHeapIndex = uHole;
        uHole = uParentIndex;
        uParentIndex >>= 1;
    }
    m_pxOpenList[uHole] = xNewElem;
    pxNode->m_uHeapIndex = uHole;
}






// match: 0x00B5B6E0
void Asura_Navigation::AStarData::ReSortNodeOnOpenList(Asura_Navigation::AStarData::AStarNode *pxNode)
{
    OpenListElement xNewElem;
    xNewElem.m_uTotalCost = Asura_Maths::FloatToSortableUInt(pxNode->m_fCostToHere + pxNode->m_fCostToGoal);
    xNewElem.m_uWPIndex = pxNode->m_uWPIndex;
    unsigned int uHole = pxNode->m_uHeapIndex;
    unsigned int uParentIndex = uHole >> 1;
    while (uHole > 1u && m_pxOpenList[uParentIndex].m_uTotalCost > xNewElem.m_uTotalCost) {
        m_pxOpenList[uHole] = m_pxOpenList[uParentIndex];
        m_pxNodeList[m_pxOpenList[uHole].m_uWPIndex].m_uHeapIndex = uHole;
        uHole = uParentIndex;
        uParentIndex >>= 1;
    }
    unsigned int uChildIndex = uHole << 1;
    while (uChildIndex <= m_uNumOpenListEntries) {
        if (uChildIndex != m_uNumOpenListEntries && m_pxOpenList[uChildIndex + 1].m_uTotalCost < m_pxOpenList[uChildIndex].m_uTotalCost) {
            ++uChildIndex;
        }
        if (m_pxOpenList[uChildIndex].m_uTotalCost < xNewElem.m_uTotalCost) {
            m_pxOpenList[uHole] = m_pxOpenList[uChildIndex];
            m_pxNodeList[m_pxOpenList[uHole].m_uWPIndex].m_uHeapIndex = uHole;
            uHole = uChildIndex;
            uChildIndex <<= 1;
        } else {
            break;
        }
    }
    m_pxOpenList[uHole] = xNewElem;
    pxNode->m_uHeapIndex = uHole;
}













// match: 0x00B5B920
Asura_Navigation::AStarData::AStarNode *Asura_Navigation::AStarData::GetOpenListNode()
{
    if (m_uNumOpenListEntries == 0u) {
        return NULL;
    }
    const unsigned int uBestWPID = m_pxOpenList[1].m_uWPIndex;
    OpenListElement xNewElem;
    xNewElem.m_uTotalCost = m_pxOpenList[m_uNumOpenListEntries].m_uTotalCost;
    xNewElem.m_uWPIndex = m_pxOpenList[m_uNumOpenListEntries].m_uWPIndex;
    --m_uNumOpenListEntries;
    unsigned int uHole = 1u;
    unsigned int uChildIndex = uHole << 1;
    while (uChildIndex <= m_uNumOpenListEntries) {
        if (uChildIndex != m_uNumOpenListEntries && m_pxOpenList[uChildIndex + 1].m_uTotalCost < m_pxOpenList[uChildIndex].m_uTotalCost) {
            ++uChildIndex;
        }
        if (m_pxOpenList[uChildIndex].m_uTotalCost < xNewElem.m_uTotalCost) {
            m_pxOpenList[uHole] = m_pxOpenList[uChildIndex];
            m_pxNodeList[m_pxOpenList[uHole].m_uWPIndex].m_uHeapIndex = uHole;
            uHole = uChildIndex;
            uChildIndex <<= 1;
        } else {
            break;
        }
    }
    m_pxOpenList[uHole] = xNewElem;
    m_pxNodeList[xNewElem.m_uWPIndex].m_uHeapIndex = uHole;
    m_pxNodeList[uBestWPID].m_uHeapIndex = uINVALID_HEAP_INDEX;
    return &m_pxNodeList[uBestWPID];
}

















// match: 0x00B5BB30
Asura_Navigation::AStarData &Asura_Navigation::AStarData::operator=(const Asura_Navigation::AStarData &xRHS)
{
    if (this != &xRHS) {
        delete[] m_pxNodeList;
        m_pxNodeList = NULL;
        m_xTouchedBitSet.Reset();
        delete[] m_pxOpenList;
        m_pxOpenList = NULL;
        m_uArraySize = xRHS.m_uArraySize;
        if (m_uArraySize != 0u) {



            m_pxNodeList = new AStarNode[m_uArraySize];

            m_pxOpenList = new OpenListElement[m_uArraySize + 1];
            Asura_Mem::Copy(m_pxNodeList, xRHS.m_pxNodeList, m_uArraySize * 20);
            Asura_Mem::Copy(m_pxOpenList + 1, xRHS.m_pxOpenList + 1, m_uArraySize << 3);
            m_xTouchedBitSet = xRHS.m_xTouchedBitSet;
            m_uNumOpenListEntries = xRHS.m_uNumOpenListEntries;
        } else {
            m_pxNodeList = NULL;
            m_pxOpenList = NULL;
            m_uNumOpenListEntries = 0u;
        }
    }
    return *this;
} // pdbx: the closing brace's line entry is line 500




// match: 0x00B5BDC0
bool Asura_Navigation::AStarData::Initialise(const unsigned int uNumNodes)
{
    if (uNumNodes == m_uArraySize) {

        return true;
    }

    delete[] m_pxNodeList;
    m_xTouchedBitSet.Reset();
    delete[] m_pxOpenList;
    m_pxNodeList = NULL;
    m_pxOpenList = NULL;

    m_uArraySize = uNumNodes;

    if (m_uArraySize != 0) {

        m_pxNodeList = m_uArraySize > 0 ? new AStarNode[m_uArraySize] : NULL;
        const bool bBitfieldOk = m_xTouchedBitSet.Reserve(m_uArraySize);

        m_pxOpenList = new OpenListElement[m_uArraySize + 1];

        if (m_pxNodeList == NULL || !bBitfieldOk || m_pxOpenList == NULL) {

            return false;
        }


        for (unsigned int u = 0; u < m_uArraySize; u++) {

            m_pxNodeList[u].m_uWPIndex = u;
        }
    }

    return true;
}
// match: 0x00B5C050
void Asura_Navigation::AStarData::BeginSearch(const unsigned int uNumNodes)
{
    m_bInUse = true;
    m_xTouchedBitSet.SetAllBits(false);
    m_uNumOpenListEntries = 0u;
} // pdbx: the closing brace's line entry is line 545

// match: 0x00B5C0C0
void Asura_Navigation::AStarData::EndSearch()
{
    m_bInUse = false;
} // pdbx: the closing brace's line entry is line 550











// match: 0x00B5C100
Asura_Navigation::NavigationFunctor::RunningSearchData::RunningSearchData()
    : m_uCurrentWPID(65535u), m_pxCurrentWP(NULL), m_pxLink(NULL), m_uNextWPID(65535u), m_pxNextWP(NULL), m_pxCurrentAStarNode(NULL)
{
}






// match: 0x00B5C190
bool Asura_Navigation::SearchFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_BASE) ? true : Asura_Navigation::NavigationFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 577
// match: 0x00B5C210
bool Asura_Navigation::SearchFunctor::VerifyInputData()
{
    if (!Asura_Navigation::NavigationFunctor::VerifyInputData()) {

        return false;
    }


    if (m_pxWPs == NULL || m_uNumWPs == 0u) {

        m_pxWPs = Asura_AI_Navigation_System::GetWaypoints();
        m_uNumWPs = Asura_AI_Navigation_System::GetNumberOfWaypoints();
    }








    return m_pxWPs != NULL && m_uNumWPs > 0u;
} // pdbx: the closing brace's line entry is line 601

























// match: 0x00B5C2E0
Asura_Navigation::AStarFunctor::AStarFunctor()
    : m_uStartWPID(65535u), m_pxPath(NULL), m_pxAStarData(NULL), m_uConnectionGeneration(0u)
{
}
// match: 0x00B5C5C0
Asura_Navigation::AStarFunctor::~AStarFunctor()
{
    if (m_pxAStarData != NULL) {
        Asura_Navigation::AStarData::DeallocateAStarData(m_pxAStarData);
        m_pxAStarData = NULL;
    }
}


// match: 0x00B5C650
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::AStarFunctor::Search()
{
    if (BeginIterativeSearch() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {
        IterateSearch(0xFFFFFFFFu);
    }
    return GetStatus();
} // pdbx: the closing brace's line entry is line 650

// match: 0x00B5C720
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::AStarFunctor::BeginIterativeSearch()
{
    SetStatus(STATUS_WORKING);

    if (!VerifyInputData()) {

        SetStatus(STATUS_IN_ERROR);
        return GetStatus();
    }

    m_uConnectionGeneration = Asura_AI_Navigation_System::GetConnectionGeneration();

    RunningSearchData xSearchData;
    const Asura_AI_NavVertex *pxWPs;
    unsigned int uNumWPs;
    GetInputBuffer(pxWPs, uNumWPs);


    const unsigned int uCurrentWPID = GetStartWPID();


    xSearchData.m_uCurrentWPID = uCurrentWPID;
    xSearchData.m_pxCurrentWP = &pxWPs[uCurrentWPID];

    if (GoalAchieved(xSearchData)) {

        PathPoint xNewPoint;
        xNewPoint.m_usWPID = static_cast<unsigned short>(uCurrentWPID);
        xNewPoint.m_ucLinkIndex = 255;
        xNewPoint.m_ucFlags = PathPoint::WAYPOINT_POINT;
        xNewPoint.m_xPosition = pxWPs[uCurrentWPID].GetPosition();
        m_pxPath->PushFront(xNewPoint);

        if (PostSearchProcessing()) {

            SetStatus(STATUS_OK);

        } else {

            SetStatus(STATUS_IN_ERROR);
        }

        return GetStatus();
    }

    m_pxAStarData = AStarData::AllocateAStarData(uNumWPs);
    if (m_pxAStarData == NULL) {

        SetStatus(STATUS_IN_ERROR);
        return GetStatus();
    }

    AStarData::AStarNode *pxCurrentNode = &m_pxAStarData->m_pxNodeList[uCurrentWPID];


    m_pxAStarData->m_xTouchedBitSet.SetBit(uCurrentWPID, true);
    pxCurrentNode->m_fCostToHere = 0.0f;
    pxCurrentNode->m_fCostToGoal = EstimateCostToGoal(xSearchData);
    pxCurrentNode->m_pxParent = NULL;

    m_pxAStarData->AddNodeToOpenList(pxCurrentNode);

    return GetStatus();
}
// match: 0x00B5CBC0
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::AStarFunctor::IterateSearch(unsigned int uNumIterations)
{
    const Asura_AI_NavVertex *pxWPs;
    unsigned int uNumWPs;
    GetInputBuffer(pxWPs, uNumWPs);

    bool bFinished = false;
    RunningSearchData xSearchData;
    AStarData::AStarNode *pxCurrentNode = NULL;
    unsigned int uCurrentWPID;


    uNumIterations = Asura_Maths::Max<unsigned int>(uNumIterations, 1);

    while (uNumIterations-- && (pxCurrentNode = m_pxAStarData->GetOpenListNode()) != NULL) {

        uCurrentWPID = pxCurrentNode->m_uWPIndex;

        const Asura_AI_NavVertex &xCurrentWP = pxWPs[uCurrentWPID];

        xSearchData.m_uCurrentWPID = uCurrentWPID;
        xSearchData.m_pxCurrentWP = &pxWPs[uCurrentWPID];
        xSearchData.m_pxCurrentAStarNode = pxCurrentNode;

        if (GoalAchieved(xSearchData)) {


            bFinished = true;
            break;

        } else {


            for (unsigned int u = 0; u < xCurrentWP.GetNumLinks(); u++) {


                xSearchData.m_uCurrentWPID = uCurrentWPID;
                xSearchData.m_pxCurrentWP = &pxWPs[uCurrentWPID];
                xSearchData.m_pxLink = xCurrentWP.GetLinkPtr(u);
                xSearchData.m_uNextWPID = xSearchData.m_pxLink->GetIndex();
                xSearchData.m_pxNextWP = &pxWPs[xSearchData.m_uNextWPID];
                xSearchData.m_pxCurrentAStarNode = pxCurrentNode;

                if (ShouldIgnoreLink(xSearchData)) {

                    continue;
                }


                AStarData::AStarNode *pxNewNode = &m_pxAStarData->m_pxNodeList[xSearchData.m_uNextWPID];
                const bool bNewNodeAlreadyTouched = m_pxAStarData->m_xTouchedBitSet.GetBit(xSearchData.m_uNextWPID);


                if (bNewNodeAlreadyTouched && pxCurrentNode->m_fCostToHere >= pxNewNode->m_fCostToHere) {

                    continue;
                }

                const float fTraversalCost = CalculateTraversalCost(xSearchData);

                if (fTraversalCost < 0.0f) {

                    continue;
                }
                const float fNewCostToHere = pxCurrentNode->m_fCostToHere + fTraversalCost;


                if (bNewNodeAlreadyTouched && fNewCostToHere >= pxNewNode->m_fCostToHere) {

                    continue;
                }


                xSearchData.m_uCurrentWPID = xSearchData.m_uNextWPID;
                xSearchData.m_pxCurrentWP = xSearchData.m_pxNextWP;
                xSearchData.m_pxCurrentAStarNode = pxNewNode;

                pxNewNode->m_pxParent = pxCurrentNode;
                pxNewNode->m_fCostToHere = fNewCostToHere;
                pxNewNode->m_fCostToGoal = EstimateCostToGoal(xSearchData);

                if (bNewNodeAlreadyTouched) {

                    if (pxNewNode->m_uHeapIndex == AStarData::uINVALID_HEAP_INDEX) {


                        m_pxAStarData->AddNodeToOpenList(pxNewNode);

                    } else {


                        m_pxAStarData->ReSortNodeOnOpenList(pxNewNode);
                    }

                } else {


                    m_pxAStarData->m_xTouchedBitSet.SetBit(xSearchData.m_uNextWPID, true);


                    m_pxAStarData->AddNodeToOpenList(pxNewNode);
                }
            }
        }
    }

    if (bFinished && m_pxPath != NULL) {


        while (pxCurrentNode != NULL) {

            PathPoint xNewPoint;
            xNewPoint.m_usWPID = static_cast<unsigned short>(pxCurrentNode->m_uWPIndex);
            xNewPoint.m_ucLinkIndex = 255;
            xNewPoint.m_ucFlags = PathPoint::WAYPOINT_POINT;
            xNewPoint.m_xPosition = pxWPs[pxCurrentNode->m_uWPIndex].GetPosition();
            m_pxPath->PushFront(xNewPoint);

            pxCurrentNode = pxCurrentNode->m_pxParent;
        }

        if (PostSearchProcessing()) {

            SetStatus(STATUS_OK);

        } else {

            SetStatus(STATUS_IN_ERROR);
        }

        AStarData::DeallocateAStarData(m_pxAStarData);
        m_pxAStarData = NULL;

    } else if (pxCurrentNode == NULL) {

        SetStatus(STATUS_IN_ERROR);

        AStarData::DeallocateAStarData(m_pxAStarData);
        m_pxAStarData = NULL;
    }

    return GetStatus();
}
// match: 0x00B5D1C0
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::AStarFunctor::StopSearch()
{
    if (m_pxAStarData != NULL) {
        Asura_Navigation::AStarData::DeallocateAStarData(m_pxAStarData);
        m_pxAStarData = NULL;
    }
    SetStatus(Asura_Navigation::NavigationFunctor::STATUS_OK);
    return GetStatus();
}


// match: 0x00B5D250
bool Asura_Navigation::AStarFunctor::IsSearchInvalidated(const Asura_Collection_LinkedList<unsigned int> &xChangedWPIDs) const
{
    if (Asura_AI_Navigation_System::GetConnectionGeneration() == m_uConnectionGeneration) {
        return false;
    }
    if (GetStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        if (m_pxAStarData == NULL) {

            return true;
        }


        Asura_ConstIterator_List<Asura_Collection_LinkedList<unsigned int>,unsigned int,Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> > xIt = xChangedWPIDs.BeginIteration();
        for (; !xIt.IsDone(); xIt.Next()) {
            if (m_pxAStarData->m_xTouchedBitSet.GetBit(xIt.GetData())) {
                return true;
            }
        }
        return false;
    } else {
        return false;
    }
}








// match: 0x00B5D370
bool Asura_Navigation::AStarFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_ASTAR_BASE) ? true : Asura_Navigation::SearchFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 909
// match: 0x00B5D3F0
bool Asura_Navigation::AStarFunctor::PostSearchProcessing()
{
    bool bOk;
    m_uConnectionGeneration = Asura_AI_Navigation_System::GetConnectionGeneration();
    bOk = SetLinkIndices();
    bOk = bOk & AddStartPosition();
    return bOk;
} // pdbx: the closing brace's line entry is line 918
// match: 0x00B5D470
bool Asura_Navigation::AStarFunctor::VerifyInputData()
{
    if (!Asura_Navigation::SearchFunctor::VerifyInputData()) {
        return false;
    }
    if (m_pxPath == NULL) { // RULE-EXCEPTION: R17, target emits jne+jmp from compiled-out branch
    } else {
        m_pxPath->Size();
    }
    return m_uStartWPID != 65535u && m_pxPath != NULL && m_pxPath->Size() == 0;
}








// match: 0x00B5D540
bool Asura_Navigation::AStarFunctor::ShouldIgnoreLink(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxLink, "Asura_Navigation::AStarFunctor::ShouldIgnoreLink - we must have a link");
    return GetTestParams().IsValidLink(*xSearchData.m_pxLink) == 0;
} // pdbx: the closing brace's line entry is line 944
// match: 0x00B5D6F0
bool Asura_Navigation::AStarFunctor::SetLinkIndices()
{
    if (!m_pxPath->Size()) { return true; }

    Asura_ListElt<PathPoint> *pxCurrElt = m_pxPath->Front();
    Asura_ListElt<PathPoint> *pxNextElt = pxCurrElt->Next();

    const Asura_AI_NavVertex *pxWPs;
    unsigned int uNumWPs;
    GetInputBuffer(pxWPs, uNumWPs);

    while (pxCurrElt != NULL && pxNextElt != NULL) {

        const Asura_AI_NavVertex *pxCurrWP = &pxWPs[pxCurrElt->Data().m_usWPID];
        if (pxCurrWP == NULL) { return false; }

        for (unsigned char ucLink = 0; ucLink < pxCurrWP->GetNumLinks(); ucLink++) {

            if (pxCurrWP->GetLink(ucLink).GetIndex() == pxNextElt->Data().m_usWPID) {

                pxCurrElt->Data().m_ucLinkIndex = ucLink;
                break;
            }
        }
        if (pxCurrElt->Data().m_ucLinkIndex == 255) {

            return false;
        }

        pxCurrElt = pxNextElt;
        pxNextElt = pxNextElt->Next();
    }

    return true;
}
// match: 0x00B5D8C0
bool Asura_Navigation::AStarFunctor::AddStartPosition()
{
    if (!m_pxPath->Size()) { return true; }

    const Asura_AI_NavVertex *pxWPs;
    unsigned int uNumWPs;
    GetInputBuffer(pxWPs, uNumWPs);

    const Asura_AI_NavVertex *pxStartWP = &pxWPs[m_pxPath->Front()->Data().m_usWPID];
    if (pxStartWP == NULL) { return false; }

    const Asura_Vector_3 &xStartPos = GetStartPosition();

    PathPoint xNewPoint;
    xNewPoint.m_usWPID = static_cast<unsigned short>(pxStartWP->Contains(xStartPos, NULL) ? m_pxPath->Front()->Data().m_usWPID : 65535);
    xNewPoint.m_ucLinkIndex = 255;
    xNewPoint.m_ucFlags = 0;
    xNewPoint.m_xPosition = xStartPos;
    m_pxPath->PushFront(xNewPoint);

    return true;
}






















































































































// match: 0x00B5DA90
Asura_Navigation::FromToPathFindFunctor::FromToPathFindFunctor()
    : m_xFromPos(Asura_Maths::ZeroVector3), m_xToPos(Asura_Maths::ZeroVector3), m_uToWPID(65535u)
{
}
// match: 0x00B5DC20
Asura_Navigation::FromToPathFindFunctor::~FromToPathFindFunctor()
{


}


// match: 0x00B5DC80
bool Asura_Navigation::FromToPathFindFunctor::VerifyInputData()
{
    const Asura_AI_NavVertex *pxFromWP;
    const Asura_AI_NavVertex *pxToWP;
    if (!Asura_Navigation::AStarFunctor::VerifyInputData()) {
        return false;
    }
    pxFromWP = Asura_AI_Navigation_System::GetWaypoint(GetStartWPID());
    pxToWP = Asura_AI_Navigation_System::GetWaypoint(m_uToWPID);
    if (pxFromWP == NULL || pxToWP == NULL) {
        return false;
    }
    if (!(GetPathfinderFlags() & 0x10)) {
        if (pxFromWP->GetZone() != pxToWP->GetZone()) {
            return false;
        }
    }
    return true;
}






// match: 0x00B5DDC0
float Asura_Navigation::FromToPathFindFunctor::EstimateCostToGoal(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxCurrentWP, "Missing Current waypoint in search data!\n");
    return (xSearchData.m_pxCurrentWP->GetPosition() - m_xToPos).Magnitude();
} // pdbx: the closing brace's line entry is line 1166
// match: 0x00B5DF40
float Asura_Navigation::FromToPathFindFunctor::CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxLink, "Missing Link in search data\n");
    return xSearchData.m_pxLink->GetLength() + Asura_AI_Navigation_System::GetWaypointWeight(static_cast<unsigned short>(xSearchData.m_uNextWPID)) * Asura_AI_Navigation_System::GetWaypointWeightFactor();
} // pdbx: the closing brace's line entry is line 1174


// match: 0x00B5E0E0
bool Asura_Navigation::FromToPathFindFunctor::GoalAchieved(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    return xSearchData.m_uCurrentWPID == m_uToWPID;
} // pdbx: the closing brace's line entry is line 1179
// match: 0x00B5E130
bool Asura_Navigation::FromToPathFindFunctor::PostSearchProcessing()
{
    bool bOk;
    bOk = Asura_Navigation::AStarFunctor::PostSearchProcessing();
    bOk = bOk & AddDestinationPosition();
    return bOk;
} // pdbx: the closing brace's line entry is line 1186
// match: 0x00B5E1A0
bool Asura_Navigation::FromToPathFindFunctor::AddDestinationPosition()
{
    if (!GetPath()->Size()) { return true; }

    const Asura_AI_NavVertex *pxDestWP = Asura_AI_Navigation_System::GetWaypoint(GetPath()->Back()->Data().m_usWPID);
    if (pxDestWP == NULL) { return false; }

    const Asura_Vector_3 &xDestPos = GetDestinationPosition();

    PathPoint xNewPoint;
    xNewPoint.m_usWPID = static_cast<unsigned short>(pxDestWP->Contains(xDestPos, NULL) ? GetPath()->Back()->Data().m_usWPID : 65535);
    xNewPoint.m_ucLinkIndex = 255;
    xNewPoint.m_ucFlags = 0;
    xNewPoint.m_xPosition = xDestPos;
    GetPath()->PushBack(xNewPoint);

    return true;
}
// match: 0x00B5E380
bool Asura_Navigation::FromToPathFindFunctor::SetFromToPos(const Asura_Vector_3 &xFrom, const Asura_Vector_3 &xTo)
{
    bool bOK;
    m_xFromPos = xFrom;
    m_xToPos = xTo;
    SetStartWPID(Asura_AI_Navigation_System::GetNearestWaypointID(m_xFromPos, GetTestParams()));
    m_uToWPID = Asura_AI_Navigation_System::GetNearestWaypointID(m_xToPos, GetTestParams());
    bOK = Asura_AI_Navigation_System::ResolveToValidPosition(m_xToPos, GetTestParams());
    return GetStartWPID() != 65535u && m_uToWPID != 65535u && bOK;
} // pdbx: the closing brace's line entry is line 1215
// match: 0x00B5E500
void Asura_Navigation::FromToPathFindFunctor::SetFromToWPIDs(const unsigned int uFromWPID, const unsigned int uToWPID)
{
    const Asura_AI_NavVertex *pxFromWP;
    const Asura_AI_NavVertex *pxToWP;
    SetStartWPID(uFromWPID);
    m_uToWPID = uToWPID;
    pxFromWP = Asura_AI_Navigation_System::GetWaypoint(GetStartWPID());
    if (pxFromWP != NULL) {
        m_xFromPos = pxFromWP->GetPosition();
    }
    pxToWP = Asura_AI_Navigation_System::GetWaypoint(m_uToWPID);
    if (pxToWP != NULL) {
        m_xToPos = pxToWP->GetPosition();
    }
} // pdbx: the closing brace's line entry is line 1231
// match: 0x00B5E5E0
void Asura_Navigation::FromToPathFindFunctor::SetFromToPosAndWPID(const Asura_Vector_3 &xFrom, const unsigned int uFromWPID, const Asura_Vector_3 &xTo, const unsigned int uToWPID)
{
    SetStartWPID(uFromWPID);
    m_uToWPID = uToWPID;
    m_xFromPos = xFrom;
    m_xToPos = xTo;
} // pdbx: the closing brace's line entry is line 1239
// match: 0x00B5E670
bool Asura_Navigation::FromToPathFindFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_PATHFIND_FROMTO) ? true : Asura_Navigation::AStarFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 1244





















































































// match: 0x00B5E6F0
Asura_Navigation::FromToCombinedPathFindFunctor::FromToCombinedPathFindFunctor()
    : m_bUseLOF(false)
    , m_fLOFWeight(0.0f)
    , m_bHasLOF(false)
    , m_uLOFToWPID(65535u)
    , m_bUseOpenClosed(false)
    , m_fOCWeight(0.0f)
    , m_fOCIdealDistance(0.0f)
    , m_fOCNormalisingFactor(0.0f)
    , m_bUseAvoid(false)
    , m_fAvoidWeight(0.0f)
    , m_fAvoidRangeSq(0.0f)
    , m_xAvoidPosition(Asura_Maths::ZeroVector3)
{
}
// match: 0x00B5E880
Asura_Navigation::FromToCombinedPathFindFunctor::~FromToCombinedPathFindFunctor()
{
} // pdbx: the closing brace's line entry is line 1355




// match: 0x00B5E8E0
bool Asura_Navigation::FromToCombinedPathFindFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_PATHFIND_FROMTO_COMBINED) ? true : Asura_Navigation::FromToPathFindFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 1360

// match: 0x00B5E960
void Asura_Navigation::FromToCombinedPathFindFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams) {
    Asura_Navigation::NavigationFunctor::SetNFParams(xOwnerBehaviour, xParams);

    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_FROMTOCOMBINED)) {

        const Asura_Navigation::FromToCombinedNFParams &xFTCNFParams = static_cast<const Asura_Navigation::FromToCombinedNFParams &>(xParams);
        m_bUseLOF = xFTCNFParams.m_bUseLOF;
        m_fLOFWeight = xFTCNFParams.m_fLOFWeight;
        m_bHasLOF = xFTCNFParams.m_bHasLOF;
        Asura_Any_Type xAnyType;
        Asura_Vector_3 xLOFToPosition;
        if (xFTCNFParams.m_xLOFToPosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xLOFToPosition)) {

            m_uLOFToWPID = Asura_AI_Navigation_System::GetNearestWaypointID(xLOFToPosition, GetTestParams());
        }

        m_bUseOpenClosed = xFTCNFParams.m_bUseOpenClosed;
        m_fOCWeight = xFTCNFParams.m_fOCWeight;
        m_fOCIdealDistance = xFTCNFParams.m_fOCIdealDistance;

        m_bUseAvoid = xFTCNFParams.m_bUseAvoid;
        m_fAvoidWeight = xFTCNFParams.m_fAvoidWeight;
        if (xFTCNFParams.m_xAvoidRange.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(m_fAvoidRangeSq)) {

            m_fAvoidRangeSq = m_fAvoidRangeSq * m_fAvoidRangeSq;
        }
        if (xFTCNFParams.m_xAvoidPosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty)) {

            xAnyType.CopyTo<Asura_Vector_3>(m_xAvoidPosition);
        }
    }
} // pdbx: the closing brace's line entry is line 1394






































































































































// match: 0x00B5EDD0
bool Asura_Navigation::FromToCombinedPathFindFunctor::VerifyInputData()
{
    if (!Asura_Navigation::FromToPathFindFunctor::VerifyInputData()) {

        return false;
    }

    if (m_bUseLOF && m_uLOFToWPID == 65535u) {



        m_bUseLOF = false;
    }


    if (m_bUseAvoid) {
        if (m_fAvoidRangeSq == 0.0f || m_xAvoidPosition == Asura_Maths::ZeroVector3) {
            m_bUseAvoid = false;
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 1554



// match: 0x00B5EF60
float Asura_Navigation::FromToCombinedPathFindFunctor::CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxLink, "Missing Link in search data\n");


    float fCost = xSearchData.m_pxLink->GetLength() + Asura_AI_Navigation_System::GetWaypointWeight(static_cast<unsigned short>(xSearchData.m_uNextWPID)) * Asura_AI_Navigation_System::GetWaypointWeightFactor();

    if (m_bUseLOF) {

        const Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
        if (pxLOFData != NULL) {

            const bool bHasLOF = !pxLOFData->HasCoverFrom(xSearchData.m_uNextWPID, m_uLOFToWPID);
            if (m_bHasLOF != bHasLOF) {

                fCost += xSearchData.m_pxLink->GetLength() * m_fLOFWeight;
            }
        }
    }

    if (m_bUseOpenClosed) {

        const Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
        if (pxLOFData != NULL) {

            float fSmallestMinLOF = LargeFloat;
            for (unsigned int u = 0; u < 8; u++) {

                const float fMinLOFValue = pxLOFData->GetMinLOFValue(xSearchData.m_uNextWPID, u);
                if (fMinLOFValue < fSmallestMinLOF) {

                    fSmallestMinLOF = fMinLOFValue;
                }
            }


            const float fSmallestMinLOFFraction = Asura_Maths::Min<float>(Asura_Maths::Abs(m_fOCIdealDistance - fSmallestMinLOF) / FromToCombinedNFParams::s_fMaxOCDistance, 1.0f);
            fCost += fSmallestMinLOFFraction * m_fOCWeight * xSearchData.m_pxLink->GetLength();
        }
    }

    if (m_bUseAvoid) {

        Asura_Vector_3 xNearestPoint;
        ASURA_ASSERT(xSearchData.m_pxCurrentWP && xSearchData.m_pxNextWP, "Missing waypoints in search data!\n");
        Asura_Maths::GetNearestPointOnLineSegment<Asura_Vector_3>(xSearchData.m_pxCurrentWP->GetPosition(), xSearchData.m_pxNextWP->GetPosition(), m_xAvoidPosition, xNearestPoint);
        const float fClosestDistanceSq = (m_xAvoidPosition - xNearestPoint).MagnitudeSquared();
        fCost += Asura_Maths::Max<float>(m_fAvoidRangeSq - fClosestDistanceSq, 0.0f) * m_fAvoidWeight * xSearchData.m_pxLink->GetLength();
    }

    return fCost;
}
// match: 0x00B5F450
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::FromToCombinedPathFindFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_FROMTOCOMBINED);
} // pdbx: the closing brace's line entry is line 1612
// match: 0x00B5F4D0
void Asura_Navigation::FromToCombinedPathFindFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::FillNFParams(xParams);

    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_FROMTOCOMBINED)) {

        Asura_Navigation::FromToCombinedNFParams &xFTCNFParams = static_cast<Asura_Navigation::FromToCombinedNFParams &>(xParams);
        xFTCNFParams.m_bUseLOF = m_bUseLOF;
        xFTCNFParams.m_fLOFWeight = m_fLOFWeight;
        xFTCNFParams.m_bHasLOF = m_bHasLOF;
        const Asura_AI_NavVertex *pxWP = Asura_AI_Navigation_System::GetWaypoint(m_uLOFToWPID);
        if (pxWP != NULL) {

            xFTCNFParams.m_xLOFToPosition = pxWP->GetPosition();
        }

        xFTCNFParams.m_bUseOpenClosed = m_bUseOpenClosed;
        xFTCNFParams.m_fOCWeight = m_fOCWeight;
        xFTCNFParams.m_fOCIdealDistance = m_fOCIdealDistance;

        xFTCNFParams.m_bUseAvoid = m_bUseAvoid;
        xFTCNFParams.m_fAvoidWeight = m_fAvoidWeight;
        xFTCNFParams.m_xAvoidRange = Asura_Maths::Sqrt(m_fAvoidRangeSq);
        xFTCNFParams.m_xAvoidPosition = m_xAvoidPosition;
    }
} // pdbx: the closing brace's line entry is line 1639


















































// match: 0x00B5F660
Asura_Navigation::FromToWithRangePathFindFunctor::FromToWithRangePathFindFunctor()
    : m_xBasePos(Asura_Maths::ZeroVector3)
{
    m_fIdealRangeSq = 0.0f;
    m_fSmallerThanRangeMultiplier = 1.0f;
    m_fLargerThanRangeMultiplier = 1.0f;
} // pdbx: the closing brace's line entry is line 1694
// match: 0x00B5F780
Asura_Navigation::FromToWithRangePathFindFunctor::~FromToWithRangePathFindFunctor()
{
} // pdbx: the closing brace's line entry is line 1701
// match: 0x00B5F7E0
bool Asura_Navigation::FromToWithRangePathFindFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_PATHFIND_FROMTO_WITHRANGE) ? true : Asura_Navigation::FromToPathFindFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 1706
// match: 0x00B5F860
void Asura_Navigation::FromToWithRangePathFindFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::SetNFParams(xOwnerBehaviour, xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_FROMTOWITHRANGE)) {
        const Asura_Navigation::FromToWithRangeNFParams &xFTWRNFParams = static_cast<const Asura_Navigation::FromToWithRangeNFParams &>(xParams);
        Asura_Any_Type xAnyType;
        if (xFTWRNFParams.m_xBasePos.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty)) {
            xAnyType.CopyTo<Asura_Vector_3>(m_xBasePos);
        }
        m_fIdealRangeSq = xFTWRNFParams.m_fIdealRange;
        m_fIdealRangeSq = m_fIdealRangeSq * m_fIdealRangeSq;
        m_fSmallerThanRangeMultiplier = xFTWRNFParams.m_fSmallerThanRangeMultiplier;
        m_fLargerThanRangeMultiplier = xFTWRNFParams.m_fLargerThanRangeMultiplier;
    }
} // pdbx: the closing brace's line entry is line 1726




// match: 0x00B5F9D0
bool Asura_Navigation::FromToWithRangePathFindFunctor::VerifyInputData()
{
    if (!Asura_Navigation::FromToPathFindFunctor::VerifyInputData()) {
        return false;
    }
    return m_fIdealRangeSq > 0.0f;
} // pdbx: the closing brace's line entry is line 1739





// match: 0x00B5FA70
float Asura_Navigation::FromToWithRangePathFindFunctor::CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    const float fParentCost = FromToPathFindFunctor::CalculateTraversalCost(xSearchData);


    Asura_Vector_3 xNearestPoint;
    ASURA_ASSERT(xSearchData.m_pxCurrentWP && xSearchData.m_pxNextWP, "Missing waypoints in search data!\n");
    Asura_Maths::GetNearestPointOnLineSegment<Asura_Vector_3>(xSearchData.m_pxCurrentWP->GetPosition(), xSearchData.m_pxNextWP->GetPosition(), m_xBasePos, xNearestPoint);
    const float fClosestDistanceSq = (m_xBasePos - xNearestPoint).MagnitudeSquared();
    const float fRangeMultiplier = fClosestDistanceSq > m_fIdealRangeSq ? m_fLargerThanRangeMultiplier : m_fSmallerThanRangeMultiplier;
    const float fRangeCost = fRangeMultiplier * fParentCost * Asura_Maths::Abs((m_fIdealRangeSq - fClosestDistanceSq) / m_fIdealRangeSq);
    return fParentCost + fRangeCost;
}
// match: 0x00B5FC80
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::FromToWithRangePathFindFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_FROMTOWITHRANGE);
} // pdbx: the closing brace's line entry is line 1758
// match: 0x00B5FD00
void Asura_Navigation::FromToWithRangePathFindFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::FillNFParams(xParams);

    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_FROMTOWITHRANGE)) {

        Asura_Navigation::FromToWithRangeNFParams &xFTWRNFParams = static_cast<Asura_Navigation::FromToWithRangeNFParams &>(xParams);
        xFTWRNFParams.m_xBasePos = m_xBasePos;
        xFTWRNFParams.m_fIdealRange = Asura_Maths::Sqrt(m_fIdealRangeSq);
        xFTWRNFParams.m_fSmallerThanRangeMultiplier = m_fSmallerThanRangeMultiplier;
        xFTWRNFParams.m_fLargerThanRangeMultiplier = m_fLargerThanRangeMultiplier;
    }
} // pdbx: the closing brace's line entry is line 1772


















































// match: 0x00B5FDE0
Asura_Navigation::AwayFromPathFindFunctor::AwayFromPathFindFunctor()
    : m_xFromPos(Asura_Maths::ZeroVector3), m_xAvoidPos(Asura_Maths::ZeroVector3)
{
    m_fDist = 0.0f;
    m_fDistSq = 0.0f;
} // pdbx: the closing brace's line entry is line 1827
// match: 0x00B5FF40
Asura_Navigation::AwayFromPathFindFunctor::~AwayFromPathFindFunctor()
{
}


// match: 0x00B5FFA0
bool Asura_Navigation::AwayFromPathFindFunctor::VerifyInputData()
{
    Asura_AI_NavVertex *pxWaypoint;
    if (!Asura_Navigation::AStarFunctor::VerifyInputData()) {
        return false;
    }
    pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(GetStartWPID());


    return pxWaypoint != NULL;
}


// match: 0x00B60020
float Asura_Navigation::AwayFromPathFindFunctor::EstimateCostToGoal(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxCurrentWP, "Missing waypoint in search data!\n");
    float fDistSq = (xSearchData.m_pxCurrentWP->GetPosition() - m_xAvoidPos).MagnitudeSquared();
    if (m_fDistSq > fDistSq) {
        return m_fDist - Asura_Maths::Sqrt(fDistSq);
    } else {
        return 0.0f;
    }
}



// match: 0x00B60130
float Asura_Navigation::AwayFromPathFindFunctor::CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    return Asura_AI_Navigation_System::GetWaypointWeight(static_cast<unsigned short>(xSearchData.m_uCurrentWPID)) * Asura_AI_Navigation_System::GetWaypointWeightFactor();
}
// match: 0x00B601C0
bool Asura_Navigation::AwayFromPathFindFunctor::GoalAchieved(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxCurrentWP, "Missing waypoint in search data!\n");
    float fDistSq = (xSearchData.m_pxCurrentWP->GetPosition() - m_xAvoidPos).MagnitudeSquared();
    return fDistSq > m_fDistSq;
} // pdbx: the closing brace's line entry is line 1875
// match: 0x00B602D0
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::AwayFromPathFindFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_AWAYFROM);
} // pdbx: the closing brace's line entry is line 1880
// match: 0x00B60350
void Asura_Navigation::AwayFromPathFindFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::FillNFParams(xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_AWAYFROM)) {
        Asura_Navigation::AwayFromNFParams &xAFNFParams = static_cast<Asura_Navigation::AwayFromNFParams &>(xParams);
        xAFNFParams.m_xAwayFromPos = m_xAvoidPos;
        xAFNFParams.m_fDist = m_fDist;
    }
} // pdbx: the closing brace's line entry is line 1892


// match: 0x00B60400
void Asura_Navigation::AwayFromPathFindFunctor::SetAvoidPosAndDistance(const Asura_Vector_3 &xOrigin, const float fDistance)
{
    m_xAvoidPos = xOrigin;
    m_fDist = fDistance;
    m_fDistSq = fDistance * fDistance;
} // pdbx: the closing brace's line entry is line 1899
// match: 0x00B60480
bool Asura_Navigation::AwayFromPathFindFunctor::SetFromPos(const Asura_Vector_3 &xFrom)
{
    SetStartWPID(Asura_AI_Navigation_System::GetNearestWaypointID(xFrom, GetTestParams()));
    m_xFromPos = xFrom;
    return GetStartWPID() != 65535u;
} // pdbx: the closing brace's line entry is line 1906
// match: 0x00B60520
void Asura_Navigation::AwayFromPathFindFunctor::SetFromWPID(const unsigned int uFromWPID)
{
    const Asura_AI_NavVertex *pxFromWP;
    SetStartWPID(uFromWPID);
    pxFromWP = Asura_AI_Navigation_System::GetWaypoint(GetStartWPID());
    if (pxFromWP != NULL) {
        m_xFromPos = pxFromWP->GetPosition();
    }
} // pdbx: the closing brace's line entry is line 1916
// match: 0x00B605B0
void Asura_Navigation::AwayFromPathFindFunctor::SetFromPosAndWPID(const Asura_Vector_3 &xFrom, const unsigned int uFromWPID)
{
    SetStartWPID(uFromWPID);
    m_xFromPos = xFrom;
} // pdbx: the closing brace's line entry is line 1922
// match: 0x00B60620
bool Asura_Navigation::AwayFromPathFindFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM) ? true : Asura_Navigation::AStarFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 1927
// match: 0x00B606A0
void Asura_Navigation::AwayFromPathFindFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::SetNFParams(xOwnerBehaviour, xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_AWAYFROM)) {
        const Asura_Navigation::AwayFromNFParams &xAFNFParams = static_cast<const Asura_Navigation::AwayFromNFParams &>(xParams);
        Asura_Any_Type xAnyType;
        if (xAFNFParams.m_xAwayFromPos.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty)) {
            xAnyType.CopyTo<Asura_Vector_3>(m_xAvoidPos);
        }
        m_fDist = xAFNFParams.m_fDist;
        m_fDistSq = m_fDist * m_fDist;
    }
} // pdbx: the closing brace's line entry is line 1945































































































// match: 0x00B607F0
Asura_Navigation::AwayFromCombinedPathFindFunctor::AwayFromCombinedPathFindFunctor()
    : m_bUseLOF(false)
    , m_fLOFWeight(0.0f)
    , m_bHasLOF(false)
    , m_uLOFToWPID(65535u)
    , m_bUseOpenClosed(false)
    , m_fOCWeight(0.0f)
    , m_fOCIdealDistance(0.0f)
    , m_fOCNormalisingFactor(0.0f)
    , m_bUseAvoid(false)
    , m_fAvoidWeight(0.0f)
    , m_fAvoidRangeSq(0.0f)
    , m_xAvoidPosition(Asura_Maths::ZeroVector3)
{
}
// match: 0x00B60980
Asura_Navigation::AwayFromCombinedPathFindFunctor::~AwayFromCombinedPathFindFunctor()
{
} // pdbx: the closing brace's line entry is line 2060




// match: 0x00B609E0
bool Asura_Navigation::AwayFromCombinedPathFindFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM_COMBINED) ? true : Asura_Navigation::AwayFromPathFindFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 2065

// match: 0x00B60A60
void Asura_Navigation::AwayFromCombinedPathFindFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams) {
    Asura_Navigation::AwayFromPathFindFunctor::SetNFParams(xOwnerBehaviour, xParams);

    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_AWAYFROMCOMBINED)) {

        const Asura_Navigation::AwayFromCombinedNFParams &xAFCNFParams = static_cast<const Asura_Navigation::AwayFromCombinedNFParams &>(xParams);
        m_bUseLOF = xAFCNFParams.m_bUseLOF;
        m_fLOFWeight = xAFCNFParams.m_fLOFWeight;
        m_bHasLOF = xAFCNFParams.m_bHasLOF;
        Asura_Any_Type xAnyType;
        Asura_Vector_3 xLOFToPosition;
        if (xAFCNFParams.m_xLOFToPosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xLOFToPosition)) {

            m_uLOFToWPID = Asura_AI_Navigation_System::GetNearestWaypointID(xLOFToPosition, GetTestParams());
        }

        m_bUseOpenClosed = xAFCNFParams.m_bUseOpenClosed;
        m_fOCWeight = xAFCNFParams.m_fOCWeight;
        m_fOCIdealDistance = xAFCNFParams.m_fOCIdealDistance;

        m_bUseAvoid = xAFCNFParams.m_bUseAvoid;
        m_fAvoidWeight = xAFCNFParams.m_fAvoidWeight;
        if (xAFCNFParams.m_xAvoidRange.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(m_fAvoidRangeSq)) {

            m_fAvoidRangeSq = m_fAvoidRangeSq * m_fAvoidRangeSq;
        }
        if (xAFCNFParams.m_xAvoidPosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty)) {

            xAnyType.CopyTo<Asura_Vector_3>(m_xAvoidPosition);
        }
    }
} // pdbx: the closing brace's line entry is line 2099






































































































































// match: 0x00B60CE0
bool Asura_Navigation::AwayFromCombinedPathFindFunctor::VerifyInputData()
{
    if (!Asura_Navigation::AwayFromPathFindFunctor::VerifyInputData()) {

        return false;
    }

    if (m_bUseLOF && m_uLOFToWPID == 65535u) {



        m_bUseLOF = false;
    }


    if (m_bUseAvoid) {
        if (m_fAvoidRangeSq == 0.0f || m_xAvoidPosition == Asura_Maths::ZeroVector3) {
            m_bUseAvoid = false;
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 2259



// match: 0x00B60DC0
float Asura_Navigation::AwayFromCombinedPathFindFunctor::CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxLink, "Missing Link in search data\n");


    float fCost = xSearchData.m_pxLink->GetLength() + Asura_AI_Navigation_System::GetWaypointWeight(static_cast<unsigned short>(xSearchData.m_uNextWPID)) * Asura_AI_Navigation_System::GetWaypointWeightFactor();

    if (m_bUseLOF) {

        const Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
        if (pxLOFData != NULL) {

            const bool bHasLOF = !pxLOFData->HasCoverFrom(xSearchData.m_uNextWPID, m_uLOFToWPID);
            if (m_bHasLOF != bHasLOF) {

                fCost += xSearchData.m_pxLink->GetLength() * m_fLOFWeight;
            }
        }
    }

    if (m_bUseOpenClosed) {

        const Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
        if (pxLOFData != NULL) {

            float fSmallestMinLOF = LargeFloat;
            for (unsigned int u = 0; u < 8; u++) {

                const float fMinLOFValue = pxLOFData->GetMinLOFValue(xSearchData.m_uNextWPID, u);
                if (fMinLOFValue < fSmallestMinLOF) {

                    fSmallestMinLOF = fMinLOFValue;
                }
            }


            const float fSmallestMinLOFFraction = Asura_Maths::Min<float>(Asura_Maths::Abs(m_fOCIdealDistance - fSmallestMinLOF) / AwayFromCombinedNFParams::s_fMaxOCDistance, 1.0f);
            fCost += fSmallestMinLOFFraction * m_fOCWeight * xSearchData.m_pxLink->GetLength();
        }
    }

    if (m_bUseAvoid) {

        Asura_Vector_3 xNearestPoint;
        ASURA_ASSERT(xSearchData.m_pxCurrentWP && xSearchData.m_pxNextWP, "Missing waypoints in search data!\n");
        Asura_Maths::GetNearestPointOnLineSegment<Asura_Vector_3>(xSearchData.m_pxCurrentWP->GetPosition(), xSearchData.m_pxNextWP->GetPosition(), m_xAvoidPosition, xNearestPoint);
        const float fClosestDistanceSq = (m_xAvoidPosition - xNearestPoint).MagnitudeSquared();
        fCost += Asura_Maths::Max<float>(m_fAvoidRangeSq - fClosestDistanceSq, 0.0f) * m_fAvoidWeight * xSearchData.m_pxLink->GetLength();
    }

    return fCost;
}
// match: 0x00B61210
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::AwayFromCombinedPathFindFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_AWAYFROMCOMBINED);
} // pdbx: the closing brace's line entry is line 2317
// match: 0x00B61290
void Asura_Navigation::AwayFromCombinedPathFindFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_AWAYFROMCOMBINED)) {

        Asura_Navigation::AwayFromCombinedNFParams &xAFCNFParams = static_cast<Asura_Navigation::AwayFromCombinedNFParams &>(xParams);
        xAFCNFParams.m_bUseLOF = m_bUseLOF;
        xAFCNFParams.m_fLOFWeight = m_fLOFWeight;
        xAFCNFParams.m_bHasLOF = m_bHasLOF;
        const Asura_AI_NavVertex *pxWP = Asura_AI_Navigation_System::GetWaypoint(m_uLOFToWPID);
        if (pxWP != NULL) {

            xAFCNFParams.m_xLOFToPosition = pxWP->GetPosition();
        }

        xAFCNFParams.m_bUseOpenClosed = m_bUseOpenClosed;
        xAFCNFParams.m_fOCWeight = m_fOCWeight;
        xAFCNFParams.m_fOCIdealDistance = m_fOCIdealDistance;

        xAFCNFParams.m_bUseAvoid = m_bUseAvoid;
        xAFCNFParams.m_fAvoidWeight = m_fAvoidWeight;
        xAFCNFParams.m_xAvoidRange = Asura_Maths::Sqrt(m_fAvoidRangeSq);
        xAFCNFParams.m_xAvoidPosition = m_xAvoidPosition;
    }
} // pdbx: the closing brace's line entry is line 2342












































// match: 0x00B61410
Asura_Navigation::AwayFromInDirPathFindFunctor::AwayFromInDirPathFindFunctor()
    : m_xDirection(Asura_Maths::ZeroVector3)
{
}
// match: 0x00B61590
bool Asura_Navigation::AwayFromInDirPathFindFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM_INDIRECTION) ? true : Asura_Navigation::AwayFromPathFindFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 2396
// match: 0x00B61610
void Asura_Navigation::AwayFromInDirPathFindFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::AwayFromPathFindFunctor::SetNFParams(xOwnerBehaviour, xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_AWAYFROMINDIR)) {
        const Asura_Navigation::AwayFromInDirNFParams &xAWIDNFParams = static_cast<const Asura_Navigation::AwayFromInDirNFParams &>(xParams);
        Asura_Any_Type xAnyType;
        if (xAWIDNFParams.m_xDirection.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty)) {
            xAnyType.CopyTo<Asura_Vector_3>(m_xDirection);
        }
    }
} // pdbx: the closing brace's line entry is line 2412




// match: 0x00B61730
bool Asura_Navigation::AwayFromInDirPathFindFunctor::VerifyInputData()
{
    if (!Asura_Navigation::AwayFromPathFindFunctor::VerifyInputData()) {
        return false;
    }
    m_xDirection == Asura_Maths::ZeroVector3;
    return m_xDirection != Asura_Maths::ZeroVector3;
} // pdbx: the closing brace's line entry is line 2424



// match: 0x00B61870
float Asura_Navigation::AwayFromInDirPathFindFunctor::CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    float fCost = Asura_Navigation::AwayFromPathFindFunctor::CalculateTraversalCost(xSearchData);

    ASURA_ASSERT(xSearchData.m_pxNextWP && xSearchData.m_pxCurrentWP, "Missing waypoint in search data!\n");
    Asura_Vector_3 xOriginToToWP = xSearchData.m_pxNextWP->GetPosition() - GetAvoidPos();
    float fOriginToToWPSq = xOriginToToWP.MagnitudeSquared();
    if (9.99999975e-05f > fOriginToToWPSq) {
        Asura_Vector_3 xFromWPToToWP = xSearchData.m_pxNextWP->GetPosition() - xSearchData.m_pxCurrentWP->GetPosition();
        xFromWPToToWP.Normalise();
        return 1.0f - (xFromWPToToWP * m_xDirection);
    }
    xOriginToToWP /= Asura_Maths::Sqrt(fOriginToToWPSq);
    return fCost + (1.0f - (xOriginToToWP * m_xDirection));
} // pdbx: the closing brace's line entry is line 2445





// match: 0x00B61B50
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::AwayFromInDirPathFindFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_AWAYFROMINDIR);
} // pdbx: the closing brace's line entry is line 2450
// match: 0x00B61BD0
void Asura_Navigation::AwayFromInDirPathFindFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::AwayFromPathFindFunctor::FillNFParams(xParams);

    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_AWAYFROMINDIR)) {

        Asura_Navigation::AwayFromInDirNFParams &xAWIDNFParams = static_cast<Asura_Navigation::AwayFromInDirNFParams &>(xParams);

        xAWIDNFParams.m_xDirection = m_xDirection;
    }
} // pdbx: the closing brace's line entry is line 2462






















// match: 0x00B61C70
Asura_Navigation::AwayFromInRangePathFindFunctor::AwayFromInRangePathFindFunctor()
    : m_fMaxDistanceFromCenterSQ(0.0f)
    , m_xCentralPosition(Asura_Maths::ZeroVector3)
{
}
// match: 0x00B61D70
Asura_Navigation::AwayFromInRangePathFindFunctor::~AwayFromInRangePathFindFunctor()
{
}



// match: 0x00B61DD0
bool Asura_Navigation::AwayFromInRangePathFindFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM_INRANGE) ? true : Asura_Navigation::AwayFromPathFindFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 2502
// match: 0x00B61E50
void Asura_Navigation::AwayFromInRangePathFindFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::AwayFromPathFindFunctor::SetNFParams(xOwnerBehaviour, xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_AWAYFROMINRANGE)) {
        const Asura_Navigation::AwayFromInRangeNFParams &xAWIRNFParams = static_cast<const Asura_Navigation::AwayFromInRangeNFParams &>(xParams);
        Asura_Any_Type xAnyType;
        if (xAWIRNFParams.m_xCentralPosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty)) {
            xAnyType.CopyTo<Asura_Vector_3>(m_xCentralPosition);
        }
        m_fMaxDistanceFromCenterSQ = xAWIRNFParams.m_fMaxDistanceFromCenter;
        m_fMaxDistanceFromCenterSQ = m_fMaxDistanceFromCenterSQ * m_fMaxDistanceFromCenterSQ;
    }
} // pdbx: the closing brace's line entry is line 2520




// match: 0x00B61FA0
bool Asura_Navigation::AwayFromInRangePathFindFunctor::VerifyInputData()
{
    return Asura_Navigation::AwayFromPathFindFunctor::VerifyInputData() && m_fMaxDistanceFromCenterSQ > 0.0f;
} // pdbx: the closing brace's line entry is line 2530





// match: 0x00B62030
bool Asura_Navigation::AwayFromInRangePathFindFunctor::ShouldIgnoreLink(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{

    ASURA_ASSERT(xSearchData.m_pxNextWP, "Missing waypoint in search data!\n");
    Asura_Vector_3 xCentralPosToTargetWP = xSearchData.m_pxNextWP->GetPosition() - m_xCentralPosition;
    float fCentralPosToTargetWPSQ = xCentralPosToTargetWP.MagnitudeSquared();
    if (fCentralPosToTargetWPSQ > m_fMaxDistanceFromCenterSQ) {
        return true;
    }
    return Asura_Navigation::AStarFunctor::ShouldIgnoreLink(xSearchData);
} // pdbx: the closing brace's line entry is line 2543

// match: 0x00B62180
bool Asura_Navigation::AwayFromInRangePathFindFunctor::GoalAchieved(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxCurrentWP, "Missing waypoint in search data!\n");
    Asura_Vector_3 xCentralToWP = xSearchData.m_pxCurrentWP->GetPosition() - m_xCentralPosition;
    float fCentralToWPSQ = xCentralToWP.MagnitudeSquared();
    if (fCentralToWPSQ > m_fMaxDistanceFromCenterSQ) {
        return false;
    }
    return Asura_Navigation::AwayFromPathFindFunctor::GoalAchieved(xSearchData);
} // pdbx: the closing brace's line entry is line 2555

// match: 0x00B622D0
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::AwayFromInRangePathFindFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_AWAYFROMINRANGE);
} // pdbx: the closing brace's line entry is line 2560
// match: 0x00B62350
void Asura_Navigation::AwayFromInRangePathFindFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::AwayFromPathFindFunctor::FillNFParams(xParams);

    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_AWAYFROMINRANGE)) {

        Asura_Navigation::AwayFromInRangeNFParams &xAWIRNFParams = static_cast<Asura_Navigation::AwayFromInRangeNFParams &>(xParams);
        xAWIRNFParams.m_xCentralPosition = m_xCentralPosition;
        xAWIRNFParams.m_fMaxDistanceFromCenter = Asura_Maths::Sqrt(m_fMaxDistanceFromCenterSQ);
    }
} // pdbx: the closing brace's line entry is line 2572




















































// match: 0x00B62410
Asura_Navigation::BreadthFirstFunctor::BreadthFirstFunctor()
    : m_uStartWPID(65535u)
{
    m_fRange = 0.0f;
    m_uCurrentWPID = 65535u;
    m_pxAStarData = NULL;
    m_uOpenListFront = 0u;
    m_uOpenListBack = 0u;
    m_uConnectionGeneration = 0u;
} // pdbx: the closing brace's line entry is line 2629
// match: 0x00B62610
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::BreadthFirstFunctor::Search()
{
    if (BeginIterativeSearch() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {
        IterateSearch(0xFFFFFFFFu);
    }
    return GetStatus();
} // pdbx: the closing brace's line entry is line 2638
// match: 0x00B626A0
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::BreadthFirstFunctor::BeginIterativeSearch()
{
    const Asura_AI_NavVertex *pxWPs;
    unsigned int uNumWPs;
    Asura_Navigation::AStarData::AStarNode *pxCurrentNode;
    SetStatus(Asura_Navigation::NavigationFunctor::STATUS_WORKING);
    if (!VerifyInputData()) {
        SetStatus(Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR);
        return GetStatus();
    }
    GetInputBuffer(pxWPs, uNumWPs);
    m_pxAStarData = Asura_Navigation::AStarData::AllocateAStarData(uNumWPs);
    if (m_pxAStarData == NULL) {
        SetStatus(Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR);
        return GetStatus();
    }
    m_uConnectionGeneration = Asura_AI_Navigation_System::GetConnectionGeneration();
    m_uCurrentWPID = m_uStartWPID;
    pxCurrentNode = &m_pxAStarData->m_pxNodeList[m_uCurrentWPID];
    m_pxAStarData->m_xTouchedBitSet.SetBit(m_uCurrentWPID, true);
    pxCurrentNode->m_fCostToHere = 0.0f;
    AddWIPDToOpenList(m_uCurrentWPID);

    return GetStatus();
}




// match: 0x00B62860
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::BreadthFirstFunctor::IterateSearch(unsigned int uNumIterations)
{
    const Asura_AI_NavVertex *pxWPs;
    unsigned int uNumWPs;
    GetInputBuffer(pxWPs, uNumWPs);

    bool bFinished = false;
    RunningSearchData xSearchData;
    AStarData::AStarNode *pxCurrentNode;


    uNumIterations = Asura_Maths::Max<unsigned int>(uNumIterations, 1);

    while (uNumIterations-- && (m_uCurrentWPID = GetOpenListWPID()) != 65535u) {

        pxCurrentNode = &m_pxAStarData->m_pxNodeList[m_uCurrentWPID];

        const Asura_AI_NavVertex &xCurrentWP = pxWPs[m_uCurrentWPID];
        xSearchData.m_uCurrentWPID = m_uCurrentWPID;
        xSearchData.m_pxCurrentWP = &pxWPs[m_uCurrentWPID];
        xSearchData.m_pxCurrentAStarNode = pxCurrentNode;

        if (VisitNode(xSearchData)) {


            bFinished = true;
            break;

        } else {


            for (unsigned int u = 0; u < xCurrentWP.GetNumLinks(); u++) {

                xSearchData.m_pxLink = xCurrentWP.GetLinkPtr(u);
                xSearchData.m_uNextWPID = xSearchData.m_pxLink->GetIndex();
                xSearchData.m_pxNextWP = &pxWPs[xSearchData.m_uNextWPID];

                if (ShouldIgnoreLink(xSearchData)) {

                    continue;
                }


                AStarData::AStarNode *pxNewNode = &m_pxAStarData->m_pxNodeList[xSearchData.m_uNextWPID];


                if (m_pxAStarData->m_xTouchedBitSet.GetBit(xSearchData.m_uNextWPID)) {

                    continue;
                }

                const float fNewDistance = pxCurrentNode->m_fCostToHere + xSearchData.m_pxLink->GetLength();
                if (fNewDistance > m_fRange) {

                    continue;
                }

                pxNewNode->m_fCostToHere = fNewDistance;
                m_pxAStarData->m_xTouchedBitSet.SetBit(xSearchData.m_uNextWPID, true);

                AddWIPDToOpenList(pxNewNode->m_uWPIndex);
            }
        }
    }

    if (bFinished || m_uCurrentWPID == 65535u) {

        AStarData::DeallocateAStarData(m_pxAStarData);
        m_pxAStarData = NULL;

        m_uConnectionGeneration = Asura_AI_Navigation_System::GetConnectionGeneration();

        SetStatus(STATUS_OK);
    }

    return GetStatus();
}
// match: 0x00B62BE0
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::BreadthFirstFunctor::StopSearch()
{
    if (m_pxAStarData != NULL) {
        Asura_Navigation::AStarData::DeallocateAStarData(m_pxAStarData);
        m_pxAStarData = NULL;
    }
    SetStatus(Asura_Navigation::NavigationFunctor::STATUS_OK);
    return GetStatus();
} // pdbx: the closing brace's line entry is line 2763


// match: 0x00B62C70
bool Asura_Navigation::BreadthFirstFunctor::IsSearchInvalidated(const Asura_Collection_LinkedList<unsigned int> &xChangedWPIDs) const
{
    if (Asura_AI_Navigation_System::GetConnectionGeneration() == m_uConnectionGeneration) {
        return false;
    }
    if (GetStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {
        if (m_pxAStarData == NULL) {
            return true;
        }


        Asura_ConstIterator_List<Asura_Collection_LinkedList<unsigned int>,unsigned int,Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> > xIt = xChangedWPIDs.BeginIteration();
        for (; !xIt.IsDone(); xIt.Next()) {
            if (m_pxAStarData->m_xTouchedBitSet.GetBit(xIt.GetData())) {
                return true;
            }
        }
    }

    return false;
}





// match: 0x00B62D90
bool Asura_Navigation::BreadthFirstFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_BREADTHFIRST) ? true : Asura_Navigation::SearchFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 2795
// match: 0x00B62E10
void Asura_Navigation::BreadthFirstFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::SetNFParams(xOwnerBehaviour, xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_BREADTHFIRST)) {
        const Asura_Navigation::BreadthFirstNFParams &xBFNFParams = static_cast<const Asura_Navigation::BreadthFirstNFParams &>(xParams);
        m_fRange = xBFNFParams.m_fRange;
    }
} // pdbx: the closing brace's line entry is line 2807



// match: 0x00B62EB0
bool Asura_Navigation::BreadthFirstFunctor::SetStartPosition(const Asura_Vector_3 &xPos)
{
    m_uStartWPID = Asura_AI_Navigation_System::GetNearestWaypointID(xPos, GetTestParams());
    return m_uStartWPID != 65535u;
} // pdbx: the closing brace's line entry is line 2813
// match: 0x00B62F30
bool Asura_Navigation::BreadthFirstFunctor::VerifyInputData()
{
    if (m_uStartWPID != 65535u) {
        Asura_AI_Navigation_System::GetWaypoint(m_uStartWPID);
    }
    return Asura_Navigation::SearchFunctor::VerifyInputData() && m_uStartWPID != 65535u && Asura_AI_Navigation_System::GetWaypoint(m_uStartWPID) != NULL && m_fRange > 0.0f;
} // pdbx: the closing brace's line entry is line 2826





// match: 0x00B63010
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::BreadthFirstFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_BREADTHFIRST);
} // pdbx: the closing brace's line entry is line 2831
// match: 0x00B63090
void Asura_Navigation::BreadthFirstFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::FillNFParams(xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_BREADTHFIRST)) {
        Asura_Navigation::BreadthFirstNFParams &xBFNFParams = static_cast<Asura_Navigation::BreadthFirstNFParams &>(xParams);
        xBFNFParams.m_fRange = m_fRange;
    }
} // pdbx: the closing brace's line entry is line 2843



// match: 0x00B63130
void Asura_Navigation::BreadthFirstFunctor::AddWIPDToOpenList(const unsigned int uWPID)
{
    m_pxAStarData->m_pxOpenList[m_uOpenListBack++].m_uWPIndex = uWPID;
}

// match: 0x00B631A0
unsigned int Asura_Navigation::BreadthFirstFunctor::GetOpenListWPID()
{
    if (m_uOpenListFront == m_uOpenListBack) {
        return 65535u;
    } else {
        return m_pxAStarData->m_pxOpenList[m_uOpenListFront++].m_uWPIndex;
    }
}










// match: 0x00B63230
Asura_Navigation::InDirectionFunctor::InDirectionFunctor()
    : m_uStartWPID(65535u)
    , m_xStartPosition(Asura_Maths::ZeroVector3)
    , m_fRangeSq(0.0f)
    , m_xDirection(Asura_Maths::ZeroVector3)
    , m_uCurrentWPID(65535u)
    , m_pxAStarData(NULL)
    , m_uOpenListFront(0u)
    , m_uOpenListBack(0u)
    , m_uConnectionGeneration(0u)
{
}
// match: 0x00B63420
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::InDirectionFunctor::Search()
{
    if (BeginIterativeSearch() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {
        IterateSearch(0xFFFFFFFFu);
    }
    return GetStatus();
} // pdbx: the closing brace's line entry is line 2890

// match: 0x00B634B0
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::InDirectionFunctor::BeginIterativeSearch()
{
    const Asura_AI_NavVertex *pxWPs;
    unsigned int uNumWPs;
    Asura_Navigation::AStarData::AStarNode *pxCurrentNode;
    SetStatus(Asura_Navigation::NavigationFunctor::STATUS_WORKING);
    if (!VerifyInputData()) {
        SetStatus(Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR);
        return GetStatus();
    }
    GetInputBuffer(pxWPs, uNumWPs);
    m_pxAStarData = Asura_Navigation::AStarData::AllocateAStarData(uNumWPs);
    if (m_pxAStarData == NULL) {
        SetStatus(Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR);
        return GetStatus();
    }
    m_uConnectionGeneration = Asura_AI_Navigation_System::GetConnectionGeneration();
    m_uCurrentWPID = m_uStartWPID;
    pxCurrentNode = &m_pxAStarData->m_pxNodeList[m_uCurrentWPID];
    m_pxAStarData->m_xTouchedBitSet.SetBit(m_uCurrentWPID, true);
    pxCurrentNode->m_fCostToHere = 0.0f;
    pxCurrentNode->m_fCostToGoal = 0.0f;
    m_pxAStarData->AddNodeToOpenList(pxCurrentNode);
    return GetStatus();
} // pdbx: the closing brace's line entry is line 2925









// match: 0x00B63680
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::InDirectionFunctor::IterateSearch(unsigned int uNumIterations)
{
    const Asura_AI_NavVertex *pxWPs;
    unsigned int uNumWPs;
    GetInputBuffer(pxWPs, uNumWPs);

    bool bFinished = false;
    RunningSearchData xSearchData;
    AStarData::AStarNode *pxCurrentNode = NULL;


    uNumIterations = Asura_Maths::Max<unsigned int>(uNumIterations, 1);

    while (uNumIterations-- && (pxCurrentNode = m_pxAStarData->GetOpenListNode()) != NULL) {

        m_uCurrentWPID = pxCurrentNode->m_uWPIndex;

        const Asura_AI_NavVertex &xCurrentWP = pxWPs[m_uCurrentWPID];
        xSearchData.m_uCurrentWPID = m_uCurrentWPID;
        xSearchData.m_pxCurrentWP = &pxWPs[m_uCurrentWPID];
        if (VisitNode(xSearchData)) {


            bFinished = true;
            break;

        } else {


            for (unsigned int u = 0; u < xCurrentWP.GetNumLinks(); u++) {

                xSearchData.m_pxLink = xCurrentWP.GetLinkPtr(u);
                xSearchData.m_uNextWPID = xSearchData.m_pxLink->GetIndex();
                xSearchData.m_pxNextWP = &pxWPs[xSearchData.m_uNextWPID];
                if (ShouldIgnoreLink(xSearchData)) {

                    continue;
                }


                AStarData::AStarNode *pxNewNode = &m_pxAStarData->m_pxNodeList[xSearchData.m_uNextWPID];


                if (m_pxAStarData->m_xTouchedBitSet.GetBit(xSearchData.m_uNextWPID)) {

                    continue;
                }

                const float fTraversalCost = CalculateTraversalCost(xSearchData);

                if (fTraversalCost < 0.0f) {

                    continue;
                }
                const float fNewCostToHere = pxCurrentNode->m_fCostToHere + fTraversalCost;

                pxNewNode->m_fCostToHere = fNewCostToHere;
                pxNewNode->m_fCostToGoal = 0.0f;

                m_pxAStarData->m_xTouchedBitSet.SetBit(xSearchData.m_uNextWPID, true);

                m_pxAStarData->AddNodeToOpenList(pxNewNode);
            }
        }
    }

    if (bFinished || pxCurrentNode == NULL) {

        AStarData::DeallocateAStarData(m_pxAStarData);
        m_pxAStarData = NULL;

        m_uConnectionGeneration = Asura_AI_Navigation_System::GetConnectionGeneration();

        SetStatus(STATUS_OK);
    }

    return GetStatus();
}
// match: 0x00B63A20
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::InDirectionFunctor::StopSearch()
{
    if (m_pxAStarData != NULL) {
        Asura_Navigation::AStarData::DeallocateAStarData(m_pxAStarData);
        m_pxAStarData = NULL;
    }
    SetStatus(Asura_Navigation::NavigationFunctor::STATUS_OK);
    return GetStatus();
} // pdbx: the closing brace's line entry is line 3016


// match: 0x00B63AB0
bool Asura_Navigation::InDirectionFunctor::IsSearchInvalidated(const Asura_Collection_LinkedList<unsigned int> &xChangedWPIDs) const
{
    if (Asura_AI_Navigation_System::GetConnectionGeneration() == m_uConnectionGeneration) {
        return false;
    }
    if (GetStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {
        if (m_pxAStarData == NULL) {
            return true;
        }


        Asura_ConstIterator_List<Asura_Collection_LinkedList<unsigned int>,unsigned int,Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> > xIt = xChangedWPIDs.BeginIteration();
        for (; !xIt.IsDone(); xIt.Next()) {
            if (m_pxAStarData->m_xTouchedBitSet.GetBit(xIt.GetData())) {
                return true;
            }
        }
    }

    return false;
}





// match: 0x00B63BD0
bool Asura_Navigation::InDirectionFunctor::SetStartPosition(const Asura_Vector_3 &xPos)
{
    m_xStartPosition = xPos;
    m_uStartWPID = Asura_AI_Navigation_System::GetNearestWaypointID(xPos, GetTestParams());
    return m_uStartWPID != 65535u;
} // pdbx: the closing brace's line entry is line 3050
// match: 0x00B63C70
void Asura_Navigation::InDirectionFunctor::SetStartWPID(const unsigned int uWPID)
{
    const Asura_AI_NavVertex *pxStartWP;
    m_uStartWPID = uWPID;
    pxStartWP = Asura_AI_Navigation_System::GetWaypoint(uWPID);
    if (pxStartWP != NULL) {
        m_xStartPosition = pxStartWP->GetPosition();
    }
} // pdbx: the closing brace's line entry is line 3060
// match: 0x00B63D00
bool Asura_Navigation::InDirectionFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_INDIRECTION) ? true : Asura_Navigation::SearchFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 3065
// match: 0x00B63D80
void Asura_Navigation::InDirectionFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::SetNFParams(xOwnerBehaviour, xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_BREADTHFIRSTINDIR)) {
        const Asura_Navigation::BreadthFirstInDirNFParams &xBFIDNFParams = static_cast<const Asura_Navigation::BreadthFirstInDirNFParams &>(xParams);
        Asura_Any_Type xAnyType;
        if (xBFIDNFParams.m_xDirection.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty)) {
            xAnyType.CopyTo<Asura_Vector_3>(m_xDirection);
        }
    }
} // pdbx: the closing brace's line entry is line 3081




// match: 0x00B63EA0
bool Asura_Navigation::InDirectionFunctor::VerifyInputData()
{
    if (m_uStartWPID != 65535u) {
        Asura_AI_Navigation_System::GetWaypoint(m_uStartWPID);
    }
    return Asura_Navigation::SearchFunctor::VerifyInputData() && m_uStartWPID != 65535u && Asura_AI_Navigation_System::GetWaypoint(m_uStartWPID) != NULL;
} // pdbx: the closing brace's line entry is line 3091


// match: 0x00B63F70
bool Asura_Navigation::InDirectionFunctor::ShouldIgnoreLink(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxNextWP, "Missing waypoint in search data\n");
    Asura_Vector_3 xStartToTargetWP = xSearchData.m_pxNextWP->GetPosition() - m_xStartPosition;
    float fStartToTargetWPSq = xStartToTargetWP.MagnitudeSquared();
    return fStartToTargetWPSq > m_fRangeSq;
} // pdbx: the closing brace's line entry is line 3101


// match: 0x00B640D0
float Asura_Navigation::InDirectionFunctor::CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxNextWP && xSearchData.m_pxCurrentWP, "Missing waypoint in search data\n");
    Asura_Vector_3 xStartToTargetWP = xSearchData.m_pxNextWP->GetPosition() - m_xStartPosition;
    float fStartToTargetWPSq = xStartToTargetWP.MagnitudeSquared();
    if (9.99999975e-05f > fStartToTargetWPSq) {
        Asura_Vector_3 xSourceWPToTargetWP = xSearchData.m_pxNextWP->GetPosition() - xSearchData.m_pxCurrentWP->GetPosition();
        xSourceWPToTargetWP.Normalise();
        return 1.0f - (xSourceWPToTargetWP * m_xDirection);
    }
    xStartToTargetWP /= Asura_Maths::Sqrt(fStartToTargetWPSq);
    return 1.0f - (xStartToTargetWP * m_xDirection);
} // pdbx: the closing brace's line entry is line 3120





// match: 0x00B642C0
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::InDirectionFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_BREADTHFIRSTINDIR);
} // pdbx: the closing brace's line entry is line 3125
// match: 0x00B64340
void Asura_Navigation::InDirectionFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::NavigationFunctor::FillNFParams(xParams);

    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_BREADTHFIRSTINDIR)) {

        Asura_Navigation::BreadthFirstInDirNFParams &xBFIDNFParams = static_cast<Asura_Navigation::BreadthFirstInDirNFParams &>(xParams);

        xBFIDNFParams.m_xDirection = m_xDirection;
    }
} // pdbx: the closing brace's line entry is line 3137








// match: 0x00B643E0
Asura_Navigation::InDirectionToIdealFunctor::InDirectionToIdealFunctor()
{
    m_fIdealDistanceSq = 0.0f;
    m_uBestWPID = 65535u;
} // pdbx: the closing brace's line entry is line 3149
// match: 0x00B64520
bool Asura_Navigation::InDirectionToIdealFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_SEARCHFUNCTOR_INDIRECTION_TOIDEAL) ? true : Asura_Navigation::InDirectionFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 3154
// match: 0x00B645A0
void Asura_Navigation::InDirectionToIdealFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::InDirectionFunctor::SetNFParams(xOwnerBehaviour, xParams);
    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_BREADTHFIRSTINDIRTOIDEAL)) {
        const Asura_Navigation::BreadthFirstInDirToIdealNFParams &xBFIDTINFParams = static_cast<const Asura_Navigation::BreadthFirstInDirToIdealNFParams &>(xParams);
        m_fIdealDistanceSq = xBFIDTINFParams.m_fIdealDistance;
        m_fIdealDistanceSq = m_fIdealDistanceSq * m_fIdealDistanceSq;
    }
} // pdbx: the closing brace's line entry is line 3167

// match: 0x00B64660
bool Asura_Navigation::InDirectionToIdealFunctor::VerifyInputData()
{
    return Asura_Navigation::InDirectionFunctor::VerifyInputData() && m_fIdealDistanceSq > 0.0f;
} // pdbx: the closing brace's line entry is line 3177





// match: 0x00B646F0
bool Asura_Navigation::InDirectionToIdealFunctor::VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    ASURA_ASSERT(xSearchData.m_pxCurrentWP, "Missing waypoint in search data\n");
    Asura_Vector_3 xStartToWP = xSearchData.m_pxCurrentWP->GetPosition() - GetStartPosition();
    float fStartToWPSq = xStartToWP.MagnitudeSquared();
    if (fStartToWPSq > m_fIdealDistanceSq) {
        m_uBestWPID = xSearchData.m_uCurrentWPID;
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 3192



// match: 0x00B64870
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::InDirectionToIdealFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(AXON_NAVFUNCTORPARAMS_BREADTHFIRSTINDIRTOIDEAL);
} // pdbx: the closing brace's line entry is line 3197
// match: 0x00B648F0
void Asura_Navigation::InDirectionToIdealFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    Asura_Navigation::InDirectionFunctor::FillNFParams(xParams);

    if (xParams.IsBaseOrDerivativeOf(AXON_NAVFUNCTORPARAMS_BREADTHFIRSTINDIRTOIDEAL)) {

        Asura_Navigation::BreadthFirstInDirToIdealNFParams &xBFIDTINFParams = static_cast<Asura_Navigation::BreadthFirstInDirToIdealNFParams &>(xParams);

        xBFIDTINFParams.m_fIdealDistance = Asura_Maths::Sqrt(m_fIdealDistanceSq);
    }
} // pdbx: the closing brace's line entry is line 3209






// match: 0x00B649A0
Asura_Navigation::PathRefineFunctor::PathRefineFunctor()
    : m_pxPath(NULL)
{
} // pdbx: the closing brace's line entry is line 3220
// match: 0x00B64A80
bool Asura_Navigation::PathRefineFunctor::VerifyInputData()
{
    if (!Asura_Navigation::NavigationFunctor::VerifyInputData()) {
        return false;
    }
    if (m_pxPath == NULL) { // RULE-EXCEPTION: R17, target emits jne+jmp from compiled-out branch
    } else {
        m_pxPath->Size();
    }
    return m_pxPath != NULL && m_pxPath->Size() > 0;
} // pdbx: the closing brace's line entry is line 3239







// match: 0x00B64B40
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::PathRefineFunctor::Refine()
{
    if (BeginIterativeRefine() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {
        IterateRefine(0xFFFFFFFFu);
    }
    return GetStatus();
} // pdbx: the closing brace's line entry is line 3248

// match: 0x00B64BD0
bool Asura_Navigation::PathRefineFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_REFINEFUNCTOR_BASE) ? true : Asura_Navigation::NavigationFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 3253






// match: 0x00B64C50
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::PathSmoothFunctor::BeginIterativeRefine()
{
    SetStatus(VerifyInputData() ? STATUS_WORKING : STATUS_IN_ERROR);
    return GetStatus();
} // pdbx: the closing brace's line entry is line 3265
// match: 0x00B64CE0
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::PathSmoothFunctor::IterateRefine(unsigned int uNumIterations)
{
    SetStatus(AnnotatePath() ? STATUS_OK : STATUS_IN_ERROR);
    if (GetStatus() == Asura_Navigation::NavigationFunctor::STATUS_OK) {
        if (PostRefineProcessing()) {
            SetStatus(Asura_Navigation::NavigationFunctor::STATUS_OK);
        } else {
            SetStatus(Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR);
        }
    }
    return GetStatus();
} // pdbx: the closing brace's line entry is line 3284






// match: 0x00B64DC0
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::PathSmoothFunctor::StopRefine()
{
    return Asura_Navigation::NavigationFunctor::STATUS_OK;
} // pdbx: the closing brace's line entry is line 3289
// match: 0x00B64E00
bool Asura_Navigation::PathSmoothFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_REFINEFUNCTOR_SMOOTH) ? true : Asura_Navigation::PathRefineFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 3294
// match: 0x00B64E80
bool Asura_Navigation::PathSmoothFunctor::WaypointIsValidForRemoval(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData)
{
    if (xData.m_pxCurrentWP != NULL && (xData.m_pxCurrentWP->GetFlags() & 0x20)) {
        return false;
    }
    return true;
} // pdbx: the closing brace's line entry is line 3304


// match: 0x00B64EF0
bool Asura_Navigation::PathSmoothFunctor::LinkIsValidForRemoval(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData)
{
    if (xData.m_pxLink != NULL && (xData.m_pxLink->GetFlags() & 8)) {
        return false;
    }
    return true;
} // pdbx: the closing brace's line entry is line 3314


// match: 0x00B64F60
bool Asura_Navigation::PathSmoothFunctor::AnnotatePath()
{

    Asura_LinkList<PathPoint> *pxPathPoints = GetPath();
    if (pxPathPoints == NULL) { return false; }
    if (pxPathPoints->Size() < 3) { return true; }
    float fActorRadius = GetTestParams().m_fActorRadius;

    Asura_ListElt<PathPoint> *pxCurrentElt = pxPathPoints->Front()->Next();

    struct AnnotateData {
        bool m_bDontAddInto;
        bool m_bLinkIsImportant;
    };

    AnnotateData xCurrAnnotateData;
    AnnotateData xPreAnnotateData;

    xPreAnnotateData.m_bDontAddInto = false;
    xPreAnnotateData.m_bLinkIsImportant = false;

    while (pxCurrentElt != NULL) {


        xCurrAnnotateData.m_bDontAddInto = false;
        xCurrAnnotateData.m_bLinkIsImportant = false;

        Asura_ListElt<PathPoint> *pxPrevElt = pxCurrentElt->Prev();
        Asura_ListElt<PathPoint> *pxNextElt = pxCurrentElt->Next();

        const Asura_AI_NavVertex *pxCurrWP = Asura_AI_Navigation_System::GetWaypoint(pxCurrentElt->Data().m_usWPID);
        const Asura_AI_NavVertex *pxNextWP = (pxNextElt != NULL && (pxNextElt->Data().m_ucFlags & PathPoint::WAYPOINT_POINT)) ? Asura_AI_Navigation_System::GetWaypoint(pxNextElt->Data().m_usWPID) : NULL;

        ASURA_ASSERT(pxCurrWP || pxCurrentElt->Next() == NULL, "AnnotatePath: Annotating a path that contain non-waypoint elements.");

        RunningSearchData xSearchData;
        xSearchData.m_uCurrentWPID = pxCurrentElt->Data().m_usWPID;
        xSearchData.m_pxCurrentWP = pxCurrWP;
        xSearchData.m_pxLink = (pxCurrWP != NULL && pxCurrentElt->Data().m_ucLinkIndex != 255) ? &pxCurrWP->GetLink(pxCurrentElt->Data().m_ucLinkIndex) : NULL;
        xSearchData.m_uNextWPID = pxCurrentElt->Next() ? pxCurrentElt->Next()->Data().m_usWPID : 65535;
        xSearchData.m_pxNextWP = pxNextWP;



        float fCurrWPRadius = pxCurrWP != NULL ? pxCurrWP->GetRadius() : 0.0f;
        bool bCurrWPTooSmall = fCurrWPRadius <= fActorRadius;
        bool bCurrWPImportant = !WaypointIsValidForRemoval(xSearchData);




        bool bAllowRemoveBecauseOfInto = xPreAnnotateData.m_bDontAddInto;
        if (!bCurrWPImportant && !xPreAnnotateData.m_bLinkIsImportant && !xPreAnnotateData.m_bDontAddInto) {

            Asura_Vector_3 xDirIn = pxCurrentElt->Data().m_xPosition - pxPrevElt->Data().m_xPosition;

            if (xDirIn.MagnitudeSquared() > 0.0f) {

                float fDistancePrevToCurr = xDirIn.Normalise();

                if (bCurrWPTooSmall) { // RULE-EXCEPTION: R17, the target jumps from here past the rest of the chain (+0x329); lines 3377..3379 have no entry



                } else if (fCurrWPRadius - fActorRadius > fDistancePrevToCurr) {

                    bAllowRemoveBecauseOfInto = true;

                } else {


                    PathPoint xNewPoint;
                    xNewPoint.m_usWPID = pxCurrentElt->Data().m_usWPID;
                    xNewPoint.m_ucLinkIndex = 255;
                    xNewPoint.m_ucFlags = 0;
                    xNewPoint.m_xPosition = pxCurrentElt->Data().m_xPosition - xDirIn * (fCurrWPRadius - fActorRadius);
                    pxPathPoints->InsertBefore(pxCurrentElt, xNewPoint);
                    bAllowRemoveBecauseOfInto = true;
                }


            } else {

                bAllowRemoveBecauseOfInto = true;
            }
        }


        xCurrAnnotateData.m_bLinkIsImportant = !LinkIsValidForRemoval(xSearchData);



        bool bAddedOutPoint = false;
        bool bAllowRemoveBecauseOfOut = false;
        if (pxNextElt != NULL && !bCurrWPImportant && !xCurrAnnotateData.m_bLinkIsImportant) {

            Asura_Vector_3 xDirOut = pxNextElt->Data().m_xPosition - pxCurrentElt->Data().m_xPosition;
            if (xDirOut.MagnitudeSquared() > 0.0f) {

                float fDistanceCurrToNext = xDirOut.Normalise();


                if (bCurrWPTooSmall) { // RULE-EXCEPTION: R17, the target jumps from here past the rest of the chain (+0x4A0); lines 3419..3422 have no entry




                } else if (fCurrWPRadius - fActorRadius > fDistanceCurrToNext) {

                    bAllowRemoveBecauseOfOut = true;


                } else if (pxNextWP != NULL && pxNextWP->GetRadius() - fActorRadius + fCurrWPRadius - fActorRadius >= fDistanceCurrToNext) {

                    PathPoint xNewPoint;
                    xNewPoint.m_usWPID = pxNextElt->Data().m_usWPID;
                    xNewPoint.m_ucLinkIndex = 255;
                    xNewPoint.m_ucFlags = 0;
                    xNewPoint.m_xPosition = pxCurrentElt->Data().m_xPosition + xDirOut * fDistanceCurrToNext * 0.5f;
                    pxPathPoints->InsertAfter(pxCurrentElt, xNewPoint);
                    xCurrAnnotateData.m_bDontAddInto = true;
                    bAddedOutPoint = true;
                    bAllowRemoveBecauseOfOut = true;


                } else {

                    PathPoint xNewPoint;
                    xNewPoint.m_usWPID = pxCurrentElt->Data().m_usWPID;
                    xNewPoint.m_ucLinkIndex = 255;
                    xNewPoint.m_ucFlags = 0;
                    xNewPoint.m_xPosition = pxCurrentElt->Data().m_xPosition + xDirOut * (fCurrWPRadius - fActorRadius);
                    pxPathPoints->InsertAfter(pxCurrentElt, xNewPoint);
                    bAddedOutPoint = true;
                    bAllowRemoveBecauseOfOut = true;
                }


            } else {

                bAllowRemoveBecauseOfOut = true;
            }
        }


        if (bAllowRemoveBecauseOfInto && bAllowRemoveBecauseOfOut) {

            Asura_ListElt<PathPoint> *pxToRemove = pxCurrentElt;
            if (bAddedOutPoint) {

                pxCurrentElt = pxCurrentElt->Next()->Next();

            } else {

                pxCurrentElt = pxCurrentElt->Next();
            }
            pxPathPoints->Remove(pxToRemove);


        } else if (bAddedOutPoint) {

            pxCurrentElt = pxCurrentElt->Next()->Next();


        } else {

            pxCurrentElt = pxCurrentElt->Next();
        }

        xPreAnnotateData = xCurrAnnotateData;
    }
    return true;
}


// match: 0x00B65960
bool Asura_Navigation::PathSmoothFunctor::PostRefineProcessing()
{

    if (GetPath()->Size() < 2u) {

        return true;
    }

    return UpdateLinkIndices();
} // pdbx: the closing brace's line entry is line 3501

// match: 0x00B659D0
bool Asura_Navigation::PathSmoothFunctor::UpdateLinkIndices()
{
    Asura_LinkList_It<Asura_Navigation::PathPoint> xIter(GetPath(), NULL);
    xIter.Next();

    for (; !xIter.Done(); xIter.Next()) {

        Asura_Navigation::PathPoint &xCurrPoint = xIter.GetCurrentNode()->Prev()->Data();
        Asura_Navigation::PathPoint &xNextPoint = xIter.GetCurrentNode()->Data();

        if (xCurrPoint.m_ucLinkIndex == 255) {

            continue;
        }


        if (!(xCurrPoint.m_ucFlags & PathPoint::WAYPOINT_POINT) || !(xNextPoint.m_ucFlags & PathPoint::WAYPOINT_POINT)) {

            xCurrPoint.m_ucLinkIndex = 255;
            continue;
        }

        const Asura_AI_NavVertex *pxCurrWP = Asura_AI_Navigation_System::GetWaypoint(xCurrPoint.m_usWPID);
        if (pxCurrWP == NULL) {

            return false;
        }
        if (pxCurrWP->GetLink(xCurrPoint.m_ucLinkIndex).GetIndex() != xNextPoint.m_usWPID) {
            xCurrPoint.m_ucLinkIndex = 255;

            continue;
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 3537






// match: 0x00B65B70
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::PathStripAndSmoothFunctor::BeginIterativeRefine()
{
    m_uIterationStep = 0u;
    return Asura_Navigation::PathSmoothFunctor::BeginIterativeRefine();
} // pdbx: the closing brace's line entry is line 3550
// match: 0x00B65BD0
Asura_Navigation::NavigationFunctor::Status Asura_Navigation::PathStripAndSmoothFunctor::IterateRefine(unsigned int uNumIterations)
{

    uNumIterations = Asura_Maths::Max<unsigned int>(uNumIterations, 1);

    bool bDone = false;
    while (uNumIterations-- && !bDone) {

        switch (m_uIterationStep++) {

            case 0: {

                if (!RemoveRedundantWaypoints()) {

                    SetStatus(STATUS_IN_ERROR);
                    bDone = true;
                }
                break;
            }

            case 1: {

                if (AnnotatePath()) {

                    SetStatus(STATUS_OK);

                } else {

                    SetStatus(STATUS_IN_ERROR);
                }

                if (GetStatus() == STATUS_OK) {

                    PostRefineProcessing();
                }

                bDone = true;
                break;
            }

            default: {

                ASURA_ASSERT(false, "Unknown iteration step in path refiner\n");
                SetStatus(STATUS_IN_ERROR);
                bDone = true;
                break;
            }
        }
    }

    return GetStatus();
}
// match: 0x00B65E00
bool Asura_Navigation::PathStripAndSmoothFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == AXON_REFINEFUNCTOR_STRIPANDSMOOTH) ? true : Asura_Navigation::PathSmoothFunctor::IsBaseOrDerivativeOf(iSearchFunctorType);
} // pdbx: the closing brace's line entry is line 3608
// match: 0x00B65E80
bool Asura_Navigation::PathStripAndSmoothFunctor::RemoveRedundantWaypoints()
{





    Asura_LinkList<PathPoint> *pxPathPoints = GetPath();

    Asura_ListElt<PathPoint> *pxBaseElt = pxPathPoints->Front();
    while (pxBaseElt != NULL && pxBaseElt->Next() && pxBaseElt->Next()->Next()) {


        Asura_ListElt<PathPoint> *pxTargetElt = pxBaseElt;
        FindTargetElt(pxBaseElt, pxTargetElt);


        if (pxTargetElt != pxBaseElt) {


            pxBaseElt->Data().m_ucLinkIndex = 255;

            Asura_ListElt<PathPoint> *pxToRemoveElt = pxBaseElt->Next();
            while (pxToRemoveElt != pxTargetElt) {

                Asura_ListElt<PathPoint> *pxNextElt = pxToRemoveElt->Next();
                pxPathPoints->Remove(pxToRemoveElt);
                pxToRemoveElt = pxNextElt;
            }
        }


        pxBaseElt = pxBaseElt->Next();
    }

    return true;
}
// match: 0x00B65FE0
void Asura_Navigation::PathStripAndSmoothFunctor::FindTargetElt(Asura_ListElt<Asura_Navigation::PathPoint> *pxBaseElt, Asura_ListElt<Asura_Navigation::PathPoint> *&pxTargetElt)
{

    const float fDistanceIncr = Asura_Maths::Max<float>(5.0f, Asura_AI_Navigation_System::GetMaxWaypointRadius());
    const float fMaxDistance = 100.0f;

    float fPrevTestDistance = 0.0f;
    float fTestDistance = fDistanceIncr;
    while (fTestDistance < fMaxDistance) {

        const float fRequiredDistance = fTestDistance;
        Asura_ListElt<PathPoint> *pxEndElt = FindEndElt(pxBaseElt, fTestDistance, fPrevTestDistance);
        if (pxEndElt != NULL) {


            const bool bIsFirstPoint = pxBaseElt->Prev() == NULL;
            const Asura_AI_NavVertex *pxBaseWP = bIsFirstPoint ? NULL : Asura_AI_Navigation_System::GetWaypoint(pxBaseElt->Data().m_usWPID);
            Asura_Vector_3 xBaseNormal(pxBaseWP != NULL ? pxBaseWP->GetNormal() : Asura_Vector_3(0.0f, -1.0f, 0.0f));

            Asura_Vector_3 xLineVector = pxEndElt->Data().m_xPosition - pxBaseElt->Data().m_xPosition;


            Asura_Vector_3 xBaseSideways = xBaseNormal ^ xLineVector;
            xBaseSideways.Normalise();
            Asura_Vector_3 xBaseSidewaysOffset = xBaseSideways * (GetActorRadius() * 0.5f);

            const Asura_AI_NavVertex *pxEndWP = Asura_AI_Navigation_System::GetWaypoint(pxEndElt->Data().m_usWPID);
            Asura_Vector_3 xEndNormal(pxEndWP != NULL ? pxEndWP->GetNormal() : Asura_Vector_3(0.0f, -1.0f, 0.0f));
            Asura_Vector_3 xEndSideways = xEndNormal ^ xLineVector;
            xEndSideways.Normalise();
            Asura_Vector_3 xEndSidewaysOffset = xEndSideways * (GetActorRadius() * 0.5f);



            if (!Asura_AI_Navigation_System::LineSegmentIsInWaypointSpace(pxBaseElt->Data().m_xPosition + xBaseSidewaysOffset + xBaseNormal * GetActorHeight() * 0.1f,
                    pxEndElt->Data().m_xPosition + xEndSidewaysOffset + xEndNormal * GetActorHeight() * 0.1f,
                    GetTestParams())) {

                break;
            }

            if (!Asura_AI_Navigation_System::LineSegmentIsInWaypointSpace(pxBaseElt->Data().m_xPosition - xBaseSidewaysOffset + xBaseNormal * GetActorHeight() * 0.1f,
                    pxEndElt->Data().m_xPosition - xEndSidewaysOffset + xEndNormal * GetActorHeight() * 0.1f,
                    GetTestParams())) {

                break;
            }


            Asura_Vector_3 xBaseUpOffset = xBaseNormal * GetActorHeight();
            Asura_Vector_3 xEndUpOffset = xEndNormal * GetActorHeight();

            if (!Asura_AI_Navigation_System::LineSegmentIsInWaypointSpace(pxBaseElt->Data().m_xPosition + xBaseUpOffset,
                    pxEndElt->Data().m_xPosition + xEndUpOffset,
                    GetTestParams())) {

                break;
            }

            pxTargetElt = pxEndElt;


            if (fTestDistance < fRequiredDistance) {

                break;
            }

            fPrevTestDistance = fTestDistance;
            fTestDistance += fDistanceIncr;

        } else {

            break;
        }
    }
}


// match: 0x00B668D0
Asura_ListElt<Asura_Navigation::PathPoint> *Asura_Navigation::PathStripAndSmoothFunctor::FindEndElt(Asura_ListElt<Asura_Navigation::PathPoint> *pxBeginElt, float &fDistance, const float fPrevDistance)
{



    RunningSearchData xSearchData;

    const float fRequiredDistance = fDistance;
    fDistance = 0.0f;

    Asura_ListElt<PathPoint> *pxResultElt = NULL;

    const Asura_AI_NavVertex *pxBeginWP = Asura_AI_Navigation_System::GetWaypoint(pxBeginElt->Data().m_usWPID);
    Asura_ListElt<PathPoint> *pxEndElt = pxBeginElt->Next();
    while (pxEndElt != NULL && fDistance < fRequiredDistance) {

        const Asura_AI_NavConnection *pxLink = pxBeginWP != NULL ? pxBeginWP->GetLinkTo(pxEndElt->Data().m_usWPID) : NULL;
        const Asura_AI_NavVertex *pxEndWP = Asura_AI_Navigation_System::GetWaypoint(pxEndElt->Data().m_usWPID);


        fDistance += (pxEndElt->Data().m_xPosition - pxBeginElt->Data().m_xPosition).Magnitude();
        if (fDistance >= fPrevDistance) {

            if (pxEndWP != NULL) {

                xSearchData.m_uCurrentWPID = pxEndElt->Data().m_usWPID;
                xSearchData.m_pxCurrentWP = pxEndWP;
                if (!WaypointIsValidForRemoval(xSearchData)) {

                    break;
                }

                if (pxLink != NULL) {

                    xSearchData.m_uCurrentWPID = pxBeginElt->Data().m_usWPID;
                    xSearchData.m_pxCurrentWP = pxBeginWP;
                    xSearchData.m_pxLink = pxLink;
                    xSearchData.m_uNextWPID = pxEndElt->Data().m_usWPID;
                    xSearchData.m_pxNextWP = pxEndWP;
                    if (!LinkIsValidForRemoval(xSearchData)) {

                        break;
                    }
                }
            }
        }


        pxResultElt = pxEndElt;
        pxBeginElt = pxEndElt;
        pxBeginWP = pxEndWP;
        pxEndElt = pxEndElt->Next();
    }

    return pxResultElt;
}
// match: 0x00B66B80
float Asura_Navigation::GetPathLength(const Asura_LinkList<Asura_Navigation::PathPoint> &xPath)
{
    return Asura_Navigation::GetPathLengthAfter(xPath.Front());
} // pdbx: the closing brace's line entry is line 3787
// match: 0x00B66BE0
float Asura_Navigation::GetPathLengthAfter(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint)
{
    float fLength = 0.0f;
    const Asura_ListElt<PathPoint> *pxElt = pxPathPoint;
    const Asura_ListElt<PathPoint> *pxNextElt = pxPathPoint != NULL ? pxPathPoint->Next() : NULL;
    while (pxElt != NULL && pxNextElt != NULL) {

        fLength += (pxNextElt->Data().m_xPosition - pxElt->Data().m_xPosition).Magnitude();

        pxElt = pxNextElt;
        pxNextElt = pxNextElt->Next();
    }

    return fLength;
}
// match: 0x00B66CE0
float Asura_Navigation::GetPathLengthAfter(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint, const Asura_Vector_3 &xPosition)
{
    const Asura_ListElt<PathPoint> *pxElt = pxPathPoint;
    const Asura_ListElt<PathPoint> *pxNextElt = pxPathPoint != NULL ? pxPathPoint->Next() : NULL;
    if (pxNextElt == NULL) {

        return 0.0f;
    }

    Asura_Vector_3 xPositionOnPath;
    bool bIsDestination;
    GetNearestPositionOnPath(pxPathPoint, xPosition, 0.0f, xPositionOnPath, bIsDestination, NULL);

    float fLength = (pxNextElt->Data().m_xPosition - xPositionOnPath).Magnitude();
    pxElt = pxNextElt;
    pxNextElt = pxNextElt->Next();
    while (pxElt != NULL && pxNextElt != NULL) {

        fLength += (pxNextElt->Data().m_xPosition - pxElt->Data().m_xPosition).Magnitude();

        pxElt = pxNextElt;
        pxNextElt = pxNextElt->Next();
    }

    return fLength;
}







// match: 0x00B66EB0
void Asura_Navigation::UpdateNearestPositionOnPath(const Asura_ListElt<Asura_Navigation::PathPoint> *&pxCurrentPathPoint, const Asura_Vector_3 &xPosition, float fLookAheadDistance, Asura_Vector_3 &xPathPosition, bool &bIsDestination, const Asura_ListElt<Asura_Navigation::PathPoint> **pxPathPoint)
{
    if (pxCurrentPathPoint == NULL) {

        xPathPosition = xPosition;
        bIsDestination = true; return;
    } else

        if (!pxCurrentPathPoint->Next()) {

            xPathPosition = pxCurrentPathPoint->Data().m_xPosition;
            bIsDestination = true;
            return;
        }





















    float fLeastDistanceSq = LargeFloat;
    const Asura_ListElt<PathPoint> *pxStartElt = pxCurrentPathPoint;
    const Asura_ListElt<PathPoint> *pxEndElt = pxStartElt->Next();
    float fSearchClosestPointExtraDistance = 0.0f;

    float fDistanceToCurrPathPointSq = (xPosition - pxStartElt->Data().m_xPosition).MagnitudeSquared();

    while (pxStartElt != NULL && pxEndElt != NULL) {

        Asura_Vector_3 xNearestPosition;
        Asura_Maths::GetNearestPointOnLineSegment<Asura_Vector_3>(pxStartElt->Data().m_xPosition, pxEndElt->Data().m_xPosition, xPosition, xNearestPosition);
        const float fDistanceSq = (xNearestPosition - xPosition).MagnitudeSquared();
        if (fDistanceSq <= fLeastDistanceSq) {

            fLeastDistanceSq = fDistanceSq;
            xPathPosition = xNearestPosition;
            pxCurrentPathPoint = pxStartElt;
            fSearchClosestPointExtraDistance = 0.0f;

        } else if (fSearchClosestPointExtraDistance < dbg_fExtraNearestPositionDistanceToLookAhead) {

            fSearchClosestPointExtraDistance += (pxEndElt->Data().m_xPosition - pxStartElt->Data().m_xPosition).Magnitude();

        } else if (fDistanceSq > fDistanceToCurrPathPointSq) {

            break;
        }

        pxStartElt = pxEndElt;
        pxEndElt = pxEndElt->Next();
    }

    pxStartElt = pxCurrentPathPoint;
    pxEndElt = pxStartElt->Next();
    while (pxStartElt != NULL && pxEndElt != NULL && fLookAheadDistance > 0.0f) {

        Asura_Vector_3 xSegmentVector = pxEndElt->Data().m_xPosition - pxStartElt->Data().m_xPosition;
        xSegmentVector.Normalise();
        const float fToSegmentEnd = (pxEndElt->Data().m_xPosition - xPathPosition).Magnitude();

        xPathPosition += xSegmentVector * Asura_Maths::Min<float>(fLookAheadDistance, fToSegmentEnd);
        fLookAheadDistance -= fToSegmentEnd;

        if (fLookAheadDistance > 0.0f) {

            pxStartElt = pxEndElt;
            pxEndElt = pxEndElt->Next();
        }
    }


    if (pxPathPoint != NULL) {

        *pxPathPoint = pxStartElt;
    }


    while (pxStartElt != NULL && pxEndElt != NULL) {

        pxStartElt = pxEndElt;
        pxEndElt = pxEndElt->Next();
    }

    ASURA_ASSERT(pxStartElt, "Asura_Navigation::UpdateNearestPositionOnPath - algorithm error");
    bIsDestination = xPathPosition.ApproximatelyEquals(pxStartElt->Data().m_xPosition, 0.000001f);
}





// match: 0x00B674E0
void Asura_Navigation::GetNearestPositionOnPath(const Asura_ListElt<Asura_Navigation::PathPoint> *pxCurrentPathPoint, const Asura_Vector_3 &xPosition, float fLookAheadDistance, Asura_Vector_3 &xPathPosition, bool &bIsDestination, const Asura_ListElt<Asura_Navigation::PathPoint> **pxPathPoint)
{
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPointCopy;
    pxPathPointCopy = pxCurrentPathPoint;
    Asura_Navigation::UpdateNearestPositionOnPath(pxPathPointCopy, xPosition, fLookAheadDistance, xPathPosition, bIsDestination, pxPathPoint);
} // pdbx: the closing brace's line entry is line 3950





// match: 0x00B675A0
void Asura_Navigation::UpdateNearestPositionOnPath(const Asura_ListElt<Asura_Navigation::PathPoint> *&pxCurrentPathPoint, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, float fLookAheadDistance, Asura_Vector_3 &xPathPosition, bool &bIsDestination, const Asura_ListElt<Asura_Navigation::PathPoint> **pxPathPoint)
{
    if (pxCurrentPathPoint == NULL) {

        xPathPosition = xPosition;
        bIsDestination = true; return;
    } else

        if (!pxCurrentPathPoint->Next()) {

            xPathPosition = pxCurrentPathPoint->Data().m_xPosition;
            bIsDestination = true;
            return;
        }

    float fLeastDistanceSq = LargeFloat;
    const Asura_ListElt<PathPoint> *pxStartElt = pxCurrentPathPoint;
    const Asura_ListElt<PathPoint> *pxEndElt = pxStartElt->Next();

    float fSearchClosestPointExtraDistance = 0.0f;

    while (pxStartElt != NULL && pxEndElt != NULL) {

        Asura_Vector_3 xNearestPosition;
        Asura_Maths::GetNearestPointOnLineSegment<Asura_Vector_3>(pxStartElt->Data().m_xPosition, pxEndElt->Data().m_xPosition, xPosition, xNearestPosition);
        const float fDistanceSq = (xNearestPosition - xPosition).MagnitudeSquared();
        if (fDistanceSq <= fLeastDistanceSq) {

            fLeastDistanceSq = fDistanceSq;
            xPathPosition = xNearestPosition;
            pxCurrentPathPoint = pxStartElt;
            fSearchClosestPointExtraDistance = 0.0f;

        } else if (fSearchClosestPointExtraDistance < dbg_fExtraNearestPositionDistanceToLookAhead) {

            fSearchClosestPointExtraDistance += (pxEndElt->Data().m_xPosition - pxStartElt->Data().m_xPosition).Magnitude();

        } else {

            break;
        }

        pxStartElt = pxEndElt;
        pxEndElt = pxEndElt->Next();
    }

    pxStartElt = pxCurrentPathPoint;
    pxEndElt = pxStartElt->Next();
    Asura_Vector_3 xForwardVector = xOrientation.GetColumn2();
    while (pxStartElt != NULL && pxEndElt != NULL && fLookAheadDistance > 0.0f) {

        Asura_Vector_3 xSegmentVector = pxEndElt->Data().m_xPosition - pxStartElt->Data().m_xPosition;
        xSegmentVector.Normalise();
        const float fToSegmentEnd = (pxEndElt->Data().m_xPosition - xPathPosition).Magnitude();

        Asura_Vector_3 xToSegmentEndVector = pxEndElt->Data().m_xPosition - xPosition;
        xToSegmentEndVector.Normalise();

        const float fScalingValue = 2.0f - xForwardVector * xToSegmentEndVector;
        float fMin = Asura_Maths::Min<float>(fLookAheadDistance, fToSegmentEnd * fScalingValue);

        xPathPosition += xSegmentVector * (fMin / fScalingValue);
        fLookAheadDistance -= fToSegmentEnd * fScalingValue;

        if (fLookAheadDistance > 0.0f) {

            pxStartElt = pxEndElt;
            pxEndElt = pxEndElt->Next();
        }
    }


    if (pxPathPoint != NULL) {

        *pxPathPoint = pxStartElt;
    }


    while (pxStartElt != NULL && pxEndElt != NULL) {

        pxStartElt = pxEndElt;
        pxEndElt = pxEndElt->Next();
    }

    ASURA_ASSERT(pxStartElt, "Asura_Navigation::UpdateNearestPositionOnPath - algorithm error");
    bIsDestination = xPathPosition.ApproximatelyEquals(pxStartElt->Data().m_xPosition, 0.000001f);
}






// match: 0x00B67B80
void Asura_Navigation::GetNearestPositionOnPath(const Asura_ListElt<Asura_Navigation::PathPoint> *pxCurrentPathPoint, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, float fLookAheadDistance, Asura_Vector_3 &xPathPosition, bool &bIsDestination, const Asura_ListElt<Asura_Navigation::PathPoint> **pxPathPoint)
{
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPointCopy;
    pxPathPointCopy = pxCurrentPathPoint;
    Asura_Navigation::UpdateNearestPositionOnPath(pxPathPointCopy, xPosition, xOrientation, fLookAheadDistance, xPathPosition, bIsDestination, pxPathPoint);
} // pdbx: the closing brace's line entry is line 4056


// match: 0x00B67C40
void Asura_Navigation::RenderPath(const Asura_LinkList<Asura_Navigation::PathPoint> &xPath, unsigned int uOverridePPColourValue)
{
    Asura_ListElt<PathPoint> *pxCurrElt = xPath.Front();
    if (pxCurrElt != NULL) {

        Asura_DebugLineRender::AddCross(pxCurrElt->Data().m_xPosition,
            uOverridePPColourValue ? uOverridePPColourValue : Asura_AI_Navigation_System::GetPathPointColour(pxCurrElt->Data()), 1.0f);

    } else {

        return;
    }

    Asura_ListElt<PathPoint> *pxNextElt = pxCurrElt->Next();
    while (pxNextElt != NULL) {

        Asura_DebugLineRender::AddArrow(pxCurrElt->Data().m_xPosition, pxNextElt->Data().m_xPosition, 0xFFFFFFFF, 0.125f, 0.0f);
        Asura_DebugLineRender::AddCross(pxNextElt->Data().m_xPosition,
            uOverridePPColourValue ? uOverridePPColourValue : Asura_AI_Navigation_System::GetPathPointColour(pxCurrElt->Data()), 1.0f);

        pxCurrElt = pxNextElt;
        pxNextElt = pxNextElt->Next();
    }
}
// match: 0x00B67E00
void Asura_Navigation::RenderPathWPs(const Asura_LinkList<Asura_Navigation::PathPoint> &xPath, unsigned int uARGB)
{
    Asura_ListElt<PathPoint> *pxCurrElt = xPath.Front();
    while (pxCurrElt != NULL) {

        const Asura_AI_NavVertex *pxWP = Asura_AI_Navigation_System::GetWaypoint(pxCurrElt->Data().m_usWPID);
        if (pxWP != NULL) {

            Asura_Matrix_3x3 xWPOrientM;
            Asura_Maths::OrientationFromNormal(xWPOrientM, -pxWP->GetNormal());
            Asura_Quat xWPOrientQ;
            xWPOrientQ.FromMatrix(xWPOrientM);
            Asura_DebugLineRender::AddCylinder(pxWP->GetPosition(), xWPOrientQ, pxWP->GetRadius(), pxWP->GetRadius(), uARGB, 8);
        }
        pxCurrElt = pxCurrElt->Next();
    }
}


// match: 0x00B68060
void *Asura_Navigation::AllocatePathPointNode()
{
    return Asura_Navigation::s_pxPathPointsMempool->Allocate();
} // pdbx: the closing brace's line entry is line 4109
// match: 0x00B680B0
bool Asura_Navigation::ValidatePath(const Asura_LinkList<Asura_Navigation::PathPoint> &xPathToTest)
{
    if (!xPathToTest.Front()) { return true; }
    if (!xPathToTest.Back()) {

        ASURA_ASSERT(false, "Path Validation Error: Path has valid first point, but last point is missing.\n");
        return false;
    }

    if (xPathToTest.Front()->Prev()) {

        ASURA_ASSERT(false, "Path Validation Error: First path point has a valid previous pointer!\n");
        return false;
    }

    if (xPathToTest.Back()->Next()) {

        ASURA_ASSERT(false, "Path Validation Error: Last path point has a valid next pointer.\n");
        return false;
    }

    Asura_ListElt<PathPoint> *pxPathPoint = xPathToTest.Front();
    Asura_ListElt<PathPoint> *pxFastTraverser = pxPathPoint->Next();
    while (pxPathPoint != NULL) {

        if (!s_pxPathPointsMempool->AllocatedThisMemory(pxPathPoint)) {

            ASURA_ASSERT(false, "Path Validation Error: Path point not allocated from mempool.\n");
            return false;
        }

        if (!pxPathPoint->Prev()) {

            if (pxPathPoint != xPathToTest.Front()) {

                ASURA_ASSERT(false, "Path Validation Error: NULL previous pointer in mid-path pathpoint.\n");
                return false;
            }

        } else {

            if (!s_pxPathPointsMempool->AllocatedThisMemory(pxPathPoint->Prev())) {

                ASURA_ASSERT(false, "Path Validation Error: Previous node not allocated from mempool.\n");
                return false;
            }

            if (pxPathPoint->Prev()->Next() != pxPathPoint) {

                ASURA_ASSERT(false, "Path Validation Error: Prev->Next doesn't point to this node.\n");
                return false;
            }
        }

        if (!pxPathPoint->Next()) {

            if (pxPathPoint != xPathToTest.Back()) {

                ASURA_ASSERT(false, "Path Validation Error: NULL next pointer in mid-path pathpoint.\n");
                return false;
            }

        } else {

            if (!s_pxPathPointsMempool->AllocatedThisMemory(pxPathPoint->Next())) {

                ASURA_ASSERT(false, "Path Validation Error: Next node not allocated from mempool.\n ");
                return false;
            }

            if (pxPathPoint->Next()->Prev() != pxPathPoint) {

                ASURA_ASSERT(false, "Path Validation Error: Next->Prev doesn't point to this node.\n");
                return false;
            }
        }

        if (pxPathPoint == pxFastTraverser) {

            ASURA_ASSERT(false, "Path Validation Error: Cycle in path.\n");
            return false;
        }

        pxPathPoint = pxPathPoint->Next();
        if (pxFastTraverser != NULL) {

            pxFastTraverser = pxFastTraverser->Next() ? pxFastTraverser->Next()->Next() : NULL;
        }
    }

    return true;
}
// match: 0x00B68800
bool Asura_Navigation::IsPointInPath(const Asura_LinkList<Asura_Navigation::PathPoint> &xPathToTest, const Asura_ListElt<Asura_Navigation::PathPoint> *pxPointToTest)
{
    if (pxPointToTest == NULL) {
        return false;
    }
    if (!Asura_Navigation::s_pxPathPointsMempool->AllocatedThisMemory(pxPointToTest)) {
        ASURA_ASSERT(false, "Path Validation Error: Point To Test is not allocated by pathpoint mempool.\n");
        return false;
    }
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint = xPathToTest.Front();
    while (pxPathPoint != NULL) {
        if (pxPathPoint == pxPointToTest) {
            return true;
        }
        pxPathPoint = pxPathPoint->Next();
    }

    return false;
}




// match: 0x00B68910
void Asura_Navigation::DeallocatePathPointNode(void *pNode)
{
    Asura_Navigation::s_pxPathPointsMempool->Deallocate(pNode);
}

// pdbx: globals the PDB places in Asura_Nav_Types.obj (their lines are not recorded):
//   0x0191BC00  const float LargeFloat;
//   0x01A2C0D8  float dbg_fExtraNearestPositionDistanceToLookAhead;
//   0x01A3D8C4  Asura_ResizingMempool *Asura_Navigation::s_pxPathPointsMempool;
//   0x01A3D8EC  Asura_Navigation::TestParams Asura_Navigation::s_xDefaultTestParams;
//   0x01A3D928  Asura_Navigation::APParams Asura_Navigation::s_xDefaultAPParams;
//   0x01A3D974  void (__cdecl *Asura_LinkList<Asura_Navigation::AStarData>::s_pMemReturnFuncPtr)(void *);
//   0x01A3D978  void *(__cdecl *Asura_LinkList<Asura_Navigation::AStarData>::s_pMemSupplyFuncPtr)();
//   0x01A3D97C  void *(__cdecl *Asura_LinkList<Asura_Navigation::PathPoint>::s_pMemSupplyFuncPtr)();
//   0x01A3D980  void (__cdecl *Asura_LinkList<Asura_Navigation::PathPoint>::s_pMemReturnFuncPtr)(void *);

// pdbx: functions the PDB places in Asura_Nav_Types.obj whose lines are in other files (or that have none):
//   0x00B5E040  Asura_AI_NavConnection::GetLength  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:168
//   0x00B5A470  Asura_AI_NavConnection::IsBlocked  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:170
//   0x00B5A4C0  Asura_AI_NavVertex::GetZone  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:259
//   0x00B5D170  Asura_AI_NavVertex::GetLinkPtr  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:267
//   0x00B66890  Asura_AI_Navigation_System::GetMaxWaypointRadius  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:550
//   0x00B5E0A0  Asura_AI_Navigation_System::GetWaypointWeightFactor  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:552
//   0x00B5CB20  Asura_AI_Navigation_System::GetConnectionGeneration  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:564
//   0x00B5F410  Asura_AI_Navigation_System::GetLOFData  c:\sourcecode\asura_root\asura\independent\ai\asura_ai_navigation.h:814
//   0x00B5A0A0  Asura_Navigation::TestParams::~TestParams  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:55
//   0x00B59F90  Asura_Navigation::TestParams::Clone  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:65
//   0x00B5A740  Asura_Navigation::APParams::~APParams  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:89
//   0x00B5A630  Asura_Navigation::APParams::Clone  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:93
//   0x00B5C3F0  Asura_Navigation::NavigationFunctor::NavigationFunctor  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:254
//   0x00B5D640  Asura_Navigation::NavigationFunctor::GetTestParams  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:273
//   0x00B5C6E0  Asura_Navigation::NavigationFunctor::GetStatus  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:283
//   0x00B5CA30  Asura_Navigation::NavigationFunctor::SetStatus  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:315
//   0x00B5C370  Asura_Navigation::SearchFunctor::SearchFunctor  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:327
//   0x00B5C4F0  Asura_Navigation::SearchFunctor::~SearchFunctor  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:328
//   0x00B5CA80  Asura_Navigation::SearchFunctor::GetInputBuffer  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:352
//   0x00B5E4B0  Asura_Navigation::AStarFunctor::SetStartWPID  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:375
//   0x00B5CAE0  Asura_Navigation::AStarFunctor::GetStartWPID  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:409
//   0x00B5DD60  Asura_Navigation::AStarFunctor::GetPathfinderFlags  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:413
//   0x00B5E340  Asura_Navigation::AStarFunctor::GetPath  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:418
//   0x00B5DB30  Asura_Navigation::FromToPathFindFunctor::GetStartPosition  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:449
//   0x00B5DB70  Asura_Navigation::FromToPathFindFunctor::GetDestinationPosition  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:450
//   0x00B61A70  Asura_Navigation::AwayFromPathFindFunctor::GetAvoidPos  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:602
//   0x00B5FE90  Asura_Navigation::AwayFromPathFindFunctor::GetStartPosition  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:624
//   0x00B61490  Asura_Navigation::AwayFromInDirPathFindFunctor::EstimateCostToGoal  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:720
//   0x00B624D0  Asura_Navigation::BreadthFirstFunctor::ShouldIgnoreLink  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:805
//   0x00B62510  Asura_Navigation::BreadthFirstFunctor::VisitNode  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:810
//   0x00B63320  Asura_Navigation::InDirectionFunctor::VisitNode  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:872
//   0x00B64830  Asura_Navigation::InDirectionFunctor::GetStartPosition  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:878
//   0x00B65920  Asura_Navigation::PathRefineFunctor::GetPath  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:942
//   0x00B667D0  Asura_Navigation::PathSmoothFunctor::GetActorRadius  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:977
//   0x00B66830  Asura_Navigation::PathSmoothFunctor::GetActorHeight  c:\sourcecode\asura_root\asura\independent\ai\asura_nav_types.h:978
//   0x00B5AF10  Asura_Collection::SetAllocator  c:\sourcecode\asura_root\asura\independent\collections\asura_collection.h:337
//   0x00B6B1A0  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::GetSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:152
//   0x00B6B1F0  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::GetCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:153
//   0x00B6B240  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::IsIndexValid  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:159
//   0x00B6A9C0  Asura_BitSet_DynamicMemoryPolicy::GetStorage  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:341
//   0x00B6A800  Asura_BitSet_DynamicMemoryPolicy::GetStorage  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:342
//   0x00B6A650  Asura_BitSet_DynamicMemoryPolicy::GetCapacityImplementation  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:343
//   0x00B6A840  Asura_BitSet_DynamicMemoryPolicy::GetUnderlyingDataSizeInBits  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:344
//   0x00B6A690  Asura_BitSet_DynamicMemoryPolicy::GetStorageSize  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:345
//   0x00B6A330  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:461
//   0x00B6A410  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::~Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:466
//   0x00B6A4C0  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:472
//   0x00B6A6D0  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::GetBit  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:604
//   0x00B6A880  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::SetBit  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:617
//   0x00B6AA00  Asura_Collection_BitSet_Base<Asura_BitSet_DynamicMemoryPolicy>::SetAllBits  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:631
//   0x00B6A390  Asura_BitSet_DynamicMemoryPolicy::Asura_BitSet_DynamicMemoryPolicy  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:715
//   0x00B6A460  Asura_BitSet_DynamicMemoryPolicy::~Asura_BitSet_DynamicMemoryPolicy  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:728
//   0x00B6A520  Asura_BitSet_DynamicMemoryPolicy::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:733
//   0x00B5BFF0  Asura_BitSet_DynamicMemoryPolicy::Reserve  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:752
//   0x00B5B240  Asura_BitSet_DynamicMemoryPolicy::Reset  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:757
//   0x00B5AFE0  Asura_BitSet_DynamicMemoryPolicy::AllocateCapacity  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:774
//   0x00B5AE90  Asura_Collection_Dynamic_BitSet::Asura_Collection_Dynamic_BitSet  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:835
//   0x00B5BD60  Asura_Collection_Dynamic_BitSet::operator=  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_bitset.h:842
//   0x00B694C0  Asura_Collection_LinkedList<unsigned int>::BeginIteration  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:164
//   0x00B6AD00  Asura_Collection_LinkedList<unsigned int>::GetBegin  c:\sourcecode\asura_root\asura\independent\collections\asura_collection_linkedlist.h:409
//   0x00B6AC20  Asura_CollectionHelper_Allocation::AllocateArray<unsigned int>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:51
//   0x00B6ABA0  Asura_CollectionHelper_Allocation::DeallocateArray<unsigned int>  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_allocation.h:52
//   0x00B6B2D0  Asura_CollectionIterator_Factory<Asura_ConstIterator_List<Asura_Collection_LinkedList<unsigned int>,unsigned int,Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> > >::Create<Asura_Collection_LinkedList<unsigned int> const >  c:\sourcecode\asura_root\asura\independent\collections\asura_collectionhelper_iteration.h:74
//   0x00B69720  Asura_ConstIterator_List<Asura_Collection_LinkedList<unsigned int>,unsigned int,Asura_CollectionNode_DoublyLinkedList_Base<unsigned int> >::GetData  c:\sourcecode\asura_root\asura\independent\collections\asura_iterator_listdata.h:64
//   0x00B69D30  Asura_ListElt<Asura_Navigation::AStarData>::Asura_ListElt<Asura_Navigation::AStarData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:47
//   0x00B69FA0  Asura_ListElt<Asura_Navigation::PathPoint>::Asura_ListElt<Asura_Navigation::PathPoint>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:47
//   0x00B69780  Asura_ListElt<Asura_Navigation::PathPoint>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:53
//   0x00B69DE0  Asura_ListElt<Asura_Navigation::AStarData>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:53
//   0x00B697C0  Asura_ListElt<Asura_Navigation::PathPoint>::Prev  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:54
//   0x00B696E0  Asura_ListElt<Asura_Navigation::AStarData>::Data  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:56
//   0x00B69800  Asura_ListElt<Asura_Navigation::PathPoint>::Data  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:56
//   0x00B69840  Asura_ListElt<Asura_Navigation::PathPoint>::Data  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:57
//   0x00B69E20  Asura_ListElt<Asura_Navigation::AStarData>::SetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:59
//   0x00B6A050  Asura_ListElt<Asura_Navigation::PathPoint>::SetData  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:59
//   0x00B69E80  Asura_ListElt<Asura_Navigation::AStarData>::~Asura_ListElt<Asura_Navigation::AStarData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:62
//   0x00B6A0B0  Asura_ListElt<Asura_Navigation::PathPoint>::~Asura_ListElt<Asura_Navigation::PathPoint>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:62
//   0x00B69EE0  Asura_ListElt<Asura_Navigation::AStarData>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:68
//   0x00B6A0F0  Asura_ListElt<Asura_Navigation::PathPoint>::SetNext  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:68
//   0x00B69F40  Asura_ListElt<Asura_Navigation::AStarData>::SetPrev  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:73
//   0x00B6A150  Asura_ListElt<Asura_Navigation::PathPoint>::SetPrev  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:73
//   0x00B6C2B0  Asura_LinkList<Asura_Navigation::AStarData>::Asura_LinkList<Asura_Navigation::AStarData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:101
//   0x00B6C310  Asura_LinkList<Asura_Navigation::AStarData>::~Asura_LinkList<Asura_Navigation::AStarData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:113
//   0x00B68C70  Asura_LinkList<Asura_Navigation::PathPoint>::GetMemoryElementSize  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:121
//   0x00B68CB0  Asura_LinkList<Asura_Navigation::PathPoint>::SetMemorySupplyFunction  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:122
//   0x00B68CF0  Asura_LinkList<Asura_Navigation::PathPoint>::SetMemoryReturnFunction  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:123
//   0x00B68970  Asura_LinkList<Asura_Navigation::AStarData>::Clear  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:126
//   0x00B68D30  Asura_LinkList<Asura_Navigation::PathPoint>::PushFront  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:141
//   0x00B68A80  Asura_LinkList<Asura_Navigation::AStarData>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:162
//   0x00B68E80  Asura_LinkList<Asura_Navigation::PathPoint>::PushBack  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:162
//   0x00B68FD0  Asura_LinkList<Asura_Navigation::PathPoint>::Front  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:181
//   0x00B69B50  Asura_LinkList<Asura_Navigation::AStarData>::Front  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:181
//   0x00B68BD0  Asura_LinkList<Asura_Navigation::AStarData>::Back  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:182
//   0x00B69010  Asura_LinkList<Asura_Navigation::PathPoint>::Back  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:182
//   0x00B68C10  Asura_LinkList<Asura_Navigation::AStarData>::PopBack  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:185
//   0x00B69050  Asura_LinkList<Asura_Navigation::PathPoint>::Remove  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:247
//   0x00B69B90  Asura_LinkList<Asura_Navigation::AStarData>::Remove  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:247
//   0x00B69190  Asura_LinkList<Asura_Navigation::PathPoint>::InsertAfter  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:299
//   0x00B69300  Asura_LinkList<Asura_Navigation::PathPoint>::InsertBefore  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:330
//   0x00B69480  Asura_LinkList<Asura_Navigation::PathPoint>::Size  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:359
//   0x00B69520  Asura_LinkList_It<Asura_Navigation::AStarData>::Asura_LinkList_It<Asura_Navigation::AStarData>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:397
//   0x00B69880  Asura_LinkList_It<Asura_Navigation::PathPoint>::Asura_LinkList_It<Asura_Navigation::PathPoint>  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:410
//   0x00B695A0  Asura_LinkList_It<Asura_Navigation::AStarData>::GetCurrent  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:426
//   0x00B69950  Asura_LinkList_It<Asura_Navigation::PathPoint>::GetCurrentNode  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:431
//   0x00B69600  Asura_LinkList_It<Asura_Navigation::AStarData>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:461
//   0x00B69990  Asura_LinkList_It<Asura_Navigation::PathPoint>::Next  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:461
//   0x00B69690  Asura_LinkList_It<Asura_Navigation::AStarData>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:482
//   0x00B69A20  Asura_LinkList_It<Asura_Navigation::PathPoint>::Done  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:482
//   0x00B69CD0  Asura_LinkList_It<Asura_Navigation::AStarData>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:488
//   0x00B6A1B0  Asura_LinkList_It<Asura_Navigation::PathPoint>::Restart  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_linklist.h:488
//   0x00B6B4F0  Asura_Any_Types::GetThisType<float>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:109
//   0x00B6B3B0  Asura_Any_Types::GetThisType<Asura_Vector_3>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:111
//   0x00B6C030  Asura_Any_Types::GetTypeDesc<float>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:128
//   0x00B6B910  Asura_Any_Types::GetTypeDesc<Asura_Vector_3>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:130
//   0x00B5EBE0  Asura_Any_Type::Asura_Any_Type  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:188
//   0x00B5EC30  Asura_Any_Type::~Asura_Any_Type  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:209
//   0x00B6B530  Asura_Any_Type::operator=<Asura_Vector_3>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:237
//   0x00B6BC60  Asura_Any_Type::operator=<float>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:237
//   0x00B6B3F0  Asura_Any_Type::GetType  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:270
//   0x00B6B340  Asura_Any_Type::TypesMatch<Asura_Vector_3>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:279
//   0x00B6B480  Asura_Any_Type::TypesMatch<float>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:279
//   0x00B6AD60  Asura_Any_Type::CopyTo<Asura_Vector_3>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:297
//   0x00B6ADE0  Asura_Any_Type::CopyTo<float>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:297
//   0x00B6BBD0  Asura_Any_Type::AnyBase::~AnyBase  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:344
//   0x00B5ECA0  Asura_Any_Type::AnyBase::Destroy  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:353
//   0x00B6B7F0  Asura_Any_Type::Any<Asura_Vector_3>::Any<Asura_Vector_3>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:377
//   0x00B6BF20  Asura_Any_Type::Any<float>::Any<float>  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:377
//   0x00B6B870  Asura_Any_Type::Any<Asura_Vector_3>::GetType  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:378
//   0x00B6BF90  Asura_Any_Type::Any<float>::GetType  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:378
//   0x00B6B8C0  Asura_Any_Type::Any<Asura_Vector_3>::GetTypeDesc  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:380
//   0x00B6BFE0  Asura_Any_Type::Any<float>::GetTypeDesc  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:380
//   0x00B6B950  Asura_Any_Type::Any<Asura_Vector_3>::GetSize  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:382
//   0x00B6C070  Asura_Any_Type::Any<float>::GetSize  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:382
//   0x00B6B990  Asura_Any_Type::Any<Asura_Vector_3>::Clone  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:383
//   0x00B6C0B0  Asura_Any_Type::Any<float>::Clone  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:383
//   0x00B6B9F0  Asura_Any_Type::Any<Asura_Vector_3>::Equals  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:385
//   0x00B6C110  Asura_Any_Type::Any<float>::Equals  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:385
//   0x00B6B670  Asura_Any_Type::Any<Asura_Vector_3>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:397
//   0x00B6BD90  Asura_Any_Type::Any<float>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_any_type.h:397
//   0x00B5B640  Asura_Maths::FloatToSortableUInt  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:310
//   0x00B67B00  Asura_Matrix_3x3::GetColumn2  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:887
//   0x00B6AFE0  Asura_Maths::ClampToRange<float>  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2003
//   0x00B6AE60  Asura_Maths::GetNearestPointOnLineSegment<Asura_Vector_3>  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2033
//   0x00B59E10  Asura_ResizingMempool::IsEmpty  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:512
//   0x00B68740  Asura_ResizingMempool::AllocatedThisMemory  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:518
//   0x00B67DD0  Asura_DebugLineRender::AddCross  c:\sourcecode\asura_root\asura\independent\debugging\asura_debuglinerender.h:427
//   0x00B68030  Asura_DebugLineRender::AddCylinder  c:\sourcecode\asura_root\asura\independent\debugging\asura_debuglinerender.h:432
//   0x00B67400  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00B6AC90  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00B67470  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00B5F3B0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x00B5DEA0  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x00B67370  Asura_Vector_3::operator+=  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:618
//   0x00B61AB0  Asura_Vector_3::operator/=  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:636
//   0x00B67F80  Asura_Vector_3::operator-  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:645
//   0x00B5EEB0  Asura_Vector_3::operator==  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:690
//   0x00B617C0  Asura_Vector_3::operator!=  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:705
//   0x00B6B0C0  Axon_MetaValue::operator=<Asura_Vector_3>  c:\sourcecode\asura_root\project\axon\behaviourtrees\axon_behaviourtree_types.h:266
//   0x00B6B130  Axon_MetaValue::operator=<float>  c:\sourcecode\asura_root\project\axon\behaviourtrees\axon_behaviourtree_types.h:266
//   0x00B5A030  Asura_Navigation::TestParams::`scalar deleting destructor'  (no line entries)
//   0x00B5A6D0  Asura_Navigation::APParams::`scalar deleting destructor'  (no line entries)
//   0x00B5B460  Asura_Collection_Dynamic_BitSet::~Asura_Collection_Dynamic_BitSet  (no line entries)
//   0x00B5C480  Asura_Navigation::SearchFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B5C550  Asura_Navigation::AStarFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B5CB60  Asura_Navigation::PathPoint::PathPoint  (no line entries)
//   0x00B5DBB0  Asura_Navigation::FromToPathFindFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B5E810  Asura_Navigation::FromToCombinedPathFindFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B5F710  Asura_Navigation::FromToWithRangePathFindFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B5FED0  Asura_Navigation::AwayFromPathFindFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B60910  Asura_Navigation::AwayFromCombinedPathFindFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B614D0  Asura_Navigation::AwayFromInDirPathFindFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B61540  Asura_Navigation::AwayFromInDirPathFindFunctor::~AwayFromInDirPathFindFunctor  (no line entries)
//   0x00B61D00  Asura_Navigation::AwayFromInRangePathFindFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B62550  Asura_Navigation::BreadthFirstFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B625C0  Asura_Navigation::BreadthFirstFunctor::~BreadthFirstFunctor  (no line entries)
//   0x00B63360  Asura_Navigation::InDirectionFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B633D0  Asura_Navigation::InDirectionFunctor::~InDirectionFunctor  (no line entries)
//   0x00B64460  Asura_Navigation::InDirectionToIdealFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B644D0  Asura_Navigation::InDirectionToIdealFunctor::~InDirectionToIdealFunctor  (no line entries)
//   0x00B64A10  Asura_Navigation::PathRefineFunctor::`scalar deleting destructor'  (no line entries)
//   0x00B69A70  Asura_ListElt<Asura_Navigation::AStarData>::`scalar deleting destructor'  (no line entries)
//   0x00B69AE0  Asura_ListElt<Asura_Navigation::PathPoint>::`scalar deleting destructor'  (no line entries)
//   0x00B6A210  Asura_Navigation::PathPoint::PathPoint  (no line entries)
//   0x00B6A2A0  Asura_Navigation::PathPoint::operator=  (no line entries)
//   0x00B6BAA0  Asura_Any_Type::Any<Asura_Vector_3>::`scalar deleting destructor'  (no line entries)
//   0x00B6BB10  Asura_Any_Type::AnyBase::AnyBase  (no line entries)
//   0x00B6BB60  Asura_Any_Type::AnyBase::`scalar deleting destructor'  (no line entries)
//   0x00B6BC10  Asura_Any_Type::Any<Asura_Vector_3>::~Any<Asura_Vector_3>  (no line entries)
//   0x00B6C1F0  Asura_Any_Type::Any<float>::`scalar deleting destructor'  (no line entries)
//   0x00B6C260  Asura_Any_Type::Any<float>::~Any<float>  (no line entries)
//   0x018FAD30  Asura_Navigation::`dynamic atexit destructor for 's_xDefaultTestParams''  (no line entries)
//   0x018FAD80  Asura_Navigation::`dynamic atexit destructor for 's_xDefaultAPParams''  (no line entries)
//   0x018FADD0  `dynamic atexit destructor for 'Asura_Navigation::AStarData::s_xAStarDataList''  (no line entries)
