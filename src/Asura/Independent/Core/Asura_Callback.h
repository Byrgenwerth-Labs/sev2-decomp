#pragma once

#include "Core/Asura_MemoryManagement_DebugOff.h"
#include <new>

// guess: template parameter names are absent from the PDB.
template<class R> class Asura_Callback_Base;

template<class R, class Arg1>
class Asura_Callback_Base_1Arg {
public:
    Asura_Callback_Base_1Arg(const unsigned int uType) : m_uType(uType) { }
    virtual ~Asura_Callback_Base_1Arg() { }
    virtual Asura_Callback_Base_1Arg<R, Arg1> *Clone() const = 0;
    virtual Asura_Callback_Base_1Arg<R, Arg1> *Clone(void *) const = 0;
    virtual Asura_Callback_Base<R> *CreateUserDataCallback(Arg1) const = 0;
    virtual R Execute(Arg1) const = 0;
    virtual bool IsNull() const = 0;
    virtual unsigned int GetSize() const = 0;
    unsigned int GetType() const { return m_uType; }
private:
    unsigned int m_uType;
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
