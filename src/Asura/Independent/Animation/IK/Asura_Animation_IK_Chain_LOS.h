#pragma once

#include "Animation/IK/Asura_Animation_IK_Chain.h"
#include "Core/Asura_LOS.h"
#include "Entity/Asura_Entity_System.h"

class Asura_AVector3;
class Asura_Entity_Renderable;
























// vtable: 0x01922BC4
class Asura_Animation_IK_Chain_LOS : public Asura_Animation_IK_Chain {
public:
    Asura_Animation_IK_Chain_LOS(const unsigned int uNumBones, const Asura_AVector3 &xLocalLOSDirection);
    Asura_Animation_IK_Chain_LOS(const int *piBoneIDs, const int *piTwistBoneIDs, const Asura_AVector3 &xLocalLOSDirection);
    virtual ~Asura_Animation_IK_Chain_LOS();





    // match: 0x0175B910
    void SetLocalLOSDirection(const Asura_AVector3 &xLocalLOSDirection) { m_xLOSDirection = xLocalLOSDirection; m_bLosDirectionInObjectSpace = true; }
    void SetCosMaxAngleOfSurfaceToConsider(float fCosAngle) { m_fCosMaxAngleOfSurfaceToConsider = fCosAngle; } // match: 0x0175B1A0
    void SetWorldSpaceLOSDirection(const Asura_AVector3 &);
    void SetTestAgainstEverything(const unsigned int uEntityToIgnore) { m_xLOSInputData.m_uEntityToIgnore = uEntityToIgnore; m_bTestAgainstEverything = true; } // match: 0x0175B1F0
    void SetExclusionLists(const unsigned int uNumClassificationExceptions, const unsigned short *ausClassification, const unsigned int uNumGuidExceptions, const unsigned int *auGuid) { m_xExclusionFunctor.SetExclusionLists(uNumClassificationExceptions, ausClassification, uNumGuidExceptions, auGuid); } // match: 0x0175B250
    void SetLOSFlags(const unsigned int, const unsigned int);
    // match: 0x00BDE810
    void SetLockTargetAnimFlag(const int iFlag) { m_iLockTargetFlag = iFlag; }
    // match: 0x01760330
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    // Asura_Animation_IK_Chain_LOS::SetLOSFunctor
    template<class T>
    void SetLOSFunctor(T *const pxLOSFunctor) { delete m_pxExternalLOSFunctorWrapper; m_pxExternalLOSFunctorWrapper = new TLOSFunctorWrapper<T>(pxLOSFunctor); }
    const Asura_LOS_InputData &GetLOSInputData() const;
    const Asura_LOS_OutputData &GetLOSOutputData() const;
    unsigned int GetLOSDataFrameStamp() const;
    static void AddConsoleVars();
protected:
    virtual bool CalculateTarget();
public:
    typedef Asura_Animation_IK_Chain PARENT;
    class ExceptionFunctor {
    public:
        // match: 0x00BD4CE0
        ExceptionFunctor(Asura_LOS_OutputData &xOutputData)
            : m_rxOutData(xOutputData), m_uNumClassificationExceptions(0), m_ausClassification(NULL), m_uNumGuidExceptions(0), m_auGuid(NULL)
        {}

        // match: 0x0175B2C0
        // Asura_Animation_IK_Chain_LOS::ExceptionFunctor::SetExclusionLists
        void SetExclusionLists(const unsigned int uNumClassificationExceptions, const unsigned short *ausClassification, const unsigned int uNumGuidExceptions, const unsigned int *auGuid)

        { m_uNumClassificationExceptions = uNumClassificationExceptions; m_ausClassification = ausClassification; m_uNumGuidExceptions = uNumGuidExceptions; m_auGuid = auGuid; }
        bool ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const;
        bool TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData);
        // match: 0x00BD6A50
        float GetInitialMaxDistance() { return m_rxOutData.m_fDistanceToIntersection; }
        float GetMaxDistance() { return m_rxOutData.m_fDistanceToIntersection; } // match: 0x00BD6A90
        bool ShouldStop() { return false; } // match: 0x00BD6AD0
    private:
        /* 0x0000 */ Asura_LOS_OutputData &m_rxOutData;
        /* 0x0004 */ unsigned int m_uNumClassificationExceptions;
        /* 0x0008 */ const unsigned short *m_ausClassification;
        /* 0x000C */ unsigned int m_uNumGuidExceptions;
        /* 0x0010 */ const unsigned int *m_auGuid;
    };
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



    // vtable: 0x01A0B754
    class TLOSFunctorWrapperBase {
    public:
        // match: 0x01760680
        // Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapperBase::~TLOSFunctorWrapperBase
        virtual ~TLOSFunctorWrapperBase() { } // vtable +0x00
        virtual void TestEntitiesWithLOSFunctor(Asura_LOS_InputData &, Asura_LOS_OutputData &) = 0; // vtable +0x04
    };
    // vtable: 0x01A0B748
    template<class T> class TLOSFunctorWrapper : public TLOSFunctorWrapperBase {
    public:

        // match: 0x01760450
        TLOSFunctorWrapper(T *const pxFunctor) : m_pxFunctor(pxFunctor) { }
        virtual ~TLOSFunctorWrapper() { delete m_pxFunctor; } // match: 0x01760600
        virtual void TestEntitiesWithLOSFunctor(Asura_LOS_InputData &xLOSInputData, Asura_LOS_OutputData &xLOSOutputData)
        {
            m_pxFunctor->SetOutputData(xLOSOutputData);
            Asura_Entity_System::TestEntitiesWithLOSFunctor(&xLOSInputData, *m_pxFunctor);
        }
    private:
        /* 0x0004 */ T *m_pxFunctor;
    };
    /* 0x01CC */ Asura_Animation_IK_Chain_LOS::TLOSFunctorWrapperBase *m_pxExternalLOSFunctorWrapper;
};
