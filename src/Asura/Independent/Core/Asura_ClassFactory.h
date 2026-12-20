#pragma once

#include "Collections/Asura_Collection_BinaryTree.h"

class Asura_Chunk_Stream;

template <class T>
class Asura_ConstReferenceWrapper {
    Asura_ConstReferenceWrapper();
public:
    Asura_ConstReferenceWrapper(const Asura_ConstReferenceWrapper<T> &xOther) : m_xData(xOther.m_xData) {}
    Asura_ConstReferenceWrapper(const T &xData) : m_xData(xData) {}
    operator const T &() const { return m_xData; }
    bool operator==(const Asura_ConstReferenceWrapper<T> &xOther) const { return &m_xData == &xOther.m_xData; }
private:
    const T &m_xData;
    Asura_ConstReferenceWrapper<T> &operator=(const Asura_ConstReferenceWrapper<T> &);
};









































































































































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
    bool Create_Internal(const T &xClass, T *&pxNewClass, const bool bCheckOverrides) const;
    template <class T>
    void Destroy_Internal(T *&pxClass) const;
private:
    static const unsigned int s_uChunkVersion;
    Asura_ClassFactory_Base &operator=(const Asura_ClassFactory_Base &);
};






































































































































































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













































































































































template <class T>
inline void Asura_ClassFactory_Base::Destroy_Internal(T *&pxClass) const
{
    delete pxClass;
    pxClass = NULL;
}

template <class T>
class Asura_AbstractClassFactory_CreationFunctor : public Asura_ClassFactory_CreationFunctor_Base {
public:
    Asura_AbstractClassFactory_CreationFunctor();
private:
    Asura_AbstractClassFactory_CreationFunctor(const Asura_AbstractClassFactory_CreationFunctor<T> &);
public:
    virtual void *Create() const { return new T(); }
    virtual void *Create(const void *pOther) const { const T *pxOther = static_cast<const T *>(pOther); return new T(*pxOther); }
private:
    Asura_AbstractClassFactory_CreationFunctor<T> &operator=(const Asura_AbstractClassFactory_CreationFunctor<T> &);
};
















template <class T>
class Asura_AbstractClassFactory : public Asura_ClassFactory_Base {
public:
    Asura_AbstractClassFactory() {}
private:
    Asura_AbstractClassFactory(const Asura_AbstractClassFactory<T> &);
public:
    bool RegisterCreation(const unsigned int uClassHash, const char *szName, const char *szDescription, const Asura_ClassFactory_CreationFunctor_Base &xFunctor);
    bool Create(const unsigned int uClassHash, T *&pxNewClass, const bool bCheckOverrides = true) const;
    bool Create(const T &xClass, T *&pxNewClass, const bool bCheckOverrides = true) const;
    bool Create(Asura_Chunk_Stream &xStream, T *&pxNewClass, const bool bCheckOverrides = true) const;
    bool WriteToChunkStream(Asura_Chunk_Stream &, const T *) const;
    template <class U>
    void Destroy(U *&pxClass) const { Destroy_Internal<U>(pxClass); }
    typedef Asura_ClassFactory_Base PARENT;
private:
    Asura_AbstractClassFactory<T> &operator=(const Asura_AbstractClassFactory<T> &);
};





























template <class T>
inline Asura_AbstractClassFactory_CreationFunctor<T>::Asura_AbstractClassFactory_CreationFunctor()
{
    const unsigned int uClassHash = T::GetStaticClassHash();
    const char *szName = NULL;
    const char *szDescription = NULL;
    typename T::ClassFactory &xFactory = T::GetClassFactory();
    const bool bOK = xFactory.RegisterCreation(uClassHash, szName, szDescription, *this);







    ASURA_ASSERTF(bOK, "Unable to register class 0x%08X", uClassHash);
}










template <class T>
inline bool Asura_AbstractClassFactory<T>::RegisterCreation(const unsigned int uClassHash, const char *szName, const char *szDescription, const Asura_ClassFactory_CreationFunctor_Base &xFunctor)
{
    return RegisterCreation_Internal(uClassHash, szName, szDescription, xFunctor);
}

template <class T>
inline bool Asura_AbstractClassFactory<T>::Create(const T &xClass, T *&pxNewClass, const bool bCheckOverrides) const
{
    return Create_Internal(xClass, pxNewClass, bCheckOverrides);
}

template <class T>
class Asura_ConcreteClassFactory_CreationFunctor : public Asura_ClassFactory_CreationFunctor_Base {
    Asura_ConcreteClassFactory_CreationFunctor(const Asura_ConcreteClassFactory_CreationFunctor<T> &);
public:
    Asura_ConcreteClassFactory_CreationFunctor();
    virtual void *Create(const void *) const;
    virtual void *Create() const;
private:
    Asura_ConcreteClassFactory_CreationFunctor<T> &operator=(const Asura_ConcreteClassFactory_CreationFunctor<T> &);
};
