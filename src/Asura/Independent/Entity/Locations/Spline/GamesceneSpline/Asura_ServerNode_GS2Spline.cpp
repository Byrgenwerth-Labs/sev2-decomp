#include "Entity/Locations/Spline/GamesceneSpline/Asura_ServerNode_GS2Spline.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Graph.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Property.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01BA2E40
Asura_Hashed_List<Asura_ServerNode_GS2Spline> Asura_ServerNode_GS2Spline::s_xList(7, false);



































// match: 0x00DF26C0
Asura_ServerNode_GS2Spline::Asura_ServerNode_GS2Spline(unsigned short usClassification, unsigned int uGuid)
    : Asura_ServerNode_Spline(usClassification, uGuid)
    , m_uFlags(0u)
    , m_pxSpeedOverTimeGraph(NULL)
    , m_fTotalTimeRequired(0.0f)
    , m_fDurationOverride(0.0f)
    , m_uBTHashID(0u)




{
    m_pxSpeedOverTimeGraph = new Asura_Graph<float>(32u, 1.75f, 1.75f, 0.0f, 1.0f);
    m_pxSpeedOverTimeGraph->SetClampingValues(true, false, 0.0f, LargeFloat);

    m_bTestForCollisions = true;

    Asura_ServerNode_GS2Spline::s_xList.AddToList(this, true);
}
// match: 0x00DF2910
Asura_ServerNode_GS2Spline::~Asura_ServerNode_GS2Spline()
{
    delete m_pxSpeedOverTimeGraph;
    m_pxSpeedOverTimeGraph = NULL;

    if (m_bUsingBespokeBT) {

        Axon_BehaviourTree_System::DestroyBT(m_uBTHashID);
    }

    m_xOccupierGuids.Clear();

    Asura_ServerNode_GS2Spline::s_xList.RemoveFromList(this);
}
// match: 0x00DF2A40
void Asura_ServerNode_GS2Spline::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    Asura_ServerNode_Spline::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        delete m_pxSpeedOverTimeGraph;
        m_pxSpeedOverTimeGraph = new Asura_Graph<float>(xStream);










        xStream >> m_fTotalTimeRequired;
        xStream >> m_fDurationOverride;
        unsigned int uNumOccupiers;

        xStream >> uNumOccupiers;
        for (unsigned int u = 0u; u < uNumOccupiers; u = u + 1) {

            unsigned int uOccupierGuid;
            xStream >> uOccupierGuid;



            m_xOccupierGuids.Push_Back(uOccupierGuid);
        }

        if (m_bUsingBespokeBT) {

            Asura_String xBTName;
            GetDefaultBTName(xBTName);

            Axon_BehaviourTree *pxBespokeBT = new Axon_BehaviourTree(xBTName);
            bool bOk = false;
            if (pxBespokeBT != NULL) {




                m_uBTHashID = pxBespokeBT->GetHashID();



                if (pxBespokeBT->ReadFromChunkStream(xStream)) {

                    pxBespokeBT->SetHashID(m_uBTHashID);
                    bOk = Axon_BehaviourTree_System::AddBT(pxBespokeBT);
                }

            }
            if (!bOk) {

                delete pxBespokeBT;
                m_bUsingBespokeBT = false;
                m_uBTHashID = 0u;
            }
        }
        else {

            xStream >> m_uBTHashID;
        }

        unsigned short usBool;
        xStream >> usBool;
    }



    else if (uVersion == 4u) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
        xStream >> xFlagsBitfield;

        delete m_pxSpeedOverTimeGraph;
        m_pxSpeedOverTimeGraph = new Asura_Graph<float>(xStream);










        xStream >> m_fTotalTimeRequired;
        xStream >> m_fDurationOverride;

        unsigned int uNumOccupiers;
        xStream >> uNumOccupiers;
        for (unsigned int u = 0u; u < uNumOccupiers; u = u + 1) {

            unsigned int uOccupierGuid;
            xStream >> uOccupierGuid;



            m_xOccupierGuids.Push_Back(uOccupierGuid);
        }

        int iBehaviourSet;
        xStream >> iBehaviourSet;

        bool bOk = false;
        Axon_BehaviourParams *pxParams = Axon_BehaviourParams::ReadTreeFromChunkStream(xStream, bOk);
        if (bOk && pxParams != NULL) {





            Asura_String xBTName;
            GetDefaultBTName(xBTName);

            Axon_BehaviourTree *pxBespokeBT = new Axon_BehaviourTree(xBTName);
            if (pxBespokeBT != NULL) {

                pxBespokeBT->AdoptNodes(pxParams);




                if (Axon_BehaviourTree_System::AddBT(pxBespokeBT)) {

                    m_bUsingBespokeBT = true;
                    m_uBTHashID = pxBespokeBT->GetHashID();
                }
                else {

                    delete pxBespokeBT;
                }

            }
            else {
                delete pxParams;
            }
        }
        else {

            delete pxParams;
        }

        unsigned short usBool;
        xStream >> usBool;
















































































































































































































































































































    }
    else {
        ASURA_ASSERTF(false, "Asura_ServerNode_GS2Spline::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x00DF3440
void Asura_ServerNode_GS2Spline::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{


    xStream << uCURRENT_CHUNK_VERSION;

    Asura_ServerNode_Spline::WriteToChunkStream(xStream);

    bool bSamplesOnly = true;
    bool bIntegrate = false;









    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uFlags);
    xFlagsBitfield.Add(m_bUsePointOrientation, 1u);
    xFlagsBitfield.Add(m_bIgnoreCollisions, 1u);
    xFlagsBitfield.Add(m_bUNUSED_1, 1u);
    xFlagsBitfield.Add(m_bDistanceVsTimeGraph, 1u);
    xFlagsBitfield.Add(m_bOverrideDuration, 1u);
    xFlagsBitfield.Add(m_bTestForCollisions, 1u);
    xFlagsBitfield.Add(m_bFollowSurface, 1u);
    xFlagsBitfield.Add(m_bFollowSurfaceTools, 1u);
    xFlagsBitfield.Add(m_bIntegratedGraph, 1u);
    xFlagsBitfield.Add(m_bUsingBespokeBT, 1u);
    xStream << xFlagsBitfield;





    m_pxSpeedOverTimeGraph->WriteToChunkStream(xStream, bSamplesOnly, bIntegrate);

    xStream << m_fTotalTimeRequired;
    xStream << m_fDurationOverride;

    const unsigned int uNumOccupiers = m_xOccupierGuids.Size();
    xStream << uNumOccupiers;
    for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xOccupierGuids, NULL); !xIt.Done(); xIt.Next()) {

        xStream << *xIt.GetCurrent();
    }

    if (m_bUsingBespokeBT) {

        Axon_BehaviourTree *pxBespokeBT = Axon_BehaviourTree_System::GetBT(m_uBTHashID);
        if (pxBespokeBT != NULL) {

            pxBespokeBT->WriteToChunkStream(xStream);

        } else {

            ASURA_ASSERT(false, "Asura_ServerNode_GS2Spline::WriteToChunkStream - we must have a BT to write or the chunk data will be wrong");
            Axon_BehaviourTree xBT;
            xBT.WriteToChunkStream(xStream);
        }

    } else {

        xStream << m_uBTHashID;
    }




    xStream << static_cast<unsigned short>(0);



}
// match: 0x00DF3840
bool Asura_ServerNode_GS2Spline::HandleMessage(const Asura_Message *pxMessage)
{
    bool bHandled = false;

    if (GetBespokeBTParams()) {

        bHandled = GetBespokeBTParams()->DoHandleMessage(pxMessage);
    }

    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_AXON_GS2_PATHFIND_TO_NODE:
    case ASURA_MSG_AXON_GS2_DONT_STOP_AT_NODE:
    case ASURA_MSG_AXON_GS2_TAKE_LINK:
    case ASURA_MSG_AXON_GS2_ANIM_CHANGE:
    case ASURA_MSG_AXON_GS2_USE_NODE:
    case ASURA_MSG_CONTAINER_CHANGE_STATE:
    case ASURA_MSG_CONTAINER_CHANGE_STATE_EXTENDED:
    case ASURA_MSG_CONTAINER_CHANGE_STATE_MULTIPLE_INPUTS:
    case ASURA_MSG_AXON_SET_BEHAVIOUR_TREE:
    case ASURA_MSG_ATTACHMENT_CREATE:
    case ASURA_MSG_ATTACHMENT_DESTROY:
    case ASURA_MSG_ATTACHMENT_DETACH:
    case ASURA_MSG_ATTACHMENT_HIDE:
    case ASURA_MSG_ATTACHMENT_UNHIDE:
    case ASURA_MSG_ATTACHMENT_CONTAINER_CHANGESTATE:
    case ASURA_MSG_EXPRESSION:
    {


        for (Asura_LinkList_ConstIt<unsigned int> xIt(m_xOccupierGuids, NULL); !xIt.Done(); xIt.Next())
        {
            Asura_Network::Forward(pxMessage, *xIt.GetCurrent(), GetGuid(), false, true);
        }

        bHandled = true;
        break;
    }

    case ASURA_MSG_AXON_GS2_EXIT_GAMESCENE:
    {

        Asura_LinkList<unsigned int> xOccupierCopy(m_xOccupierGuids);
        for (Asura_LinkList_ConstIt<unsigned int> xIt(xOccupierCopy, NULL); !xIt.Done(); xIt.Next())
        {
            Asura_Network::Forward(pxMessage, *xIt.GetCurrent(), GetGuid(), false, true);
        }

        bHandled = true;
        break;
    }
    default: ;
    }





    if (bHandled) {

        return true;

    } else {

        return Asura_ServerEntity_Node::HandleMessage(pxMessage);
    }
}
// match: 0x00DF3B10
bool Asura_ServerNode_GS2Spline::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == AsuraEntityClass_GS2Spline) {

        return true;
    }
    return Asura_ServerNode_Spline::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x00DF3B80
