#include "Core/Threads/Asura_Task_Stack.h"
















// match: 0x00CFA550
// Asura_Task_Stack::Asura_Task_Stack
Asura_Task_Stack::Asura_Task_Stack(const char *szStackName, unsigned int uMaxStackSize, void (__cdecl *pfnTask)(const void *))
    : m_pfnTask(pfnTask)
    , m_szStackName(szStackName)
    , m_uMaxStackSize(uMaxStackSize)
    , m_uCurrentStackSize(0)
    , m_ppTaskStack(NULL)
    , m_pxStackSpace(NULL)
{
    m_pxStackSpace = new Asura_Semaphore("ATS_StackSpace", uMaxStackSize, uMaxStackSize);
    m_pxStackWorkAvailable = new Asura_Semaphore("ATS_StackWorkAvailable", 0, uMaxStackSize);

    m_ppTaskStack = new void *[m_uMaxStackSize];

    SubmitTask();
    Asura_Task_System::SetExclusiveMode(true);
}
// match: 0x00CFA870
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Task_Stack::~Asura_Task_Stack
Asura_Task_Stack::~Asura_Task_Stack()
{
    SetShouldTerminate();
    for (unsigned int u = 0; u < Asura_Task_System::GetNumberOfWorkerThreads(); u++)
    {
        m_pxStackWorkAvailable->Signal();
    }
    YieldUntilTaskFinished();

    delete m_pxStackSpace;
    delete m_pxStackWorkAvailable;
    delete[] m_ppTaskStack;
    Asura_Task_System::SetExclusiveMode(false);
}

// match: 0x00CFA9F0
// Asura_Task_Stack::AddToStack_NonBlocking
bool Asura_Task_Stack::AddToStack_NonBlocking(void *pStackData)
{
    if (GetShouldTerminate())
    {
        return false;
    }

    if (m_uCurrentStackSize == m_uMaxStackSize)
    {
        return false;
    }

    m_xStackAccessMutex.Lock();

    if (m_uCurrentStackSize == m_uMaxStackSize || GetShouldTerminate())
    {
        m_xStackAccessMutex.Unlock();
        return false;
    }

    AddToStack_PostLock(pStackData);

    return true;
}

// match: 0x00CFAAC0
// Asura_Task_Stack::AddToStack
void Asura_Task_Stack::AddToStack(void *pStackData)
{
    if (GetShouldTerminate())
    {
        return;
    }

    bool bAquiredLock = false;
    do
    {
        m_pxStackSpace->Wait();
        m_xStackAccessMutex.Lock();
        if (GetShouldTerminate())
        {
            m_xStackAccessMutex.Unlock();
            return;
        }

        if (m_uCurrentStackSize == m_uMaxStackSize)
        {
            m_xStackAccessMutex.Unlock();
        }
        else
        {
            bAquiredLock = true;
        }
    } while (!bAquiredLock);

    AddToStack_PostLock(pStackData);
}

// match: 0x00CFABA0
// Asura_Task_Stack::AddToStack_PostLock
void Asura_Task_Stack::AddToStack_PostLock(void *pData)
{
    m_pxStackWorkAvailable->Signal();
    m_ppTaskStack[m_uCurrentStackSize] = pData;
    m_uCurrentStackSize++;

    m_xStackAccessMutex.Unlock();
}

// match: 0x00CFAC30
// Asura_Task_Stack::OnSubmissionCallback
void Asura_Task_Stack::OnSubmissionCallback()
{
}

// match: 0x00CFAC70
// Asura_Task_Stack::DoTaskCallback
void Asura_Task_Stack::DoTaskCallback()
{
    while (!GetShouldTerminate())
    {
        m_pxStackWorkAvailable->Wait();
        if (GetShouldTerminate())
        {
            break;
        }

        m_xStackAccessMutex.Lock();
        if (m_uCurrentStackSize == 0 || GetShouldTerminate())
        {
            m_xStackAccessMutex.Unlock();
            break;
        }

        m_uCurrentStackSize--;
        void *pData = m_ppTaskStack[m_uCurrentStackSize];

        m_pxStackSpace->Signal();
        m_xStackAccessMutex.Unlock();

        m_pfnTask(pData);
    }
}

// match: 0x00CFADA0
// Asura_Task_Stack::GetMaxStackSize
unsigned int Asura_Task_Stack::GetMaxStackSize() const
{
    return m_uMaxStackSize;
}

// match: 0x00CFADE0
// Asura_Task_Stack::GetCurrentStackSize
unsigned int Asura_Task_Stack::GetCurrentStackSize() const
{
    return m_uCurrentStackSize;
}
