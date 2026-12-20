#pragma once

#include "Animation/IK/Asura_Animation_IK_Chain.h"
#include "Core/Asura_LOS.h"

class Asura_AVector3;
class Asura_Entity_Renderable;

// vtable: 0x01922BC4
class Asura_Animation_IK_Chain_LOS : public Asura_Animation_IK_Chain {
public:
    class ExceptionFunctor;
    class TLOSFunctorWrapperBase;
    class ExceptionFunctor {
    public:
        ExceptionFunctor(Asura_LOS_OutputData &xOutputData);
        void SetExclusionLists(const unsigned int uNumClassificationExceptions, const unsigned short *ausClassification, const unsigned int uNumGuidExceptions, const unsigned int *auGuid);
        bool ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const;
        bool TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData);
        float GetInitialMaxDistance();
        float GetMaxDistance();
        bool ShouldStop();
    private:
        /* 0x0000 */ Asura_LOS_OutputData &m_rxOutData;
        /* 0x0004 */ unsigned int m_uNumClassificationExceptions;
        /* 0x0008 */ const unsigned short *m_ausClassification;
        /* 0x000C */ unsigned int m_uNumGuidExceptions;
        /* 0x0010 */ const unsigned int *m_auGuid;
    };
    class TLOSFunctorWrapperBase {
    public:
        virtual ~TLOSFunctorWrapperBase(); // vtable +0x00
        virtual void TestEntitiesWithLOSFunctor(Asura_LOS_InputData &, Asura_LOS_OutputData &) = 0; // vtable +0x04
    };
    Asura_Animation_IK_Chain_LOS(const unsigned int uNumBones, const Asura_AVector3 &xLocalLOSDirection);
    Asura_Animation_IK_Chain_LOS(const int *piBoneIDs, const int *piTwistBoneIDs, const Asura_AVector3 &xLocalLOSDirection);
    virtual ~Asura_Animation_IK_Chain_LOS();
    void SetLocalLOSDirection(const Asura_AVector3 &xLocalLOSDirection);
    void SetCosMaxAngleOfSurfaceToConsider(float fCosAngle);
    void SetWorldSpaceLOSDirection(const Asura_AVector3 &);
    void SetTestAgainstEverything(const unsigned int uEntityToIgnore);
    void SetExclusionLists(const unsigned int uNumClassificationExceptions, const unsigned short *ausClassification, const unsigned int uNumGuidExceptions, const unsigned int *auGuid);
    void SetLOSFlags(const unsigned int, const unsigned int);
    // match: 0x00BDE810
    void SetLockTargetAnimFlag(const int iFlag) { m_iLockTargetFlag = iFlag; }
    const Asura_LOS_InputData &GetLOSInputData() const;
    const Asura_LOS_OutputData &GetLOSOutputData() const;
    unsigned int GetLOSDataFrameStamp() const;
    static void AddConsoleVars();
protected:
    virtual bool CalculateTarget();
public:
    typedef Asura_Animation_IK_Chain PARENT;
private:
    /* 0x0110 */ Asura_Animation_IK_Chain_LOS::ExceptionFunctor m_xExclusionFunctor;
    /* 0x0130 */ Asura_AVector3 m_xLOSDirection;
    /* 0x0140 */ Asura_Vector_3 m_xLastLOSOrigin;
    /* 0x014C */ Asura_Vector_3 m_xLastAnimPosition;
    /* 0x0158 */ bool m_bTestAgainstEverything;
    /* 0x0159 */ bool m_bLosDirectionInObjectSpace;
    /* 0x015C */ Asura_LOS_InputData m_xLOSInputData;
    /* 0x0194 */ Asura_LOS_OutputData m_xLOSOutputData;
    /* 0x01BC */ unsigned int m_uLOSDataFrameStamp;
    /* 0x01C0 */ int m_iLockTargetFlag;
    /* 0x01C4 */ float m_fCosMaxAngleOfSurfaceToConsider;
    /* 0x01C8 */ float m_fLastLOSDistToInt;
public:
private:
    /* 0x01CC */ Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapperBase *m_pxExternalLOSFunctorWrapper;
};




// match: 0x00BD4CE0
inline Asura_Animation_IK_Chain_LOS::ExceptionFunctor::ExceptionFunctor(Asura_LOS_OutputData &xOutputData)
    : m_rxOutData(xOutputData), m_uNumClassificationExceptions(0), m_ausClassification(NULL), m_uNumGuidExceptions(0), m_auGuid(NULL)
{}

// match: 0x00BD6A50
inline float Asura_Animation_IK_Chain_LOS::ExceptionFunctor::GetInitialMaxDistance() { return m_rxOutData.m_fDistanceToIntersection; }
// match: 0x00BD6A90
inline float Asura_Animation_IK_Chain_LOS::ExceptionFunctor::GetMaxDistance() { return m_rxOutData.m_fDistanceToIntersection; }
// match: 0x00BD6AD0
inline bool Asura_Animation_IK_Chain_LOS::ExceptionFunctor::ShouldStop() { return false; }
