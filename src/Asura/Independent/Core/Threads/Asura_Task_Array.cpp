#include "Core/Threads/Asura_Task_Array.h"
#include "Core/Asura_Atomic.h"














// match: 0x00CF99B0
// Asura_Task_Array::Asura_Task_Array
Asura_Task_Array::Asura_Task_Array(unsigned int uTotalArraySize, unsigned int uSuggestedNumberPerTask, void (__cdecl *pfnTask)(unsigned int, unsigned int, unsigned int, void *), void *pUserData)
    : m_pfnTask(pfnTask)
    , m_uArraySize(uTotalArraySize)
    , m_uStep(0)
    , m_uElementsPerTask(uSuggestedNumberPerTask)
    , m_pUserData(pUserData)
{
}

// match: 0x00CF9CD0
// Asura_Task_Array::~Asura_Task_Array
Asura_Task_Array::~Asura_Task_Array()
{
    SetShouldTerminate();
    YieldUntilTaskFinished();
}

// match: 0x00CF9F20
// Asura_Task_Array::OnSubmissionCallback
void Asura_Task_Array::OnSubmissionCallback()
{
    m_uStep = 0;
}

// match: 0x00CF9F70
// Asura_Task_Array::DoTaskCallback
void Asura_Task_Array::DoTaskCallback()
{
    while (!GetShouldTerminate())
    {
        unsigned int uStep = Asura_Atomic::Increment(m_uStep) - 1;
        const unsigned int uNewArrayIndex = uStep * m_uElementsPerTask;
        if (uNewArrayIndex >= m_uArraySize)
        {
            SetShouldTerminate();
            return;
        }

        const unsigned int uRemainingElements = m_uArraySize - uNewArrayIndex;
        const unsigned int uElementsForThisTask = Asura_Maths::Min(uRemainingElements, m_uElementsPerTask);

        m_pfnTask(uNewArrayIndex, uElementsForThisTask, m_uArraySize, m_pUserData);
    }
}

// match: 0x00CFA120
// Asura_Task_Array::GetCurrentIndex
unsigned int Asura_Task_Array::GetCurrentIndex() const
{
    return Asura_Maths::Min(m_uStep * m_uElementsPerTask, m_uArraySize);
}

// match: 0x00CFA1A0
// Asura_Task_Array::HasFinished
bool Asura_Task_Array::HasFinished() const
{
    return GetShouldTerminate();
}
