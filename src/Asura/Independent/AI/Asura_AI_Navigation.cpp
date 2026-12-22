#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types_NFParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_MemPool.h"
#include "Core/Asura_OrientedVolume.h"
#include "Core/Asura_SortAndSearch.h"
#include "Core/Asura_StaticBVH.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_System.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/Locations/OrientedNode/GameSceneNode/Asura_ServerNode_GS2Node.h"
#include "Interface/Asura_CommandConsole.h"


























// data: 0x01A2C030
const char *s_aszAIConnectionFlagsStrings[5] = {
    "Blocked",
    "Fall",
    "Lane",
    "GS2",
    "Blank",
};


















// match: 0x00B3E660
unsigned int Asura_AI_NavVertex::GetID() const
{
    return this - Asura_AI_Navigation_System::GetWaypoints();
}
// match: 0x00B3E700
const Asura_Vector_3 &Asura_AI_NavVertex::GetNormal() const
{
    return s_axNormalTable[m_ucNormalIndex];
}
// match: 0x00B3E750
Asura_AI_NavVertex *Asura_AI_NavVertex::GetLinkedWaypoint(const unsigned int uLinkIndex) const
{
    return Asura_AI_Navigation_System::GetWaypoint(m_pxConnections[uLinkIndex].GetIndex());
}
// match: 0x00B3E800
void Asura_AI_NavVertex::SetNormal(const Asura_Vector_3 &xNormal)
{

    float fBestDotProduct = -1.0f;
    float fDotProduct = -1.0f;
    for (unsigned char uc = 0; uc < 255; uc++)
    {
        fDotProduct = xNormal * s_axNormalTable[uc];
        if (fDotProduct > fBestDotProduct)
        {
            fBestDotProduct = fDotProduct;
            m_ucNormalIndex = uc;
        }
    }
}
// match: 0x00B3E8D0
bool Asura_AI_NavVertex::Contains(const Asura_Vector_3 &xPosition, float *pfDistanceSq) const
{

    const Asura_Vector_3 xToPosition = xPosition - m_xPosition;
    const float fToPositionMagSq = xToPosition.MagnitudeSquared();
    if (pfDistanceSq) *pfDistanceSq = fToPositionMagSq;
    const float fRadius = GetRadius();
    if (fToPositionMagSq > fRadius * fRadius) return false;


    const Asura_Vector_3 &xNormal = GetNormal();
    Asura_Vector_3 xModifiedToPosition = xPosition - (m_xPosition - xNormal * 0.1f);
    xModifiedToPosition.Normalise();



    return xToPosition * xNormal > -0.0871557f;
}
// match: 0x00B3ECA0
Asura_AI_NavVertex &Asura_AI_NavVertex::operator=(const Asura_AI_NavVertex &xOther)
{
    m_xPosition = xOther.m_xPosition;
    m_pxConnections = xOther.m_pxConnections;
    m_usZone = xOther.m_usZone;
    m_usFlags = xOther.m_usFlags;
    m_ucNumConnections = xOther.m_ucNumConnections;
    m_ucNormalIndex = xOther.m_ucNormalIndex;
    m_usRadius = xOther.m_usRadius;

    return *this;
}
// match: 0x00B3ED60
GS2WaypointData::GS2WaypointData()
    : m_xGS2WaypointList(6, false)






{
}


























// match: 0x00B3EEA0
void GS2WaypointData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0;
    xStream >> uVersion;


    if (uVersion == uCURRENT_CHUNK_VERSION)
    {

        int iNumEntries = 0;
        xStream >> iNumEntries;

        for (int i = 0; i < iNumEntries; i++)
        {
            GS2WaypointData::WaypointAndNodes *pxWPnNode = new GS2WaypointData::WaypointAndNodes;
            xStream >> pxWPnNode->m_usWPID;
            xStream >> pxWPnNode->m_usNumNodes;
            pxWPnNode->m_puGS2NodeGuids = new unsigned int[pxWPnNode->m_usNumNodes];
            for (unsigned short usGuid = 0; usGuid < pxWPnNode->m_usNumNodes; usGuid++)
            {
                xStream >> pxWPnNode->m_puGS2NodeGuids[usGuid];
            }
            m_xGS2WaypointList.AddToList(pxWPnNode, true);
        }
    }
    else
    {
        ASURA_ASSERT(false, "ReadFromChunkStream() - unhandled chunk version.");
    }
}
// match: 0x00B3F120
void GS2WaypointData::DestroyGS2LookupData()
{
    Asura_Hashed_List_Deleter_It<GS2WaypointData::WaypointAndNodes> xListIter(&m_xGS2WaypointList);
    while (!xListIter.Done())
    {
        GS2WaypointData::WaypointAndNodes *pxToDelete = xListIter.GetCurrent();
        xListIter.DeleteCurrent();
        delete[] pxToDelete->m_puGS2NodeGuids;
        delete pxToDelete;
    }
}
// match: 0x00B3F230
// stop: static-local guard symbol index ($S1 vs $S4 from earlier headers; bytes identical)
bool GS2WaypointData::CalculateGS2LookupData() {
    DestroyGS2LookupData();


    for (Asura_Hashed_List_It<Asura_ServerNode_GS2Node> xGS2NodeIter(Asura_ServerNode_GS2Node::GetList()); !xGS2NodeIter.Done(); xGS2NodeIter.Next())
    {
        Asura_ServerNode_GS2Node *pxGS2Node = xGS2NodeIter.GetCurrent();
        if (!pxGS2Node) continue;
        pxGS2Node->SetWaypointID(ASURA_INVALID_WAYPOINT_ID);
    }


    for (unsigned short usWPID = 0; usWPID < Asura_AI_Navigation_System::GetNumberOfWaypoints(); usWPID++)
    {
        const Asura_AI_NavVertex *pxWP = Asura_AI_Navigation_System::GetWaypoint(usWPID);
        if (!(pxWP->GetFlags() & 0x20))
        {
            continue;
        }

        Asura_ServerNode_GS2Node *apxMatchingNodes[128];

        unsigned short usNumMatchingNodes = 0;
        for (Asura_Hashed_List_It<Asura_ServerNode_GS2Node> xGS2NodeIter(Asura_ServerNode_GS2Node::GetList()); !xGS2NodeIter.Done(); xGS2NodeIter.Next())
        {
            Asura_ServerNode_GS2Node *pxGS2Node = xGS2NodeIter.GetCurrent();

            if (!pxGS2Node || !pxGS2Node->GetPosition().ApproximatelyEquals(pxWP->m_xPosition))
            {
                continue;
            }


            Asura_Matrix_3x3 xNodeOrientM;
            pxGS2Node->GetOrientation(xNodeOrientM);
            Asura_Vector_3 xNodeUp = Asura_Vector_3(0.0f, -1.0f, 0.0f) * xNodeOrientM;
            static const float s_fCos15Degrees = Asura_Maths::Cosine(Asura_Maths::DegToRad(15.0f));
            if (xNodeUp * pxWP->GetNormal() < s_fCos15Degrees)
            {
                continue;
            }

            if (usNumMatchingNodes == 0xFFFF)
            {
                ASURA_ASSERTF(false, "GenerateGS2LookupData - too many matching nodes for waypoint %u", usWPID);
            }

            apxMatchingNodes[usNumMatchingNodes++] = pxGS2Node;
        }

        GS2WaypointData::WaypointAndNodes *pxWPnNodes = new GS2WaypointData::WaypointAndNodes;
        pxWPnNodes->m_usWPID = usWPID;
        pxWPnNodes->m_usNumNodes = usNumMatchingNodes;
        pxWPnNodes->m_puGS2NodeGuids = new unsigned int[usNumMatchingNodes];

        for (unsigned short usMatchingNode = 0; usMatchingNode < usNumMatchingNodes; usMatchingNode++)
        {
            pxWPnNodes->m_puGS2NodeGuids[usMatchingNode] = apxMatchingNodes[usMatchingNode]->GetGuid();
            apxMatchingNodes[usMatchingNode]->SetWaypointID(usWPID);
        }
        m_xGS2WaypointList.AddToList(pxWPnNodes, true);
    }

    return true;
}
// match: 0x00B40340
bool GS2WaypointData::GetGS2NodeGuidsFromWPIndex(const unsigned short usWPIndex, const unsigned int *&puNodeGuids, int &iNumNodesGuids)
{
    const GS2WaypointData::WaypointAndNodes *pxWPnNode = m_xGS2WaypointList.FindEntity(usWPIndex);
    if (pxWPnNode)
    {
        puNodeGuids = pxWPnNode->m_puGS2NodeGuids;
        iNumNodesGuids = pxWPnNode->m_usNumNodes;
        return true;
    }
    else
    {
        return false;
    }
}



// data: 0x01A3C942
bool Asura_AI_Navigation_System::s_bWaypointsValid = false;
// data: 0x01A3C944
Asura_AI_Navigation_System *Asura_AI_Navigation_System::s_pxThis = NULL;
// data: 0x01A3C948
unsigned short Asura_AI_Navigation_System::s_usNumWaypoints = 0;
// data: 0x01A3C94C
Asura_AI_NavVertex *Asura_AI_Navigation_System::s_pxWaypointStorage = NULL;
// data: 0x01A3C950
unsigned int Asura_AI_Navigation_System::s_uNumConnections = 0;
// data: 0x01A3C954
Asura_AI_NavConnection *Asura_AI_Navigation_System::s_pxNavConnectionStorage = NULL;
// data: 0x01A3C958
unsigned char *Asura_AI_Navigation_System::s_pucWaypointWeights = NULL;
// data: 0x01A2C044
float Asura_AI_Navigation_System::s_fWaypointWeightFactor = 5.0f;


// data: 0x01A3C990
Asura_StaticBVH Asura_AI_Navigation_System::s_xWaypointTree;
// data: 0x01A2C048
unsigned int Asura_AI_Navigation_System::s_uConnectionGeneration = 100;

// data: 0x01A3C99C
Asura_Collection_LinkedList<unsigned int> Asura_AI_Navigation_System::s_xWaypointsChangedThisFrame;
// data: 0x01A3C95C
void (__cdecl *Asura_AI_Navigation_System::s_pfnBlockCallback)(unsigned int, unsigned int, const bool) = NULL;
// data: 0x01A3C960
float Asura_AI_Navigation_System::s_fMaxWaypointRadius = 0.0f;
// data: 0x01A3C9BC
GS2WaypointData Asura_AI_Navigation_System::s_xGS2WaypointData;
// data: 0x01A3C964
Asura_AI_LOFData *Asura_AI_Navigation_System::s_pxLOFData = NULL;
// data: 0x01A3C968
Asura_ResizingMempool *Asura_AI_Navigation_System::s_pxNavigationFunctorMempool = NULL;
// data: 0x01A3C9D4







Asura_LinkList<Asura_AI_Navigation_System::AsynchSearch> Asura_AI_Navigation_System::s_xAsynchSearches; // data: 0x01A3C9E0
Asura_LinkList<Asura_AI_Navigation_System::AsynchRefine> Asura_AI_Navigation_System::s_xAsynchRefines;

