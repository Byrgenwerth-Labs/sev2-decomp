#include "Blackboard/Asura_Blackboard_System.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Core/Asura_FlowGraph.h"
#include "Core/NodeGraph/Asura_FlowGraph_WIP.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PlatformMaths.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Animation/Asura_Hierarchy.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"
#include "Camera/Asura_Camera.h"
#include "Core/Maths/Asura_Interpolator.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_ContainerInstance.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "Camera/Asura_Frustum_Planes.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_TextureAnimation.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Core/Asura_Any_Expression.h"
#include "Core/Asura_FlowGraph_Nodes.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Graph_Store.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Collections/Asura_Collection_Map.h"
#include "Collections/Deprecated/Asura_HeapArray.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_TextureFlags.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/MetaElements/Asura_MetaTag_ReferenceList.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/PhysicalObject/Asura_Dynamic_Extents.h"


// data: 0x01E5CD88
Asura_Blackboard_System *Asura_Blackboard_System::s_pxInstance = NULL;

// data: 0x01E5CD94
Asura_TemplateHashTree<Asura_Blackboard *> Asura_Blackboard_System::s_xBlackboardTemplateTree;
// match: 0x013D1B10
void Asura_Blackboard_System::Initialise()
{
    s_pxInstance = Project_CreateBlackboardSystem();
    s_pxInstance->InitialiseThis();




}
// match: 0x013D1B80
void Asura_Blackboard_System::Reset()
{
    s_pxInstance->ResetThis();
}

// match: 0x013D1BE0
void Asura_Blackboard_System::Shutdown() {
    s_pxInstance->ShutdownThis();

    delete s_pxInstance;
    s_pxInstance = NULL;
}
// match: 0x013D1CB0
bool Asura_Blackboard_System::ImportFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;


    xStream >> uVersion;

    if (uVersion == 0) {
        int iNumBlackboards;

        xStream >> iNumBlackboards;

        for (int i = 0; i < iNumBlackboards; i++) {

            if (!AddBBTemplateFromStream(xStream)) {

                return false;

            }

        }
    } else {
        ASURA_ASSERTF(false, "Asura_Blackboard_System::ImportFromChunkStream - unhandled chunk version (%u)", uVersion);
        return false;
    }

    return true;
}

















// match: 0x013D1E40
void Asura_Blackboard_System::InitialiseThis()
{
}
// match: 0x013D1E80
void Asura_Blackboard_System::ResetThis()
{

    for (Asura_TemplateHashTree_Iterator<Asura_Blackboard *> xBBIter(s_xBlackboardTemplateTree); !xBBIter.Done(); xBBIter.Next()) {

        Asura_Blackboard **ppxBB = xBBIter.GetCurrent();
        delete *ppxBB;
    }

    s_xBlackboardTemplateTree.Reset();
}
// match: 0x013D2000
void Asura_Blackboard_System::ShutdownThis()
{
    Reset();
}
// match: 0x013D2050
Asura_Blackboard *Asura_Blackboard_System::AddBBTemplateFromStream(Asura_Chunk_Stream &xStream)
{
    Asura_Blackboard *pxBB = new Asura_Blackboard;
    if (pxBB == NULL) {

        return NULL;
    }



    pxBB->ReadFromChunkStream(xStream);


    Asura_Blackboard **ppxExistingBB = s_xBlackboardTemplateTree.GetData(pxBB->GetTemplateHashID());
    if (ppxExistingBB != NULL) {



        ASURA_ASSERTF(false, "Asura_Blackboard_System::AddBBTemplateFromStream - discarding duplicate BB template with hash ID %u\n", pxBB->GetTemplateHashID());

        delete pxBB;
        return *ppxExistingBB;

    } else {

        s_xBlackboardTemplateTree.AddNode(pxBB->GetTemplateHashID(), pxBB);
        return pxBB;
    }
}
// match: 0x013D2270
Asura_Blackboard *Asura_Blackboard_System::GetBBTemplate(const unsigned int uBBTemplateHashID)
{
    Asura_Blackboard **ppxBB = s_xBlackboardTemplateTree.GetDataByHash(uBBTemplateHashID);
    return ppxBB != NULL ? *ppxBB : NULL;
}
// match: 0x013D2300
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
unsigned int Asura_Blackboard_System::CreateBBTemplate(const Asura_String &xRoot, const Asura_String &xName) {
    const unsigned int uBBHashID = (xRoot + "." + xName).GetHash();
    if (s_xBlackboardTemplateTree.GetDataByHash(uBBHashID)) {


        return 0;
    }

    Asura_Blackboard *pxBB = new Asura_Blackboard;
    if (pxBB == NULL) {

        return 0;
    }
    pxBB->SetRoot(xRoot);
    pxBB->SetName(xName);
    pxBB->SetTemplateHashID(uBBHashID);




    if (s_xBlackboardTemplateTree.AddNode(uBBHashID, pxBB)) {

        return uBBHashID;

    } else {

        delete pxBB;
        return 0;
    }
}
// match: 0x013D2640
void Asura_Blackboard_System::DestroyBBTemplate(const unsigned int uBBTemplateHashID)
{


    Asura_Blackboard **ppxBB = s_xBlackboardTemplateTree.GetDataByHash(uBBTemplateHashID);
    if (ppxBB != NULL) {

        delete *ppxBB;
        s_xBlackboardTemplateTree.DeleteNodeByHash(uBBTemplateHashID);
    }
}
// match: 0x013D2700
Asura_Blackboard *Asura_Blackboard_System::CreateBBInstance(const unsigned int uBBTemplateHashID)
{
    const Asura_Blackboard *pxBlackboard = GetBBTemplate(uBBTemplateHashID);
    if (pxBlackboard != NULL) {

        Asura_Blackboard *pxCopy = new Asura_Blackboard;
        if (pxCopy != NULL) {

            *pxCopy = *pxBlackboard;
            return pxCopy;
        }
    }

    return NULL;
}


















































