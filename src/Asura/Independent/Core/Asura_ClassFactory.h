#pragma once

#include "Collections/Asura_Collection_BinaryTree.h"

class Asura_Chunk_Stream;
template <typename T1, typename T2> class Asura_ConstIterator_BinaryTree;
template <typename T> class Asura_ConstReferenceWrapper;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
template <typename T1, typename T2> class Asura_Iterator_BinaryTree;

// pdbx: 0x14B3, 4 bytes, vtable 0x01923E84
class Asura_ClassFactory_CreationFunctor_Base {
public:
    Asura_ClassFactory_CreationFunctor_Base();
private:
    Asura_ClassFactory_CreationFunctor_Base(const Asura_ClassFactory_CreationFunctor_Base &);
public:
    virtual ~Asura_ClassFactory_CreationFunctor_Base(); // vtable +0x00
    virtual void *Create() const = 0; // vtable +0x08
    virtual void *Create(const void *) const = 0; // vtable +0x04
private:
    Asura_ClassFactory_CreationFunctor_Base &operator=(const Asura_ClassFactory_CreationFunctor_Base &);
};

// pdbx: 0x14CC, 32 bytes
class Asura_ClassFactory_Base {
public:
    typedef Asura_Collection_BinaryTree<unsigned int,char const *,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > StringCollection;
    typedef Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,char const *,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,char const *> StringIterator;
    typedef Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,char const *,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,char const *> StringConstIterator;
    bool OverrideCreation(const unsigned int, const unsigned int);
    bool CanCreate(const unsigned int, const bool) const;
    unsigned int ConvertToOverriddenHash(const unsigned int) const;
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_ConstReferenceWrapper<Asura_ClassFactory_CreationFunctor_Base>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > CreationFunctorCollection;
    typedef Asura_Collection_BinaryTree<unsigned int,unsigned int,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > CreationOverrideCollection;
protected:
    /* 0x0000 */ Asura_Collection_BinaryTree<unsigned int,Asura_ConstReferenceWrapper<Asura_ClassFactory_CreationFunctor_Base>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > m_xCreationFunctors;
    /* 0x0010 */ Asura_Collection_BinaryTree<unsigned int,unsigned int,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > m_xCreationOverrides;
    static const unsigned int s_uInvalidHashID;
    Asura_ClassFactory_Base();
private:
    Asura_ClassFactory_Base(const Asura_ClassFactory_Base &);
protected:
    bool RegisterCreation_Internal(const unsigned int uClassHash, const char *szName, const char *szDescription, const Asura_ClassFactory_CreationFunctor_Base &xFunctor);
private:
    static const unsigned int s_uChunkVersion;
    Asura_ClassFactory_Base &operator=(const Asura_ClassFactory_Base &);
};

// pdbx: 0x1724, 32 bytes
class Asura_ConcreteClassFactory : public Asura_ClassFactory_Base {
public:
    static bool RegisterCreation(const unsigned int uClassHash, const char *szName, const char *szDescription, const Asura_ClassFactory_CreationFunctor_Base &xFunctor);
    typedef Asura_ClassFactory_Base PARENT;
private:
    Asura_ConcreteClassFactory();
    Asura_ConcreteClassFactory(const Asura_ConcreteClassFactory &);
    Asura_ConcreteClassFactory &operator=(const Asura_ConcreteClassFactory &);
    static Asura_ConcreteClassFactory &GetInstance();
};

// pdbx: class template (18 instances in PDB)
template <typename T>
class Asura_AbstractClassFactory : public Asura_ClassFactory_Base {
public:
    Asura_AbstractClassFactory();
private:
    Asura_AbstractClassFactory(const Asura_AbstractClassFactory<T> &);
public:
    bool RegisterCreation(const unsigned int, const char *, const char *, const Asura_ClassFactory_CreationFunctor_Base &);
    bool Create(const unsigned int, T *&, const bool) const;
    bool Create(const T &, T *&, const bool) const;
    bool Create(Asura_Chunk_Stream &, T *&, const bool) const;
    bool WriteToChunkStream(Asura_Chunk_Stream &, const T *) const;
    typedef Asura_ClassFactory_Base PARENT;
private:
    Asura_AbstractClassFactory<T> &operator=(const Asura_AbstractClassFactory<T> &);
};

// pdbx: class template (59 instances in PDB)
template <typename T>
class Asura_AbstractClassFactory_CreationFunctor : public Asura_ClassFactory_CreationFunctor_Base {
public:
    Asura_AbstractClassFactory_CreationFunctor();
private:
    Asura_AbstractClassFactory_CreationFunctor(const Asura_AbstractClassFactory_CreationFunctor<T> &);
public:
    virtual void *Create() const;
    virtual void *Create(const void *) const;
private:
    Asura_AbstractClassFactory_CreationFunctor<T> &operator=(const Asura_AbstractClassFactory_CreationFunctor<T> &);
};

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_ConcreteClassFactory_CreationFunctor : public Asura_ClassFactory_CreationFunctor_Base {
public:
    Asura_ConcreteClassFactory_CreationFunctor();
private:
    Asura_ConcreteClassFactory_CreationFunctor(const Asura_ConcreteClassFactory_CreationFunctor<T> &);
public:
    virtual void *Create() const;
    virtual void *Create(const void *) const;
private:
    Asura_ConcreteClassFactory_CreationFunctor<T> &operator=(const Asura_ConcreteClassFactory_CreationFunctor<T> &);
};