// match: 0x00B403D0
void Asura_AI_Navigation_System::RenderWaypoints(const unsigned int uColour, const unsigned int uNumSegments, const unsigned int uNumSlices)
{
    GetInstance()->ThisRenderWaypoints(uColour, uNumSegments, uNumSlices);
}
// match: 0x00B40490
void Asura_AI_Navigation_System::RenderLinks(const unsigned int uColour)
{
    GetInstance()->ThisRenderLinks(uColour);
}
// match: 0x00B40510
void Asura_AI_Navigation_System::RenderBlockedLinks(const unsigned int uColour)
{
    GetInstance()->ThisRenderBlockedLinks(uColour);
}
// match: 0x00B40590
void Asura_AI_Navigation_System::ThisRenderWaypoints(const unsigned int uColour, const unsigned int uNumSegments, const unsigned int uNumSlices)
{
    for (unsigned short us = 0; us < s_usNumWaypoints; us++)
    {
        if ((s_pxWaypointStorage[us].m_xPosition - Asura_Camera::GetCameraData(0).m_xPosition).MagnitudeSquared() > Axon_System::GetRenderNavRangeSQ())
        {
            continue;
        }
        Asura_DebugLineRender::AddSphere(s_pxWaypointStorage[us].m_xPosition, s_pxWaypointStorage[us].GetRadius(), uColour, uNumSegments, uNumSlices);
    }
}
// match: 0x00B40760
void Asura_AI_Navigation_System::ThisRenderLinks(const unsigned int uColour)
{
    for (unsigned short us = 0; us < s_usNumWaypoints; us++)
    {
        const Asura_AI_NavVertex &xSourceWP = s_pxWaypointStorage[us];
        const Asura_Vector_3 &xSourcePosition = xSourceWP.GetPosition();
        const Asura_Vector_3 &xSourceNormal = xSourceWP.GetNormal();

        Asura_Vector_3 xFromCamera = xSourcePosition - Asura_Camera::GetCameraData(0).m_xPosition;
        const float fFromCamera = xFromCamera.Normalise();


        if (fFromCamera * fFromCamera > Axon_System::GetRenderNavRangeSQ())
        {
            continue;
        }

        const Asura_Matrix_3x3 &xCameraOriM = Asura_Camera::GetCameraData(0).m_xOrientation;
        const Asura_Vector_3 xCameraDir(xCameraOriM.e13, xCameraOriM.e23, xCameraOriM.e33);
        if (xFromCamera * xCameraDir < 0.0f)
        {
            continue;
        }

        for (unsigned int u = 0; u < xSourceWP.GetNumLinks(); u++)
        {
            const Asura_AI_NavVertex &xTargetWP = *xSourceWP.GetLinkedWaypoint(u);
            const Asura_Vector_3 &xTargetPosition = xTargetWP.GetPosition();
            const Asura_Vector_3 &xTargetNormal = xTargetWP.GetNormal();

            Asura_Vector_3 xLinkDirection = xTargetPosition - xSourcePosition;
            float fLinkDistance = xLinkDirection.Normalise();

            Asura_Vector_3 xSidewaysOffset = xLinkDirection ^ xSourceNormal;
            xSidewaysOffset *= 0.05f;

            const Asura_Vector_3 xSourceRenderPos = xSourcePosition + xSourceNormal * 0.1f + xSidewaysOffset;
            const Asura_Vector_3 xTargetRenderPos = xTargetPosition + xTargetNormal * 0.1f + xSidewaysOffset;

            Asura_DebugLineRender::AddLine(xSourceRenderPos, xTargetRenderPos, uColour);
            Asura_DebugLineRender::AddArrow(xSourceRenderPos, xSourceRenderPos + xLinkDirection * fLinkDistance * 0.25f, uColour, 0.025f, 0.0f);
        }
    }
}
// match: 0x00B40E10
void Asura_AI_Navigation_System::ThisRenderBlockedLinks(const unsigned int uColour)
{
    for (unsigned short us = 0; us < s_usNumWaypoints; us++)
    {
        const Asura_AI_NavVertex &xSourceWP = s_pxWaypointStorage[us];
        const Asura_Vector_3 &xSourcePosition = xSourceWP.GetPosition();
        const Asura_Vector_3 &xSourceNormal = xSourceWP.GetNormal();

        Asura_Vector_3 xFromCamera = xSourcePosition - Asura_Camera::GetCameraData(0).m_xPosition;
        const float fFromCamera = xFromCamera.Normalise();


        if (fFromCamera * fFromCamera > Axon_System::GetRenderNavRangeSQ())
        {
            continue;
        }

        const Asura_Matrix_3x3 &xCameraOriM = Asura_Camera::GetCameraData(0).m_xOrientation;
        const Asura_Vector_3 xCameraDir(xCameraOriM.e13, xCameraOriM.e23, xCameraOriM.e33);
        if (xFromCamera * xCameraDir < 0.0f)
        {
            continue;
        }

        for (unsigned int u = 0; u < xSourceWP.GetNumLinks(); u++)
        {
            if (!(xSourceWP.GetLink(u).GetFlags() & ASURA_AI_CONNECTION_FLAGS_BLOCKED))
            {
                continue;
            }

            const Asura_AI_NavVertex &xTargetWP = *xSourceWP.GetLinkedWaypoint(u);
            const Asura_Vector_3 &xTargetPosition = xTargetWP.GetPosition();
            const Asura_Vector_3 &xTargetNormal = xTargetWP.GetNormal();

            Asura_Vector_3 xLinkDirection = xTargetPosition - xSourcePosition;
            float fLinkDistance = xLinkDirection.Normalise();

            Asura_Vector_3 xSidewaysOffset = xLinkDirection ^ xSourceNormal;
            xSidewaysOffset *= 0.05f;

            const Asura_Vector_3 xSourceRenderPos = xSourcePosition + xSourceNormal * 0.1f + xSidewaysOffset;
            const Asura_Vector_3 xTargetRenderPos = xTargetPosition + xTargetNormal * 0.1f + xSidewaysOffset;

            Asura_DebugLineRender::AddLine(xSourceRenderPos, xTargetRenderPos, uColour);
            Asura_DebugLineRender::AddArrow(xSourceRenderPos, xSourceRenderPos + xLinkDirection * fLinkDistance * 0.25f, uColour, 0.025f, 0.0f);
        }
    }
}
// match: 0x00B41350
unsigned int Asura_AI_Navigation_System::GetPathPointColour(const Asura_Navigation::PathPoint &xPoint)
{
    return GetInstance()->ThisGetPathPointColour(xPoint);
}
// match: 0x00B413D0
void Asura_AI_Navigation_System::PrintAllocations()
{
    if (GetInstance())
    {
        GetInstance()->ThisPrintAllocations();
    }
}
// match: 0x00B41450
void Asura_AI_Navigation_System::ThisPrintAllocations()
{
    __Asura_OutputToDebugger("Num waypoints: %u (=%u bytes), num links: %u (=%u bytes)\n",
        s_usNumWaypoints, s_usNumWaypoints * sizeof(Asura_AI_NavVertex), s_uNumConnections, s_uNumConnections * sizeof(Asura_AI_NavConnection));


    Asura_CommandConsole::Printf("Num waypoints: %u (=%u bytes), num links: %u (=%u bytes)", s_usNumWaypoints, s_usNumWaypoints * sizeof(Asura_AI_NavVertex), s_uNumConnections, s_uNumConnections * sizeof(Asura_AI_NavConnection));

    __Asura_OutputToDebugger("Waypoint tree: %u bytes, waypoint weights: %u bytes\n",

        s_xWaypointTree.GetNumberOfNodes() * sizeof(Asura_StaticBVH_Node), s_usNumWaypoints);


    Asura_CommandConsole::Printf("Waypoint tree: %u bytes, waypoint weights: %u bytes", s_xWaypointTree.GetNumberOfNodes() * sizeof(Asura_StaticBVH_Node), s_usNumWaypoints);


    if (s_pxLOFData)
    {
        s_pxLOFData->PrintAllocations();
    }
}







// match: 0x00B415C0
Asura_AI_Navigation_System::Asura_AI_Navigation_System()
{
    s_bWaypointsValid = false;
    s_usNumWaypoints = 0;
    s_pxWaypointStorage = NULL;
    s_uNumConnections = 0;
    s_pxNavConnectionStorage = NULL;
    s_pucWaypointWeights = NULL;
    s_fWaypointWeightFactor = 5.0f;

    s_uConnectionGeneration = 100;

    s_fMaxWaypointRadius = 0.0f;

    s_pxNavigationFunctorMempool = NULL;


}
// match: 0x00B41800
void Asura_AI_Navigation_System::InitialiseThis()
{
    const unsigned int uLargestNavigationFunctorSize = DetermineLargestNavigationFunctorSize();
    s_pxNavigationFunctorMempool = new Asura_ResizingMempool(32, uLargestNavigationFunctorSize, __FILE__, __LINE__);
}
// match: 0x00B41BA0
void Asura_AI_Navigation_System::ResetThis()
{
    s_pxNavigationFunctorMempool->Reset();
}
// match: 0x00B41E70
void Asura_AI_Navigation_System::UpdateThis()
{
    if (s_xWaypointsChangedThisFrame.GetSize() > 0)
    {
        s_uConnectionGeneration++;
    }

    UpdateAsynchFunctors(s_xAsynchSearches);
    UpdateAsynchFunctors(s_xAsynchRefines);


    for (Asura_Collection_LinkedList<unsigned int>::Iterator xIt = s_xWaypointsChangedThisFrame.GetBegin(); !xIt.IsDone(); xIt.Next())
    {
        s_pxWaypointStorage[xIt.GetData()].UnsetChanged();
    }
    s_xWaypointsChangedThisFrame.Clear();
}
// match: 0x00B41FE0
void Asura_AI_Navigation_System::ShutdownThis()
{
    delete s_pxNavigationFunctorMempool;
    s_pxNavigationFunctorMempool = NULL;
    s_xGS2WaypointData.DestroyGS2LookupData();
}
// match: 0x00B42260
void Asura_AI_Navigation_System::Initialise()
{
    s_pxThis = Project_CreateSystem();
    if (s_pxThis)
    {
        s_pxThis->InitialiseThis();
    }

    Reset();

    s_pxLOFData = new Asura_AI_LOFData;

    Asura_Navigation::Initialise();
}
// match: 0x00B42350
void Asura_AI_Navigation_System::Shutdown()
{
    Asura_Navigation::Shutdown();

    if (s_pxLOFData)
    {
        s_pxLOFData->Shutdown();
        delete s_pxLOFData;
        s_pxLOFData = NULL;
    }










    Reset();

    if (s_pxThis)
    {
        s_pxThis->ShutdownThis();
    }

    delete s_pxThis;
    s_pxThis = NULL;
}
// match: 0x00B424C0
void Asura_AI_Navigation_System::Reset()
{
    Asura_Navigation::AStarData::ShutdownAStarStorage();

    if (s_pxLOFData)
    {
        s_pxLOFData->Reset();
    }

    delete[] s_pxWaypointStorage;
    delete[] s_pxNavConnectionStorage;
    s_xWaypointTree.Reset();
    delete[] s_pucWaypointWeights;

    s_bWaypointsValid = false;
    s_usNumWaypoints = 0;
    s_pxWaypointStorage = NULL;
    s_uNumConnections = 0;
    s_pxNavConnectionStorage = NULL;
    s_pucWaypointWeights = NULL;

    s_xWaypointsChangedThisFrame.Clear();
    s_uConnectionGeneration = 100;






















    if (GetInstance())
    {
        GetInstance()->ResetThis();
    }
}
// match: 0x00B42630
void Asura_AI_Navigation_System::Update()
{
    if (GetInstance())
    {
        GetInstance()->UpdateThis();
    }
}
// match: 0x00B426B0
void Asura_AI_Navigation_System::ReadUDWDataFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;



    if (uVersion == 0 || uVersion == 1) {
        unsigned int uNumUDWs;

        xStream >> uNumUDWs;
        for (unsigned int u = 0; u < uNumUDWs; u++)
        {
            Asura_AI_Navigation_System::UserDefinedWaypoint *pxUDW = CreateUserDefinedWaypoint();
            pxUDW->ReadFromChunkStream(xStream);





            DestroyUserDefinedWaypoint(pxUDW);

        }
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_AI_Navigation_System::ReadFromChunkStream - bad chunk version (%u)", uVersion);
    }
}
// match: 0x00B42880
void Asura_AI_Navigation_System::ReadWPLDataFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;



    if (uVersion == 1) {
        unsigned int uNumWLP;

        xStream >> uNumWLP;
        for (unsigned int u = 0; u < uNumWLP; u++)
        {
            Asura_AI_Navigation_System::WaypointLanePoint *pxWLP = CreateWaypointLanePoint();
            pxWLP->ReadFromChunkStream(xStream);





            DestroyWaypointLanePoint(pxWLP);

        }

        unsigned int uNumWLL;
        xStream >> uNumWLL;
        for (unsigned int u = 0; u < uNumWLL; u++)
        {
            Asura_AI_Navigation_System::WaypointLaneLink *pxWLL = CreateWaypointLaneLink();
            pxWLL->ReadFromChunkStream(xStream);





            DestroyWaypointLaneLink(pxWLL);

        }

        unsigned int uNumWLS;
        xStream >> uNumWLS;
        for (unsigned int u = 0; u < uNumWLS; u++)
        {
            Asura_AI_Navigation_System::WaypointLaneStructure *pxWLS = CreateWaypointLaneStructure();
            pxWLS->ReadFromChunkStream(xStream);





            DestroyWaypointLaneStructure(pxWLS);

        }
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_AI_Navigation_System::ReadFromChunkStream - bad chunk version (%u)", uVersion);
    }
}










































// pdbx: 0x22E4E, 16 bytes
class NearestWaypointHelper {
public:
    /* 0x0000 */ const Asura_Vector_3 &m_xTestPosition;
    /* 0x0004 */ const Asura_Navigation::TestParams &m_xTestParams;
    /* 0x0008 */ unsigned int m_uBestWPID;
    /* 0x000C */ float m_fBestFactor;

