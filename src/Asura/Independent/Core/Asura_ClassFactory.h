#pragma once

#include "Collections/Asura_Collection_BinaryTree.h"

class Asura_Chunk_Stream;






















































































































































// vtable: 0x01923E84
class Asura_ClassFactory_CreationFunctor_Base {
public:
    // match: 0x00BF1C60
    Asura_ClassFactory_CreationFunctor_Base() {}
private:
    Asura_ClassFactory_CreationFunctor_Base(const Asura_ClassFactory_CreationFunctor_Base &);
public:
    // match: 0x00BF1D20
    virtual ~Asura_ClassFactory_CreationFunctor_Base() {}
    virtual void *Create() const = 0;
    virtual void *Create(const void *) const = 0;
private:
    Asura_ClassFactory_CreationFunctor_Base &operator=(const Asura_ClassFactory_CreationFunctor_Base &);
};













































class Asura_ClassFactory_Base {
    typedef Asura_Collection_BinaryTree<unsigned int, const char *, Asura_GeneralPurposeFunctors::LessThan<unsigned int> > StringCollection;
    typedef Asura_Iterator_BinaryTree<StringCollection, const char *> StringIterator;
    typedef Asura_ConstIterator_BinaryTree<StringCollection, const char *> StringConstIterator;
public:
    bool OverrideCreation(const unsigned int, const unsigned int);
    bool CanCreate(const unsigned int, const bool) const;
    unsigned int ConvertToOverriddenHash(const unsigned int) const;
    typedef Asura_Collection_BinaryTree<unsigned int, Asura_ConstReferenceWrapper<Asura_ClassFactory_CreationFunctor_Base>, Asura_GeneralPurposeFunctors::LessThan<unsigned int> > CreationFunctorCollection;
    typedef Asura_Collection_BinaryTree<unsigned int, unsigned int, Asura_GeneralPurposeFunctors::LessThan<unsigned int> > CreationOverrideCollection;
protected:
    CreationFunctorCollection m_xCreationFunctors;
    CreationOverrideCollection m_xCreationOverrides;
    static const unsigned int s_uInvalidHashID;
private:
    Asura_ClassFactory_Base(const Asura_ClassFactory_Base &);
protected:
    // match: 0x00BE1F20
    Asura_ClassFactory_Base() {}
    bool RegisterCreation_Internal(const unsigned int, const char *, const char *, const Asura_ClassFactory_CreationFunctor_Base &);
    template <class T>
    bool Create_Internal(const unsigned int uClassHash, T *&pxNewClass, const bool bCheckOverrides) const;
    template <class T>
    bool Create_Internal(const T &xClass, T *&pxNewClass, const bool bCheckOverrides) const;
    template <class T>
    bool Create_Internal(Asura_Chunk_Stream &xStream, T *&pxNewClass, const bool bCheckOverrides) const;
    template <class T>
    bool WriteToChunkStream_Internal(Asura_Chunk_Stream &xStream, const T *pxClass) const;
    template <class T>
    void Destroy_Internal(T *&pxClass) const;
private:
    static const unsigned int s_uChunkVersion;
    Asura_ClassFactory_Base &operator=(const Asura_ClassFactory_Base &);
};

















































































































// match: 0x00BF1FE0
inline bool Asura_ClassFactory_Base::RegisterCreation_Internal(const unsigned int uClassHash, const char *szName, const char *szDescription, const Asura_ClassFactory_CreationFunctor_Base &xFunctor)
{
    CreationFunctorCollection::Iterator xIterator = m_xCreationFunctors.InsertReturningIterator(uClassHash, xFunctor);
    if (xIterator.IsValid()) {
        return true;
    } else {
        return false;
    }
}

