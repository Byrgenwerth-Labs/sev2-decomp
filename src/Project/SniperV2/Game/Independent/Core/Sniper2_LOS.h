#pragma once

class Asura_Entity_Renderable;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;

// pdbx: 0x119DE, 1 bytes
class Sniper2_LOS {
public:
    class ExceptionFunctor;
    class PhysicsAndLiftsObjFunctor;
    class IgnoreRagdollsFunctor;
    class ExceptionFunctor {
    public:
        ExceptionFunctor(Asura_LOS_OutputData &xOutputData, const unsigned int uNumClassificationExceptions, const unsigned short *ausClassification, const unsigned int uNumGuidExceptions, const unsigned int *auGuid);
        bool ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const;
        bool TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData);
        float GetInitialMaxDistance();
        float GetMaxDistance();
        bool ShouldStop();
    private:
        /* 0x0000 */ Asura_LOS_OutputData &m_rxOutData;
        /* 0x0004 */ const unsigned int m_uNumClassificationExceptions;
        /* 0x0008 */ const unsigned short *const m_ausClassification;
        /* 0x000C */ const unsigned int m_uNumGuidExceptions;
        /* 0x0010 */ const unsigned int *const m_auGuid;
    };
    class PhysicsAndLiftsObjFunctor {
    public:
        PhysicsAndLiftsObjFunctor(Asura_LOS_OutputData &xOutputData, const unsigned int uNumGuidExceptions, const unsigned int *auGuid);
        bool ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const;
        bool TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData);
        float GetInitialMaxDistance();
        float GetMaxDistance();
        bool ShouldStop();
    private:
        /* 0x0000 */ Asura_LOS_OutputData &m_rxOutData;
        /* 0x0004 */ const unsigned int m_uNumGuidExceptions;
        /* 0x0008 */ const unsigned int *const m_auGuid;
    };
    class IgnoreRagdollsFunctor {
    public:
        IgnoreRagdollsFunctor(Asura_LOS_OutputData &xOutputData);
        bool ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const;
        bool TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData);
        float GetInitialMaxDistance();
        float GetMaxDistance();
        bool ShouldStop();
    private:
        /* 0x0000 */ Asura_LOS_OutputData &m_pxOutData;
    };
    static const Asura_LOS_OutputData *TestAgainstAlmostEverything(const Asura_LOS_InputData *pxInputData, const unsigned int uNumClassificationExceptions, const unsigned short *ausClassification, const unsigned int uNumGuidExceptions, const unsigned int *auGuid);
    static const Asura_LOS_OutputData *TestAgainstEnvPlusPhysicsAndLiftsObj(const Asura_LOS_InputData *pxInputDataconst, unsigned int uNumGuidExceptions, const unsigned int *auGuid);
    static const Asura_LOS_OutputData *TestAgainstPhysicsAndLiftsObjects(const Asura_LOS_InputData *pxInputDataconst, unsigned int uNumGuidExceptions, const unsigned int *auGuid);
    static const Asura_LOS_OutputData *TestAgainstEverythingBarRagdolls(const Asura_LOS_InputData *pxInputData);
    static unsigned int GetLOSTestCount();
    static void ResetLOSTestStats();
private:
    static Asura_LOS_OutputData s_xOutData;
    static unsigned int s_uLOSTestCount;
};
