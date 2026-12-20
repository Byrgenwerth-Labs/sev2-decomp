#pragma once

#include "Core/Events/Asura_Event.h"
#include "Collections/Asura_Collection_Vector.h"






























// vtable: 0x0193C0E8
// pdbx: 0x20A28, 24 bytes
class Asura_EventAction_SubActionCollection : public Asura_EventAction {
public:
    // match: 0x00D071A0
    static unsigned int GetStaticClassHash() { return 0xF749D9D8u; }
    // match: 0x00D07150
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;

    // vtable: 0x0193C0B8
    // pdbx: 0x20A3E, 24 bytes
    class Cache : public Asura_EventAction::Cache {
    public:
        // match: 0x00D06760
        static unsigned int GetStaticClassHash() { return 0xDE61136Au; }
        // match: 0x00D06710
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00D0B420
        Cache() : m_xSubActionCollection() { }
        Cache(const Asura_EventAction_SubActionCollection::Cache &xOther);
        Cache(const Asura_EventAction_SubActionCollection &xAction, const Asura_EventContextCollection &xContexts);
        virtual ~Cache();
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
        virtual void OnTimerExpired(Asura_EventContextCollection &xContexts) const;
        typedef Asura_Collection_Vector<Asura_EventAction::Cache *> SubActionCollection;
        typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_EventAction::Cache *> > SubActionIterator;
        typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_EventAction::Cache *> > SubActionConstIterator;
    protected:
        Asura_Collection_Vector<Asura_EventAction::Cache *> m_xSubActionCollection;
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_SubActionCollection::Cache &operator=(const Asura_EventAction_SubActionCollection::Cache &);
    };

    typedef Asura_Collection_Vector<Asura_EventAction *> SubActionCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_EventAction *> > SubActionIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_EventAction *> > SubActionConstIterator;

    // match: 0x00D0B8F0
    Asura_EventAction_SubActionCollection() : m_xSubActionCollection() { m_fTimeDelay = 0.0f; }
    Asura_EventAction_SubActionCollection(const Asura_EventAction_SubActionCollection &xOther);
    virtual ~Asura_EventAction_SubActionCollection();
    Asura_EventAction_SubActionCollection &operator=(const Asura_EventAction_SubActionCollection &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;















    // match: 0x00D071E0
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Asura_EventAction_SubActionCollection::Cache(*this, xContexts); }
    void Clear();
    Asura_Collection_Vector<Asura_EventAction *> &GetSubActionCollection();
    // match: 0x00D06A00
    const Asura_Collection_Vector<Asura_EventAction *> &GetSubActionCollection() const { return m_xSubActionCollection; }
    // match: 0x00D06C70
    float GetTimeDelay() const { return m_fTimeDelay; }

protected:
    Asura_Collection_Vector<Asura_EventAction *> m_xSubActionCollection;
    float m_fTimeDelay;
    typedef Asura_EventAction PARENT;

private:
    static const unsigned int s_uChunkVersion;
};
