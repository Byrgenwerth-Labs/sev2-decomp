#pragma once

#include "Core/Asura_MemoryManagement_DebugOff.h"
#include <new>

// guess: template parameter names are absent from the PDB.
template<class R> class Asura_Callback_Base;







enum Asura_CallbackTypes {
    ASURA_CT_MF = 0,
    ASURA_CT_MFUD = 1,
    ASURA_CT_MF2UD = 2,
    ASURA_CT_MF3UD = 3,
    ASURA_CT_UD = 4,
    ASURA_CT_2UD = 5,
    ASURA_CT_3UD = 6,
    ASURA_CT_4UD = 7,
    ASURA_CT_V = 8,
    ASURA_CT_MF_1ARG = 9,
    ASURA_CT_MFUD_1ARG = 10,
    ASURA_CT_UD_1ARG = 11,
    ASURA_CT_2UD_1ARG = 12,
    ASURA_CT_3UD_1ARG = 13,
    ASURA_CT_V_1ARG = 14,
};

























































































// vtable: 0x01935508
// vtable: 0x0193BD04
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
// vtable: 0x0193549C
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
template<class R>
class Asura_Callback_Wrapper {
public:



    // match: 0x00F5AC00
    Asura_Callback_Wrapper()
    {
        m_pxCallback = 0;
    }

    Asura_Callback_Wrapper(const Asura_Callback_Base<R> *);
    const Asura_Callback_Wrapper &operator=(const Asura_Callback_Wrapper &);

    // match: 0x00CB3040
    Asura_Callback_Wrapper(const Asura_Callback_Base<R> &xCallback) {

        m_pxCallback = NULL;
        SetCallback(&xCallback);
    }
    // match: 0x00CB4350
    Asura_Callback_Wrapper(const Asura_Callback_Wrapper &xWrapper) {
        m_pxCallback = NULL;
        SetCallback(xWrapper.GetCallback());
    }













    // match: 0x013C56A0
    ~Asura_Callback_Wrapper() {
        delete m_pxCallback;
    }

    bool operator==(const Asura_Callback_Wrapper &) const;












    // match: 0x00CB3170
    void SetCallback(const Asura_Callback_Base<R> *pxCallback) {
        MakeNull();
        m_pxCallback = pxCallback && !pxCallback->IsNull() ? pxCallback->Clone() : NULL;
    }
    // match: 0x00CB43C0
    const Asura_Callback_Base<R> *GetCallback() const { return m_pxCallback; }
    // match: 0x013C1D10
    bool IsValid() const { return m_pxCallback && !m_pxCallback->IsNull(); }
    // match: 0x00F5A820
    bool IsNull() const { return !m_pxCallback || m_pxCallback->IsNull(); }






    // match: 0x013C1DB0
    void MakeNull() {
        delete m_pxCallback;
        m_pxCallback = 0;
    }


    // match: 0x013C1E70
    R Execute() const {
        return m_pxCallback->Execute();
    }

private:
    Asura_Callback_Base<R> *m_pxCallback;
};







































































// vtable: 0x019CA194
// vtable: 0x019CA1B0
// vtable: 0x019C9D30
// vtable: 0x019C9D4C
// vtable: 0x01A23C58
template<class R, class T, class A1, int iUserData>
class Asura_Callback_MemberFunctionWithUserData : public Asura_Callback_Base<R> {
public:
    typedef R (__thiscall T::*ConstCallbackFnPtr)(A1) const;
    typedef R (__thiscall T::*NonConstCallbackFnPtr)(A1);
    typedef R (__thiscall T::*CallbackFnPtr)(A1);
    typedef T QualifiedClassType;

    Asura_Callback_MemberFunctionWithUserData();
    // match: 0x01883350
    Asura_Callback_MemberFunctionWithUserData(T *pxObject, CallbackFnPtr pFnPtr, A1 xUserData) : Asura_Callback_Base<R>(ASURA_CT_MFUD), m_pCallbackFnPtr(pFnPtr), m_pxObject(pxObject), m_xUserData(xUserData) {
    }
    void SetCallback(T *pxObject, CallbackFnPtr pFnPtr, A1 xUserData);