// match: 0x00D03990
template <class T>
inline bool Asura_ClassFactory_Base::Create_Internal(const unsigned int uClassHash, T *&pxNewClass, const bool bCheckOverrides) const
{
    if (uClassHash == 0u) {
        pxNewClass = NULL;
        return true;
    } else {
        CreationOverrideCollection::ConstIterator xOverrideIterator = m_xCreationOverrides.FindIterator(uClassHash);
        const unsigned int uOverriddenClassHash = (bCheckOverrides && xOverrideIterator.IsValid()) ? xOverrideIterator.GetData() : uClassHash;
        CreationFunctorCollection::ConstIterator xCreationIterator = m_xCreationFunctors.FindIterator(uOverriddenClassHash);
        if (xCreationIterator.IsValid()) {
            const Asura_ClassFactory_CreationFunctor_Base &xFunctor = xCreationIterator.GetData();
            pxNewClass = static_cast<T *>(xFunctor.Create());
            return pxNewClass != NULL;
        } else {











            ASURA_ASSERTF(false, "Failed to create class with hash-ID of %08X - has it been registered?", uOverriddenClassHash);
            return false;
        }
    }
}


// match: 0x00BE35A0
template <class T>
inline bool Asura_ClassFactory_Base::Create_Internal(const T &xClass, T *&pxNewClass, const bool bCheckOverrides) const
{
    const unsigned int uClassHash = xClass.GetClassHash();
    CreationOverrideCollection::ConstIterator xOverrideIterator = m_xCreationOverrides.FindIterator(uClassHash);
    const unsigned int uOverriddenClassHash = (bCheckOverrides && xOverrideIterator.IsValid()) ? xOverrideIterator.GetData() : uClassHash;
    CreationFunctorCollection::ConstIterator xCreationIterator = m_xCreationFunctors.FindIterator(uOverriddenClassHash);

    if (xCreationIterator.IsValid())
    {
        const Asura_ClassFactory_CreationFunctor_Base &xFunctor = xCreationIterator.GetData();


        pxNewClass = static_cast<T *>(xFunctor.Create(&xClass));
        return (pxNewClass != NULL);
    }
    else
    {







        ASURA_ASSERTF(false, "Failed to create class with hash-ID of %08X - has it been registered?", uOverriddenClassHash);

        return false;
    }
}









// match: 0x00D02D00
template <class T>
inline bool Asura_ClassFactory_Base::Create_Internal(Asura_Chunk_Stream &xStream, T *&pxNewClass, const bool bCheckOverrides) const
{
    unsigned int uVersion;
    xStream >> uVersion;
    switch (uVersion) {
    case 1u:
        {
            unsigned int uClassHash;
            xStream >> uClassHash;
            if (uClassHash == 0u) {
                pxNewClass = NULL;
                return false;
            } else {
                if (Create_Internal(uClassHash, pxNewClass, bCheckOverrides)) {
                    return pxNewClass->ReadFromChunkStream(xStream);
                } else {











                    ASURA_ASSERTF(false, "Failed to create class with hash-ID of %08X - has it been registered?", uClassHash);
                    return false;
                }
            }
        }
    case 2u:
        {
            unsigned int uClassHash;
            xStream >> uClassHash;
            if (uClassHash == 0u) {
                pxNewClass = NULL;
                return false;
            } else {
                unsigned int uDataSize;
                xStream >> uDataSize;
                if (Create_Internal(uClassHash, pxNewClass, bCheckOverrides)) {
                    return pxNewClass->ReadFromChunkStream(xStream);
                } else {















                    ASURA_ASSERTF(false, "Failed to create class with hash-ID of %08X - has it been registered?", uClassHash);
                    xStream.Skip(uDataSize);
                    return false;
                }
            }
        }
    default:
        {

            ASURA_ASSERTF(false, "Unexpected chunk-version found when reading via class-factory (found %d, current %d)", uVersion, 2);
            return false;
        }
    }
}








// match: 0x00D028D0
template <class T>
inline bool Asura_ClassFactory_Base::WriteToChunkStream_Internal(Asura_Chunk_Stream &xStream, const T *pxClass) const
{
    xStream << 2u;
    if (pxClass == NULL) {
        xStream << 0u;
        return true;
    } else {
        const unsigned int uHash = pxClass->GetClassHash();
        unsigned int uDataSize = 0u;

        xStream << uHash;
        const unsigned int uDataSizePosition = xStream.GetPosition();
        xStream << uDataSize;

        const unsigned int uDataStartPosition = xStream.GetPosition();
        const bool bSuccess = pxClass->WriteToChunkStream(xStream);
        const unsigned int uDataEndPosition = xStream.GetPosition();

        uDataSize = uDataEndPosition - uDataStartPosition;
        xStream.Write(4u, &uDataSize, uDataSizePosition);
        return bSuccess;
    }
}









