#pragma once

#include "Collections/Asura_Collection_LinkedList.h"
#include "Core/Axon_Sound_Registry.h"
#include "Core/Axon_System.h"

class Asura_Scheduler;
class Asura_Vector_3;











































// vtable: 0x019C6C84
class Axon_Project_Sound_Registry : public Axon_Sound_Registry {
public:
    class ProjectSoundEntry {
    public:
        /* 0x0000 */ unsigned int m_uSourceGuid;
        /* 0x0004 */ unsigned int m_uClassification;
        /* 0x0008 */ Asura_Vector_3 m_xPosition;
        /* 0x0014 */ float m_fRange;
        /* 0x0018 */ unsigned int m_uSoundType;
        /* 0x001C */ float m_fLifeTime;
        /* 0x0020 */ unsigned int m_uProjectData;
        /* 0x0024 */ unsigned int m_uActualEntity;
        ProjectSoundEntry();
    };
    typedef Axon_Sound_Registry PARENT;
    typedef Asura_Collection_LinkedList<ProjectSoundEntry *> EntryCollection;
    Axon_Project_Sound_Registry();
    // match: 0x0143A0E0
    virtual ~Axon_Project_Sound_Registry() { }
    virtual void Initialise();
    virtual void Update();
    virtual void Shutdown();






    // match: 0x01439FD0
    virtual void RegisterSound(const unsigned int uSourceGuid, const unsigned int uClassification, const Asura_Vector_3 &xPosition, const float fRange, const unsigned int uSoundType, const unsigned int uProjectData)
    {
        ASURA_ASSERT(0, "Should be calling RegisterProjectSound\n");
    }
    virtual void Clear();
    void RegisterProjectSound(const unsigned int uSourceGuid, const unsigned int uClassification, const Asura_Vector_3 &xPosition, const float fRange, const unsigned int uSoundType, const unsigned int uProjectData, const unsigned int uActualEntity);








    // match: 0x014C7EC0
    const EntryCollection &GetEntries() const { return m_xEntries; }
protected:
    /* 0x0018 */ Asura_Collection_LinkedList<ProjectSoundEntry *> m_xEntries;
};







// vtable: 0x019C6E70
class Axon_Project_System : public Axon_System {
    friend class Axon_System; // guess: Axon_System::Project_CreateAxonSystem constructs this class, whose constructor is protected
public:
    typedef Axon_System PARENT;
    static void RegisterSound(const unsigned int uSourceGuid, const Asura_Vector_3 *pxPosition, const unsigned int uSoundType, const float fSoundRange);
    static float GetFootstepSoundRangeLow();
    // match: 0x015830B0
    static float GetFootstepSoundRangeMed() { return s_fFootstepSoundRangeMed; }
    // match: 0x015830F0
    static float GetFootstepSoundRangeHigh() { return s_fFootstepSoundRangeHigh; }
    static float GetFullMaskSoundTimeOut();


    // match: 0x0145E990
    static bool ShouldRenderActorKnowledge(const unsigned int uOwnerGuid) { return uOwnerGuid == s_uRenderActorKnowledgeGuid; }
    static void SetRenderAll(bool bEnable) { s_bRenderAllVar = bEnable; } // match: 0x014E9B30
    // match: 0x0146EE40
    static bool GetRenderCollisionAvoidance() { return s_bRenderCollisionAvoidance; }






    // match: 0x0145E9E0
    static bool GetRenderAnimation() { return s_bRenderAnimationVar; }

    static void SetRenderAnimation(bool bEnabled) { s_bRenderAnimationVar = bEnabled; } // match: 0x014E9B70
    static void UpdateCoverHeightValues();


    // match: 0x0143CFB0
    static Axon_Project_Sound_Registry *GetProjectSoundRegistry() { return static_cast<Axon_Project_Sound_Registry *>(s_pxSoundRegistry); }
    // match: 0x01451A40
    static Asura_Scheduler &GetCollisionUpdateScheduler() { return s_xCollisionUpdateScheduler; }
protected:
    // match: 0x0143A800
    Axon_Project_System() { }
    // match: 0x0143A9D0
    virtual ~Axon_Project_System() { }
    virtual void InitialiseThis();
    virtual void PostLoadInitialiseThis();
    virtual void ShutdownThis();
    virtual void UpdateThis();
    virtual Axon_Sound_Registry *CreateSoundRegistry();
    virtual Axon_Move_Registry *CreateMoveRegistry();
    void InitFromBlueprints();
    void UpdateSoundMaskingTimer();


    // match: 0x0143CFF0
    static unsigned int GetNextUniqueSoundID() { return s_uNextUniqueSoundID++; }
    virtual void RenderScheduler();
    virtual void ResetSchedulerStatistics();
private:
    static bool s_bRenderCollisionAvoidance;
    static bool s_bRenderAllVar;
    static bool s_bRenderAnimationVar;
    static float s_fFootstepSoundRangeLow;
    static float s_fFootstepSoundRangeMed;
    static float s_fFootstepSoundRangeHigh;
    static unsigned int s_uRenderActorKnowledgeGuid;
    static float s_fTimeSinceLastFullMaskSound;
    static float s_fFullMaskSoundTimeOut;
    static float s_fSoundTimeOutDiscrepancyForHUD;
    static unsigned int s_uNextUniqueSoundID;
    static Asura_Scheduler s_xCollisionUpdateScheduler;
};
