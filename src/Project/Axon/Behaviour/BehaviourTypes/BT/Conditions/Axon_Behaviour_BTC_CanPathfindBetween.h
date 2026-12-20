#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"
#include "Collections/Deprecated/Asura_LinkList.h"

class Asura_Chunk_Stream;
namespace Asura_Navigation { class FromToPathFindFunctor; }
namespace Asura_Navigation { struct PathPoint; }
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTC_CanPathfindBetween: out-of-line functions in Axon_Behaviour_BTC_CanPathfindBetween.cpp (11)
// pdbx: 0x51C5, 100 bytes, vtable 0x01A17DD8
class Axon_Behaviour_BTC_CanPathfindBetween : public Axon_Behaviour_BTC_Base {
public:
    enum State {
        STATE_WAITING = 0,
        STATE_SEARCHING = 1,
    };
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_CanPathfindBetween(Axon_Brain &xBrain);
    virtual ~Axon_Behaviour_BTC_CanPathfindBetween();
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PostLoadInitialise();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual void Deactivate();
    virtual bool CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
private:
    void SwitchToState(const unsigned int uNextState);
    bool InitialiseSearch(Asura_Navigation::FromToPathFindFunctor &xFTFunctor, Asura_LinkList<Asura_Navigation::PathPoint> &xPath);
public:
private:
    /* 0x0044 */ unsigned int m_uState;
    /* 0x0048 */ float m_fStateTimer;
    /* 0x004C */ Asura_Navigation::FromToPathFindFunctor *m_pxFTFunctor;
    /* 0x0050 */ unsigned int m_uPathConnectionGeneration;
    /* 0x0054 */ Asura_LinkList<Asura_Navigation::PathPoint> m_xPath;
    /* 0x0060 */ bool m_bHaveEverCheckedPath;
    /* 0x0061 */ bool m_bPathFound;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