bool Asura_ServerNode_GS2Spline::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0x171B2721) {

        Asura_GuidAndUserData xGnT(999u, 2);
        if (m_xOccupierGuids.Size() > 0) {

            xGnT.m_uGuid = m_xOccupierGuids.Back()->Data();
        }
        xValue = xGnT;
        return true;

    } else {

        return Asura_ServerEntity_Node::GetProperty(uProperty, xValue, xAdditionalData);
    }
}
// match: 0x00DF3C80
void Asura_ServerNode_GS2Spline::EnterSpline(const unsigned int uActorGuid)
{

    ASURA_ASSERT(!m_xOccupierGuids.Find( uActorGuid ), "Asura_ServerNode_GS2Spline::EnterSpline - guid already registered");

    SetIsOccupied(true);
    m_xOccupierGuids.Push_Front(uActorGuid);

    SendMessagesForEvent(11);
}
// match: 0x00DF3D80
void Asura_ServerNode_GS2Spline::ExitSpline(const unsigned int uActorGuid)
{

    ASURA_ASSERT(m_xOccupierGuids.Find( uActorGuid ), "Asura_ServerNode_GS2Spline::ExitSpline - guid not registered");

    SendMessagesForEvent(115);

    m_xOccupierGuids.Remove(uActorGuid);
    SetIsOccupied(m_xOccupierGuids.Size() > 0);
}
// match: 0x00DF3EA0
Axon_BehaviourTree *Asura_ServerNode_GS2Spline::GetBT() const
{
    return Axon_BehaviourTree_System::GetBT(m_uBTHashID);
}
// match: 0x00DF3F00
Axon_BehaviourParams *Asura_ServerNode_GS2Spline::GetBespokeBTParams() const
{
    if (m_bUsingBespokeBT) {

        Axon_BehaviourTree *pxBespokeBT = Axon_BehaviourTree_System::GetBT(m_uBTHashID);
        return pxBespokeBT != NULL ? pxBespokeBT->GetRootNode() : NULL;

    } else {

        return NULL;
    }
}
// match: 0x00DF3FB0
float Asura_ServerNode_GS2Spline::GetAverageLinkSpeed() const
{
    return GetTotalLinkTime() > 0.001f ? GetTotalLength() / GetTotalLinkTime() : LargeFloat;
}
// match: 0x00DF4100
float Asura_ServerNode_GS2Spline::GetPositionFromTime(const float fTimeElapsed, Asura_Vector_3 &xOutput, Asura_Quat *pxOutputOrientation) const
{
    const float fProportion = GetProportionFromTime(fTimeElapsed);
    GetPositionFromProportion(fProportion, xOutput, pxOutputOrientation);
    return fTimeElapsed > GetTotalLinkTime() ? fTimeElapsed - GetTotalLinkTime() : 0.0f;
}
// match: 0x00DF41E0
float Asura_ServerNode_GS2Spline::GetTangentFromTime(const float fTimeElapsed, Asura_Vector_3 &xOutput) const
{
    const float fProportion = GetProportionFromTime(fTimeElapsed);
    GetTangentFromProportion(fProportion, xOutput);
    return fTimeElapsed > GetTotalLinkTime() ? fTimeElapsed - GetTotalLinkTime() : 0.0f;
}
// match: 0x00DF42A0
float Asura_ServerNode_GS2Spline::GetSpeedFromTime(const float fTimeElapsed) const
{
    const float fProportion = GetProportionFromTime(fTimeElapsed);
    if (m_bDistanceVsTimeGraph) {

        ASURA_ASSERT(0, "Unimplemented!");
        return 1.0f;
    }
    else if (m_bOverrideDuration) {

        return m_pxSpeedOverTimeGraph->GetValueAtTime_Discrete(fProportion) * m_fTotalTimeRequired / m_fDurationOverride;

    } else {

        return m_pxSpeedOverTimeGraph->GetValueAtTime_Discrete(fProportion);
    }
}
// match: 0x00DF43E0
float Asura_ServerNode_GS2Spline::GetFinalSpeed() const
{
    return GetSpeedFromTime(1.0f);
}
// match: 0x00DF4440
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
float Asura_ServerNode_GS2Spline::GetProportionFromTime(float fTimeElapsed) const {

    if (((m_bOverrideDuration || m_bDistanceVsTimeGraph) && m_fDurationOverride <= 0.0f) || m_fTotalTimeRequired <= 0.0f) {

        return 0.0f;
    }

    if (m_bDistanceVsTimeGraph) {

        const float fTime = Asura_Maths::ClampToRange(fTimeElapsed / m_fDurationOverride, 0.0f, 1.0f);
        return m_pxSpeedOverTimeGraph->GetValueAtTime_Discrete(fTime);

    } else {

        const float fLength = GetTotalLength();


        const float fTime = m_bOverrideDuration ? Asura_Maths::ClampToRange(fTimeElapsed / m_fDurationOverride, 0.0f, 1.0f) : Asura_Maths::ClampToRange(fTimeElapsed / m_fTotalTimeRequired, 0.0f, 1.0f);


        const float fValue = m_bIntegratedGraph ? m_pxSpeedOverTimeGraph->GetValueAtTime_Discrete(fTime) : m_pxSpeedOverTimeGraph->GetAreaUnderGraph(fTime);

        return fValue * m_fTotalTimeRequired / fLength;
    }
}