    // match: 0x00B42F10
    NearestWaypointHelper(const Asura_Vector_3 &xHelperTestPosition, const Asura_Navigation::TestParams &xHelperTestParams) : m_xTestPosition(xHelperTestPosition), m_xTestParams(xHelperTestParams), m_uBestWPID(ASURA_INVALID_WAYPOINT_ID), m_fBestFactor(LargeFloat) {
    }
    // match: 0x00B561E0
    void VisitNode(const unsigned int uNodeIndex) {
        const Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uNodeIndex);
        if (!pxWaypoint)
        {
            return;
        }

        const float fRadius = pxWaypoint->GetRadius();
        const float fFactor = (pxWaypoint->GetPosition() - m_xTestPosition).MagnitudeSquared();

        if (fFactor < m_fBestFactor * fRadius)
        {
            if (m_xTestParams.IsValidWaypoint(*pxWaypoint))
            {
                m_fBestFactor = fFactor / fRadius;
                m_uBestWPID = uNodeIndex;
            }
        }
    }
};





// match: 0x00B42BB0
unsigned int Asura_AI_Navigation_System::GetNearestWaypointID(const Asura_Vector_3 &xPosition, const Asura_Navigation::TestParams &xTestParams)
{

    Asura_Bounding_Box xBB = xTestParams.GetNearestWaypointTestBB();
    xBB.Displace(xPosition);
    NearestWaypointHelper xHelper(xPosition, xTestParams);
    SearchWaypoints(xBB, xHelper);
    if (xHelper.m_uBestWPID != ASURA_INVALID_WAYPOINT_ID)
    {
        return xHelper.m_uBestWPID;
    }


    if (xTestParams.m_bAllowLinearSearch)
    {
        unsigned short usBestWPID = ASURA_INVALID_WAYPOINT_ID;
        float fBestFactor = LargeFloat;

        for (unsigned short usWP = 0; usWP < s_usNumWaypoints; usWP++)
        {
            const Asura_AI_NavVertex &xWP = s_pxWaypointStorage[usWP];

            const float fRadius = xWP.GetRadius();
            const float fFactor = (xWP.GetPosition() - xPosition).MagnitudeSquared();









            if (fFactor < fBestFactor * fRadius)
            {
                if (xTestParams.IsValidWaypoint(xWP))
                {
                    fBestFactor = fFactor / fRadius;
                    usBestWPID = usWP;
                }
            }
        }

        return usBestWPID;
    }
    else
    {
        return ASURA_INVALID_WAYPOINT_ID;
    }
}
// match: 0x00B42F80
Asura_AI_NavVertex *Asura_AI_Navigation_System::GetNearestWaypoint(const Asura_Vector_3 &xPosition, const Asura_Navigation::TestParams &xParams)
{
    const unsigned int uNearestWaypointID = GetNearestWaypointID(xPosition, xParams);
    if (uNearestWaypointID < s_usNumWaypoints)
    {
        return &s_pxWaypointStorage[uNearestWaypointID];
    }
    else
    {
        return NULL;
    }
}
// match: 0x00B43000
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_AI_Navigation_System::UpdateNearestWaypointID(const Asura_Vector_3 &xPosition, unsigned int &uCurrentWaypointID, const Asura_Navigation::TestParams &xParams) {
    if (uCurrentWaypointID == ASURA_INVALID_WAYPOINT_ID)
    {

        uCurrentWaypointID = GetNearestWaypointID(xPosition, xParams);
    }
    else
    {



        unsigned int uBestWaypointID = ASURA_INVALID_WAYPOINT_ID;

        const Asura_AI_NavVertex *pxNavVertex = GetWaypoint(uCurrentWaypointID);
        if (pxNavVertex && xParams.IsValidWaypoint(*pxNavVertex))
        {
            float fBestFactor = (xPosition - pxNavVertex->GetPosition()).MagnitudeSquared() / pxNavVertex->GetRadius();
            uBestWaypointID = uCurrentWaypointID;

            for (unsigned char ucLinkIndex = 0; ucLinkIndex < pxNavVertex->m_ucNumConnections; ucLinkIndex++)
            {
                if (!xParams.IsValidLink(pxNavVertex->GetLink(ucLinkIndex)))
                {
                    continue;
                }

                const Asura_AI_NavConnection *pxConnection = &pxNavVertex->m_pxConnections[ucLinkIndex];
                const Asura_AI_NavVertex *pxNextNavVertex = GetWaypoint(pxConnection->m_usIndex);

                const float fRadius = pxNextNavVertex->GetRadius();
                const float fFactor = (xPosition - pxNextNavVertex->GetPosition()).MagnitudeSquared();

                if (fFactor < fBestFactor * fRadius)
                {
                    if (xParams.IsValidWaypoint(*pxNextNavVertex))
                    {
                        fBestFactor = fFactor / fRadius;
                        uBestWaypointID = pxConnection->m_usIndex;
                    }
                }
            }
        }

        if (uBestWaypointID != ASURA_INVALID_WAYPOINT_ID)
        {
            uCurrentWaypointID = uBestWaypointID;
        }
        else
        {

            uCurrentWaypointID = GetNearestWaypointID(xPosition, xParams);
        }
    }
}
// match: 0x00B43270
bool Asura_AI_Navigation_System::ResolveToValidPosition(Asura_Vector_3 &xPosition, const Asura_Navigation::TestParams &xParams)
{
    const Asura_AI_NavVertex *pxNearestWaypoint = GetNearestWaypoint(xPosition, xParams);
    if (!pxNearestWaypoint) return false;

    Asura_Vector_3 xWaypointToPosition = xPosition - pxNearestWaypoint->m_xPosition;


    const Asura_Vector_3 &xWaypointNormal = pxNearestWaypoint->GetNormal();
    const float fDotProduct = xWaypointToPosition * xWaypointNormal;
    xPosition = xPosition - xWaypointNormal * fDotProduct;


    xWaypointToPosition = xPosition - pxNearestWaypoint->m_xPosition;
    const float fWaypointToPosition = xWaypointToPosition.Normalise();
    const float fModifiedRadius = pxNearestWaypoint->GetRadius() - xParams.m_fActorRadius;
    if (fWaypointToPosition > fModifiedRadius)
    {
        xPosition = pxNearestWaypoint->m_xPosition + xWaypointToPosition * fModifiedRadius;
    }

    return true;
}

// pdbx: 0x22E57, 12 bytes
class Asura_AI_Nav_InWaypointedSpaceFunctor {
public:



    // match: 0x00B43590
    Asura_AI_Nav_InWaypointedSpaceFunctor(const Asura_Vector_3 &xTestPosition, const Asura_Navigation::TestParams &xTestParams) : m_xTestPosition(xTestPosition), m_xTestParams(xTestParams), m_bIsInWaypointedSpace(false) {
    }

    // match: 0x00B56350
    void VisitNode(const unsigned int uNodeIndex) {
        if (m_bIsInWaypointedSpace)
        {
            return;
        }

        const Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uNodeIndex);
        m_bIsInWaypointedSpace = pxWaypoint && pxWaypoint->Contains(m_xTestPosition, NULL) && m_xTestParams.IsValidWaypoint(*pxWaypoint);
    }
    // match: 0x00B435F0
    bool IsInWaypointedSpace() const { return m_bIsInWaypointedSpace; }
private:
    /* 0x0000 */ const Asura_Vector_3 &m_xTestPosition;
    /* 0x0004 */ const Asura_Navigation::TestParams &m_xTestParams;
    /* 0x0008 */ bool m_bIsInWaypointedSpace;
};

// match: 0x00B43420
bool Asura_AI_Navigation_System::PositionIsInWaypointSpace(const Asura_Vector_3 &xPosition, const Asura_Navigation::TestParams &xParams)
{
    Asura_Bounding_Box xTestBB;
    xTestBB.SetToPoint(xPosition);

    Asura_AI_Nav_InWaypointedSpaceFunctor xIWSFunctor(xPosition, xParams);

    SearchWaypoints(xTestBB, xIWSFunctor);

    return xIWSFunctor.IsInWaypointedSpace();
}
// match: 0x00B43630
bool Asura_AI_Navigation_System::PositionIsInsideWaypoint(const Asura_Vector_3 &xPosition, const unsigned int uWPID)
{
    const Asura_AI_NavVertex *pxWP = GetWaypoint(uWPID);
    return pxWP ? pxWP->Contains(xPosition, NULL) : false;
}
// match: 0x00B436C0
bool Asura_AI_Navigation_System::AtPosition(const Asura_Vector_3 &xCurrentPosition, const Asura_Vector_3 &xDesiredPosition, const Asura_Navigation::APParams &xParams)
{

    float fLargestRangeSq = Asura_Maths::Max(xParams.m_fMaxCoplanarOffset, xParams.m_fMaxPerpendicularOffset);
    fLargestRangeSq *= fLargestRangeSq;
    if ((xCurrentPosition - xDesiredPosition).MagnitudeSquared() > fLargestRangeSq)
    {
        return false;
    }
    else if (xParams.m_bSphericalTestOnly)
    {
        return true;
    }


    Asura_OrientedVolume xOrientedVolume;
    xOrientedVolume.m_xOrient.Identity();
    xOrientedVolume.m_xBox.Reset();
    xOrientedVolume.m_xBox.Set(Asura_Vector_3(-xParams.m_fMaxCoplanarOffset, -xParams.m_fMaxPerpendicularOffset, -xParams.m_fMaxCoplanarOffset));
    xOrientedVolume.m_xBox.Set(Asura_Vector_3(xParams.m_fMaxCoplanarOffset, xParams.m_fMaxPerpendicularOffset, xParams.m_fMaxCoplanarOffset));
    xOrientedVolume.m_xBox.Displace(xDesiredPosition);

    if (xParams.m_bUseNormal)
    {
        Asura_Matrix_3x3 xOrientationMatrix;
        Asura_Maths::OrientationFromNormal(xOrientationMatrix, xParams.m_xNormal);
        xOrientedVolume.m_xOrient.FromMatrix(xOrientationMatrix);
    }

    return xOrientedVolume.Contains(xCurrentPosition);
}

















































































































