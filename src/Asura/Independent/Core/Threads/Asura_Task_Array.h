#pragma once

#include "Core/Threads/Asura_Task_System.h"

// vtable: 0x0193AE60
class Asura_Task_Array : public Asura_Task {
public:
    Asura_Task_Array(unsigned int uTotalArraySize, unsigned int uSuggestedNumberPerTask, void (__cdecl *pfnTask)(unsigned int, unsigned int, unsigned int, void *), void *pUserData);
    virtual ~Asura_Task_Array();
    unsigned int GetCurrentIndex() const;
    bool HasFinished() const;
private:
    virtual void OnSubmissionCallback();
    virtual void DoTaskCallback();
    void (__cdecl *m_pfnTask)(unsigned int, unsigned int, unsigned int, void *);
    unsigned int m_uArraySize;
    unsigned int m_uStep;
    unsigned int m_uElementsPerTask;
    void *m_pUserData;
};
