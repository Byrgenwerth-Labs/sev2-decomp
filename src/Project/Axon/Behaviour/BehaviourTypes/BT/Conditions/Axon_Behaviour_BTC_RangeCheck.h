#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// vtable: 0x01A19878
class Axon_Behaviour_BTC_RangeCheck : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_RangeCheck(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    enum RangeCheckMode {
        RCM_LOWER_THAN = 0,
        RCM_BETWEEN = 1,
        RCM_HIGHER_THAN = 2,
        RCM_END_ENUM = 3,
    };
    enum RangeCheckShape {
        RCS_SPHERE = 0,
        RCS_CYLINDER = 1,
        RCS_END_ENUM = 2,
    };
    static const char *s_aszRangeCheckModeStrings[3];
    static const char *s_aszRangeCheckShapeStrings[2];
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
