#pragma once

#include "Core/Asura_FlowGraph.h"
#include "Core/Asura_FlowGraph_Nodes.h"

class Asura_Chunk_Stream;
template <typename T1, typename T2, typename T3> class Asura_Collection_HashTable;
template <typename T> struct Asura_Default_Hash;
class Asura_String;

// pdbx: 0x1C892, 36 bytes, vtable 0x0199E084
class Asura_DMS_FlowGraphNodeFactory : public Asura_FlowGraph_DefaultNodeFactory {
public:
    Asura_DMS_FlowGraphNodeFactory();
    virtual ~Asura_DMS_FlowGraphNodeFactory();
    virtual Asura_FlowGraph_Node *CreateNode(const unsigned int uNodeType) const;
};

// pdbx: 0x1C8A4, 40 bytes, vtable 0x0199DF90
class Asura_FlowGraph_ActivateTriggerNode : public Asura_FlowGraph_Node {
public:
    static const unsigned int uTYPE_HASH;
    virtual unsigned int GetTypeHash() const;
    Asura_FlowGraph_ActivateTriggerNode();
protected:
    virtual void OnEnterNode();
    virtual void OnUpdateNode();
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    /* 0x0024 */ unsigned int m_uTriggerHash;
private:
    static const int iCHUNK_VERSION;
};

// pdbx: 0x1C8B3, 104 bytes
class Asura_DMS_Automation_Preset {
public:
    Asura_DMS_Automation_Preset();
    ~Asura_DMS_Automation_Preset();
    void Begin();
    void Update();
    void Stop();
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream);
    Asura_String *GetName();
private:
    static const unsigned int uCHUNK_VERSION;
    /* 0x0000 */ Asura_FlowGraph m_xFlowgraph;
    /* 0x0058 */ Asura_String m_xName;
    /* 0x0064 */ float m_fLastFlowgraphRun;
};

// guess: Asura_DMS_Automation: out-of-line functions in Asura_Dynamic_Music_System_Automation.cpp (11)
// pdbx: 0x1C932, 1 bytes
class Asura_DMS_Automation {
public:
    enum {
        DMS_AUTOMATION_LOADSAVE_STATE_VERSION = 0,
    };
    static void Initialise();
    static void Update();
    static void Shutdown();
    static void BeginAutomation(unsigned int uPresetHash);
    static void StopAutomation();
    static Asura_DMS_FlowGraphNodeFactory *GetNodeFactory();
    static void WriteStateToChunkStream(Asura_Chunk_Stream &xStream);
    static void ReadStateFromChunkStream(Asura_Chunk_Stream &xStream);
    static void Debug_GetActiveAutomation(char *szText, unsigned int uBufferSize);
private:
    static Asura_DMS_Automation_Preset *FindAutomationPresetByHash(const unsigned int uHash);
    static void ClearPresetList();
    static unsigned int s_uActivePreset;
    static Asura_Collection_HashTable<unsigned int,Asura_DMS_Automation_Preset *,Asura_Default_Hash<unsigned int> > s_xPresets;
    static Asura_DMS_FlowGraphNodeFactory s_xNodeFactory;
};

// guess: Asura_MsgData_DynamicMusic_Automation: read by 2 modules; narrowest common header (4 readers)
// pdbx: 0x1C991, 4 bytes
class Asura_MsgData_DynamicMusic_Automation {
public:
    /* 0x0000 */ unsigned int m_uAutomationPreset;
};

// guess: Asura_MsgData_DynamicMusic_Trigger: read by 2 modules; narrowest common header (4 readers)
// pdbx: 0x1C98F, 8 bytes
class Asura_MsgData_DynamicMusic_Trigger {
public:
    /* 0x0000 */ unsigned int m_uTriggerHash;
    /* 0x0004 */ bool m_bHaltAutomation;
};
