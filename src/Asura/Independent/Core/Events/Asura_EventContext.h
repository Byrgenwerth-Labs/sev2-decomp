#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Iterator_HashTable.h"
#include "Core/Asura_ClassFactory.h"
































// vtable: 0x01960D70
class Asura_EventContext {
public:
    typedef Asura_AbstractClassFactory<Asura_EventContext> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x00D0F470
    static Asura_AbstractClassFactory<Asura_EventContext> &GetClassFactory()
    {
        static Asura_AbstractClassFactory<Asura_EventContext> xClassFactory;
        return xClassFactory;
    }

    // match: 0x00F0C750
    virtual Asura_EventContext *Duplicate() const { Asura_EventContext *pxNewClass; if (GetClassFactory().Create(*this, pxNewClass, true)) { return pxNewClass; } else { return NULL; } } // vtable +0x04


    // match: 0x00F0C8D0
    virtual ~Asura_EventContext() {} // vtable +0x08
protected:
    // match: 0x00F0C810
    Asura_EventContext() {}
    // match: 0x00F0CB50
    Asura_EventContext(const Asura_EventContext &xOther) {}
private:
    Asura_EventContext &operator=(const Asura_EventContext &);
};
















// pdbx: 0xDFF3, 24 bytes
class Asura_EventContextCollection {
public:

    // match: 0x00D0F8D0
    Asura_EventContextCollection(const unsigned int uFlags) : m_xContextCollection(16, NULL), m_uFlags(uFlags)
    {}
private:
    Asura_EventContextCollection(const Asura_EventContextCollection &);
public:
    ~Asura_EventContextCollection();








    // match: 0x00D0F940
    bool IsEmpty() const { return m_xContextCollection.IsEmpty(); }
    Asura_EventContextCollection *Clone() const;



    // match: 0x00D0F990
    unsigned int GetFlags() const { return m_uFlags; }



















    // match: 0x00EC0B90
    template <typename T>
    bool Create(T *&pxContext)
    {
        const unsigned int uClassHash = T::GetStaticClassHash();
        Asura_AbstractClassFactory<Asura_EventContext> &xClassFactory = Asura_EventContext::GetClassFactory();
        Asura_EventContext *pxNewContext;
        if (xClassFactory.Create(uClassHash, pxNewContext, true)) {
            if (m_xContextCollection.Insert(uClassHash, pxNewContext)) {
                pxContext = static_cast<T *>(pxNewContext);
                return true;
            } else {
                xClassFactory.Destroy(pxNewContext);
                return false;
            }
        } else {
            return false;
        }
    }
    typedef Asura_Collection_HashTable<unsigned int,Asura_EventContext *,Asura_Default_Hash<unsigned int> > ContextCollection;

































    // match: 0x00F064F0
    template <typename T>
    bool Find(T *&pxContext)
    {
        const unsigned int uClassHash = T::GetStaticClassHash();
        ContextCollection::Iterator xIterator = m_xContextCollection.FindIterator(uClassHash);


        if (xIterator.IsInvalid()) {




            ASURA_ASSERTF(false, "Failed to find event-context %08X - did you add it to the collection?", T::GetStaticClassHash());

            return false;

        } else {

            pxContext = static_cast<T *>(xIterator.GetData());
            return pxContext != NULL;
        }
    }
    // match: 0x00F05DD0
    template <typename T>
    bool Find(const T *&pxContext) const
    {
        const unsigned int uClassHash = T::GetStaticClassHash();
        ContextCollection::ConstIterator xIterator = m_xContextCollection.FindIterator(uClassHash);


        if (xIterator.IsInvalid()) {




            ASURA_ASSERTF(false, "Failed to find event-context %08X - did you add it to the collection?", T::GetStaticClassHash());

            return false;

        } else {

            pxContext = static_cast<const T *>(xIterator.GetData());
            return pxContext != NULL;
        }
    }
private:
    /* 0x0000 */ Asura_Collection_HashTable<unsigned int,Asura_EventContext *,Asura_Default_Hash<unsigned int> > m_xContextCollection;
    /* 0x0014 */ const unsigned int m_uFlags;
    Asura_EventContextCollection &operator=(const Asura_EventContextCollection &);
};
