#pragma once

#include "Core/Asura_Atomic.h"
#include "Core/Threads/Asura_Task_System.h"
// vtable: 0x019947C4
// vtable: 0x019925F0
// vtable: 0x01992600
// vtable: 0x01996224
// pdbx: class template (4 instances in PDB)
template <typename T>
class Asura_Task_Queue : public Asura_Task {
public:
    typedef void (__cdecl *Asura_TaskQueueFunction)(T *);
    // match: 0x010D6FC0
    Asura_Task_Queue(Asura_TaskQueueFunction pfnTask)
    {
        m_pfnTask = pfnTask;
        m_ptQueue = NULL;
    }
    // match: 0x010D77A0
    virtual ~Asura_Task_Queue()
    {
        SetShouldTerminate();
        YieldUntilTaskFinished();
    }
    // match: 0x010D7040
    void SetHeadOfQueue(T *ptHeadOfQueue)
    {
        m_ptQueue = ptHeadOfQueue;
    }
private:
    // match: 0x010D7090
    virtual void OnSubmissionCallback() {}
    // match: 0x010D70D0
    virtual void DoTaskCallback()
    {
        while (!GetShouldTerminate())
        {
            T *ptCurrentHead = m_ptQueue;
            if (ptCurrentHead == NULL)
            {
                SetShouldTerminate();
                return;
            }
            T *ptCurrentHeadNext = ptCurrentHead->GetNext();
            if (Asura_Atomic::CompareAndSwapPointer<T>(m_ptQueue, ptCurrentHead, ptCurrentHeadNext) == ptCurrentHead)
            {
                m_pfnTask(ptCurrentHead);
            }
        }
    }
    /* 0x0014 */ Asura_TaskQueueFunction m_pfnTask;
    /* 0x0018 */ T *m_ptQueue;
};
