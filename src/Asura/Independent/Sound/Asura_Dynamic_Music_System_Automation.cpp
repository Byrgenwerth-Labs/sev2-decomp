#include "Sound/Asura_Dynamic_Music_System_Automation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Iterator_HashTable.h"
#include "Core/Asura_Timers.h"
#include "Sound/Asura_Dynamic_Music_System.h"

// data: 0x0199DF8C
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
const float fASURA_DMS_AUTOMATION_FLOWGRAPH_RUN_INTERVAL = 0.25f;

// data: 0x01BE97DC
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
unsigned int Asura_DMS_Automation::s_uActivePreset = 0u;
// data: 0x01BE97E8
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_Collection_HashTable<unsigned int, Asura_DMS_Automation_Preset *, Asura_Default_Hash<unsigned int> > Asura_DMS_Automation::s_xPresets(32u, NULL);
// data: 0x01BE97FC
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_DMS_FlowGraphNodeFactory Asura_DMS_Automation::s_xNodeFactory;

// match: 0x011A8930
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_FlowGraph_ActivateTriggerNode::Asura_FlowGraph_ActivateTriggerNode()
    : m_uTriggerHash(0u)
{
}

// match: 0x011A8AA0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_FlowGraph_ActivateTriggerNode::OnEnterNode()
{
    Asura_Dynamic_Music_System::ActivateTrigger(m_uTriggerHash, NULL);
}

// match: 0x011A8B00
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_FlowGraph_ActivateTriggerNode::OnUpdateNode()
{
    if (!Asura_Dynamic_Music_System::IsTriggerActive(m_uTriggerHash)) {
        Finish(-1);
    }
}

// match: 0x011A8B70
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
bool Asura_FlowGraph_ActivateTriggerNode::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    if (!Asura_FlowGraph_Node::ReadFromChunkStream(xStream)) {
        return false;
    }

    int iVersion;
    xStream >> iVersion;
    if (iVersion > iCHUNK_VERSION) {
        ASURA_ASSERT(false, "Unknown chunk version in flowgraph node (need new code?)");
        return false;
    }

    xStream >> m_uTriggerHash;
    return true;
}

// match: 0x011A8CB0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_FlowGraph_ActivateTriggerNode::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_FlowGraph_Node::WriteToChunkStream(xStream);
    xStream << iCHUNK_VERSION;
    xStream << m_uTriggerHash;
}

// match: 0x011A8D30
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_DMS_FlowGraphNodeFactory::Asura_DMS_FlowGraphNodeFactory()
{
    RemoveSupportedType(0xC5FE277Fu);
    AddSupportedType(Asura_FlowGraph_ActivateTriggerNode::uTYPE_HASH);
}

// match: 0x011A8E80
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_FlowGraph_Node *Asura_DMS_FlowGraphNodeFactory::CreateNode(const unsigned int uNodeType) const
{
    switch (uNodeType) {
    case Asura_FlowGraph_ActivateTriggerNode::uTYPE_HASH:
        return new Asura_FlowGraph_ActivateTriggerNode;
    case 0xCACAD316u:
        return new Asura_FlowGraph_FlowGraphNode;
    default:
        return Asura_FlowGraph_DefaultNodeFactory::CreateNode(uNodeType);
    }
}

// match: 0x011A8FD0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_DMS_Automation_Preset::Asura_DMS_Automation_Preset()
{
    m_fLastFlowgraphRun = 0.0f;
    m_xFlowgraph.SetNodeFactory(Asura_DMS_Automation::GetNodeFactory());
}

// match: 0x011A9060
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_DMS_Automation_Preset::~Asura_DMS_Automation_Preset()
{
    Stop();
}

// match: 0x011A90D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation_Preset::Begin()
{
    m_fLastFlowgraphRun = 0.0f;
}

// match: 0x011A9120
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation_Preset::Update()
{
    if (m_xFlowgraph.IsExecuting()) {
        m_xFlowgraph.Update();
    } else if (Asura_Timers::GetLocalUnscaledTime() - m_fLastFlowgraphRun > fASURA_DMS_AUTOMATION_FLOWGRAPH_RUN_INTERVAL) {
        m_xFlowgraph.Restart();
        m_fLastFlowgraphRun = Asura_Timers::GetLocalUnscaledTime();
    }
}

// match: 0x011A91C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation_Preset::Stop()
{
    if (m_xFlowgraph.IsExecuting()) {
        m_xFlowgraph.Stop();
    }
}

