#pragma once

class Asura_Platform_MutexData {
public:
    // match: 0x00B41AF0
    // Asura_Platform_MutexData::Asura_Platform_MutexData
    Asura_Platform_MutexData()
    {
        ::InitializeCriticalSection(&m_xCriticalSection);
    }
    // match: 0x00B42200
    // Asura_Platform_MutexData::~Asura_Platform_MutexData
    ~Asura_Platform_MutexData()
    {
        ::DeleteCriticalSection(&m_xCriticalSection);
    }
protected:
    CRITICAL_SECTION m_xCriticalSection;
};

class Asura_Platform_Semaphore {
public:
    // match: 0x00CE8C30
    // Asura_Platform_Semaphore::Asura_Platform_Semaphore
    Asura_Platform_Semaphore(const char * /*szName*/, unsigned int uInitialCount, unsigned int uMaxCount)
    {
        m_xSemaphoreHandle = CreateSemaphoreA(NULL, uInitialCount, uMaxCount, NULL);
    }
    // match: 0x00CE9380
    // Asura_Platform_Semaphore::~Asura_Platform_Semaphore
    ~Asura_Platform_Semaphore()
    {
        CloseHandle(m_xSemaphoreHandle);
    }
protected:
    HANDLE m_xSemaphoreHandle;
};

// addr: 0x013EDC30
const char *Asura_PC_GetCurrentThreadName();
