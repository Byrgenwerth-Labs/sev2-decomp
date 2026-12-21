#pragma once

#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Behaviour;
class Axon_Brain;

// vtable: 0x01A1C380
class Axon_Behaviour_BTM_Sentinel : public Axon_Behaviour_BTM_Base {
public:
    enum ChildSubTreeType {
        CSTT_ENTRY = 0,
        CSTT_MAIN = 1,
        CSTT_EXIT = 2,
        CSTT_NUM_SUB_TREE_TYPES = 3,
    };
    enum State {
        ENTRY_TREE_ACTIVATE = 0,
        ENTRY_TREE_EXECUTE = 1,
        ENTRY_TREE_DEACTIVATE = 2,
        MAIN_TREE_ACTIVATE = 3,
        MAIN_TREE_EXECUTE = 4,
        MAIN_TREE_DEACTIVATE = 5,
        EXIT_TREE_ACTIVATE = 6,
        EXIT_TREE_EXECUTE = 7,
        EXIT_TREE_DEACTIVATE = 8,
        INTO_FINISHED = 9,
        FINISHED = 10,
    };
    typedef Axon_Behaviour_BTM_Base PARENT;
    Axon_Behaviour_BTM_Sentinel(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void DoUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Update(const float fTimeslice);
    virtual bool CanTerminate() const;
    virtual void RequestTerminate();



















    // match: 0x018562E0
    virtual unsigned int GetDebugTextColour() const { return 0xFFB26131; }
private:
    void FindSubTreeTypeChildren(Axon_Behaviour *&pxEntryChild, Axon_Behaviour *&pxMainChild, Axon_Behaviour *&pxExitChild) const;
    void UpdateState(const float fTimeslice);
    /* 0x0040 */ unsigned int m_uState;
    /* 0x0044 */ bool m_bTerminationRequested;
    /* 0x0045 */ bool m_bEntryTreeFailed;
    /* 0x0046 */ bool m_bMainTreeFailed;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
