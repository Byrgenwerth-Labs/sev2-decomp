#pragma once

#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"

class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTC_Condition: out-of-line functions in Axon_Behaviour_BTC_Condition.cpp (17)
// pdbx: 0x5201, 68 bytes, vtable 0x01A18250
class Axon_Behaviour_BTC_Condition : public Axon_Behaviour_BTC_Base {
public:
    enum Compare {
        COMPARE_NONE = 0,
        OBJECT_IS_SET = 1,
        OBJECT_IS_UNSET = 2,
        BOOL_IS_TRUE = 3,
        BOOL_IS_FALSE = 4,
        LESS_THAN = 5,
        LESS_OR_EQUAL = 6,
        EQUAL_TO = 7,
        GREATER_OR_EQUAL = 8,
        GREATER_THAN = 9,
        NOT_EQUAL_TO = 10,
        COMPARE_END_ENUM = 11,
    };
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_Condition(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    static bool IsBinaryCompareType(int iCompareType);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
public:
    typedef bool (__thiscall Axon_Behaviour_BTC_Condition::*EvalCompFuncPtr)(const Asura_Any_Type &, const Asura_Any_Type &);
private:
    static bool (__thiscall Axon_Behaviour_BTC_Condition::*const s_apfnCompareEvaluateFunc[11])(const Asura_Any_Type &, const Asura_Any_Type &);
    bool EvalObjectIsSet(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalObjectIsUnset(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalBoolIsTrue(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalBoolIsFalse(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalLessThan(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalLessOrEqual(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalEqualTo(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalGreaterOrEqual(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalGreaterThan(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    bool EvalNotEqualTo(const Asura_Any_Type &xLHSValue, const Asura_Any_Type &xRHSValue);
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// guess: Axon_Behaviour_BTC_ExprCondition: out-of-line functions in Axon_Behaviour_BTC_Condition.cpp (6)
// pdbx: 0x5213, 68 bytes, vtable 0x01A183D8
class Axon_Behaviour_BTC_ExprCondition : public Axon_Behaviour_BTC_Base {
public:
    typedef Axon_Behaviour_BTC_Base PARENT;
    Axon_Behaviour_BTC_ExprCondition(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext);
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
