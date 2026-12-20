#pragma once

class Asura_Entity_Renderable;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;

static const float fASURA_MAX_STOPPING_POWER = 1.0f;








































// pdbx: 0x1CB2B, 4 bytes, vtable 0x0199C39C
// vtable: 0x0199C39C
class Asura_Penetration {
public:
    // match: 0x0118B140
    Asura_Penetration() {}
    // match: 0x0118B380
    virtual ~Asura_Penetration() {} // vtable +0x00




    // match: 0x0118B190
    virtual float GetStoppingPower(unsigned int /*uMaterialResponseHashID*/) const // vtable +0x08
    {
        return fASURA_MAX_STOPPING_POWER;
    }






    // match: 0x0118B1D0
    virtual float GetStoppingPower(const Asura_LOS_OutputData &/*xOutput*/, unsigned short /*usClassification*/) const // vtable +0x04
    {
        return fASURA_MAX_STOPPING_POWER;
    }






    // match: 0x0118B210
    virtual float GetThresholdBeforeMaxDistanceKicksIn() const // vtable +0x0C
    {
        return fASURA_MAX_STOPPING_POWER;
    }
    // match: 0x0118B250
    virtual float GetMaxDistanceAfterEnvironmentImpact() const // vtable +0x10
    {
        return 1000000000.0f;
    }

    // match: 0x0118B290
    virtual unsigned int GetMaxEnvironmentLoSHits() const // vtable +0x14
    {
        return 12;
    }
    // match: 0x0118B2D0
    virtual unsigned int GetMaxEntityLoSHits() const // vtable +0x18
    {
        return 12;
    }
};

// pdbx: 0x1CB39, 1 bytes
class Asura_LOS_Penetration {
public:
    static void TestAgainstEverything(const Asura_LOS_InputData *const pxData, const Asura_Penetration &xFunctor);
    static void TestAgainstEnvironment(const Asura_LOS_InputData *const pxData, const Asura_Penetration &xFunctor);
    static int GetNumberOfHits();
    static const Asura_LOS_OutputData *GetHit(int iHitNumber);
    static float GetTotalStoppingPower(int iHitNumber);
    static float GetMaxDistance();
    static bool HasHitEntity(unsigned int uGuid);
    static void Dump();
    static void SetShouldBeRunningOnMainThread(bool);
protected:
    static bool RegisterHit(const Asura_Penetration &xFunctor, unsigned short usClassification);
private:
    static int s_iNumHits;
    static float s_fMaxDistance;
    static bool s_bShouldBeRunningOnMainThread;
};

// guess: Asura_DynamicBVH_Penetration_Functor: out-of-line functions in Asura_LOS_Penetration.cpp (6)
// pdbx: 0x21605, 16 bytes
class Asura_DynamicBVH_Penetration_Functor {
public:
    Asura_DynamicBVH_Penetration_Functor(int iLOSCounter, float fInitialMaxDistance, const Asura_Penetration &xFunctor);
    bool ShouldIgnore(const unsigned int uGuid, Asura_Entity_Renderable &xEntity) const;
    bool TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData);
    float GetInitialMaxDistance() const;
    float GetMaxDistance();
    bool ShouldStop() const;
private:
    /* 0x0000 */ const Asura_Penetration &m_xFunctor;
    /* 0x0004 */ int m_iLOSCounter;
    /* 0x0008 */ float m_fInitialMaxDistance;
    /* 0x000C */ bool m_bStop;
};