    // match: 0x018833E0
    virtual Asura_Callback_Base<R> *Clone() const {
        return new(__FILE__, __LINE__, 0) Asura_Callback_MemberFunctionWithUserData<R, T, A1, iUserData>(m_pxObject, m_pCallbackFnPtr, m_xUserData);
    }
    // match: 0x018834A0
    virtual Asura_Callback_Base<R> *Clone(void *pMemory) const {

        return new(pMemory) Asura_Callback_MemberFunctionWithUserData<R, T, A1, iUserData>(m_pxObject, m_pCallbackFnPtr, m_xUserData);

    }
    // match: 0x01883560
    virtual R Execute() const { return (m_pxObject->*m_pCallbackFnPtr)(m_xUserData); }
    // match: 0x018835D0
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }
    // match: 0x01883620
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    CallbackFnPtr m_pCallbackFnPtr;
    T *m_pxObject;
    A1 m_xUserData;
};













































































































// vtable: 0x019D79A0
// vtable: 0x019D79BC
// vtable: 0x019D79D8
// vtable: 0x0197665C
template<class R, class U1>
class Asura_Callback_UserData : public Asura_Callback_Base<R> {
    typedef R (__cdecl *CallbackFnPtr)(U1);
public:

    // match: 0x014EBF20
    Asura_Callback_UserData() : Asura_Callback_Base<R>(ASURA_CT_UD), m_pCallbackFnPtr(NULL)
    {
    }


    // match: 0x014ECAA0
    Asura_Callback_UserData(CallbackFnPtr pFnPtr, U1 xUserData) : Asura_Callback_Base<R>(ASURA_CT_UD), m_xUserData(xUserData), m_pCallbackFnPtr(pFnPtr)
    {
    }
    void SetCallback(CallbackFnPtr pFnPtr, U1 xUserData) { m_xUserData = xUserData; m_pCallbackFnPtr = pFnPtr; } // match: 0x014EBF90
    // match: 0x014EBFE0
    virtual Asura_Callback_Base<R> *Clone() const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_UserData<R, U1>(m_pCallbackFnPtr, m_xUserData);
    }
    // match: 0x01015530
    virtual Asura_Callback_Base<R> *Clone(void *pMemory) const {

        return new(pMemory) Asura_Callback_UserData<R, U1>(m_pCallbackFnPtr, m_xUserData);

    }
    // match: 0x014EC150
    virtual R Execute() const { return m_pCallbackFnPtr(m_xUserData); }
    // match: 0x014EC1C0
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }




    // match: 0x014EC210
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    U1 m_xUserData;
    CallbackFnPtr m_pCallbackFnPtr;
};









// vtable: 0x0193BCE8
template<class R, class U1, class U2>
class Asura_Callback_2UserData : public Asura_Callback_Base<R> {
    typedef R (__cdecl *CallbackFnPtr)(U1, U2);
public:
    // match: 0x00CFD330
    Asura_Callback_2UserData(CallbackFnPtr pFnPtr, U1 xUserData1, U2 xUserData2)
        : Asura_Callback_Base<R>(ASURA_CT_2UD), m_xUserData1(xUserData1), m_xUserData2(xUserData2), m_pCallbackFnPtr(pFnPtr)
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





























































































































// match: 0x00CB1160
template<class R>
inline Asura_Callback_Void<R>::Asura_Callback_Void(CallbackFnPtr pFnPtr) : Asura_Callback_Base<R>(ASURA_CT_V), m_pCallbackFnPtr(pFnPtr) {
}

// match: 0x00CB11D0
template<class R>
inline Asura_Callback_Base<R> *Asura_Callback_Void<R>::Clone() const {
    return new(__FILE__, __LINE__, 0) Asura_Callback_Void<R>(m_pCallbackFnPtr);
}
// match: 0x00CB1280
template<class R>
inline Asura_Callback_Base<R> *Asura_Callback_Void<R>::Clone(void *pMemory) const {
    return new(pMemory) Asura_Callback_Void<R>(m_pCallbackFnPtr);

}
// match: 0x00CB1320
template<class R> inline R Asura_Callback_Void<R>::Execute() const { return m_pCallbackFnPtr(); }
// match: 0x00CB1380
template<class R> inline bool Asura_Callback_Void<R>::IsNull() const { return m_pCallbackFnPtr == NULL; }




// match: 0x00CB13D0
template<class R> inline unsigned int Asura_Callback_Void<R>::GetSize() const { return sizeof(*this); }





// vtable: 0x019D78A0
// vtable: 0x019D78FC
// vtable: 0x019C9CE8
// vtable: 0x0193BCA0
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


