// match: 0x00B566C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
static bool RayIntersectsCylinder(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Vector_3 &xCylinderStart, const Asura_Vector_3 &xCylinderNormal, const float fCylinderHeight, const float fCylinderRadius, float *fMin, float *fMax)
{




    const Asura_Vector_3 xRayEnd = xRayOrigin + xRayDirection;
    const float fRadiusSq = fCylinderRadius * fCylinderRadius;
    const Asura_Vector_3 xCylinderEnd = xCylinderStart + xCylinderNormal * fCylinderHeight;
    const float fRayDotCylinderAxis = xRayDirection * xCylinderNormal;
    const Asura_Vector_3 xRayOriginToCylinderStart = xCylinderStart - xRayOrigin;
    const Asura_Vector_3 xRayEndToCylinderStart = xCylinderStart - xRayEnd;
    const float fDistanceROToCylinderStartAlongAxis = xRayOriginToCylinderStart * xCylinderNormal;
    const float fDistanceREToCylinderStartAlongAxis = xRayEndToCylinderStart * xCylinderNormal;
    Asura_Vector_3 xIntersection[2] = { Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3 };
    unsigned int uNumIntersections = 0;




    if (((fDistanceROToCylinderStartAlongAxis < 0.0f && fRayDotCylinderAxis >= 0.0f) ||
        (fDistanceROToCylinderStartAlongAxis > 0.0f && fRayDotCylinderAxis <= 0.0f)) &&
        fRayDotCylinderAxis != 0.0f)
    {

        const float fIntersectionDistance = fDistanceROToCylinderStartAlongAxis / fRayDotCylinderAxis;
        const Asura_Vector_3 xIntersectionPoint = xRayOrigin + xRayDirection * fIntersectionDistance;
        const float fDistanceOnCapSquared = (xIntersectionPoint - xCylinderStart).MagnitudeSquared();

        if (fDistanceOnCapSquared <= fRadiusSq)
        {
            ASURA_ASSERT(uNumIntersections < 2, "RayIntersectsCylinder - More than two intersections!");
            xIntersection[uNumIntersections] = xIntersectionPoint;
            uNumIntersections++;
        }
    }

    if (((fDistanceREToCylinderStartAlongAxis < 0.0f && fRayDotCylinderAxis >= 0.0f) ||
        (fDistanceREToCylinderStartAlongAxis > 0.0f && fRayDotCylinderAxis <= 0.0f)) &&
        fRayDotCylinderAxis != 0.0f)
    {

        const float fIntersectionDistance = fDistanceREToCylinderStartAlongAxis / -fRayDotCylinderAxis;
        const Asura_Vector_3 xIntersectionPoint = xRayEnd - xRayDirection * fIntersectionDistance;
        const float fDistanceOnCapSquared = (xIntersectionPoint - xCylinderStart).MagnitudeSquared();

        if (fDistanceOnCapSquared <= fRadiusSq)
        {
            ASURA_ASSERT(uNumIntersections < 2, "RayIntersectsCylinder - More than two intersections!");
            xIntersection[uNumIntersections] = xIntersectionPoint;
            uNumIntersections++;
        }
    }




    if (uNumIntersections < 2)
    {
        if (((fDistanceROToCylinderStartAlongAxis + fCylinderHeight > 0.0f && fRayDotCylinderAxis <= 0.0f) ||
            (fDistanceROToCylinderStartAlongAxis + fCylinderHeight > 0.0f && fRayDotCylinderAxis <= 0.0f)) &&
            fRayDotCylinderAxis != 0.0f)
        {

            const float fIntersectionDistance = (fDistanceROToCylinderStartAlongAxis + fCylinderHeight) / fRayDotCylinderAxis;
            const Asura_Vector_3 xIntersectionPoint = xRayOrigin + xRayDirection * fIntersectionDistance;
            const float fDistanceOnCapSquared = (xIntersectionPoint - xCylinderEnd).MagnitudeSquared();

            if (fDistanceOnCapSquared <= fRadiusSq)
            {
                ASURA_ASSERT(uNumIntersections < 2, "RayIntersectsCylinder - More than two intersections!");
                xIntersection[uNumIntersections] = xIntersectionPoint;
                uNumIntersections++;
            }
        }
    }

    if (uNumIntersections < 2)
    {
        if (((fDistanceREToCylinderStartAlongAxis + fCylinderHeight < 0.0f && fRayDotCylinderAxis >= 0.0f) ||
            (fDistanceREToCylinderStartAlongAxis + fCylinderHeight > 0.0f && fRayDotCylinderAxis <= 0.0f)) &&
            fRayDotCylinderAxis != 0.0f)
        {

            const float fIntersectionDistance = (fDistanceREToCylinderStartAlongAxis + fCylinderHeight) / -fRayDotCylinderAxis;
            const Asura_Vector_3 xIntersectionPoint = xRayEnd - xRayDirection * fIntersectionDistance;
            const float fDistanceOnCapSquared = (xIntersectionPoint - xCylinderEnd).MagnitudeSquared();

            if (fDistanceOnCapSquared <= fRadiusSq)
            {
                ASURA_ASSERT(uNumIntersections < 2, "RayIntersectsCylinder - More than two intersections!");
                xIntersection[uNumIntersections] = xIntersectionPoint;
                uNumIntersections++;
            }
        }
    }


    if (uNumIntersections < 2)
    {

        Asura_Vector_3 xPerpendicularDirection = xRayDirection ^ xCylinderNormal;
        const float fPerpendicularLength = xPerpendicularDirection.Normalise();
        const float fShortestDistanceToAxis = xRayOriginToCylinderStart * xPerpendicularDirection;
        const float fShortestDistanceToAxisSquared = fShortestDistanceToAxis * fShortestDistanceToAxis;

        if (fShortestDistanceToAxisSquared <= fRadiusSq)
        {

            const Asura_Vector_3 xD1 = xRayOriginToCylinderStart ^ xCylinderNormal;
            const float fDistanceToClosestPoint = xD1 * xPerpendicularDirection / fPerpendicularLength;

            const Asura_Vector_3 xD2 = xPerpendicularDirection ^ xCylinderNormal;
            const float fS = Asura_Maths::Abs(Asura_Maths::Sqrt(fRadiusSq - fShortestDistanceToAxisSquared) / (xRayDirection * xD2));
            const float fFirstIntersectionDistance = fDistanceToClosestPoint - fS;
            const Asura_Vector_3 xFirstIntersectionPoint = xRayOrigin + xRayDirection * fFirstIntersectionDistance;

            if (fFirstIntersectionDistance >= 0.0f)
            {
                ASURA_ASSERT(uNumIntersections < 2, "RayIntersectsCylinder - More than two intersections!");
                xIntersection[uNumIntersections] = xFirstIntersectionPoint;
                uNumIntersections++;
            }


            if (uNumIntersections < 2)
            {
                const float fSecondIntersectionDistance = fDistanceToClosestPoint + fS;

                if (fSecondIntersectionDistance > fFirstIntersectionDistance)
                {
                    const Asura_Vector_3 xSecondIntersectionPoint = xRayOrigin + xRayDirection * fSecondIntersectionDistance;

                    if (fSecondIntersectionDistance >= 0.0f)
                    {
                        ASURA_ASSERT(uNumIntersections < 2, "RayIntersectsCylinder - More than two intersections!");
                        xIntersection[uNumIntersections] = xSecondIntersectionPoint;
                        uNumIntersections++;
                    }
                }
                else
                {
                    ASURA_ASSERT(uNumIntersections < 2, "RayIntersectsCylinder - More than two intersections!");
                    xIntersection[uNumIntersections] = xFirstIntersectionPoint;
                    uNumIntersections++;
                }
            }
        }
    }


    if (uNumIntersections == 1)
    {
        float fDistanceRayOriginToIntersection = (xIntersection[0] - xRayOrigin).Magnitude();
        float fLineDistance = xRayDirection.Magnitude();

        *fMin = 0.0f;
        *fMax = fDistanceRayOriginToIntersection / fLineDistance;

        return true;
    }

    else if (uNumIntersections == 2)
    {
        float fDistanceToFirstIntersection = (xIntersection[0] - xRayOrigin).Magnitude();
        float fDistanceToSecondIntersection = (xIntersection[1] - xRayOrigin).Magnitude();
        float fLineDistance = xRayDirection.Magnitude();


        if (fDistanceToFirstIntersection > fDistanceToSecondIntersection)
        {
            *fMin = fDistanceToSecondIntersection / fLineDistance;
            *fMax = fDistanceToFirstIntersection / fLineDistance;
        }
        else
        {
            *fMin = fDistanceToFirstIntersection / fLineDistance;
            *fMax = fDistanceToSecondIntersection / fLineDistance;
        }
        return true;
    }


    *fMin = 0.0f;
    *fMax = 0.0f;
    return false;
}


// pdbx: 0x22E61, 1040 bytes
class LineSegmentHelper {
public:

    struct ParametricHit {
        /* 0x0000 */ float m_fMin;
        /* 0x0004 */ float m_fMax;
    };



    // match: 0x00B44280
    LineSegmentHelper(const Asura_Vector_3 &xLineStart, const Asura_Vector_3 &xLineDirection, const Asura_Navigation::TestParams &xHelperTestParams) : m_xLineStart(xLineStart), m_xLineDirection(xLineDirection), m_xTestParams(xHelperTestParams), m_uNumParametricHits(0) {
    }

    // match: 0x00B564A0
    void VisitNode(const unsigned int uNodeIndex) {
        const Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uNodeIndex);


        if (!m_xTestParams.IsValidWaypoint(*pxWaypoint))
        {
            return;
        }

        if (m_uNumParametricHits < MAX_HITS_ALLOWED)
        {
            const Asura_Vector_3 &xCylinderNormal = pxWaypoint->GetNormal();
            const Asura_Vector_3 xCylinderPosition = pxWaypoint->m_xPosition - xCylinderNormal;
            const float fCylinderRadius = pxWaypoint->GetRadius();
            const float fCylinderHeight = fCylinderRadius + 1.0f;



            if (RayIntersectsCylinder(m_xLineStart, m_xLineDirection, xCylinderPosition, xCylinderNormal, fCylinderHeight, fCylinderRadius,
                &m_axParametricHits[m_uNumParametricHits].m_fMin,
                &m_axParametricHits[m_uNumParametricHits].m_fMax)) {

                m_uNumParametricHits++;
            }
        }
        else
        {
            ASURA_ASSERT(false, "LineSegmentHelper::VisitNode - run out of hit space");
        }

    }
    // match: 0x00B442F0

    bool MergedHitsCoverLine() {
        if (m_uNumParametricHits == 0)
        {
            return false;
        }



        Asura_SortAndSearch::Quicksort(m_axParametricHits, m_uNumParametricHits, CompareHitFMin);

        unsigned int u = 0;


        while (m_axParametricHits[u].m_fMax < 0.0f)
        {
            if (++u == m_uNumParametricHits)
            {
                return false;
            }
        }

        if (m_axParametricHits[u].m_fMin > 0.0f)
        {
            return false;
        }



        float fLargestMax = m_axParametricHits[u].m_fMax;
        while (fLargestMax < 1.0f)
        {

            if (++u == m_uNumParametricHits)
            {
                return false;
            }


            if (m_axParametricHits[u].m_fMin > fLargestMax)
            {
                return false;
            }

            fLargestMax = Asura_Maths::Max(fLargestMax, m_axParametricHits[u].m_fMax);
        }

        return true;
    }
private:
    // match: 0x00B444B0

    static int CompareHitFMin(const void *pData1, const void *pData2) {
        const ParametricHit *pxHit1 = static_cast<const ParametricHit *>(pData1);
        const ParametricHit *pxHit2 = static_cast<const ParametricHit *>(pData2);
        if (pxHit1->m_fMin < pxHit2->m_fMin)
        {
            return -1;
        }
        else if (pxHit1->m_fMin > pxHit2->m_fMin)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    /* 0x0000 */ const Asura_Vector_3 &m_xLineStart;
    /* 0x0004 */ const Asura_Vector_3 &m_xLineDirection;
    /* 0x0008 */ const Asura_Navigation::TestParams &m_xTestParams;
    enum {
        MAX_HITS_ALLOWED = 128,
    };
    /* 0x000C */ LineSegmentHelper::ParametricHit m_axParametricHits[MAX_HITS_ALLOWED];
    /* 0x040C */ unsigned int m_uNumParametricHits;
};





