#pragma once

#include "Core/Threads/Asura_Task_System.h"

// vtable: 0x0193AEF4
class Asura_Task_Function : public Asura_Task {
public:
    Asura_Task_Function(void (__cdecl *pfnTask)());
    virtual ~Asura_Task_Function();
    bool HasFinished() const;
private:
    virtual void OnSubmissionCallback();
    virtual void DoTaskCallback();
    void (__cdecl *m_pfnTask)();
    volatile unsigned int m_uNumberOfCalls;
};