    // match: 0x011F4330
    Asura_Callback_Wrapper_1Arg()
    {
        m_pxCallback = NULL;
    }
    // match: 0x01010BA0
    Asura_Callback_Wrapper_1Arg(const Asura_Callback_Base_1Arg<R, A1> *pxCallback)
    {
        m_pxCallback = NULL;
        SetCallback(pxCallback);
    }
    // match: 0x01010C10
    Asura_Callback_Wrapper_1Arg(const Asura_Callback_Base_1Arg<R, A1> &xCallback)
    {
        m_pxCallback = NULL;
        SetCallback(&xCallback);
    }
    const Asura_Callback_Wrapper_1Arg &operator=(const Asura_Callback_Wrapper_1Arg &);












    // match: 0x011F4380
    ~Asura_Callback_Wrapper_1Arg()
    {
        delete m_pxCallback;
    }
    bool operator==(const Asura_Callback_Wrapper_1Arg &) const;












    // match: 0x014EAEA0
    void SetCallback(const Asura_Callback_Base_1Arg<R, A1> *pxCallback)
    {
        MakeNull();
        m_pxCallback = pxCallback && !pxCallback->IsNull() ? pxCallback->Clone() : NULL;
    }
    const Asura_Callback_Base_1Arg<R, A1> *GetCallback() const { return m_pxCallback; }

    // match: 0x011F1EE0
    bool IsValid() const { return m_pxCallback && !m_pxCallback->IsNull(); }
    bool IsNull() const { return !m_pxCallback || m_pxCallback->IsNull(); }


    // match: 0x014EC6E0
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














// vtable: 0x019CA14C
// vtable: 0x019CA170
// vtable: 0x019C9CC4
// vtable: 0x019C9D0C
// vtable: 0x01A23C34
template<class R, class A1, class T>
class Asura_Callback_MemberFunction_1Arg : public Asura_Callback_Base_1Arg<R, A1> {
public:
    typedef R (__thiscall T::*CallbackFnPtr)(A1);


    Asura_Callback_MemberFunction_1Arg();
    // match: 0x01882BD0
    Asura_Callback_MemberFunction_1Arg(T *pxObject, CallbackFnPtr pFnPtr) : Asura_Callback_Base_1Arg<R, A1>(ASURA_CT_MF_1ARG), m_pCallbackFnPtr(pFnPtr), m_pxObject(pxObject) {
    }
    void SetCallback(T *pxObject, CallbackFnPtr pFnPtr);

    // match: 0x01882C50
    virtual Asura_Callback_Base_1Arg<R, A1> *Clone() const {
        return new(__FILE__, __LINE__, 0) Asura_Callback_MemberFunction_1Arg<R, A1, T>(m_pxObject, m_pCallbackFnPtr);
    }
    // match: 0x01882D00
    virtual Asura_Callback_Base_1Arg<R, A1> *Clone(void *pMemory) const {

        return new(pMemory) Asura_Callback_MemberFunction_1Arg<R, A1, T>(m_pxObject, m_pCallbackFnPtr);

    }

