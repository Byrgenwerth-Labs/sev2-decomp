#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_LinkedList;
class Asura_Msg_Move;
class Asura_Scheduler;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Move_Registry;
class Axon_Sound_Registry;

































// vtable: 0x019C6EB8
class Axon_System {
public:
    static void Initialise();
    static void Update();
    static void Render();
    static void Shutdown();
    static void Reset();
    static void PostLoadInitialise();
    static void RegisterBrain(Axon_Brain *pxBrain);
    static void UnregisterBrain(Axon_Brain *pxBrain);
    typedef Asura_Collection_LinkedList<Axon_Brain *> BrainCollection;

    static const Axon_Brain *GetBrain(const unsigned int uOwnerGuid);

    // match: 0x01877CC0
    static const Asura_Collection_LinkedList<Axon_Brain *> &GetBrains() { return s_xBrains; }

    // match: 0x0143ACD0
    static Asura_Scheduler &GetBehaviourUpdateScheduler() { return s_xBehaviourUpdateScheduler; }
    // match: 0x0143AD10
    static Asura_Scheduler &GetKnowledgeUpdateScheduler() { return s_xKnowledgeUpdateScheduler; }
    // match: 0x0188DA10
    static Axon_Sound_Registry *GetSoundRegistry() { return s_pxSoundRegistry; }
    // match: 0x014905F0
    static Axon_Move_Registry *GetMoveRegistry() { return s_pxMoveRegistry; }
    static bool ConsoleCmd_AIActorBreakpointsToggle(unsigned int uGuid, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AIActorBreakpointsUnpause(unsigned int uGuid, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AIActorRenderAll(bool bRender, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AIGS2Render(bool bRender, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AINavRenderLinksAll(bool bRender, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AINavRenderLinksBlocked(bool bRender, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AINavRenderRange(float fRange, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AINavRenderWPs(bool bRender, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AISchedulerRender(bool bRender, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AISchedulerResetStats(bool bHelp);
    static bool ConsoleCmd_AISpawnersRender(bool bRender, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AISystemUpdate(bool bUpdate, bool bInterrogate, bool bHelp);
    static bool ConsoleCmd_AISystemPrintAllocations(bool bHelp);
    static bool ConsoleCmd_AISystemPrintBehaviourSizes(bool bHelp);

































































    // match: 0x01889220
    static bool GetRenderNavWPs() { return s_bRenderNavWPs; }
    // match: 0x01889260
    static bool GetRenderNavLinksAll() { return s_bRenderNavLinksAll; }
    // match: 0x018892A0
    static bool GetRenderNavLinksBlocked() { return s_bRenderNavLinksBlocked; }
    // match: 0x00B40720
    static float GetRenderNavRangeSQ() { return s_fRenderNavRangeSQ; }
    // match: 0x01889050
    static bool GetShouldUpdateAI() { return s_bUpdateAI; }
    // match: 0x018892E0
    static bool GetRenderScheduler() { return s_bRenderScheduler; }
    // match: 0x013D00D0
    static Asura_Vector_2 &GetTextRenderPos() { return s_xTextPosition; }
    static unsigned int GetOutputLevel();
protected:
    // match: 0x0143A860
    Axon_System() { }
    // match: 0x0143A920
    virtual ~Axon_System() { } // vtable +0x00
    virtual void InitialiseThis(); // vtable +0x04
    virtual void UpdateThis(); // vtable +0x08
    virtual void RenderThis(); // vtable +0x0C
    virtual void ShutdownThis(); // vtable +0x10
    virtual void ResetThis(); // vtable +0x14
    virtual void PostLoadInitialiseThis(); // vtable +0x18
    virtual Axon_Sound_Registry *CreateSoundRegistry(); // vtable +0x1C
    virtual void DestroySoundRegistry(Axon_Sound_Registry *&pxRegistry); // vtable +0x20
    virtual Axon_Move_Registry *CreateMoveRegistry(); // vtable +0x24
    virtual void ResetSchedulerStatistics(); // vtable +0x28
    virtual void RenderNavWPs(); // vtable +0x2C
    virtual void RenderNavLinks(); // vtable +0x30
    virtual void RenderNavLinksBlocked(); // vtable +0x34
    virtual void RenderScheduler(); // vtable +0x38
    static Axon_System *Project_CreateAxonSystem();
private:
    static void LogInternal(const char *, char *);
protected:
    static Axon_System *s_pxAxonSystem;
    static Axon_Sound_Registry *s_pxSoundRegistry;
    static Asura_Collection_LinkedList<Axon_Brain *> s_xBrains;
    static Asura_Scheduler s_xBehaviourUpdateScheduler;
    static Asura_Scheduler s_xKnowledgeUpdateScheduler;
    static Axon_Move_Registry *s_pxMoveRegistry;
    static bool s_bSupportFreeMovementMoveExactlyTo;
private:
    static unsigned int s_uOutputLevel;
    static bool s_bRenderNavWPs;
    static bool s_bRenderNavLinksAll;
    static bool s_bRenderNavLinksBlocked;
    static float s_fRenderNavRangeSQ;
    static bool s_bUpdateAI;
    static bool s_bRenderScheduler;
    static Asura_Vector_2 s_xTextPosition;
};











































































// vtable: 0x019C6A34
class Axon_Move_DescNode {
public:
    // match: 0x014384E0
    Axon_Move_DescNode(const char *pzName) : m_pzMoveName(pzName) {}
    // match: 0x014385B0
    virtual ~Axon_Move_DescNode() {} // vtable +0x00
    // match: 0x01438430
    virtual const char *GetMoveName() const { return m_pzMoveName; } // vtable +0x04
    virtual Asura_Msg_Move *CreateMoveMessage() const = 0; // vtable +0x08
    virtual unsigned int GetSizeOfMoveMessage() const = 0; // vtable +0x0C
    virtual void WriteToChunkStream(Asura_Msg_Move *, Asura_Chunk_Stream &) const = 0; // vtable +0x10
    virtual void ReadFromChunkStream(Asura_Msg_Move *, Asura_Chunk_Stream &) const = 0; // vtable +0x14
    virtual unsigned int GetSizeOfChunkData(Asura_Msg_Move *) const = 0; // vtable +0x18
    virtual void ClearFlags(Asura_Msg_Move *) = 0; // vtable +0x1C
protected:
    /* 0x0004 */ const char *m_pzMoveName;
};

// vtable: 0x01A247FC
class Axon_Move_Registry {
public:
    Axon_Move_Registry();
    virtual ~Axon_Move_Registry(); // vtable +0x00
    virtual void Initialise(); // vtable +0x04
    unsigned int GetNumberOfNodes() const;
    Axon_Move_DescNode *GetMoveDescNodeByHash(const unsigned int uMoveHash);
protected:
    virtual void AddMoves(); // vtable +0x08
    static void Traverse_DeleteAll(unsigned int uHashID, Axon_Move_DescNode **ppxMoveNode);
    /* 0x0004 */ Asura_TemplateHashTree<Axon_Move_DescNode *> m_xMoveDescTree;
    static unsigned int s_uBuildNameListIndex;
};

// match: 0x0145E950
inline unsigned int Axon_System::GetOutputLevel() { return s_uOutputLevel; }