// match: 0x00B44090
bool Asura_AI_Navigation_System::LineSegmentIsInWaypointSpace(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xFinish, const Asura_Navigation::TestParams &xParams)
{



    Asura_Vector_3 xLineDirection = xFinish - xStart;


    Asura_Vector_3 xLineDirectionNormalised(xLineDirection);
    float fLineLength = xLineDirectionNormalised.Normalise() + s_fMaxWaypointRadius * 2.2f;
    const Asura_Vector_3 xModifiedStart = xStart - xLineDirectionNormalised * s_fMaxWaypointRadius * 1.1f;

    LineSegmentHelper xHelper(xStart, xLineDirection, xParams);
    SearchWaypoints(xModifiedStart, xLineDirectionNormalised, &fLineLength, xHelper);
    return xHelper.MergedHitsCoverLine();
}
// match: 0x00B44530
Asura_Navigation::NavigationFunctor::Status Asura_AI_Navigation_System::AsynchSearchWaypoints(Asura_Navigation::SearchFunctor &xSearchFunctor)
{




    AsynchSearch xAsynchSearch(xSearchFunctor);
    if (!s_xAsynchSearches.Find(xAsynchSearch))
    {
        Asura_Navigation::NavigationFunctor::Status eStatus = xAsynchSearch.GetFunctor().BeginIterativeSearch();
        if (eStatus != Asura_Navigation::NavigationFunctor::STATUS_WORKING)
        {
            return eStatus;
        }

        const float fInitialTimeInFrame = Asura_Timers::GetTimeInFrame();



        eStatus = xAsynchSearch.GetFunctor().IterateSearch(20);
        if (eStatus != Asura_Navigation::NavigationFunctor::STATUS_WORKING)
        {
            return eStatus;
        }


        xAsynchSearch.m_uNumIterations = 20;
        xAsynchSearch.m_fTotalExecutionTime = Asura_Timers::GetTimeInFrame() - fInitialTimeInFrame;

        xAsynchSearch.m_uNumAttempts = 1;

        s_xAsynchSearches.PushBack(xAsynchSearch);
        return eStatus;
    }
    else
    {
        ASURA_ASSERT(false, "Asura_AI_Navigation_System::AsynchSearchWaypoints - search already registered");
        return Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
    }
}
// match: 0x00B447E0
void Asura_AI_Navigation_System::AsynchStopSearchingWaypoints(Asura_Navigation::SearchFunctor &xSearchFunctor)
{
    AsynchSearch xAsynchSearch(xSearchFunctor);
    Asura_ListElt<Asura_AI_Navigation_System::AsynchSearch> *pxElt = s_xAsynchSearches.Find(xAsynchSearch);
    if (pxElt)
    {
        s_xAsynchSearches.Remove(pxElt);
    }
    else
    {
        ASURA_ASSERT(false, "Asura_AI_Navigation_System::AsynchStopSearchingWaypoints - search not registered");
    }
}
// match: 0x00B44900
Asura_Navigation::NavigationFunctor::Status Asura_AI_Navigation_System::AsynchRefineRoute(Asura_Navigation::PathRefineFunctor &xRefineFunctor)
{
    static unsigned int dbg_uNumInitialIterations = 20;




    AsynchRefine xAsynchRefine(xRefineFunctor);
    if (!s_xAsynchRefines.Find(xAsynchRefine))
    {
        Asura_Navigation::NavigationFunctor::Status eStatus = xAsynchRefine.GetFunctor().BeginIterativeRefine();
        if (eStatus != Asura_Navigation::NavigationFunctor::STATUS_WORKING)
        {
            return eStatus;
        }

        const float fInitialTimeInFrame = Asura_Timers::GetTimeInFrame();



        eStatus = xAsynchRefine.GetFunctor().IterateRefine(dbg_uNumInitialIterations);
        if (eStatus != Asura_Navigation::NavigationFunctor::STATUS_WORKING)
        {
            return eStatus;
        }


        xAsynchRefine.m_uNumIterations = dbg_uNumInitialIterations;
        xAsynchRefine.m_fTotalExecutionTime = Asura_Timers::GetTimeInFrame() - fInitialTimeInFrame;

        s_xAsynchRefines.PushBack(xAsynchRefine);
        return eStatus;
    }
    else
    {
        ASURA_ASSERT(false, "Asura_AI_Navigation_System::AsynchRefineRoute - refine already registered");
        return Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
    }
}
// match: 0x00B44BA0
void Asura_AI_Navigation_System::AsynchStopRefiningRoute(Asura_Navigation::PathRefineFunctor &xRefineFunctor)
{
    AsynchRefine xAsynchRefine(xRefineFunctor);
    Asura_ListElt<Asura_AI_Navigation_System::AsynchRefine> *pxElt = s_xAsynchRefines.Find(xAsynchRefine);
    if (pxElt)
    {
        s_xAsynchRefines.Remove(pxElt);
    }
    else
    {
        ASURA_ASSERT(false, "Asura_AI_Navigation_System::AsynchStopRefiningRoute - refine not registered");
    }
}
// match: 0x00B44CC0
void Asura_AI_Navigation_System::AddWaypointWeight(const unsigned int uWaypointIndex, const unsigned char ucWaypointWeight)
{
    const int iTotal = s_pucWaypointWeights[uWaypointIndex] + ucWaypointWeight;
    ASURA_ASSERT(iTotal <= 255, "Asura_AI_Navigation_System::AddWaypointWeight - value overflow");
    s_pucWaypointWeights[uWaypointIndex] = static_cast<unsigned char>(Asura_Maths::Min(iTotal, 255));
}
// match: 0x00B44DE0
void Asura_AI_Navigation_System::RemoveWaypointWeight(const unsigned int uWaypointIndex, const unsigned char ucWaypointWeight)
{
    const int iTotal = s_pucWaypointWeights[uWaypointIndex] - ucWaypointWeight;
    ASURA_ASSERT(iTotal >= 0, "Asura_AI_Navigation_System::RemoveWaypointWeight - value underflow");
    s_pucWaypointWeights[uWaypointIndex] = static_cast<unsigned char>(Asura_Maths::Max(iTotal, 0));
}
// match: 0x00B44F00
unsigned char Asura_AI_Navigation_System::GetWaypointWeight(const unsigned int uWaypointIndex)
{
    return s_pucWaypointWeights[uWaypointIndex];
}
// match: 0x00B44F40
void Asura_AI_Navigation_System::MarkConnectionAsBlocked(const Asura_AI_NavConnection_Index &xConnectionIndex, const bool bBlock)
{
    if (xConnectionIndex.m_usWaypointIndex >= s_usNumWaypoints)
    {






        ASURA_ASSERT(false, "Waypoint index out of range - this is probably because the entity file is out of sync with the nav file");

        return;
    }

    Asura_AI_NavVertex &xWaypoint = s_pxWaypointStorage[xConnectionIndex.m_usWaypointIndex];

    if (xConnectionIndex.m_usConnectionIndex >= xWaypoint.m_ucNumConnections)
    {






        ASURA_ASSERT(false, "Connection index out of range - this is probably because the entity file is out of sync with the nav file");

        return;
    }

    bool bDataChanged = false;

    Asura_AI_NavConnection &xConnection = xWaypoint.m_pxConnections[xConnectionIndex.m_usConnectionIndex];
    if (bBlock)
    {

        bDataChanged = xConnection.m_usBlockCount == 0;
        xConnection.m_usBlockCount++;
        xConnection.m_usFlags |= ASURA_AI_CONNECTION_FLAGS_BLOCKED;
    }
    else
    {

        ASURA_ASSERT(xConnection.m_usBlockCount > 0, "Block count has been reduced to less than 0!");
        xConnection.m_usBlockCount--;
        if (xConnection.m_usBlockCount == 0)
        {
            bDataChanged = true;
            xConnection.m_usFlags &= ~ASURA_AI_CONNECTION_FLAGS_BLOCKED;
        }
    }

    if (s_pfnBlockCallback)
    {
        s_pfnBlockCallback(xConnectionIndex.m_usWaypointIndex, xConnectionIndex.m_usConnectionIndex, bBlock);
    }

    if (bDataChanged && !xWaypoint.IsChanged())
    {
        s_xWaypointsChangedThisFrame.PushBack(xConnectionIndex.m_usWaypointIndex);
        xWaypoint.SetChanged();
    }
}
// match: 0x00B452C0
unsigned int Asura_AI_Navigation_System::GetConnectionOffset(const Asura_AI_NavConnection *pxConnection)
{
    ASURA_ASSERT(pxConnection >= s_pxNavConnectionStorage && pxConnection < s_pxNavConnectionStorage + s_uNumConnections, "GetConnectionIndex connection not in storage");
    if (pxConnection >= s_pxNavConnectionStorage && pxConnection < s_pxNavConnectionStorage + s_uNumConnections)
    {
        return pxConnection - s_pxNavConnectionStorage;
    }

    return 0xFFFFFFFF;
}
// match: 0x00B453C0
void Asura_AI_Navigation_System::SetBlockCallback(void (__cdecl *pfnCallback)(unsigned int, unsigned int, const bool))
{
    s_pfnBlockCallback = pfnCallback;
}
// match: 0x00B45400
const Asura_AI_NavConnection *Asura_AI_Navigation_System::GetWaypointLink(const unsigned int uStartWaypointIndex, const unsigned int uEndWaypointIndex)
{
    const Asura_AI_NavVertex *pxStartWP = GetWaypoint(uStartWaypointIndex);
    if (pxStartWP)
    {
        return pxStartWP->GetLinkTo(uEndWaypointIndex);
    }

    return NULL;
}
// match: 0x00B45510
Asura_Navigation::NavigationFunctor *Asura_AI_Navigation_System::CreateNavigationFunctor(const int iType)
{
    void *pMemory = AllocateNavigationFunctorMemory();
    if (pMemory)
    {
        Asura_Navigation::NavigationFunctor *pxNavFunctor = CreateNavigationFunctorHere(iType, pMemory);
        if (pxNavFunctor)
        {
            return pxNavFunctor;
        }
        else
        {
            DeallocateNavigationFunctorMemory(pMemory);
        }
    }

    return NULL;
}
// match: 0x00B455C0
void Asura_AI_Navigation_System::DestroyNavigationFunctor(Asura_Navigation::NavigationFunctor *pxNavigationFunctor)
{
    if (pxNavigationFunctor)
    {
        pxNavigationFunctor->~NavigationFunctor();
        DeallocateNavigationFunctorMemory(pxNavigationFunctor);
    }
}













































// match: 0x00B45640
Asura_Navigation::NavigationFunctorParams *Asura_AI_Navigation_System::CreateNavigationFunctorParams(const int iType)
{

    switch (iType)
    {
        case 10:
            return new Asura_Navigation::FromToCombinedNFParams;

        case 11:
            return new Asura_Navigation::FromToWithRangeNFParams;

        case 50:
            return new Asura_Navigation::AwayFromNFParams(50);

        case 51:
            return new Asura_Navigation::AwayFromCombinedNFParams;

        case 52:
            return new Asura_Navigation::AwayFromInDirNFParams;

        case 53:
            return new Asura_Navigation::AwayFromInRangeNFParams;

        case 100:
            return new Asura_Navigation::BreadthFirstNFParams(100);

        case 101:
            return new Asura_Navigation::BreadthFirstInDirNFParams(101);

        case 102:
            return new Asura_Navigation::BreadthFirstInDirToIdealNFParams;

        default:
            return NULL;
    }
}
// match: 0x00B45B10
void Asura_AI_Navigation_System::DestroyNavigationFunctorParams(Asura_Navigation::NavigationFunctorParams *pxNavigationFunctorParams)
{
    delete pxNavigationFunctorParams;
}



// pdbx: 0x22E6C, 1 bytes
struct Asura_AI_Nav_BVHCreator {



    // match: 0x00B4FA20
    unsigned int GetNumberOfItems() const { return Asura_AI_Navigation_System::s_usNumWaypoints; }

    // match: 0x00B4FA60
    void GetAABB(const unsigned int uItemIndex, Asura_Bounding_Box &xAABB) {
        const Asura_AI_NavVertex &xWP = Asura_AI_Navigation_System::s_pxWaypointStorage[uItemIndex];



        xAABB.Zero();
        xAABB.Grow(xWP.GetRadius());

        Asura_Matrix_3x3 xOrientation;
        Asura_Maths::OrientationFromNormal(xOrientation, xWP.GetNormal());
        xAABB.FromOBB(xAABB, xOrientation, false);
        xAABB.Displace(xWP.m_xPosition);
    }

