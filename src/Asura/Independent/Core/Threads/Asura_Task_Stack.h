#pragma once

#include "Core/Threads/Asura_Task_System.h"

// vtable: 0x0193AF94
class Asura_Task_Stack : public Asura_Task {
public:
    Asura_Task_Stack(const char *szStackName, unsigned int uMaxStackSize, void (__cdecl *pfnTask)(const void *));
    virtual ~Asura_Task_Stack();
    bool AddToStack_NonBlocking(void *pStackData);
    void AddToStack(void *pStackData);
    unsigned int GetMaxStackSize() const;
    unsigned int GetCurrentStackSize() const;
private:
    virtual void OnSubmissionCallback();
    virtual void DoTaskCallback();
    void AddToStack_PostLock(void *pData);
    void (__cdecl *m_pfnTask)(const void *);
    const char *m_szStackName;
    unsigned int m_uMaxStackSize;
    unsigned int m_uCurrentStackSize;
    void **m_ppTaskStack;
    Asura_Semaphore *m_pxStackSpace;
    Asura_Semaphore *m_pxStackWorkAvailable;
    Asura_Mutex m_xStackAccessMutex;
};
