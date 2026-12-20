#pragma once

#include "Core/Asura_MemoryManagement_DebugOff.h"
#include <new>

// guess: template parameter names are absent from the PDB.
template<class R> class Asura_Callback_Base;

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






























































































template<class R>
class Asura_Callback_Base {
public:
    // match: 0x00CFD7B0
    Asura_Callback_Base(const unsigned int uType) : m_uType(uType) { }
    // match: 0x00CFD700
    virtual ~Asura_Callback_Base() { }
    virtual Asura_Callback_Base<R> *Clone() const = 0;
    virtual Asura_Callback_Base<R> *Clone(void *) const = 0;
    virtual R Execute() const = 0;
    virtual bool IsNull() const = 0;
    virtual unsigned int GetSize() const = 0;
    unsigned int GetType() const { return m_uType; }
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
    virtual Asura_Callback_Base<R> *Clone() const;
    virtual Asura_Callback_Base<R> *Clone(void *) const;
    virtual R Execute() const;
    virtual bool IsNull() const;
    virtual unsigned int GetSize() const;
private:
    CallbackFnPtr m_pCallbackFnPtr;
};












































































































































































































































































































































































template<class R, class U1, class U2>
class Asura_Callback_2UserData : public Asura_Callback_Base<R> {
    typedef R (__cdecl *CallbackFnPtr)(U1, U2);
public:
    // match: 0x00CFD330
    Asura_Callback_2UserData(CallbackFnPtr pFnPtr, U1 xUserData1, U2 xUserData2)
        : Asura_Callback_Base<R>(5), m_xUserData1(xUserData1), m_xUserData2(xUserData2), m_pCallbackFnPtr(pFnPtr)
    {
    }
    Asura_Callback_2UserData();
    void SetCallback(CallbackFnPtr, U1, U2);




    // match: 0x00CFD3C0
    virtual Asura_Callback_Base<R> *Clone() const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_2UserData<R, U1, U2>(m_pCallbackFnPtr, m_xUserData1, m_xUserData2);
    }
    // match: 0x00CFD480
    virtual Asura_Callback_Base<R> *Clone(void *pMemory) const
    {
        return new(pMemory) Asura_Callback_2UserData<R, U1, U2>(m_pCallbackFnPtr, m_xUserData1, m_xUserData2);
    }

    // match: 0x00CFD540
    virtual R Execute() const { return m_pCallbackFnPtr(m_xUserData1, m_xUserData2); }
    // match: 0x00CFD5B0
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }




    // match: 0x00CFD600
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    U1 m_xUserData1;
    U2 m_xUserData2;
    CallbackFnPtr m_pCallbackFnPtr;
};
































































































































































template<class R, class A1>
class Asura_Callback_Base_1Arg {
public:
    // match: 0x00CFD2D0
    Asura_Callback_Base_1Arg(const unsigned int uType) : m_uType(uType) { }
    // match: 0x00CFCDA0
    virtual ~Asura_Callback_Base_1Arg() { }
    virtual Asura_Callback_Base_1Arg<R, A1> *Clone() const = 0;
    virtual Asura_Callback_Base_1Arg<R, A1> *Clone(void *) const = 0;
    virtual Asura_Callback_Base<R> *CreateUserDataCallback(A1) const = 0;
    virtual R Execute(A1) const = 0;
    virtual bool IsNull() const = 0;
    virtual unsigned int GetSize() const = 0;
    unsigned int GetType() const { return m_uType; }
private:
    unsigned int m_uType;
};

template<class R, class A1>
class Asura_Callback_Wrapper_1Arg {
public:
    Asura_Callback_Wrapper_1Arg(const Asura_Callback_Wrapper_1Arg &);
    Asura_Callback_Wrapper_1Arg(const Asura_Callback_Base_1Arg<R, A1> &);
    Asura_Callback_Wrapper_1Arg(const Asura_Callback_Base_1Arg<R, A1> *);
















    // match: 0x011F4330
    Asura_Callback_Wrapper_1Arg()
    {
        m_pxCallback = NULL;
    }
    const Asura_Callback_Wrapper_1Arg &operator=(const Asura_Callback_Wrapper_1Arg &);
























    // match: 0x011F4380
    ~Asura_Callback_Wrapper_1Arg()
    {
        delete m_pxCallback;
    }
    bool operator==(const Asura_Callback_Wrapper_1Arg &) const;
    void SetCallback(const Asura_Callback_Base_1Arg<R, A1> *pxCallback)
    {
        delete m_pxCallback;
        m_pxCallback = pxCallback ? pxCallback->Clone() : NULL;
    }
    const Asura_Callback_Base_1Arg<R, A1> *GetCallback() const { return m_pxCallback; }














    // match: 0x011F1EE0
    bool IsValid() const { return m_pxCallback && !m_pxCallback->IsNull(); }
    bool IsNull() const { return !m_pxCallback || m_pxCallback->IsNull(); }
    void MakeNull()
    {
        delete m_pxCallback;
        m_pxCallback = NULL;
    }




    // match: 0x011F1F80
    R Execute(A1 xArg) const
    {
        return m_pxCallback->Execute(xArg);
    }
private:
    Asura_Callback_Base_1Arg<R, A1> *m_pxCallback;
};


















































































































template<class R, class A1, class U1>
class Asura_Callback_UserData_1Arg : public Asura_Callback_Base_1Arg<R, A1> {
    typedef R (__cdecl *CallbackFnPtr)(A1, U1);
public:
    // match: 0x00CFCE50
    Asura_Callback_UserData_1Arg(CallbackFnPtr pFnPtr, U1 xUserData)
        : Asura_Callback_Base_1Arg<R, A1>(11), m_xUserData(xUserData), m_pCallbackFnPtr(pFnPtr)
    {
    }
    Asura_Callback_UserData_1Arg();
    void SetCallback(CallbackFnPtr, U1);
    // match: 0x00CFCED0
    virtual Asura_Callback_Base_1Arg<R, A1> *Clone() const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_UserData_1Arg<R, A1, U1>(m_pCallbackFnPtr, m_xUserData);
    }
    // match: 0x00CFCF80
    virtual Asura_Callback_Base_1Arg<R, A1> *Clone(void *pMemory) const
    {
        return new(pMemory) Asura_Callback_UserData_1Arg<R, A1, U1>(m_pCallbackFnPtr, m_xUserData);
    }

    // match: 0x00CFD030
    virtual Asura_Callback_Base<R> *CreateUserDataCallback(A1 xUserData) const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_2UserData<R, A1, U1>(m_pCallbackFnPtr, xUserData, m_xUserData);
    }
    // match: 0x00CFD0F0
    virtual R Execute(A1 xArg) const { return m_pCallbackFnPtr(xArg, m_xUserData); }
    // match: 0x00CFD160
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }
    // match: 0x00CFD1B0
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    U1 m_xUserData;
    CallbackFnPtr m_pCallbackFnPtr;
};

#include "Core/Asura_MemoryManagement_DebugOn.h"