    // match: 0x00B4FD70
    void ReorderItems(unsigned int *puNewOrder) {


        unsigned int *puInverseNewOrder = new unsigned int[Asura_AI_Navigation_System::s_usNumWaypoints];
        if (!puInverseNewOrder) {

            ASURA_ASSERT(false, "Asura_AI_Nav_BVHCreator::ReorderItems - could not create new translation array");
            return;
        }


        for (unsigned int u = 0; u < Asura_AI_Navigation_System::s_usNumWaypoints; u++)
        {
            for (unsigned int v = 0; v < Asura_AI_Navigation_System::s_usNumWaypoints; v++)
            {
                if (puNewOrder[v] == u)
                {
                    puInverseNewOrder[u] = v;
                    break;
                }
            }
        }

        Asura_AI_Navigation_System::s_pxThis->TranslateWaypointData(puInverseNewOrder);

        delete[] puInverseNewOrder;
    }
};
// match: 0x00B45BC0
void Asura_AI_Navigation_System::CreateWaypointTree()
{
    s_xWaypointTree.Reset();

    if (s_usNumWaypoints == 0)
    {
        return;
    }

    Asura_AI_Nav_BVHCreator xCreationHelper;
    Asura_StaticBVH_Creator xCreator(s_xWaypointTree, xCreationHelper, true);
}
// match: 0x00B45CF0
void Asura_AI_Navigation_System::TranslateWaypointData(const unsigned int auTranslationArray[])
{
    Asura_AI_NavVertex *pxNewWPs = new Asura_AI_NavVertex[s_usNumWaypoints];
    if (!pxNewWPs)
    {
        ASURA_ASSERT(false, "Asura_AI_Navigation_System::TranslateWaypointData - could not create new waypoint array");
        return;
    }
    Asura_AI_NavConnection *pxNewLinks = new Asura_AI_NavConnection[s_uNumConnections];
    if (!pxNewLinks)
    {
        ASURA_ASSERT(false, "Asura_AI_Navigation_System::TranslateWaypointData - could not create new link array");
        delete[] pxNewWPs;
        return;
    }


    for (unsigned int u = 0; u < s_usNumWaypoints; u++)
    {
        pxNewWPs[auTranslationArray[u]] = s_pxWaypointStorage[u];
    }


    Asura_AI_NavConnection *pxWritePtr = pxNewLinks;
    for (unsigned int u = 0; u < s_usNumWaypoints; u++)
    {
        Asura_AI_NavConnection *pxFirstConnection = pxWritePtr;
        for (unsigned int c = 0; c < pxNewWPs[u].GetNumLinks(); c++)
        {
            *pxWritePtr++ = pxNewWPs[u].m_pxConnections[c];
        }
        pxNewWPs[u].m_pxConnections = pxFirstConnection;
    }


    for (unsigned int u = 0; u < s_uNumConnections; u++)
    {
        pxNewLinks[u].m_usIndex = static_cast<unsigned short>(auTranslationArray[pxNewLinks[u].m_usIndex]);
    }


    delete[] s_pxWaypointStorage;
    s_pxWaypointStorage = pxNewWPs;

    delete[] s_pxNavConnectionStorage;
    s_pxNavConnectionStorage = pxNewLinks;
}
// match: 0x00B46230
unsigned int Asura_AI_Navigation_System::DetermineLargestNavigationFunctorSize()
{
    unsigned int uLargestNavigationFunctorSize = 0;
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::FromToPathFindFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::FromToPathFindFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::FromToCombinedPathFindFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::FromToCombinedPathFindFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::FromToWithRangePathFindFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::FromToWithRangePathFindFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::AwayFromPathFindFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::AwayFromPathFindFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::AwayFromCombinedPathFindFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::AwayFromCombinedPathFindFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::AwayFromInDirPathFindFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::AwayFromInDirPathFindFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::AwayFromInRangePathFindFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::AwayFromInRangePathFindFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::BreadthFirstFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::BreadthFirstFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::InDirectionFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::InDirectionFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::InDirectionToIdealFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::InDirectionToIdealFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::PathSmoothFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::PathSmoothFunctor);
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::PathStripAndSmoothFunctor)) uLargestNavigationFunctorSize = sizeof(Asura_Navigation::PathStripAndSmoothFunctor);
    return uLargestNavigationFunctorSize;
}
#include "Core/Asura_MemoryManagement_DebugOff.h"
// match: 0x00B46340
Asura_Navigation::NavigationFunctor *Asura_AI_Navigation_System::CreateNavigationFunctorHere(const int iType, void *pMemory)
{
    switch (iType)
    {
        case 10:
        {
            return new (pMemory) Asura_Navigation::FromToPathFindFunctor;
        }

        case 11:
        {
            return new (pMemory) Asura_Navigation::FromToCombinedPathFindFunctor;
        }

        case 12:
        {
            return new (pMemory) Asura_Navigation::FromToWithRangePathFindFunctor;
        }

        case 50:
        {
            return new (pMemory) Asura_Navigation::AwayFromPathFindFunctor;
        }

        case 51:
        {
            return new (pMemory) Asura_Navigation::AwayFromCombinedPathFindFunctor;
        }

        case 52:
        {
            return new (pMemory) Asura_Navigation::AwayFromInDirPathFindFunctor;
        }

        case 53:
        {
            return new (pMemory) Asura_Navigation::AwayFromInRangePathFindFunctor;
        }

        case 100:
        {
            return new (pMemory) Asura_Navigation::BreadthFirstFunctor;
        }

        case 101:
        {
            return new (pMemory) Asura_Navigation::InDirectionFunctor;
        }

        case 102:
        {
            return new (pMemory) Asura_Navigation::InDirectionToIdealFunctor;
        }

        case 510:
        {
            return new (pMemory) Asura_Navigation::PathSmoothFunctor;
        }

        case 511:
        {
            return new (pMemory) Asura_Navigation::PathStripAndSmoothFunctor;
        }

        default:
        {
            ASURA_ASSERTF(false, "Unknown search functor type %d\n", iType);
            return NULL;
        }
    }
}
#include "Core/Asura_MemoryManagement_DebugOn.h"
// match: 0x00B46F30
Asura_Navigation::NavigationFunctor::Status Asura_AI_Navigation_System::RestartFunctorIfNecessary(Asura_AI_Navigation_System::AsynchSearch &xSearch)
{
    if (xSearch.GetFunctor().IsSearchInvalidated(s_xWaypointsChangedThisFrame))
    {
        xSearch.m_uNumAttempts++;
        if (xSearch.m_uNumAttempts > 5)
        {
            __Asura_OutputToDebugger("Asura_AI_Navigation_System::RestartFunctorIfNecessary - functor has been restarted many times\n");
        }

        Asura_Navigation::NavigationFunctor::Status eStatus = xSearch.GetFunctor().StopSearch();
        if (eStatus != Asura_Navigation::NavigationFunctor::STATUS_OK) {

            return eStatus;
        }
        return xSearch.GetFunctor().BeginIterativeSearch();
    }

    return Asura_Navigation::NavigationFunctor::STATUS_WORKING;
}
// match: 0x00B47070
Asura_Navigation::NavigationFunctor::Status Asura_AI_Navigation_System::RestartFunctorIfNecessary(Asura_AI_Navigation_System::AsynchRefine &)
{
    return Asura_Navigation::NavigationFunctor::STATUS_WORKING;
}

// match: 0x00B470B0
Asura_Navigation::NavigationFunctor::Status Asura_AI_Navigation_System::IterateFunctor(Asura_Navigation::SearchFunctor &xSearchFunctor, unsigned int uNumIterations)
{
    return xSearchFunctor.IterateSearch(uNumIterations);
}

// match: 0x00B47110
Asura_Navigation::NavigationFunctor::Status Asura_AI_Navigation_System::IterateFunctor(Asura_Navigation::PathRefineFunctor &xRefineFunctor, unsigned int uNumIterations)
{
    return xRefineFunctor.IterateRefine(uNumIterations);
}

// match: 0x00B4DE50
template <typename T> void Asura_AI_Navigation_System::UpdateAsynchFunctors(Asura_LinkList<T> &xFunctorList)
{
    static float dbg_fPerFrameTime = 1.0f / 1200.0f;































    float fTotalTimeLeft = dbg_fPerFrameTime;
    unsigned int uNumFunctors = xFunctorList.Size();
    float fPerFunctorTime = fTotalTimeLeft;
    if (uNumFunctors > 1)
    {
        fPerFunctorTime /= uNumFunctors;
    }

    const bool bWaypointsChangedThisFrame = s_xWaypointsChangedThisFrame.GetSize() > 0;

    unsigned int uNumFunctorsUpdated = 0;
    Asura_LinkList_It<T> xFunctorRegisterIter(xFunctorList);
    while (!xFunctorRegisterIter.Done() && fTotalTimeLeft > 0.0f)
    {
        T *pxFunctorRegister = xFunctorRegisterIter.GetCurrent();

        const float fInitialTimeInFrame = Asura_Timers::GetTimeInFrame();

        bool bShouldUnregisterFunctor = false;

        if (bWaypointsChangedThisFrame)
        {
            if (RestartFunctorIfNecessary(*pxFunctorRegister) != Asura_Navigation::NavigationFunctor::STATUS_WORKING)
            {

                bShouldUnregisterFunctor = true;
            }
        }

        if (!bShouldUnregisterFunctor)
        {
            const float fPostCheckTimeInFrame = Asura_Timers::GetTimeInFrame();
            const float fCheckDuration = fPostCheckTimeInFrame - fInitialTimeInFrame;
            const float fRemainingFunctorTime = fPerFunctorTime - fCheckDuration;


            const unsigned int uNumIterations = Asura_Maths::FloatToInt_Chop(fRemainingFunctorTime / pxFunctorRegister->GetIterationTimeAv());


            if (IterateFunctor(pxFunctorRegister->GetFunctor(), uNumIterations) == Asura_Navigation::NavigationFunctor::STATUS_WORKING)
            {

                const float fIterationDuration = Asura_Timers::GetTimeInFrame() - fPostCheckTimeInFrame;


                pxFunctorRegister->m_uNumIterations += uNumIterations;
                pxFunctorRegister->m_fTotalExecutionTime += fIterationDuration;

                xFunctorRegisterIter.Next();
            }
            else
            {

                bShouldUnregisterFunctor = true;
            }
        }

        if (bShouldUnregisterFunctor)
        {
            Asura_ListElt<T> *pxElt = xFunctorRegisterIter.GetCurrentNode();
            xFunctorRegisterIter.Next();
            xFunctorList.Remove(pxElt);
        }


        const float fUpdateTime = Asura_Timers::GetTimeInFrame() - fInitialTimeInFrame;
        fTotalTimeLeft -= fUpdateTime;
        const unsigned int uNumFunctorsLeft = uNumFunctors - ++uNumFunctorsUpdated;

        fPerFunctorTime = fTotalTimeLeft;
        if (uNumFunctorsLeft > 1) {

            fPerFunctorTime /= uNumFunctorsLeft;
        }
    }
}
// match: 0x00B47170
void *Asura_AI_Navigation_System::AllocateNavigationFunctorMemory()
{
    return s_pxNavigationFunctorMempool->Allocate();
}
// match: 0x00B47A80
void Asura_AI_Navigation_System::DeallocateNavigationFunctorMemory(void *pMemory)
{
    s_pxNavigationFunctorMempool->Deallocate(pMemory);
}




// data: 0x01A3C980
unsigned int Asura_AI_Navigation_System::UserDefinedWaypoint::s_uCurrentID = 0;


// match: 0x00B47DA0
Asura_AI_Navigation_System::UserDefinedWaypoint::UserDefinedWaypoint()
    : m_xPosition(Asura_Maths::ZeroVector3)
    , m_xOrientQ(Asura_Maths::IdentityQuat)
    , m_uFlags(0)
    , m_uID(0)
{
}
// match: 0x00B47F10
void Asura_AI_Navigation_System::UserDefinedWaypoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;



    if (uVersion == uCURRENT_CHUNK_VERSION)
    {
        xStream >> m_uID;
        UpdateCurrentID(m_uID);
        xStream >> m_xPosition;
        xStream >> m_xOrientQ;
        xStream >> m_uFlags;
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_AI_Navigation_System::UserDefinedWaypoint::ReadFromChunkStream - bad chunk version (%u)", uVersion);
    }
}
// match: 0x00B48100
void Asura_AI_Navigation_System::UserDefinedWaypoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;



    xStream << m_uID;
    xStream << m_xPosition;
    xStream << m_xOrientQ;
    xStream << m_uFlags;
}
// match: 0x00B481A0
Asura_AI_Navigation_System::UserDefinedWaypoint *Asura_AI_Navigation_System::CreateUserDefinedWaypoint()
{
    return new Asura_AI_Navigation_System::UserDefinedWaypoint;
}
// match: 0x00B48250
void Asura_AI_Navigation_System::DestroyUserDefinedWaypoint(Asura_AI_Navigation_System::UserDefinedWaypoint *pxUDW)
{
    delete pxUDW;
}


// data: 0x01A2C050
unsigned int Asura_AI_Navigation_System::WaypointLanePoint::s_uMaxID = 1;


// match: 0x00B48300
Asura_AI_Navigation_System::WaypointLanePoint *Asura_AI_Navigation_System::CreateWaypointLanePoint()
{
    return new Asura_AI_Navigation_System::WaypointLanePoint;
}
// match: 0x00B483B0
void Asura_AI_Navigation_System::DestroyWaypointLanePoint(Asura_AI_Navigation_System::WaypointLanePoint *pxWLP)
{
    delete pxWLP;
}
// match: 0x00B48460
Asura_AI_Navigation_System::WaypointLanePoint::WaypointLanePoint()
    : m_uID(0)
    , m_uStructureID(0)
    , m_xPosition(Asura_Maths::ZeroVector3)
    , m_xNormal(0.0f, -1.0f, 0.0f)
    , m_bVisited(false)
{
}
// match: 0x00B485D0
void Asura_AI_Navigation_System::WaypointLanePoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;



    if (uVersion == uCURRENT_CHUNK_VERSION)
    {
        xStream >> m_uID;
        xStream >> m_uStructureID;
        xStream >> m_xPosition;
        xStream >> m_xNormal;
        AdjustID();
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_AI_Navigation_System::WaypointLanePoint::ReadFromChunkStream - bad chunk version (%u)", uVersion);
    }
}
// match: 0x00B487C0
void Asura_AI_Navigation_System::WaypointLanePoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_uID;
    xStream << m_uStructureID;
    xStream << m_xPosition;
    xStream << m_xNormal;
}















// data: 0x01A2C054
unsigned int Asura_AI_Navigation_System::WaypointLaneLink::s_uMaxID = 1;


// match: 0x00B48860
Asura_AI_Navigation_System::WaypointLaneLink *Asura_AI_Navigation_System::CreateWaypointLaneLink()
{
    return new Asura_AI_Navigation_System::WaypointLaneLink;
}
// match: 0x00B48910
void Asura_AI_Navigation_System::DestroyWaypointLaneLink(Asura_AI_Navigation_System::WaypointLaneLink *pxWLL)
{
    delete pxWLL;
}
// match: 0x00B489C0
Asura_AI_Navigation_System::WaypointLaneLink::WaypointLaneLink()
    : m_uID(0)
    , m_uStructureID(0)
    , m_uPointID1(0)
    , m_uPointID2(0)
    , m_bVisited(false)
{
}
// match: 0x00B48B30
void Asura_AI_Navigation_System::WaypointLaneLink::SetPointID(unsigned int uPointID1, unsigned int uPointID2)
{
    ASURA_ASSERT(m_uPointID1 == 0 && m_uPointID2 == 0, "Setting Point ID twice is illegal");
    m_uPointID1 = uPointID1;
    m_uPointID2 = uPointID2;














}