    // match: 0x01882DB0
    virtual Asura_Callback_Base<R> *CreateUserDataCallback(A1 xUserData) const {
        return new(__FILE__, __LINE__, 0) Asura_Callback_MemberFunctionWithUserData<R, T, A1, 0>(m_pxObject, m_pCallbackFnPtr, xUserData);
    }
    // match: 0x01882E70
    virtual R Execute(A1 xArg) const { return (m_pxObject->*m_pCallbackFnPtr)(xArg); }
    // match: 0x01882EE0
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }
    // match: 0x01882F30
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    CallbackFnPtr m_pCallbackFnPtr;
    T *m_pxObject;
};

























































// vtable: 0x0193BCC4
template<class R, class A1, class U1>
class Asura_Callback_UserData_1Arg : public Asura_Callback_Base_1Arg<R, A1> {
    typedef R (__cdecl *CallbackFnPtr)(A1, U1);
public:
    // match: 0x00CFCE50
    Asura_Callback_UserData_1Arg(CallbackFnPtr pFnPtr, U1 xUserData)
        : Asura_Callback_Base_1Arg<R, A1>(ASURA_CT_UD_1ARG), m_xUserData(xUserData), m_pCallbackFnPtr(pFnPtr)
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
// vtable: 0x019D78E0
template<class R, class A1, class A2>
class Asura_Callback_Base_2Arg {
public:
    virtual ~Asura_Callback_Base_2Arg();
    virtual Asura_Callback_Base_2Arg<R, A1, A2> *Clone() const = 0;
    virtual Asura_Callback_Base_2Arg<R, A1, A2> *Clone(void *) const = 0;
    virtual R Execute(A1, A2) const = 0;
    virtual bool IsNull() const = 0;
    virtual unsigned int GetSize() const = 0;
};



































































































// vtable: 0x019D793C
// vtable: 0x019D7960
// vtable: 0x019764E8
template<class R, class A1>
class Asura_Callback_Void_1Arg : public Asura_Callback_Base_1Arg<R, A1> {
    typedef R (__cdecl *CallbackFnPtr)(A1);
public:
    Asura_Callback_Void_1Arg();



    // match: 0x014EB570
    Asura_Callback_Void_1Arg(CallbackFnPtr pFnPtr) : Asura_Callback_Base_1Arg<R, A1>(ASURA_CT_V_1ARG), m_pCallbackFnPtr(pFnPtr)
    {
    }
    void SetCallback(CallbackFnPtr);
    // match: 0x014EB5E0
    virtual Asura_Callback_Base_1Arg<R, A1> *Clone() const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_Void_1Arg<R, A1>(m_pCallbackFnPtr);
    }
    // match: 0x01011FF0
    virtual Asura_Callback_Base_1Arg<R, A1> *Clone(void *pMemory) const {

        return new(pMemory) Asura_Callback_Void_1Arg<R, A1>(m_pCallbackFnPtr);

    }
    // match: 0x014EB730
    virtual Asura_Callback_Base<R> *CreateUserDataCallback(A1 xUserData) const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_UserData<R, A1>(m_pCallbackFnPtr, xUserData);
    }
    // match: 0x014EB7E0
    virtual R Execute(A1 xArg) const { return m_pCallbackFnPtr(xArg); }
    // match: 0x014EB850
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }
    // match: 0x014EB8A0
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    CallbackFnPtr m_pCallbackFnPtr;
};








// match: 0x014EB160
template<class R, class A1, class A2>
inline Asura_Callback_Base_2Arg<R, A1, A2>::~Asura_Callback_Base_2Arg() { }







template<class R, class A1, class A2>
class Asura_Callback_Wrapper_2Arg {
public:
    Asura_Callback_Wrapper_2Arg(const Asura_Callback_Wrapper_2Arg &);
    Asura_Callback_Wrapper_2Arg(const Asura_Callback_Base_2Arg<R, A1, A2> &);
    Asura_Callback_Wrapper_2Arg(const Asura_Callback_Base_2Arg<R, A1, A2> *);






