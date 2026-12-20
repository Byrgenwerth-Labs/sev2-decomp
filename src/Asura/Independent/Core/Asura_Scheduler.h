#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Deprecated/Asura_List.h"

template <typename T1, typename T2> class Asura_Callback_Base_1Arg;
class Asura_ResizingMempool;
class Asura_Vector_2;

// pdbx: 0x3AAE, 12 bytes
class Asura_SampleStats {
public:
    Asura_SampleStats();
    void Reset();
    unsigned int GetNumSamples() const;
    float GetMean() const;
    float GetStdDev() const;
private:
    /* 0x0000 */ unsigned int m_uNumSamples;
    /* 0x0004 */ float m_fA;
    /* 0x0008 */ float m_fQ;
};

// pdbx: 0x3AD1, 128 bytes
class Asura_Scheduler {
public:
    struct QueueEntry {
        static int Compare(const Asura_Scheduler::QueueEntry &xOne, const Asura_Scheduler::QueueEntry &xTwo);
        /* 0x0000 */ int m_iHandle;
        /* 0x0004 */ Asura_Callback_Base_1Arg<void,float> *m_pxCallback;
        /* 0x0008 */ float m_fScaledUpdatePeriod;
        /* 0x000C */ bool m_bUpdatePeriodHasChanged;
        /* 0x0010 */ float m_fLastScaledExecutionTime;
        /* 0x0014 */ float m_fNextScaledExecutionTime;
        /* 0x0018 */ float m_fAvInFrameExecutionTime;
        /* 0x001C */ unsigned int m_uNumExecutions;
    };
    Asura_Scheduler();
    ~Asura_Scheduler();
    void ResetUpdateStatistics();
    void Update();
    void SetMaxPerFrameExecutionTime(const float fTime);
    int RegisterCallback(const float fUpdatePeriod, const Asura_Callback_Base_1Arg<void,float> *pxCallback);
    void SetUpdatePeriodForCallback(const int iHandle, const float fUpdatePeriod);
    void RequestUpdateCallback(const int iHandle);
    void UnregisterCallback(const int iHandle);
    void RenderDebugInfo(Asura_Vector_2 &xTextPosition);
    void SetPerFrameLogFile(const char *szPerFrameLogFile);
    static void Initialise();
    static void Shutdown();
private:
    void ExecuteTaskAndUpdateStats(Asura_Scheduler::QueueEntry *pxTask, const float fInitialInFrameTimeThisIteration, const float fInitialScaledTimeThisIteration);
    static void *AllocateFromQueueListNodeMempool();
    static void DeallocateToQueueListNodeMempool(void *pMemory);
    /* 0x0000 */ float m_fMaxPerFrameTime;
    /* 0x0004 */ int m_iNextHandle;
    /* 0x0008 */ bool m_bMidUpdate;
    /* 0x000C */ float m_fPrevInitialScaledTime;
    /* 0x0010 */ float m_fAvScaledUpdatePeriod;
    /* 0x0014 */ unsigned int m_uNumUpdates;
    /* 0x0018 */ Asura_List<Asura_Scheduler::QueueEntry> m_xQueue;
    /* 0x0024 */ Asura_List<Asura_Scheduler::QueueEntry> m_xToBeRegistered;
public:
    typedef Asura_Collection_Vector<int> HandleVector;
private:
    /* 0x0030 */ Asura_Collection_Vector<int> m_xToBeUnregistered;
    /* 0x0040 */ Asura_Collection_Vector<int> m_xToBeUpdated;
    /* 0x0050 */ Asura_SampleStats m_xAvExecutionPeriodFraction;
    /* 0x005C */ Asura_SampleStats m_xAvPerFrameTime;
    /* 0x0068 */ Asura_SampleStats m_xAvTasksPerFrame;
    /* 0x0074 */ const char *m_szPerFrameLogFile;
    /* 0x0078 */ char *m_szAccumulatedLog;
    /* 0x007C */ unsigned int m_uAccumulatedLogLength;
    void __cdecl AddToSchedulerLog(const char *szFormat, ...);
    void FlushSchedulerLog(bool bLeaveEmpty);
    static Asura_ResizingMempool s_xListNodeMempool;
    static Asura_ResizingMempool s_xQueueEntryMempool;
    static Asura_ResizingMempool s_xCallbackMempool;
};