// match: 0x00B48C00
void Asura_AI_Navigation_System::WaypointLaneLink::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;



    if (uVersion == uCURRENT_CHUNK_VERSION)
    {
        xStream >> m_uID;
        xStream >> m_uStructureID;
        xStream >> m_uPointID1;
        xStream >> m_uPointID2;
        AdjustID();
        m_xSpline.ReadFromChunkStream(xStream);
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_AI_Navigation_System::WaypointLaneLink::ReadFromChunkStream - bad chunk version (%u)", uVersion);
    }
}
// match: 0x00B48E20
void Asura_AI_Navigation_System::WaypointLaneLink::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_uID;
    xStream << m_uStructureID;
    xStream << m_uPointID1;
    xStream << m_uPointID2;
    m_xSpline.WriteToChunkStream(xStream);
}
















// data: 0x01A2C058
unsigned int Asura_AI_Navigation_System::WaypointLaneStructure::s_uMaxID = 1;


// match: 0x00B48EF0
Asura_AI_Navigation_System::WaypointLaneStructure *Asura_AI_Navigation_System::CreateWaypointLaneStructure()
{
    return new Asura_AI_Navigation_System::WaypointLaneStructure;
}
// match: 0x00B48FA0
void Asura_AI_Navigation_System::DestroyWaypointLaneStructure(Asura_AI_Navigation_System::WaypointLaneStructure *pxWLS)
{
    delete pxWLS;
}

// match: 0x00B49050
Asura_AI_Navigation_System::WaypointLaneStructure::WaypointLaneStructure()
    : m_uID(0)
    , m_bUseUserDefinedWaypointMaxRadius(false)
    , m_bUseUserDefinedWaypointMinRadius(false)
    , m_fWaypointsMaxRadius(2.0f)
    , m_fWaypointsMinRadius(0.5f)
    , m_bMarkWaypointsAndLinksAsLane(true)
    , m_bVisited(false)
{
}
// match: 0x00B491A0
void Asura_AI_Navigation_System::WaypointLaneStructure::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;



    if (uVersion == uCURRENT_CHUNK_VERSION)
    {
        xStream >> m_uID;
        xStream >> m_bUseUserDefinedWaypointMaxRadius;
        xStream >> m_fWaypointsMaxRadius;
        xStream >> m_bUseUserDefinedWaypointMinRadius;
        xStream >> m_fWaypointsMinRadius;
        xStream >> m_bMarkWaypointsAndLinksAsLane;
        AdjustID();
    }
    else if (uVersion == 0)
    {
        xStream >> m_uID;
        xStream >> m_bUseUserDefinedWaypointMaxRadius;
        xStream >> m_fWaypointsMaxRadius;
        xStream >> m_bMarkWaypointsAndLinksAsLane;
        AdjustID();
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_AI_Navigation_System::WaypointLaneStructure::ReadFromChunkStream - bad chunk version (%u)", uVersion);
    }
}
// match: 0x00B49420
void Asura_AI_Navigation_System::WaypointLaneStructure::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_uID;
    xStream << m_bUseUserDefinedWaypointMaxRadius;
    xStream << m_fWaypointsMaxRadius;
    xStream << m_bUseUserDefinedWaypointMinRadius;
    xStream << m_fWaypointsMinRadius;
    xStream << m_bMarkWaypointsAndLinksAsLane;
}




































































































































































































































































































































































































































































































































































































































































































































































