// match: 0x00BFA0D0
template <class T>
inline void Asura_ClassFactory_Base::Destroy_Internal(T *&pxClass) const
{
    delete pxClass;
    pxClass = NULL;
}
// vtable: 0x01923E74, 0x01923FC0, 0x01924194, 0x01924254
// vtable: 0x01924498, 0x0193C278, 0x0193C288, 0x0193C37C, 0x0193C3A0
// vtable: 0x0193C438, 0x0193C45C, 0x01960BFC, 0x01960C0C
// vtable: 0x01960C1C, 0x01960C2C, 0x01960C3C, 0x01960C4C, 0x01960C5C
// vtable: 0x01960C6C, 0x01960C7C, 0x01960C8C, 0x01960C9C
// vtable: 0x01960CAC, 0x01960CBC, 0x01960CCC, 0x01960CDC, 0x01960CEC
// vtable: 0x01960CFC, 0x01960D0C, 0x01960D1C, 0x01960D2C
// vtable: 0x01960D50, 0x01960D80, 0x01960DA0, 0x01960DC0, 0x01960DE0
// vtable: 0x01960E00, 0x01960E20, 0x01960E40, 0x01960E60
// vtable: 0x01991340, 0x01991380, 0x01991448, 0x0199147C, 0x01991914
// vtable: 0x019919EC, 0x01991AB8, 0x01991B98, 0x01991BEC
// vtable: 0x01A04D78, 0x01A04D88, 0x01A04D98, 0x01A0D950, 0x01A0D960
// vtable: 0x01A0D970, 0x01A0D980, 0x01A0D990, 0x01A0D9A0, 0x01A0D9B0
template <class T>
class Asura_AbstractClassFactory_CreationFunctor : public Asura_ClassFactory_CreationFunctor_Base {
public:
    Asura_AbstractClassFactory_CreationFunctor();
private:
    Asura_AbstractClassFactory_CreationFunctor(const Asura_AbstractClassFactory_CreationFunctor<T> &);
public:
    // match: 0x00BF1D60
    virtual void *Create() const { return new T(); }
    virtual void *Create(const void *pOther) const { const T *pxOther = static_cast<const T *>(pOther); return new T(*pxOther); } // match: 0x00BF1E00
private:
    Asura_AbstractClassFactory_CreationFunctor<T> &operator=(const Asura_AbstractClassFactory_CreationFunctor<T> &);
};
















template <class T>
class Asura_AbstractClassFactory : public Asura_ClassFactory_Base {
public:
    // match: 0x00BE1EC0
    Asura_AbstractClassFactory() {}
private:
    Asura_AbstractClassFactory(const Asura_AbstractClassFactory<T> &);
public:
    bool RegisterCreation(const unsigned int uClassHash, const char *szName, const char *szDescription, const Asura_ClassFactory_CreationFunctor_Base &xFunctor);
    bool Create(const unsigned int uClassHash, T *&pxNewClass, const bool bCheckOverrides = true) const;
    bool Create(const T &xClass, T *&pxNewClass, const bool bCheckOverrides = true) const;
    bool Create(Asura_Chunk_Stream &xStream, T *&pxNewClass, const bool bCheckOverrides = true) const;
    bool WriteToChunkStream(Asura_Chunk_Stream &, const T *) const;
    // match: 0x00BF89E0
    template <class U>
    void Destroy(U *&pxClass) const { Destroy_Internal<U>(pxClass); }
    typedef Asura_ClassFactory_Base PARENT;
private:
    Asura_AbstractClassFactory<T> &operator=(const Asura_AbstractClassFactory<T> &);
};


