    // match: 0x010876D0
    Asura_Callback_Wrapper_2Arg()
    {
        m_pxCallback = NULL;
    }
    const Asura_Callback_Wrapper_2Arg &operator=(const Asura_Callback_Wrapper_2Arg &);























    // match: 0x01087880
    ~Asura_Callback_Wrapper_2Arg()
    {
        delete m_pxCallback;
    }

    // match: 0x014EB060
    void SetCallback(const Asura_Callback_Base_2Arg<R, A1, A2> *pxCallback)
    {
        MakeNull();
        m_pxCallback = pxCallback && !pxCallback->IsNull() ? pxCallback->Clone() : NULL;
    }

    const Asura_Callback_Base_2Arg<R, A1, A2> *GetCallback() const { return m_pxCallback; }
    // match: 0x01087510
    bool IsValid() const { return m_pxCallback && !m_pxCallback->IsNull(); }
    bool IsNull() const { return !m_pxCallback || m_pxCallback->IsNull(); }


    // match: 0x014EC8C0
    void MakeNull()
    {
        delete m_pxCallback;
        m_pxCallback = NULL;
    }

    // match: 0x010875B0
    R Execute(A1 xArg1, A2 xArg2) const
    {
        return m_pxCallback->Execute(xArg1, xArg2);
    }
private:
    Asura_Callback_Base_2Arg<R, A1, A2> *m_pxCallback;
};
// vtable: 0x019D78C4
template<class R, class A1, class A2, class A3, class A4>
class Asura_Callback_Base_4Arg {
public:
    virtual ~Asura_Callback_Base_4Arg();
    virtual Asura_Callback_Base_4Arg<R, A1, A2, A3, A4> *Clone() const = 0;
    virtual Asura_Callback_Base_4Arg<R, A1, A2, A3, A4> *Clone(void *) const = 0;
    virtual R Execute(A1, A2, A3, A4) const = 0;
    virtual bool IsNull() const = 0;
    virtual unsigned int GetSize() const = 0;
};




















































// vtable: 0x019D7984
template<class R, class A1, class A2>
class Asura_Callback_Void_2Arg : public Asura_Callback_Base_2Arg<R, A1, A2> {
    typedef R (__cdecl *CallbackFnPtr)(A1, A2);
public:
    Asura_Callback_Void_2Arg();

    // match: 0x014EBC60
    Asura_Callback_Void_2Arg(CallbackFnPtr pFnPtr) : m_pCallbackFnPtr(pFnPtr) { }
    void SetCallback(CallbackFnPtr);
    // match: 0x014EBCD0
    virtual Asura_Callback_Base_2Arg<R, A1, A2> *Clone() const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_Void_2Arg<R, A1, A2>(m_pCallbackFnPtr);
    }
    // match: 0x014EBD80
    virtual Asura_Callback_Base_2Arg<R, A1, A2> *Clone(void *pMemory) const {

        return new(pMemory) Asura_Callback_Void_2Arg<R, A1, A2>(m_pCallbackFnPtr);

    }
    // match: 0x014EBE20
    virtual R Execute(A1 xArg1, A2 xArg2) const { return m_pCallbackFnPtr(xArg1, xArg2); }
    // match: 0x014EBE90
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }
    // match: 0x014EBEE0
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    CallbackFnPtr m_pCallbackFnPtr;
};
// vtable: 0x01976560
// vtable: 0x01976598
// vtable: 0x019765D0
// vtable: 0x01976528
// vtable: 0x01976608
// vtable: 0x01976640
template<class R, class A1, class A2, class A3>
class Asura_Callback_Base_3Arg { public:
    // match: 0x01012510
    virtual ~Asura_Callback_Base_3Arg() { }
    virtual Asura_Callback_Base_3Arg<R, A1, A2, A3> *Clone() const = 0;
    virtual Asura_Callback_Base_3Arg<R, A1, A2, A3> *Clone(void *) const = 0;
    virtual R Execute(A1, A2, A3) const = 0;
    virtual bool IsNull() const = 0;
    virtual unsigned int GetSize() const = 0;
};












