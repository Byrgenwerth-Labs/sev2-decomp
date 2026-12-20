#include "Core/Asura_Multithread.h"
#include "Core/Asura_Core.h"
#include <process.h>

// data: 0x01A3104C
unsigned int Asura_Thread_System::s_auStackSizes[ASURA_MULTITHREAD_STACK_NUM_SIZES] = {
    32 * 1024,
    128 * 1024,
    0,
};

// data: 0x01E5F820
bool Asura_Thread_System::s_bMainThreadShuttingDown = false;

// data: 0x01A31058
static DWORD g_uThreadNameTLSIndex = TLS_OUT_OF_INDEXES;

struct Asura_PC_ThreadInfo {
    unsigned long m_uType;
    const char *m_szName;
    unsigned long m_uThreadID;
    unsigned long m_uFlags;
};

class Asura_PC_ThreadParams {
public:
    // match: 0x013EE250
    // Asura_PC_ThreadParams::Asura_PC_ThreadParams
    Asura_PC_ThreadParams(Asura_Semaphore *pxSyncEvent, void (__cdecl *pfnThreadFunc)(const void *), const void *pUserData, const char *pszThreadName)
        : m_pxSyncEvent(pxSyncEvent)
        , m_pfnThreadFunc(pfnThreadFunc)
        , m_pUserData(pUserData)
        , m_pszThreadName(pszThreadName)
    {
    }
    Asura_Semaphore *m_pxSyncEvent;
    void (__cdecl *m_pfnThreadFunc)(const void *);
    const void *m_pUserData;
    const char *m_pszThreadName;
};

// match: 0x013EDC30
const char *Asura_PC_GetCurrentThreadName()
{
    if (g_uThreadNameTLSIndex != TLS_OUT_OF_INDEXES)
    {
        const char *szThreadName = static_cast<const char *>(TlsGetValue(g_uThreadNameTLSIndex));
        if (szThreadName != NULL)
        {
            return szThreadName;
        }
    }

    return NULL;
}
// match: 0x013EDCB0
// stop: match.exe cannot resolve compiler-generated function-local static guard $S1 in .bss (data and reloc CRCs match)
void Asura_PC_SetThreadName(const char *szThreadName)
{
    {
        Asura_PC_ThreadInfo xInfo;
        xInfo.m_uType = 0x1000;
        xInfo.m_szName = szThreadName;
        xInfo.m_uThreadID = static_cast<unsigned long>(-1);
        xInfo.m_uFlags = 0;

        __try
        {
            const unsigned long uNumArgs = sizeof(xInfo) / sizeof(unsigned long);
            const unsigned long *const puPtr = (const unsigned long *)&xInfo;
            RaiseException(0x406D1388, 0, uNumArgs, puPtr);
        }
        __except (EXCEPTION_CONTINUE_EXECUTION)
        {
        }
    }

    {
        if (g_uThreadNameTLSIndex == TLS_OUT_OF_INDEXES)
        {
            static Asura_Mutex xMutex;
            xMutex.Lock();
            if (g_uThreadNameTLSIndex == TLS_OUT_OF_INDEXES)
            {
                g_uThreadNameTLSIndex = TlsAlloc();
            }
            xMutex.Unlock();
        }

        if (g_uThreadNameTLSIndex != TLS_OUT_OF_INDEXES && TlsGetValue(g_uThreadNameTLSIndex) == NULL)
        {
            char *szThreadNameCopy = Asura_StringUtil::Duplicate(szThreadName);
            if (szThreadNameCopy != NULL)
            {
                TlsSetValue(g_uThreadNameTLSIndex, szThreadNameCopy);
            }
        }
    }
}

// match: 0x013EDED0
void Asura_PC_FreeThreadNameStorage()
{
    if (g_uThreadNameTLSIndex != TLS_OUT_OF_INDEXES)
    {
        void *pvThreadNameCopy = TlsGetValue(g_uThreadNameTLSIndex);
        if (pvThreadNameCopy != NULL)
        {
            delete[] pvThreadNameCopy;
            TlsSetValue(g_uThreadNameTLSIndex, NULL);
        }
    }
}

// match: 0x013EE2C0
static unsigned int __stdcall Asura_PC_ThreadStartup(void *pParam)
{
    const Asura_PC_ThreadParams *pxParams = static_cast<const Asura_PC_ThreadParams *>(pParam);
    Asura_PC_SetThreadName(pxParams->m_pszThreadName);

    void (__cdecl *pfnThreadFunc)(const void *) = pxParams->m_pfnThreadFunc;
    const void *pUserData = pxParams->m_pUserData;

    pxParams->m_pxSyncEvent->Signal();
    pfnThreadFunc(pUserData);

    Asura_PC_FreeThreadNameStorage();
    return 0;
}
























