// match: 0x00BF1B40
template <class T>
inline Asura_AbstractClassFactory_CreationFunctor<T>::Asura_AbstractClassFactory_CreationFunctor()
{
    const unsigned int uClassHash = T::GetStaticClassHash();
    const char *szName = NULL;
    const char *szDescription = NULL;
    typename T::ClassFactory &xClassFactory = T::GetClassFactory();
    bool bOK = xClassFactory.RegisterCreation(uClassHash, szName, szDescription, *this);







    ASURA_ASSERTF(bOK, "Unable to register class 0x%08X", uClassHash);
}









// match: 0x00BF1F70
template <class T>
inline bool Asura_AbstractClassFactory<T>::RegisterCreation(const unsigned int uClassHash, const char *szName, const char *szDescription, const Asura_ClassFactory_CreationFunctor_Base &xFunctor)
{
    return RegisterCreation_Internal(uClassHash, szName, szDescription, xFunctor);
}
// match: 0x00BE2320
template <class T>
inline bool Asura_AbstractClassFactory<T>::Create(const T &xClass, T *&pxNewClass, const bool bCheckOverrides) const
{
    return Create_Internal(xClass, pxNewClass, bCheckOverrides);
}

// match: 0x00D02490
template <class T>
inline bool Asura_AbstractClassFactory<T>::Create(Asura_Chunk_Stream &xStream, T *&pxNewClass, const bool bCheckOverrides) const
{
    return Create_Internal(xStream, pxNewClass, bCheckOverrides);
}

// match: 0x00D00DA0
template <class T>
inline bool Asura_AbstractClassFactory<T>::WriteToChunkStream(Asura_Chunk_Stream &xStream, const T *pxClass) const
{
    return WriteToChunkStream_Internal(xStream, pxClass);
}

class Asura_ConcreteClassFactory : public Asura_ClassFactory_Base {
public:
    // match: 0x00D052D0
    static bool RegisterCreation(const unsigned int uClassHash, const char *szName, const char *szDescription, const Asura_ClassFactory_CreationFunctor_Base &xFunctor)
    {
        return GetInstance().RegisterCreation_Internal(uClassHash, szName, szDescription, xFunctor);
    }
    typedef Asura_ClassFactory_Base PARENT;
private:
    Asura_ConcreteClassFactory(const Asura_ConcreteClassFactory &);
    // match: 0x00D053C0
    Asura_ConcreteClassFactory() {}
    Asura_ConcreteClassFactory &operator=(const Asura_ConcreteClassFactory &);
    // match: 0x00D05340
    static Asura_ConcreteClassFactory &GetInstance()
    {
        static Asura_ConcreteClassFactory xInstance;
        return xInstance;
    }
};





// vtable: 0x0193C094
// vtable: 0x0193C0A4
template <class T>
class Asura_ConcreteClassFactory_CreationFunctor : public Asura_ClassFactory_CreationFunctor_Base {
    Asura_ConcreteClassFactory_CreationFunctor(const Asura_ConcreteClassFactory_CreationFunctor<T> &);
public:
    Asura_ConcreteClassFactory_CreationFunctor();
    // match: 0x00D05890
    virtual void *Create() const { return new T(); }
    virtual void *Create(const void *pOther) const { const T *pxOther = static_cast<const T *>(pOther); return new T(*pxOther); } // match: 0x00D05550
private:
    Asura_ConcreteClassFactory_CreationFunctor<T> &operator=(const Asura_ConcreteClassFactory_CreationFunctor<T> &);
};






































































// match: 0x00D05730
template <class T>
inline Asura_ConcreteClassFactory_CreationFunctor<T>::Asura_ConcreteClassFactory_CreationFunctor()
{
    const unsigned int uClassHash = T::GetStaticClassHash();
    const char *szName = NULL;
    const char *szDescription = NULL;
    const bool bOK = Asura_ConcreteClassFactory::RegisterCreation(uClassHash, szName, szDescription, *this);
    ASURA_ASSERTF(bOK, "Unable to register class 0x%08X", uClassHash);
}

// match: 0x010C1110
template <class T>
inline bool Asura_AbstractClassFactory<T>::Create(const unsigned int uClassHash, T *&pxNewClass, const bool bCheckOverrides) const
{
    return Create_Internal(uClassHash, pxNewClass, bCheckOverrides);
}