// match: 0x00DF4740
void Asura_ServerNode_GS2Spline::DoRenderDebugInfo()
{
    Asura_Hashed_List<Asura_ServerNode_GS2Spline> *pxGS2SplineList = Asura_ServerNode_GS2Spline::GetList();
    Asura_Hashed_List_It<Asura_ServerNode_GS2Spline> xIt(pxGS2SplineList, true);

    while (!xIt.Done()) {

        Asura_ServerNode_GS2Spline *pxGS2Spline = xIt.GetCurrent();
        xIt.Next();

        if (pxGS2Spline != NULL) {

            pxGS2Spline->RenderDebugInfo();
        }
    }
}
// match: 0x00DF4870
void Asura_ServerNode_GS2Spline::RenderDebugInfo()
{
    Asura_ServerEntity_Node::RenderDebugInfo();

    const unsigned int uColour = IsEntityActive() ? (IsAvailable() ? 0xFF00FF00 : 0xFFFF0000) : 0xFFA0A0A0;


    Asura_ServerEntity_Node *pxSourceNode = Asura_ServerEntity_Node::GetList()->FindEntity(GetSourceGuid(), true);
    Asura_ServerEntity_Node *pxTargetNode = Asura_ServerEntity_Node::GetList()->FindEntity(GetTargetGuid(), true);
    if (pxSourceNode != NULL && pxTargetNode != NULL) {

        Asura_DebugLineRender::AddArrow(pxSourceNode->GetPosition(), pxTargetNode->GetPosition(), uColour, 0.025f, 0.0f);
    }

    if (!DebugTextPosOnScreen()) return;


    Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 1.0f, uColour, 0x1004, "GS2 Spline: %u", GetGuid());
    GetDebugTextPos().y += Asura_Font_System::GetFontHeight();
}

// match: 0x00DF4A90
Asura_Entity *Asura_ServerNode_GS2Spline::Create(const unsigned int uGuid)
{
    return new Asura_ServerNode_GS2Spline(AsuraEntityClass_GS2Spline, uGuid);
}





































































































































































































































// match: 0x00DF4B40
void Asura_ServerNode_GS2Spline::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    Asura_ServerEntity_Node::EnumerateProperties(xEnumerator);

    Asura_GuidAndUserData xGnT(999u, 2);



    xEnumerator.Enumerate(0x171B2721, xGnT, 3u, 1u, "Occupier Guid", "The first guid to occupy this node.");
}

// match: 0x00DF4C90
void Asura_ServerNode_GS2Spline::GetDefaultBTName(Asura_String &xName) const
{
    xName.MakeBlank();









    xName += "GS2 Spline ";
    xName.Append(GetGuid(), "%u");

    xName += " BT";
}