template<class R, class A1, class A2, class A3>
class Asura_Callback_Wrapper_3Arg {
public:
    Asura_Callback_Wrapper_3Arg();
    Asura_Callback_Wrapper_3Arg(const Asura_Callback_Base_3Arg<R, A1, A2, A3> *);





    // match: 0x01010E40
    Asura_Callback_Wrapper_3Arg(const Asura_Callback_Base_3Arg<R, A1, A2, A3> &xCallback)
    {
        m_pxCallback = NULL;
        SetCallback(&xCallback);
    }
    Asura_Callback_Wrapper_3Arg(const Asura_Callback_Wrapper_3Arg &);
    const Asura_Callback_Wrapper_3Arg &operator=(const Asura_Callback_Wrapper_3Arg &);












    // match: 0x01010EB0
    ~Asura_Callback_Wrapper_3Arg()
    {
        delete m_pxCallback;
    }
    bool operator==(Asura_Callback_Wrapper_3Arg &) const;





    // match: 0x010142A0
    void SetCallback(const Asura_Callback_Base_3Arg<R, A1, A2, A3> *pxCallback)
    {
        MakeNull();
        m_pxCallback = pxCallback && !pxCallback->IsNull() ? pxCallback->Clone() : NULL;
    }
    const Asura_Callback_Base_3Arg<R, A1, A2, A3> *GetCallback() const { return m_pxCallback; }

    // match: 0x01010F60
    bool IsValid() const { return m_pxCallback && !m_pxCallback->IsNull(); }
    bool IsNull() const { return !m_pxCallback || m_pxCallback->IsNull(); }


    // match: 0x01015960
    void MakeNull()
    {
        delete m_pxCallback;
        m_pxCallback = NULL;
    }

    // match: 0x01011000
    R Execute(A1 xArg1, A2 xArg2, A3 xArg3) const
    {
        return m_pxCallback->Execute(xArg1, xArg2, xArg3);
    }
private:
    Asura_Callback_Base_3Arg<R, A1, A2, A3> *m_pxCallback;
};


























































// vtable: 0x01976544
// vtable: 0x0197657C
// vtable: 0x019765B4
// vtable: 0x019765EC
// vtable: 0x01976624
// vtable: 0x0197650C
template<class R, class A1, class A2, class A3>
class Asura_Callback_Void_3Arg : public Asura_Callback_Base_3Arg<R, A1, A2, A3> {
    typedef R (__cdecl *CallbackFnPtr)(A1, A2, A3);
public:
    Asura_Callback_Void_3Arg();

    // match: 0x01012240
    Asura_Callback_Void_3Arg(CallbackFnPtr pFnPtr) : m_pCallbackFnPtr(pFnPtr) { }
    void SetCallback(CallbackFnPtr);
    // match: 0x010122B0
    virtual Asura_Callback_Base_3Arg<R, A1, A2, A3> *Clone() const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_Void_3Arg<R, A1, A2, A3>(m_pCallbackFnPtr);
    }
    // match: 0x01012360
    virtual Asura_Callback_Base_3Arg<R, A1, A2, A3> *Clone(void *pMemory) const {

        return new(pMemory) Asura_Callback_Void_3Arg<R, A1, A2, A3>(m_pCallbackFnPtr);

    }
    // match: 0x01012400
    virtual R Execute(A1 xArg1, A2 xArg2, A3 xArg3) const { return m_pCallbackFnPtr(xArg1, xArg2, xArg3); }
    // match: 0x01012480
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }
    // match: 0x010124D0
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    CallbackFnPtr m_pCallbackFnPtr;
};







