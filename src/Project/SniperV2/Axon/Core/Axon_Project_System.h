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
    typedef Asura_Collection_LinkedList<Axon_Project_Sound_Registry::ProjectSoundEntry *> EntryCollection;
    Axon_Project_Sound_Registry();
    virtual ~Axon_Project_Sound_Registry();
    virtual void Initialise();
    virtual void Update();
    virtual void Shutdown();
    virtual void RegisterSound(const unsigned int uSourceGuid, const unsigned int uClassification, const Asura_Vector_3 &xPosition, const float fRange, const unsigned int uSoundType, const unsigned int uProjectData);
    virtual void Clear();
    void RegisterProjectSound(const unsigned int uSourceGuid, const unsigned int uClassification, const Asura_Vector_3 &xPosition, const float fRange, const unsigned int uSoundType, const unsigned int uProjectData, const unsigned int uActualEntity);
    const Asura_Collection_LinkedList<Axon_Project_Sound_Registry::ProjectSoundEntry *> &GetEntries() const;
protected:
    /* 0x0018 */ Asura_Collection_LinkedList<Axon_Project_Sound_Registry::ProjectSoundEntry *> m_xEntries;
};

// vtable: 0x019C6E70
class Axon_Project_System : public Axon_System { friend class Axon_System; // guess: Axon_System::Project_CreateAxonSystem constructs this protected constructor's class
public:
    typedef Axon_System PARENT;
    static void RegisterSound(const unsigned int uSourceGuid, const Asura_Vector_3 *pxPosition, const unsigned int uSoundType, const float fSoundRange);
    static float GetFootstepSoundRangeLow();
    static float GetFootstepSoundRangeMed();
    static float GetFootstepSoundRangeHigh();
    static float GetFullMaskSoundTimeOut();
    static bool ShouldRenderActorKnowledge(const unsigned int uOwnerGuid);
    static void SetRenderAll(bool bEnable);
    static bool GetRenderCollisionAvoidance();
    static bool GetRenderAnimation();
    static void SetRenderAnimation(bool bEnabled);
    static void UpdateCoverHeightValues();
    static Axon_Project_Sound_Registry *GetProjectSoundRegistry();
    static Asura_Scheduler &GetCollisionUpdateScheduler();
protected:
    Axon_Project_System();
    virtual ~Axon_Project_System();
    virtual void InitialiseThis();
    virtual void PostLoadInitialiseThis();
    virtual void ShutdownThis();
    virtual void UpdateThis();
    virtual Axon_Sound_Registry *CreateSoundRegistry();
    virtual Axon_Move_Registry *CreateMoveRegistry();
    void InitFromBlueprints();
    void UpdateSoundMaskingTimer();
    static unsigned int GetNextUniqueSoundID();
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
















































// match: 0x0146EE40
inline bool Axon_Project_System::GetRenderCollisionAvoidance() { return Axon_Project_System::s_bRenderCollisionAvoidance; }

// match: 0x0143A0E0
inline Axon_Project_Sound_Registry::~Axon_Project_Sound_Registry() { }

// match: 0x0143A800
inline Axon_Project_System::Axon_Project_System() { }

// match: 0x0143A9D0
inline Axon_Project_System::~Axon_Project_System() { }

// match: 0x0143CFB0
inline Axon_Project_Sound_Registry *Axon_Project_System::GetProjectSoundRegistry() { return static_cast<Axon_Project_Sound_Registry *>(Axon_System::s_pxSoundRegistry); }

// match: 0x0143CFF0
inline unsigned int Axon_Project_System::GetNextUniqueSoundID() { return Axon_Project_System::s_uNextUniqueSoundID++; }
