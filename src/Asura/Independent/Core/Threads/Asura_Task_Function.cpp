#include "Core/Threads/Asura_Task_Function.h"
#include "Core/Asura_Atomic.h"














// match: 0x00CFA260
// Asura_Task_Function::Asura_Task_Function
Asura_Task_Function::Asura_Task_Function(void (__cdecl *pfnTask)())
    : m_pfnTask(pfnTask)
{
    SetNumberOfThreadsToUse(1);
}

// match: 0x00CFA3A0
// Asura_Task_Function::~Asura_Task_Function
Asura_Task_Function::~Asura_Task_Function()
{
    SetShouldTerminate();
    YieldUntilTaskFinished();
}

// match: 0x00CFA410
// Asura_Task_Function::OnSubmissionCallback
void Asura_Task_Function::OnSubmissionCallback()
{
    m_uNumberOfCalls = 0;
}

// match: 0x00CFA460
// Asura_Task_Function::DoTaskCallback
void Asura_Task_Function::DoTaskCallback()
{
    if (!GetShouldTerminate())
    {
        unsigned int uCalls = Asura_Atomic::Increment(m_uNumberOfCalls);
        if (uCalls != 1)
        {
            SetShouldTerminate();
            return;
        }

        m_pfnTask();
    }
}

// match: 0x00CFA500
// Asura_Task_Function::HasFinished
bool Asura_Task_Function::HasFinished() const
{
    return GetShouldTerminate();
}