// match: 0x013EDF80
// Asura_Thread_System::Platform_GetNumHardwareThreads
unsigned int Asura_Thread_System::Platform_GetNumHardwareThreads() { SYSTEM_INFO xSystemInfo; GetSystemInfo(&xSystemInfo); return xSystemInfo.dwNumberOfProcessors; }
// match: 0x013EE020
// stop: match.exe cannot resolve multiple function-local .bss statics named ucIgnore (data and reloc CRCs match)
// Asura_Thread_System::Platform_CreateThread
bool Asura_Thread_System::Platform_CreateThread(const char *szThreadName, void (__cdecl *pfnThreadFunc)(const void *), const void *pUserData, ASURA_MULTITHREAD_STACK_SIZE eStackSize)
{
    ASURA_ASSERT(eStackSize != ASURA_MULTITHREAD_STACK_NUM_SIZES, "Invalid stack size enumeration passed to Platform_CreateThread");

    Asura_Semaphore xSyncEvent("thread creation", 0, 1);

    Asura_PC_ThreadParams xParams(&xSyncEvent, pfnThreadFunc, pUserData, szThreadName);

    unsigned int uThreadID;








    uintptr_t pThreadHandle = _beginthreadex(NULL, s_auStackSizes[eStackSize], Asura_PC_ThreadStartup, &xParams, 0, &uThreadID);

    xSyncEvent.Wait();

    ASURA_ASSERT(pThreadHandle != NULL, "CreateThread failed");
    const bool bReturn = (pThreadHandle != NULL);



    if (pThreadHandle != NULL)
    {
        CloseHandle((HANDLE)pThreadHandle);
    }


    return bReturn;
}

// match: 0x013EE360
// Asura_Thread_System::Platform_TerminateCurrentThread
void Asura_Thread_System::Platform_TerminateCurrentThread() { ExitThread(0); }
// match: 0x013EE3C0
// Asura_Thread_System::IsMainThread
bool Asura_Thread_System::IsMainThread() { return Asura_Core::IsMainThread(); }
// match: 0x013EE410
// Asura_Thread_System::Platform_YieldCurrentThread
void Asura_Thread_System::Platform_YieldCurrentThread() { SwitchToThread(); }
// match: 0x013EE470
// Asura_Thread_System::Platform_DelayCurrentThread
void Asura_Thread_System::Platform_DelayCurrentThread(float fTimeInSeconds, bool /*bAllowCallbacks*/) { Sleep(static_cast<DWORD>(fTimeInSeconds * 1000.0f)); }
// match: 0x013EE510
// Asura_Thread_System::Platform_GetCurrentThreadID
unsigned int Asura_Thread_System::Platform_GetCurrentThreadID() { return GetCurrentThreadId(); }
// match: 0x013EE570
// Asura_Thread_System::Platform_GetInvalidThreadID
unsigned int Asura_Thread_System::Platform_GetInvalidThreadID() { return static_cast<unsigned int>(-1); }
// match: 0x013EE5B0
// Asura_Mutex::Platform_Lock
void Asura_Mutex::Platform_Lock() { ::EnterCriticalSection(&m_xCriticalSection); }
// match: 0x013EE610
// Asura_Mutex::Platform_Unlock
void Asura_Mutex::Platform_Unlock() { ::LeaveCriticalSection(&m_xCriticalSection); }
























// match: 0x013EE670
// Asura_Semaphore::Platform_Wait
void Asura_Semaphore::Platform_Wait()
{



    const DWORD uRet = WaitForSingleObject(m_xSemaphoreHandle, INFINITE);

    ASURA_ASSERTF(uRet == WAIT_OBJECT_0, "Unexpected return value 0x%08x from WaitforSingleObject() in semaphore %s", uRet, GetName()); }
// match: 0x013EE7A0
// Asura_Semaphore::Platform_TryWait
bool Asura_Semaphore::Platform_TryWait()
{
    const DWORD uRet = WaitForSingleObject(m_xSemaphoreHandle, 0);

    if (uRet == WAIT_OBJECT_0)
    {
        return true;
    }

    ASURA_ASSERTF(uRet == WAIT_TIMEOUT, "Unexpected return value 0x%08x from WaitforSingleObject() in semaphore %s", uRet, GetName());
    return false;
}

// match: 0x013EE8A0
// Asura_Semaphore::Platform_Signal
bool Asura_Semaphore::Platform_Signal()
{
    const BOOL bRet = ReleaseSemaphore(m_xSemaphoreHandle, 1, NULL);
    return bRet != 0;
}
