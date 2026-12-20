#pragma once

#include "Core/Asura_MemoryManagement_DebugOff.h"
#include <new>

// guess: template parameter names are absent from the PDB.
template<class R>
class Asura_Callback_Base {
public:
    Asura_Callback_Base(const unsigned int uType);
    virtual ~Asura_Callback_Base();
    virtual Asura_Callback_Base<R> *Clone(void *) const = 0;
    virtual Asura_Callback_Base<R> *Clone() const = 0;
    virtual R Execute() const = 0;
    virtual bool IsNull() const = 0;
    virtual unsigned int GetSize() const = 0;
    unsigned int GetType() const;

private:
    unsigned int m_uType;
};

template<class R>
class Asura_Callback_Wrapper {
public:
    Asura_Callback_Wrapper() : m_pxCallback(0) {}
    Asura_Callback_Wrapper(const Asura_Callback_Base<R> *);
    Asura_Callback_Wrapper(const Asura_Callback_Base<R> &);
    Asura_Callback_Wrapper(const Asura_Callback_Wrapper &);
    const Asura_Callback_Wrapper &operator=(const Asura_Callback_Wrapper &);
    ~Asura_Callback_Wrapper();
    bool operator==(const Asura_Callback_Wrapper &) const;
    void SetCallback(const Asura_Callback_Base<R> *);
    const Asura_Callback_Base<R> *GetCallback() const;
    bool IsValid() const;
    bool IsNull() const { return !m_pxCallback || m_pxCallback->IsNull(); }
    void MakeNull();
    R Execute() const;

private:
    Asura_Callback_Base<R> *m_pxCallback;
};

#include "Core/Asura_MemoryManagement_DebugOn.h"