// match: 0x011A9230
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
bool Asura_DMS_Automation_Preset::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCHUNK_VERSION) {
        ASURA_ASSERT(false, "Unknown chunk verison for DMS automation preset, need new code?");
        return false;
    }

    if (!m_xFlowgraph.ReadFromChunkStream(xStream)) {
        return false;
    }

    xStream >> m_xName;
    return true;
}

// match: 0x011A9380
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation_Preset::WriteToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << uCHUNK_VERSION;
    m_xFlowgraph.WriteToChunkStream(xStream);
    xStream << m_xName;
}

// match: 0x011A9410
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::Initialise()
{
    s_uActivePreset = 0u;
}

// match: 0x011A9450
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::Update()
{
    if (s_uActivePreset != 0u) {
        Asura_DMS_Automation_Preset *pxPreset = FindAutomationPresetByHash(s_uActivePreset);
        if (pxPreset != NULL) {
            pxPreset->Update();
        }
    }
}

// match: 0x011A94C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::Shutdown()
{
    s_uActivePreset = 0u;
    ClearPresetList();
}

// match: 0x011A9520
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::ClearPresetList()
{
    Asura_Collection_HashTable<unsigned int, Asura_DMS_Automation_Preset *, Asura_Default_Hash<unsigned int> >::Iterator xIter = s_xPresets.BeginIteration();
    while (!xIter.IsDone()) {
        delete xIter.GetData();
        xIter.Next();
    }
    s_xPresets.Clear();
}

// match: 0x011A96A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::BeginAutomation(unsigned int uPresetHash)
{
    if (s_uActivePreset == uPresetHash) {
        return;
    }

    StopAutomation();

    Asura_DMS_Automation_Preset *pxPreset = FindAutomationPresetByHash(uPresetHash);
    if (pxPreset == NULL) {
        ASURA_ASSERTF(false, "Failed to find automation preset with hash %u", uPresetHash);
        return;
    }

    s_uActivePreset = uPresetHash;
    pxPreset->Begin();
}

// match: 0x011A97B0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::StopAutomation()
{
    if (s_uActivePreset != 0u) {
        Asura_DMS_Automation_Preset *pxPreset = FindAutomationPresetByHash(s_uActivePreset);
        if (pxPreset != NULL) {
            pxPreset->Stop();
        }
        s_uActivePreset = 0u;
    }
}

// match: 0x011A9830
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_DMS_Automation_Preset *Asura_DMS_Automation::FindAutomationPresetByHash(const unsigned int uHash)
{
    Asura_Collection_HashTable<unsigned int, Asura_DMS_Automation_Preset *, Asura_Default_Hash<unsigned int> >::Iterator xIter = s_xPresets.FindIterator(uHash);
    if (xIter.IsValid()) {
        return xIter.GetData();
    }
    return NULL;
}

// match: 0x011A98F0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
Asura_DMS_FlowGraphNodeFactory *Asura_DMS_Automation::GetNodeFactory()
{
    return &s_xNodeFactory;
}

// match: 0x011A9930
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::WriteStateToChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream << static_cast<unsigned int>(DMS_AUTOMATION_LOADSAVE_STATE_VERSION);
    xStream << s_uActivePreset;

    Asura_DMS_Automation_Preset *pxPreset = FindAutomationPresetByHash(s_uActivePreset);
    if (pxPreset != NULL) {
        pxPreset->WriteToChunkStream(xStream);
    }
}

// match: 0x011A99C0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::ReadStateFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion != DMS_AUTOMATION_LOADSAVE_STATE_VERSION) {
        ASURA_ASSERT(false, "Unknown DMS automation save state version, ignoring");
        return;
    }

    xStream >> s_uActivePreset;
    Asura_DMS_Automation_Preset *pxPreset = FindAutomationPresetByHash(s_uActivePreset);
    if (pxPreset != NULL) {
        pxPreset->ReadFromChunkStream(xStream);
    }
    ASURA_ASSERT(pxPreset || ( s_uActivePreset == ASURA_HASH_ID_UNSET ), "Failed to find automation preset to resume?");
}

// match: 0x011A9B60
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions)
void Asura_DMS_Automation::Debug_GetActiveAutomation(char *szText, unsigned int uBufferSize)
{
    if (s_uActivePreset == 0u) {
        Asura_StringUtil::Copy(szText, "[None]", uBufferSize);
        return;
    }

    Asura_DMS_Automation_Preset *pxPreset = FindAutomationPresetByHash(s_uActivePreset);
    if (pxPreset != NULL) {
        Asura_PrintfToBfr(szText, "%s", uBufferSize, true, pxPreset->GetName()->GetString());
    }
}
