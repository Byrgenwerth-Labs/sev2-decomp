#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
namespace Asura_Navigation { class Sniper2_BreadthFirst_PositionSelector_Functor; }
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// pdbx: 0x16FCF, 72 bytes, vtable 0x019CF6B8
class Sniper2_Behaviour_BTC_CanChoosePosition : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Sniper2_Behaviour_BTC_CanChoosePosition(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
    virtual Axon_Project_Brain &GetActorBrain(); // vtable +0x7C
    /* 0x0044 */ Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor *m_pxSearchFunctor;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
};