// data: 0x01A3C9F0
const Asura_Vector_3 s_axNormalTable[255] = {
    Asura_Vector_3(0.0f, 0.0f, 1.0f),
    Asura_Vector_3(0.21960449f, 0.0f, 0.9755249f),
    Asura_Vector_3(0.06781006f, 0.2088623f, 0.9755249f),
    Asura_Vector_3(0.4284668f, 0.0f, 0.9035034f),
    Asura_Vector_3(0.28979492f, 0.21051025f, 0.93359375f),
    Asura_Vector_3(0.13238525f, 0.40753174f, 0.9035034f),
    Asura_Vector_3(0.6164551f, 0.0f, 0.7873535f),
    Asura_Vector_3(0.5020752f, 0.21234131f, 0.8383179f),
    Asura_Vector_3(0.3571167f, 0.41186523f, 0.8383179f),
    Asura_Vector_3(0.19049072f, 0.5863037f, 0.7873535f),
    Asura_Vector_3(0.774353f, 0.0f, 0.6326904f),
    Asura_Vector_3(0.690979f, 0.21264648f, 0.69085693f),
    Asura_Vector_3(0.56915283f, 0.41351318f, 0.7105713f),
    Asura_Vector_3(0.41577148f, 0.59143066f, 0.69085693f),
    Asura_Vector_3(0.23925781f, 0.7364502f, 0.6326904f),
    Asura_Vector_3(0.8944092f, 0.0f, 0.4472046f),
    Asura_Vector_3(0.8422241f, 0.2088623f, 0.49694824f),
    Asura_Vector_3(0.74890137f, 0.40753174f, 0.52246094f),
    Asura_Vector_3(0.61901855f, 0.5863037f, 0.52246094f),
    Asura_Vector_3(0.4588623f, 0.7364502f, 0.49694824f),
    Asura_Vector_3(0.2763672f, 0.850647f, 0.4472046f),
    Asura_Vector_3(-0.17767334f, 0.12908936f, 0.9755249f),
    Asura_Vector_3(-0.11065674f, 0.34069824f, 0.93359375f),
    Asura_Vector_3(-0.3466797f, 0.25183105f, 0.9035034f),
    Asura_Vector_3(-0.046813965f, 0.54315186f, 0.8383179f),
    Asura_Vector_3(-0.28131104f, 0.46691895f, 0.8383179f),
    Asura_Vector_3(-0.49871826f, 0.36236572f, 0.7873535f),
    Asura_Vector_3(0.011230469f, 0.72283936f, 0.69085693f),
    Asura_Vector_3(-0.21740723f, 0.6691284f, 0.7105713f),
    Asura_Vector_3(-0.43395996f, 0.57818604f, 0.69085693f),
    Asura_Vector_3(-0.62646484f, 0.45513916f, 0.6326904f),
    Asura_Vector_3(0.061584473f, 0.86553955f, 0.49694824f),
    Asura_Vector_3(-0.15612793f, 0.8381958f, 0.52246094f),
    Asura_Vector_3(-0.366333f, 0.76989746f, 0.52246094f),
    Asura_Vector_3(-0.55859375f, 0.66400146f, 0.49694824f),
    Asura_Vector_3(-0.7235718f, 0.5256958f, 0.4472046f),
    Asura_Vector_3(-0.17767334f, -0.12908936f, 0.9755249f),
    Asura_Vector_3(-0.35821533f, 0.0f, 0.93359375f),
    Asura_Vector_3(-0.3466797f, -0.25183105f, 0.9035034f),
    Asura_Vector_3(-0.53100586f, 0.12322998f, 0.8383179f),
    Asura_Vector_3(-0.53100586f, -0.12322998f, 0.8383179f),
    Asura_Vector_3(-0.49871826f, -0.36236572f, 0.7873535f),
    Asura_Vector_3(-0.684021f, 0.23406982f, 0.69085693f),
    Asura_Vector_3(-0.70355225f, 0.0f, 0.7105713f),
    Asura_Vector_3(-0.684021f, -0.23406982f, 0.69085693f),
    Asura_Vector_3(-0.62646484f, -0.45513916f, 0.6326904f),
    Asura_Vector_3(-0.8041382f, 0.3260498f, 0.49694824f),
    Asura_Vector_3(-0.84539795f, 0.11047363f, 0.52246094f),
    Asura_Vector_3(-0.84539795f, -0.11047363f, 0.52246094f),
    Asura_Vector_3(-0.8041382f, -0.3260498f, 0.49694824f),
    Asura_Vector_3(-0.7235718f, -0.5256958f, 0.4472046f),
    Asura_Vector_3(0.06781006f, -0.2088623f, 0.9755249f),
    Asura_Vector_3(-0.11065674f, -0.34069824f, 0.93359375f),
    Asura_Vector_3(0.13238525f, -0.40753174f, 0.9035034f),
    Asura_Vector_3(-0.28131104f, -0.46691895f, 0.8383179f),
    Asura_Vector_3(-0.046813965f, -0.54315186f, 0.8383179f),
    Asura_Vector_3(0.19049072f, -0.5863037f, 0.7873535f),
    Asura_Vector_3(-0.43395996f, -0.57818604f, 0.69085693f),
    Asura_Vector_3(-0.21740723f, -0.6691284f, 0.7105713f),
    Asura_Vector_3(0.011230469f, -0.72283936f, 0.69085693f),
    Asura_Vector_3(0.23925781f, -0.7364502f, 0.6326904f),
    Asura_Vector_3(-0.55859375f, -0.66400146f, 0.49694824f),
    Asura_Vector_3(-0.366333f, -0.76989746f, 0.52246094f),
    Asura_Vector_3(-0.15612793f, -0.8381958f, 0.52246094f),
    Asura_Vector_3(0.061584473f, -0.86553955f, 0.49694824f),
    Asura_Vector_3(0.2763672f, -0.850647f, 0.4472046f),
    Asura_Vector_3(0.28979492f, -0.21051025f, 0.93359375f),
    Asura_Vector_3(0.3571167f, -0.41186523f, 0.8383179f),
    Asura_Vector_3(0.5020752f, -0.21234131f, 0.8383179f),
    Asura_Vector_3(0.41577148f, -0.59143066f, 0.69085693f),
    Asura_Vector_3(0.56915283f, -0.41351318f, 0.7105713f),
    Asura_Vector_3(0.690979f, -0.21264648f, 0.69085693f),
    Asura_Vector_3(0.4588623f, -0.7364502f, 0.49694824f),
    Asura_Vector_3(0.61901855f, -0.5863037f, 0.52246094f),
    Asura_Vector_3(0.74890137f, -0.40753174f, 0.52246094f),
    Asura_Vector_3(0.8422241f, -0.2088623f, 0.49694824f),
    Asura_Vector_3(0.95202637f, -0.12908936f, 0.27734375f),
    Asura_Vector_3(0.95202637f, 0.12908936f, 0.27734375f),
    Asura_Vector_3(0.96313477f, -0.25183105f, 0.093933105f),
    Asura_Vector_3(0.99523926f, 0.0f, 0.09710693f),
    Asura_Vector_3(0.96313477f, 0.25183105f, 0.093933105f),
    Asura_Vector_3(0.9272461f, -0.36236572f, -0.093933105f),
    Asura_Vector_3(0.9873047f, -0.12322998f, -0.10003662f),
    Asura_Vector_3(0.9873047f, 0.12322998f, -0.10003662f),
    Asura_Vector_3(0.9272461f, 0.36236572f, -0.093933105f),
    Asura_Vector_3(0.84606934f, -0.45513916f, -0.27734375f),
    Asura_Vector_3(0.9238281f, -0.23406982f, -0.30285645f),
    Asura_Vector_3(0.9501953f, 0.0f, -0.3114624f),
    Asura_Vector_3(0.9238281f, 0.23406982f, -0.30285645f),
    Asura_Vector_3(0.84606934f, 0.45513916f, -0.27734375f),
    Asura_Vector_3(0.7235718f, -0.5256958f, -0.4472046f),
    Asura_Vector_3(0.8041382f, -0.3260498f, -0.49694824f),
    Asura_Vector_3(0.84539795f, -0.11047363f, -0.52246094f),
    Asura_Vector_3(0.84539795f, 0.11047363f, -0.52246094f),
    Asura_Vector_3(0.8041382f, 0.3260498f, -0.49694824f),
    Asura_Vector_3(0.7235718f, 0.5256958f, -0.4472046f),
    Asura_Vector_3(0.41693115f, 0.86553955f, 0.27734375f),
    Asura_Vector_3(0.17138672f, 0.9453125f, 0.27734375f),
    Asura_Vector_3(0.5371704f, 0.8381958f, 0.093933105f),
    Asura_Vector_3(0.30755615f, 0.9465332f, 0.09710693f),
    Asura_Vector_3(0.058044434f, 0.99383545f, 0.093933105f),
    Asura_Vector_3(0.63116455f, 0.76989746f, -0.093933105f),
    Asura_Vector_3(0.42230225f, 0.9008789f, -0.10003662f),
    Asura_Vector_3(0.18780518f, 0.9770508f, -0.10003662f),
    Asura_Vector_3(-0.058044434f, 0.99383545f, -0.093933105f),
    Asura_Vector_3(0.69433594f, 0.66400146f, -0.27734375f),
    Asura_Vector_3(0.50805664f, 0.8062744f, -0.30285645f),
    Asura_Vector_3(0.29364014f, 0.9036865f, -0.3114624f),
    Asura_Vector_3(0.062805176f, 0.95092773f, -0.30285645f),
    Asura_Vector_3(-0.17138672f, 0.9453125f, -0.27734375f),
    Asura_Vector_3(0.55859375f, 0.66400146f, -0.49694824f),
    Asura_Vector_3(0.366333f, 0.76989746f, -0.52246094f),
    Asura_Vector_3(0.15612793f, 0.8381958f, -0.52246094f),
    Asura_Vector_3(-0.061584473f, 0.86553955f, -0.49694824f),
    Asura_Vector_3(-0.2763672f, 0.850647f, -0.4472046f),
    Asura_Vector_3(-0.69433594f, 0.66400146f, 0.27734375f),
    Asura_Vector_3(-0.84606934f, 0.45513916f, 0.27734375f),
    Asura_Vector_3(-0.63116455f, 0.76989746f, 0.093933105f),
    Asura_Vector_3(-0.8051758f, 0.58496094f, 0.09710693f),
    Asura_Vector_3(-0.9272461f, 0.36236572f, 0.093933105f),
    Asura_Vector_3(-0.5371704f, 0.8381958f, -0.093933105f),
    Asura_Vector_3(-0.7262573f, 0.6800537f, -0.10003662f),
    Asura_Vector_3(-0.8712158f, 0.4805298f, -0.10003662f),
    Asura_Vector_3(-0.96313477f, 0.25183105f, -0.093933105f),
    Asura_Vector_3(-0.41693115f, 0.86553955f, -0.27734375f),
    Asura_Vector_3(-0.60980225f, 0.73236084f, -0.30285645f),
    Asura_Vector_3(-0.7687378f, 0.5585327f, -0.3114624f),
    Asura_Vector_3(-0.88494873f, 0.3536377f, -0.30285645f),
    Asura_Vector_3(-0.95202637f, 0.12908936f, -0.27734375f),
    Asura_Vector_3(-0.4588623f, 0.7364502f, -0.49694824f),
    Asura_Vector_3(-0.61901855f, 0.5863037f, -0.52246094f),
    Asura_Vector_3(-0.74890137f, 0.40753174f, -0.52246094f),
    Asura_Vector_3(-0.8422241f, 0.2088623f, -0.49694824f),
    Asura_Vector_3(-0.8944092f, 0.0f, -0.4472046f),
    Asura_Vector_3(-0.84606934f, -0.45513916f, 0.27734375f),
    Asura_Vector_3(-0.69433594f, -0.66400146f, 0.27734375f),
    Asura_Vector_3(-0.9272461f, -0.36236572f, 0.093933105f),
    Asura_Vector_3(-0.8051758f, -0.58496094f, 0.09710693f),
    Asura_Vector_3(-0.63116455f, -0.76989746f, 0.093933105f),
    Asura_Vector_3(-0.96313477f, -0.25183105f, -0.093933105f),
    Asura_Vector_3(-0.8712158f, -0.4805298f, -0.10003662f),
    Asura_Vector_3(-0.7262573f, -0.6800537f, -0.10003662f),
    Asura_Vector_3(-0.5371704f, -0.8381958f, -0.093933105f),
    Asura_Vector_3(-0.95202637f, -0.12908936f, -0.27734375f),
    Asura_Vector_3(-0.88494873f, -0.3536377f, -0.30285645f),
    Asura_Vector_3(-0.7687378f, -0.5585327f, -0.3114624f),
    Asura_Vector_3(-0.60980225f, -0.73236084f, -0.30285645f),
    Asura_Vector_3(-0.41693115f, -0.86553955f, -0.27734375f),
    Asura_Vector_3(-0.8422241f, -0.2088623f, -0.49694824f),
    Asura_Vector_3(-0.74890137f, -0.40753174f, -0.52246094f),
    Asura_Vector_3(-0.61901855f, -0.5863037f, -0.52246094f),
    Asura_Vector_3(-0.4588623f, -0.7364502f, -0.49694824f),
    Asura_Vector_3(-0.2763672f, -0.850647f, -0.4472046f),
    Asura_Vector_3(0.17138672f, -0.9453125f, 0.27734375f),
    Asura_Vector_3(0.41693115f, -0.86553955f, 0.27734375f),
    Asura_Vector_3(0.058044434f, -0.99383545f, 0.093933105f),
    Asura_Vector_3(0.30755615f, -0.9465332f, 0.09710693f),
    Asura_Vector_3(0.5371704f, -0.8381958f, 0.093933105f),
    Asura_Vector_3(-0.058044434f, -0.99383545f, -0.093933105f),
    Asura_Vector_3(0.18780518f, -0.9770508f, -0.10003662f),
    Asura_Vector_3(0.42230225f, -0.9008789f, -0.10003662f),
    Asura_Vector_3(0.63116455f, -0.76989746f, -0.093933105f),
    Asura_Vector_3(-0.17138672f, -0.9453125f, -0.27734375f),
    Asura_Vector_3(0.062805176f, -0.95092773f, -0.30285645f),
    Asura_Vector_3(0.29364014f, -0.9036865f, -0.3114624f),
    Asura_Vector_3(0.50805664f, -0.8062744f, -0.30285645f),
    Asura_Vector_3(0.69433594f, -0.66400146f, -0.27734375f),
    Asura_Vector_3(-0.061584473f, -0.86553955f, -0.49694824f),
    Asura_Vector_3(0.15612793f, -0.8381958f, -0.52246094f),
    Asura_Vector_3(0.366333f, -0.76989746f, -0.52246094f),
    Asura_Vector_3(0.55859375f, -0.66400146f, -0.49694824f),
    Asura_Vector_3(0.8051758f, 0.58496094f, -0.09710693f),
    Asura_Vector_3(0.7262573f, 0.6800537f, 0.10003662f),
    Asura_Vector_3(0.8712158f, 0.4805298f, 0.10003662f),
    Asura_Vector_3(0.60980225f, 0.73236084f, 0.30285645f),
    Asura_Vector_3(0.7687378f, 0.5585327f, 0.3114624f),
    Asura_Vector_3(0.88494873f, 0.3536377f, 0.30285645f),
    Asura_Vector_3(-0.30755615f, 0.9465332f, -0.09710693f),
    Asura_Vector_3(-0.42230225f, 0.9008789f, 0.10003662f),
    Asura_Vector_3(-0.18780518f, 0.9770508f, 0.10003662f),
    Asura_Vector_3(-0.50805664f, 0.8062744f, 0.30285645f),
    Asura_Vector_3(-0.29364014f, 0.9036865f, 0.3114624f),
    Asura_Vector_3(-0.062805176f, 0.95092773f, 0.30285645f),
    Asura_Vector_3(-0.99523926f, 0.0f, -0.09710693f),
    Asura_Vector_3(-0.9873047f, -0.12322998f, 0.10003662f),
    Asura_Vector_3(-0.9873047f, 0.12322998f, 0.10003662f),
    Asura_Vector_3(-0.9238281f, -0.23406982f, 0.30285645f),
    Asura_Vector_3(-0.9501953f, 0.0f, 0.3114624f),
    Asura_Vector_3(-0.9238281f, 0.23406982f, 0.30285645f),
    Asura_Vector_3(-0.30755615f, -0.9465332f, -0.09710693f),
    Asura_Vector_3(-0.18780518f, -0.9770508f, 0.10003662f),
    Asura_Vector_3(-0.42230225f, -0.9008789f, 0.10003662f),
    Asura_Vector_3(-0.062805176f, -0.95092773f, 0.30285645f),
    Asura_Vector_3(-0.29364014f, -0.9036865f, 0.3114624f),
    Asura_Vector_3(-0.50805664f, -0.8062744f, 0.30285645f),
    Asura_Vector_3(0.8051758f, -0.58496094f, -0.09710693f),
    Asura_Vector_3(0.8712158f, -0.4805298f, 0.10003662f),
    Asura_Vector_3(0.7262573f, -0.6800537f, 0.10003662f),
    Asura_Vector_3(0.88494873f, -0.3536377f, 0.30285645f),
    Asura_Vector_3(0.7687378f, -0.5585327f, 0.3114624f),
    Asura_Vector_3(0.60980225f, -0.73236084f, 0.30285645f),
    Asura_Vector_3(0.0f, 0.0f, -1.0f),
    Asura_Vector_3(-0.06781006f, 0.2088623f, -0.9755249f),
    Asura_Vector_3(0.17767334f, 0.12908936f, -0.9755249f),
    Asura_Vector_3(-0.13238525f, 0.40753174f, -0.9035034f),
    Asura_Vector_3(0.11065674f, 0.34069824f, -0.93359375f),
    Asura_Vector_3(0.3466797f, 0.25183105f, -0.9035034f),
    Asura_Vector_3(-0.19049072f, 0.5863037f, -0.7873535f),
    Asura_Vector_3(0.046813965f, 0.54315186f, -0.8383179f),
    Asura_Vector_3(0.28131104f, 0.46691895f, -0.8383179f),
    Asura_Vector_3(0.49871826f, 0.36236572f, -0.7873535f),
    Asura_Vector_3(-0.23925781f, 0.7364502f, -0.6326904f),
    Asura_Vector_3(-0.011230469f, 0.72283936f, -0.69085693f),
    Asura_Vector_3(0.21740723f, 0.6691284f, -0.7105713f),
    Asura_Vector_3(0.43395996f, 0.57818604f, -0.69085693f),
    Asura_Vector_3(0.62646484f, 0.45513916f, -0.6326904f),
    Asura_Vector_3(-0.21960449f, 0.0f, -0.9755249f),
    Asura_Vector_3(-0.4284668f, 0.0f, -0.9035034f),
    Asura_Vector_3(-0.28979492f, 0.21051025f, -0.93359375f),
    Asura_Vector_3(-0.6164551f, 0.0f, -0.7873535f),
    Asura_Vector_3(-0.5020752f, 0.21234131f, -0.8383179f),
    Asura_Vector_3(-0.3571167f, 0.41186523f, -0.8383179f),
    Asura_Vector_3(-0.774353f, 0.0f, -0.6326904f),
    Asura_Vector_3(-0.690979f, 0.21264648f, -0.69085693f),
    Asura_Vector_3(-0.56915283f, 0.41351318f, -0.7105713f),
    Asura_Vector_3(-0.41577148f, 0.59143066f, -0.69085693f),
    Asura_Vector_3(-0.06781006f, -0.2088623f, -0.9755249f),
    Asura_Vector_3(-0.13238525f, -0.40753174f, -0.9035034f),
    Asura_Vector_3(-0.28979492f, -0.21051025f, -0.93359375f),
    Asura_Vector_3(-0.19049072f, -0.5863037f, -0.7873535f),
    Asura_Vector_3(-0.3571167f, -0.41186523f, -0.8383179f),
    Asura_Vector_3(-0.5020752f, -0.21234131f, -0.8383179f),
    Asura_Vector_3(-0.23925781f, -0.7364502f, -0.6326904f),
    Asura_Vector_3(-0.41577148f, -0.59143066f, -0.69085693f),
    Asura_Vector_3(-0.56915283f, -0.41351318f, -0.7105713f),
    Asura_Vector_3(-0.690979f, -0.21264648f, -0.69085693f),
    Asura_Vector_3(0.17767334f, -0.12908936f, -0.9755249f),
    Asura_Vector_3(0.3466797f, -0.25183105f, -0.9035034f),
    Asura_Vector_3(0.11065674f, -0.34069824f, -0.93359375f),
    Asura_Vector_3(0.49871826f, -0.36236572f, -0.7873535f),
    Asura_Vector_3(0.28131104f, -0.46691895f, -0.8383179f),
    Asura_Vector_3(0.046813965f, -0.54315186f, -0.8383179f),
    Asura_Vector_3(0.62646484f, -0.45513916f, -0.6326904f),
    Asura_Vector_3(0.43395996f, -0.57818604f, -0.69085693f),
    Asura_Vector_3(0.21740723f, -0.6691284f, -0.7105713f),
    Asura_Vector_3(-0.011230469f, -0.72283936f, -0.69085693f),
    Asura_Vector_3(0.35821533f, 0.0f, -0.93359375f),
    Asura_Vector_3(0.53100586f, 0.12322998f, -0.8383179f),
    Asura_Vector_3(0.53100586f, -0.12322998f, -0.8383179f),
    Asura_Vector_3(0.684021f, 0.23406982f, -0.69085693f),
    Asura_Vector_3(0.70355225f, 0.0f, -0.7105713f),
    Asura_Vector_3(0.684021f, -0.23406982f, -0.69085693f),
    Asura_Vector_3(0.0f, -1.0f, 0.0f),
    Asura_Vector_3(0.0f, 1.0f, 0.0f),

    Asura_Vector_3(1.0f, 0.0f, 0.0f) };
