#pragma once

#include "Core/Asura_MemoryManagement_DebugOff.h"
#include <new>

// guess: template parameter names are absent from the PDB.
template<class R>
class Asura_Callback_Base {
public:
    Asura_Callback_Base(const unsigned int);
    virtual ~Asura_Callback_Base();
    virtual Asura_Callback_Base *Clone(void *) const = 0;
    virtual Asura_Callback_Base *Clone() const = 0;
    virtual R Execute() const = 0;
    virtual bool IsNull() const = 0;
    virtual unsigned int GetSize() const = 0;
    unsigned int GetType() const;
private:
    unsigned int m_uType;
};

template<class R>
class Asura_Callback_Void : public Asura_Callback_Base<R> {
    typedef R (__cdecl *CallbackFnPtr)();
public:
    Asura_Callback_Void(CallbackFnPtr);
    Asura_Callback_Void();
    void SetCallback(CallbackFnPtr);
    virtual Asura_Callback_Base<R> *Clone(void *) const;
    virtual Asura_Callback_Base<R> *Clone() const;
    virtual R Execute() const;
    virtual bool IsNull() const;
    virtual unsigned int GetSize() const;
private:
    CallbackFnPtr m_pCallbackFnPtr;
};

template<class R>
class Asura_Callback_Wrapper {
public:
    Asura_Callback_Wrapper();
    Asura_Callback_Wrapper(const Asura_Callback_Base<R> *);
    Asura_Callback_Wrapper(const Asura_Callback_Base<R> &);
    Asura_Callback_Wrapper(const Asura_Callback_Wrapper &);
    const Asura_Callback_Wrapper &operator=(const Asura_Callback_Wrapper &);
    ~Asura_Callback_Wrapper();
    bool operator==(const Asura_Callback_Wrapper &) const;
    void SetCallback(const Asura_Callback_Base<R> *);
    const Asura_Callback_Base<R> *GetCallback() const;
    bool IsValid() const;
    bool IsNull() const;
    void MakeNull();
    R Execute() const;

private:
    Asura_Callback_Base<R> *m_pxCallback;
};

#include "Core/Asura_MemoryManagement_DebugOn.h"