// match: 0x014EB120
template<class R, class A1, class A2, class A3, class A4>
inline Asura_Callback_Base_4Arg<R, A1, A2, A3, A4>::~Asura_Callback_Base_4Arg() { }







template<class R, class A1, class A2, class A3, class A4>
class Asura_Callback_Wrapper_4Arg {
public:
    Asura_Callback_Wrapper_4Arg(const Asura_Callback_Wrapper_4Arg &);
    Asura_Callback_Wrapper_4Arg(const Asura_Callback_Wrapper_4Arg *);







    // match: 0x01087630
    Asura_Callback_Wrapper_4Arg()
    {
        m_pxCallback = NULL;
    }
    const Asura_Callback_Wrapper_4Arg &operator=(const Asura_Callback_Wrapper_4Arg &);


















    // match: 0x01087720
    ~Asura_Callback_Wrapper_4Arg()
    {
        delete m_pxCallback;
    }

    bool operator==(Asura_Callback_Wrapper_4Arg &) const;




    // match: 0x014EAFA0
    void SetCallback(const Asura_Callback_Base_4Arg<R, A1, A2, A3, A4> *pxCallback)
    {
        MakeNull();
        m_pxCallback = pxCallback && !pxCallback->IsNull() ? pxCallback->Clone() : NULL;
    }

    const Asura_Callback_Base_4Arg<R, A1, A2, A3, A4> *GetCallback() const { return m_pxCallback; }
    // match: 0x010872D0
    bool IsValid() const { return m_pxCallback && !m_pxCallback->IsNull(); }
    bool IsNull() const { return !m_pxCallback || m_pxCallback->IsNull(); }


    // match: 0x014EC800
    void MakeNull()
    {
        delete m_pxCallback;
        m_pxCallback = NULL;
    }

    // match: 0x01087370
    R Execute(A1 xArg1, A2 xArg2, A3 xArg3, A4 xArg4) const
    {
        return m_pxCallback->Execute(xArg1, xArg2, xArg3, xArg4);
    }
private:
    Asura_Callback_Base_4Arg<R, A1, A2, A3, A4> *m_pxCallback;
};

// vtable: 0x019D7920
template<class R, class A1, class A2, class A3, class A4>
class Asura_Callback_Void_4Arg : public Asura_Callback_Base_4Arg<R, A1, A2, A3, A4> {
    typedef R (__cdecl *CallbackFnPtr)(A1, A2, A3, A4);
public:
    Asura_Callback_Void_4Arg();

    // match: 0x014EB2A0
    Asura_Callback_Void_4Arg(CallbackFnPtr pFnPtr) : m_pCallbackFnPtr(pFnPtr) { }
    void SetCallback(CallbackFnPtr);
    // match: 0x014EB310
    virtual Asura_Callback_Base_4Arg<R, A1, A2, A3, A4> *Clone() const
    {
        return new(__FILE__, __LINE__, 0) Asura_Callback_Void_4Arg<R, A1, A2, A3, A4>(m_pCallbackFnPtr);
    }
    // match: 0x014EB3C0
    virtual Asura_Callback_Base_4Arg<R, A1, A2, A3, A4> *Clone(void *pMemory) const {

        return new(pMemory) Asura_Callback_Void_4Arg<R, A1, A2, A3, A4>(m_pCallbackFnPtr);

    }
    // match: 0x014EB460
    virtual R Execute(A1 xArg1, A2 xArg2, A3 xArg3, A4 xArg4) const { return m_pCallbackFnPtr(xArg1, xArg2, xArg3, xArg4); }
    // match: 0x014EB4E0
    virtual bool IsNull() const { return m_pCallbackFnPtr == NULL; }
    // match: 0x014EB530
    virtual unsigned int GetSize() const { return sizeof(*this); }
private:
    CallbackFnPtr m_pCallbackFnPtr;
};

#include "Core/Asura_MemoryManagement_DebugOn.h"
