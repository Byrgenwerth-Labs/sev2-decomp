#pragma once

#include "Core/Asura_Platform_MultithreadTypes.h"

enum ASURA_MULTITHREAD_STACK_SIZE {
    ASURA_MULTITHREAD_STACK_SIZE_SMALL = 0,
    ASURA_MULTITHREAD_STACK_SIZE_MEDIUM = 1,
    ASURA_MULTITHREAD_STACK_SIZE_LARGE = 2,
    ASURA_MULTITHREAD_STACK_NUM_SIZES = 3,
};

class Asura_Thread_System {
public:
    // match: 0x00CFB0A0
    // Asura_Thread_System::GetNumHardwareThreads
    static unsigned int GetNumHardwareThreads() { return Platform_GetNumHardwareThreads(); }

    // match: 0x00CE8B60
    // Asura_Thread_System::CreateThread
    static bool CreateThread(const char *szThreadName, void (__cdecl *pfnThreadFunc)(const void *), const void *pUserData, ASURA_MULTITHREAD_STACK_SIZE eStackSize)
    {
        return Platform_CreateThread(szThreadName, pfnThreadFunc, pUserData, eStackSize);
    }

    static void TerminateCurrentThread();
    static void ForceMainThreadShutdown();

    // match: 0x00D81120
    // Asura_Thread_System::CheckForMainThreadForcedShutDown
    static void CheckForMainThreadForcedShutDown()
    {
        if (s_bMainThreadShuttingDown)
        {
            if (!IsMainThread())
            {
                Platform_TerminateCurrentThread();
            }
        }
    }

    // match: 0x00CF79B0
    // Asura_Thread_System::YieldCurrentThread
    static void YieldCurrentThread() { Platform_YieldCurrentThread(); }
    // match: 0x00CE8670
    // Asura_Thread_System::DelayCurrentThread
    static void DelayCurrentThread(float fTimeInSeconds, bool bAllowCallbacks) { Platform_DelayCurrentThread(fTimeInSeconds, bAllowCallbacks); }

    enum {
        DELAY_DONT_ALLOW_CALLBACKS = 0,
        DELAY_ALLOW_CALLBACKS = 1,
    };

    static bool IsMainThread();

    // match: 0x00B47360
    // Asura_Thread_System::GetCurrentThreadID
    static unsigned int GetCurrentThreadID() { return Platform_GetCurrentThreadID(); }
    // match: 0x00B41B50
    // Asura_Thread_System::GetInvalidThreadID
    static unsigned int GetInvalidThreadID() { return Platform_GetInvalidThreadID(); }

    static void RedefineStackSize(const ASURA_MULTITHREAD_STACK_SIZE, const unsigned int);

private:
    static unsigned int Platform_GetNumHardwareThreads();
    static bool Platform_CreateThread(const char *, void (__cdecl *)(const void *), const void *, const ASURA_MULTITHREAD_STACK_SIZE);
    static void Platform_TerminateCurrentThread();
    static void Platform_YieldCurrentThread();
    static void Platform_DelayCurrentThread(float, bool);
    static unsigned int Platform_GetCurrentThreadID();
    static unsigned int Platform_GetInvalidThreadID();
    static bool s_bMainThreadShuttingDown;
    static unsigned int s_auStackSizes[3];
};


















































class Asura_Mutex : public Asura_Platform_MutexData {
public:
    // match: 0x00B41A80
    // Asura_Mutex::Asura_Mutex
    Asura_Mutex()
    {
        m_uLockCount = 0;
        m_xLockOwnerThreadID = Asura_Thread_System::GetInvalidThreadID();
    }
    // match: 0x00B472C0
    // Asura_Mutex::Lock
    void Lock()
    {
        const unsigned int xThisThreadID = Asura_Thread_System::GetCurrentThreadID();
        if (m_xLockOwnerThreadID == xThisThreadID)
        {
            m_uLockCount++;
        }
        else
        {
            Platform_Lock();
            m_xLockOwnerThreadID = xThisThreadID;
            m_uLockCount++;
        }
    }
    // match: 0x00B473B0
    // Asura_Mutex::Unlock
    void Unlock()
    {
        ASURA_ASSERT(m_uLockCount, "mutex not locked, mismatched lock/unlock calls?");
        if (!m_uLockCount)
        {
            return;
        }

        ASURA_ASSERT(m_xLockOwnerThreadID == Asura_Thread_System::GetCurrentThreadID(), "mutex unlock called by different thread to locking thread");

        m_uLockCount--;
        if (!m_uLockCount)
        {
            m_xLockOwnerThreadID = Asura_Thread_System::GetInvalidThreadID();
            Platform_Unlock();
        }
    }
    int MultiUnlock();
    void MultiLock(int);
private:
    void Platform_Lock();
    void Platform_Unlock();
    volatile unsigned int m_xLockOwnerThreadID;
    volatile unsigned int m_uLockCount;
};

class Asura_Semaphore : public Asura_Platform_Semaphore {
public:
    // match: 0x00CE8BC0
    // Asura_Semaphore::Asura_Semaphore
    Asura_Semaphore(const char *szName, unsigned int uInitialCount, unsigned int uMaxCount)
        : Asura_Platform_Semaphore(szName, uInitialCount, uMaxCount)
    {
        m_szName = szName;
    }
    // match: 0x00CE86D0
    // Asura_Semaphore::Wait
    void Wait()
    {
        Platform_Wait();
    }
    // match: 0x00CE9FA0
    // Asura_Semaphore::TryWait
    bool TryWait()
    {
        return Platform_TryWait();
    }
    // match: 0x00CE8720
    // Asura_Semaphore::Signal
    bool Signal()
    {
        return Platform_Signal();
    }
    // match: 0x013EE760
    // Asura_Semaphore::GetName
    const char *GetName() const { return m_szName; }
private:
    void Platform_Wait();
    bool Platform_TryWait();
    bool Platform_Signal();
    const char *m_szName;
};
