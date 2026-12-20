#pragma once

#include "Core/Threads/Asura_Task_System.h"

// pdbx: class template (4 instances in PDB)
template <typename T>
class Asura_Task_Queue : public Asura_Task {
public:
    typedef void (__cdecl *Asura_TaskQueueFunction)(T *);
    Asura_Task_Queue(void (__cdecl *)(T *));
    virtual ~Asura_Task_Queue();
    void SetHeadOfQueue(T *);
private:
    virtual void OnSubmissionCallback();
    virtual void DoTaskCallback();
    /* 0x0014 */ void (__cdecl *m_pfnTask)(T *);
    /* 0x0018 */ T *m_ptQueue;
};