// match: 0x013D28F0
Asura_Blackboard_Fetcher::Asura_Blackboard_Fetcher()
    : m_pxImpl(NULL)
{
}
// match: 0x013D2940
Asura_Blackboard_Fetcher::Asura_Blackboard_Fetcher(const Asura_Blackboard_Fetcher &xRHS)
    : m_pxImpl(xRHS.m_pxImpl != NULL ? xRHS.m_pxImpl->Clone() : NULL)
{
}
// match: 0x013D29E0
Asura_Blackboard_Fetcher::Asura_Blackboard_Fetcher(const Axon_BehaviourParams &xBehaviourParams)
    : m_pxImpl(new Impl_BehaviourParams(xBehaviourParams))
{
}
// match: 0x013D2E10
Asura_Blackboard_Fetcher::Asura_Blackboard_Fetcher(const Axon_Behaviour &xBehaviour)
    : m_pxImpl(new Impl_Behaviour(xBehaviour))
{
}
// match: 0x013D3130
Asura_Blackboard_Fetcher::Asura_Blackboard_Fetcher(const Asura_FlowGraph &xFlowgraph)
    : m_pxImpl(new Impl_Flow_Graph(xFlowgraph))
{
}

// match: 0x013D3450
Asura_Blackboard_Fetcher::Asura_Blackboard_Fetcher(const Asura_FlowGraph_WIP &xFlowgraph)
    : m_pxImpl(new Impl_Flow_Graph_WIP(xFlowgraph))
{
}

// match: 0x013D3770
Asura_Blackboard_Fetcher::~Asura_Blackboard_Fetcher()
{
    delete m_pxImpl;
}
// match: 0x013D3820
Asura_Blackboard_Fetcher &Asura_Blackboard_Fetcher::operator=(const Asura_Blackboard_Fetcher &xRHS)
{
    if (this != &xRHS) {

        delete m_pxImpl;
        m_pxImpl = xRHS.m_pxImpl != NULL ? xRHS.m_pxImpl->Clone() : NULL;
    }
    return *this;
}










// match: 0x013D3930
Asura_Blackboard *Asura_Blackboard_Fetcher::GetBlackboard(const unsigned int uBBDTemplateHashID) const
{
    if (m_pxImpl != NULL) {

        return m_pxImpl->GetBlackboard(uBBDTemplateHashID);

    } else {

        return NULL;
    }
}













// match: 0x013D39B0
Asura_Blackboard *Asura_Blackboard_Fetcher::Impl_Global::GetBlackboard(const unsigned int uBBDTemplateHashID) const
{
    return Asura_Blackboard_System::GetBBTemplate(uBBDTemplateHashID);
}













// match: 0x013D3A10
Asura_Blackboard *Asura_Blackboard_Fetcher::Impl_BehaviourParams::GetBlackboard(const unsigned int uBBDTemplateHashID) const
{



    return NULL;

}













// match: 0x013D3A50
Asura_Blackboard *Asura_Blackboard_Fetcher::Impl_Behaviour::GetBlackboard(const unsigned int uBBDTemplateHashID) const
{
    return m_xBehaviour.DoGetBlackboardUp(uBBDTemplateHashID);
}













// match: 0x013D3AB0
Asura_Blackboard *Asura_Blackboard_Fetcher::Impl_Flow_Graph::GetBlackboard(const unsigned int uBBDTemplateHashID) const
{
    return m_xFlowGraph.FindBlackboardRecursive(uBBDTemplateHashID);
}














// match: 0x013D3B10
Asura_Blackboard *Asura_Blackboard_Fetcher::Impl_Flow_Graph_WIP::GetBlackboard(const unsigned int uBBDTemplateHashID) const
{
    return m_xFlowGraph.FindBlackboardRecursive(uBBDTemplateHashID);
}







// data: 0x01E5CDB4
const Asura_Blackboard_Var_Ref xASURA_BBD_VAR_REF_UNSET;
// match: 0x013D3B70
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Blackboard_Var_Ref &xValue)
{
    xStream >> xValue.m_uBlackboardTemplateHashID;
    xStream >> xValue.m_uBlackboardVarHashID;
    return xStream;
}
// match: 0x013D3BE0
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_Blackboard_Var_Ref &xValue)
{
    xStream << xValue.m_uBlackboardTemplateHashID;
    xStream << xValue.m_uBlackboardVarHashID;
    return xStream;
}
