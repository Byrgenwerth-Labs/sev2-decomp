#pragma once

#include "Core/Asura_Multithread.h"

template <typename T> class Asura_LockFreePipe;
class Asura_Task;

class Asura_Task_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void SubmitTask(Asura_Task *);
    static unsigned int GetNumberOfWorkerThreads();
    // match: 0x00CF9EA0
    // Asura_Task_System::IsShuttingDown
    static bool IsShuttingDown() { return s_bTerminateThreads; }

    // match: 0x00CFA760
    // Asura_Task_System::SetExclusiveMode
    static void SetExclusiveMode(bool bMode) { s_bExclusiveMode = bMode; }
private:
    static void WorkerThreadFunction(const void *);
    static Asura_LockFreePipe<Asura_Task *> *s_pxPipe;
    static Asura_Semaphore *s_pxThreadsTerminated;
    static unsigned int s_uNumberOfWorkerThreads;
    static volatile bool s_bTerminateThreads;
    static bool s_bExclusiveMode;
};






































// vtable: 0x0193AEE4
// Asura_Task vtable 0x0193AEE4: MATCH per-unit, not claimed because gate.c splices _purecall differently
class Asura_Task {
public:
    // match: 0x00CF9A50
    // Asura_Task::Asura_Task
    Asura_Task()
        : m_bTerminate(false)
        , m_uActiveSubmissions(0)
    {
        const unsigned int uNumberOfThreads = Asura_Task_System::GetNumberOfWorkerThreads();
        m_uNumberOfThreadsToUse = uNumberOfThreads;
        if (uNumberOfThreads)
        {
            m_pxTaskFinished = new Asura_Semaphore("AsuraTaskFinished", 0, uNumberOfThreads);
        }
        else
        {
            m_pxTaskFinished = NULL;
        }
    }
    // match: 0x00CF9BC0
    // Asura_Task::~Asura_Task
    virtual ~Asura_Task()
    {
        delete m_pxTaskFinished;
    }
    // match: 0x00CFA7A0
    // Asura_Task::SubmitTask
    void SubmitTask()
    {
        Asura_Task_System::SubmitTask(this);
    }
    // match: 0x00CF9D40
    // Asura_Task::YieldUntilTaskFinished
    void YieldUntilTaskFinished()
    {
        if (!m_uActiveSubmissions)
        {
            return;
        }

        if (!GetShouldTerminate())
        {
            DoTaskCallback();
        }

        if (m_pxTaskFinished)
        {
            for (unsigned int uThread = 0; uThread < m_uActiveSubmissions; uThread++)
            {
                m_pxTaskFinished->Wait();
            }
        }

        m_uActiveSubmissions = 0;
    }

    // match: 0x00CF9E10
    // Asura_Task::GetShouldTerminate
    bool GetShouldTerminate() const { return m_bTerminate || Asura_Task_System::IsShuttingDown(); }
    // match: 0x00CFB5A0
    // Asura_Task::GetNumberOfThreadsToUse
    unsigned int GetNumberOfThreadsToUse() const { return m_uNumberOfThreadsToUse; }
protected:
    // match: 0x00CF9EE0
    // Asura_Task::SetShouldTerminate
    void SetShouldTerminate() { m_bTerminate = true; }
    // match: 0x00CFA2E0
    // Asura_Task::SetNumberOfThreadsToUse
    void SetNumberOfThreadsToUse(unsigned int uThreads)
    {
        m_uNumberOfThreadsToUse = uThreads;
    }
private:
    friend class Asura_Task_System;
    virtual void DoTaskCallback() = 0;
    virtual void OnSubmissionCallback() = 0;
    volatile bool m_bTerminate;
    volatile unsigned int m_uActiveSubmissions;
    Asura_Semaphore *m_pxTaskFinished;
    unsigned int m_uNumberOfThreadsToUse;
};
