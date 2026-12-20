#pragma once

#include "Collections/Asura_Collection_HashTable.h"

template <typename T> class Asura_AbstractClassFactory;

// pdbx: 0xDFC6, 4 bytes, vtable 0x01960D70
class Asura_EventContext {
public:
    typedef Asura_AbstractClassFactory<Asura_EventContext> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    virtual Asura_EventContext *Duplicate() const; // vtable +0x04
    static Asura_AbstractClassFactory<Asura_EventContext> &GetClassFactory();
    virtual ~Asura_EventContext(); // vtable +0x08
protected:
    Asura_EventContext();
    Asura_EventContext(const Asura_EventContext &xOther);
private:
    Asura_EventContext &operator=(const Asura_EventContext &);
};

// pdbx: 0xDFF3, 24 bytes
class Asura_EventContextCollection {
public:
    Asura_EventContextCollection(const unsigned int uFlags);
private:
    Asura_EventContextCollection(const Asura_EventContextCollection &);
public:
    ~Asura_EventContextCollection();
    bool IsEmpty() const;
    Asura_EventContextCollection *Clone() const;
    unsigned int GetFlags() const;
    typedef Asura_Collection_HashTable<unsigned int,Asura_EventContext *,Asura_Default_Hash<unsigned int> > ContextCollection;
private:
    /* 0x0000 */ Asura_Collection_HashTable<unsigned int,Asura_EventContext *,Asura_Default_Hash<unsigned int> > m_xContextCollection;
    /* 0x0014 */ const unsigned int m_uFlags;
    Asura_EventContextCollection &operator=(const Asura_EventContextCollection &);
};
