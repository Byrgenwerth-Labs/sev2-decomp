#pragma once

#include "Core/Asura_ClassFactory.h"
#include "Collections/Asura_Collection_Map.h"
class Asura_Chunk_Stream;
template <typename T1, typename T2> class Asura_Collection_MultiMap;
class Asura_EventContextCollection;
template <typename T> class Asura_TrackingHandlePool;
// vtable: 0x0193C2F4
// pdbx: 0xE14A, 4 bytes
class Asura_EventCondition {
public:
    // vtable: 0x0193C2BC
    class Cache {
    public:
        typedef Asura_AbstractClassFactory<Asura_EventCondition::Cache> ClassFactory;
        virtual unsigned int GetClassHash() const = 0; // vtable +0x00
        // match: 0x00D0BD10
        // Asura_EventCondition::Cache::Duplicate
        virtual Asura_EventCondition::Cache *Duplicate() const { Asura_EventCondition::Cache *pxNewClass; if (Asura_EventCondition::Cache::GetClassFactory().Create(*this, pxNewClass, true)) { return pxNewClass; } else { return NULL; } } // vtable +0x04
        // match: 0x00D0BDD0
        // Asura_EventCondition::Cache::GetClassFactory
        static Asura_AbstractClassFactory<Asura_EventCondition::Cache> &GetClassFactory() { static Asura_AbstractClassFactory<Asura_EventCondition::Cache> xClassFactory; return xClassFactory; }
        // match: 0x00D0BF20
        // Asura_EventCondition::Cache::~Cache
        virtual ~Cache() { } // vtable +0x08
        virtual bool IsConditionMet(const Asura_EventContextCollection &) const = 0; // vtable +0x0C
    protected:
        // match: 0x00D0DB90
        // Asura_EventCondition::Cache::Cache
        Cache() { }
        // match: 0x00D0C0F0
        // Asura_EventCondition::Cache::Cache
        Cache(const Asura_EventCondition &xCondition, const Asura_EventContextCollection &xContexts) : m_pxCondition(&xCondition) { }
        // match: 0x00D0BE50
        // Asura_EventCondition::Cache::Cache
        Cache(const Asura_EventCondition::Cache &xOther) : m_pxCondition(xOther.m_pxCondition) { }
        // match: 0x00EFFE60
        const Asura_EventCondition &GetCondition() const { return *m_pxCondition; }
    private:
        /* 0x0004 */ const Asura_EventCondition *m_pxCondition;
        Asura_EventCondition::Cache &operator=(const Asura_EventCondition::Cache &);
    };
    typedef Asura_AbstractClassFactory<Asura_EventCondition> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x00D0C4A0
    // Asura_EventCondition::Duplicate
    virtual Asura_EventCondition *Duplicate() const { Asura_EventCondition *pxNewClass; if (Asura_EventCondition::GetClassFactory().Create(*this, pxNewClass, true)) { return pxNewClass; } else { return NULL; } } // vtable +0x04
    // match: 0x00CFFC80
    static Asura_AbstractClassFactory<Asura_EventCondition> &GetClassFactory() { static Asura_AbstractClassFactory<Asura_EventCondition> xClassFactory; return xClassFactory; }
    // match: 0x00D0C660
    // Asura_EventCondition::ReadFromChunkStream
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { return true; } // vtable +0x08
    // match: 0x00D0C6A0
    // Asura_EventCondition::WriteToChunkStream
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const { return true; } // vtable +0x0C
    // match: 0x00D0C620
    // Asura_EventCondition::~Asura_EventCondition
    virtual ~Asura_EventCondition() { } // vtable +0x10
    virtual bool CanCreateCache(const Asura_EventContextCollection &) const = 0; // vtable +0x14
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &) const = 0; // vtable +0x18
protected:
    // match: 0x00D0E290
    // Asura_EventCondition::Asura_EventCondition
    Asura_EventCondition() { }
    // match: 0x00D0C560
    // Asura_EventCondition::Asura_EventCondition
    Asura_EventCondition(const Asura_EventCondition &xOther) { }
    // match: 0x00EFE570
    Asura_EventCondition &operator=(const Asura_EventCondition &xOther) { return *this; }
};
// vtable: 0x0193C10C
// pdbx: 0xE1AE, 4 bytes, vtable 0x0193C10C
class Asura_EventAction {
public:
    // vtable: 0x0193C0D0
    class Cache {
    public:
        typedef Asura_AbstractClassFactory<Asura_EventAction::Cache> ClassFactory;
        virtual unsigned int GetClassHash() const = 0; // vtable +0x00
        // match: 0x00D06480
        virtual Asura_EventAction::Cache *Duplicate() const { Asura_EventAction::Cache *pxNewClass; if (Asura_EventAction::Cache::GetClassFactory().Create(*this, pxNewClass, true)) { return pxNewClass; } else { return NULL; } } // vtable +0x04
        // match: 0x00D06540
        static Asura_AbstractClassFactory<Asura_EventAction::Cache> &GetClassFactory() { static Asura_AbstractClassFactory<Asura_EventAction::Cache> xClassFactory; return xClassFactory; }
        // match: 0x00D066D0
        virtual ~Cache() { } // vtable +0x08
        virtual void Execute(Asura_EventContextCollection &) const = 0; // vtable +0x0C
        // match: 0x00D06620
        virtual void OnTimerExpired(Asura_EventContextCollection &xContexts) const { } // vtable +0x10
    protected:
        Cache() { } // match: 0x00D0B490
        // match: 0x00D069A0
        Cache(const Asura_EventAction &xAction, const Asura_EventContextCollection &xContexts) : m_pxAction(&xAction) { }
        // match: 0x00D065C0
        Cache(const Asura_EventAction::Cache &xOther) : m_pxAction(xOther.m_pxAction) { }
        // match: 0x00D06C30
        const Asura_EventAction &GetAction() const { return *m_pxAction; }
    private:
        /* 0x0004 */ const Asura_EventAction *m_pxAction;
        Asura_EventAction::Cache &operator=(const Asura_EventAction::Cache &);
    };
    typedef Asura_AbstractClassFactory<Asura_EventAction> ClassFactory;
    virtual unsigned int GetClassHash() const = 0; // vtable +0x00
    // match: 0x00D06F10
    virtual Asura_EventAction *Duplicate() const { Asura_EventAction *pxNewClass; if (Asura_EventAction::GetClassFactory().Create(*this, pxNewClass, true)) { return pxNewClass; } else { return NULL; } } // vtable +0x04
    // match: 0x00CFFD00
    static Asura_AbstractClassFactory<Asura_EventAction> &GetClassFactory() { static Asura_AbstractClassFactory<Asura_EventAction> xClassFactory; return xClassFactory; }
    // match: 0x00D070D0
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { return true; } // vtable +0x08
    // match: 0x00D07110
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const { return true; } // vtable +0x0C
    // match: 0x00D07090
    virtual ~Asura_EventAction() { } // vtable +0x10
    virtual bool CanCreateCache(const Asura_EventContextCollection &) const = 0; // vtable +0x14
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &) const = 0; // vtable +0x18
protected:
    // match: 0x00D0B980
    Asura_EventAction() { }
    // match: 0x00D06FD0
    Asura_EventAction(const Asura_EventAction &xOther) { }
    // match: 0x00D074D0
    Asura_EventAction &operator=(const Asura_EventAction &xOther) { return *this; }
};
// pdbx: 0xE23A, 8 bytes
class Asura_EventAction_CacheIdentifier {
public:
    Asura_EventAction_CacheIdentifier(const Asura_EventAction::Cache *pxActionCache, const int iContextHandle);
    Asura_EventAction_CacheIdentifier(const Asura_EventAction_CacheIdentifier &xOther);
    Asura_EventAction_CacheIdentifier &operator=(const Asura_EventAction_CacheIdentifier &xOther);
    ~Asura_EventAction_CacheIdentifier();
    // match: 0x00D00AE0
    const Asura_EventAction::Cache *GetCache() const { return m_pxCache; }
    // match: 0x00D00B20
    int GetContextHandle() const { return m_iContextHandle; }
private:
    /* 0x0000 */ const Asura_EventAction::Cache *m_pxCache;
    /* 0x0004 */ int m_iContextHandle;
};

// guess: Asura_Event_System: out-of-line functions in Asura_Event.cpp (9)
// pdbx: 0x20BEE, 1 bytes
class Asura_Event_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static bool RegisterActionTimer(const float fDuration, const Asura_EventAction::Cache *const pxActionCache, const Asura_EventContextCollection &xContexts);
    static bool UnregisterActionTimer(const Asura_EventAction::Cache *const pxActionCache);
private:
    static void UpdateTimers();
    static void ResetClonedEventContextPool();
    static void DeleteClonedEventContext(const int iContextHandle);
public:
    typedef Asura_Collection_MultiMap<float,Asura_EventAction_CacheIdentifier> EventActionTimerCollection;
private:
    static Asura_Collection_MultiMap<float,Asura_EventAction_CacheIdentifier> s_xEventActionTimers;
    static Asura_TrackingHandlePool<Asura_EventContextCollection *> s_xClonedEventContextPool;
};


















































































// pdbx: 0xE215, 8 bytes
class Asura_Event {
public:
    class Cache {
    public:
        // match: 0x00D05420
        static unsigned int GetStaticClassHash() { return 0x224B6B95u; }
        unsigned int GetClassHash() const;
        // match: 0x00D05500
        Cache() : m_pxCondition(NULL), m_pxAction(NULL) {}
        Cache(const Asura_Event::Cache &xOther);
        Cache(const Asura_Event &xEvent, const Asura_EventContextCollection &xContexts);
        ~Cache();
        bool Handle(Asura_EventContextCollection &xContexts) const;
    private:
        /* 0x0000 */ Asura_EventCondition::Cache *m_pxCondition;
        /* 0x0004 */ Asura_EventAction::Cache *m_pxAction;
        static const unsigned int s_uChunkVersion;
        Asura_Event::Cache &operator=(const Asura_Event::Cache &);
    };
    // match: 0x00D05850
    static unsigned int GetStaticClassHash() { return 0xE0518C0Du; }
    unsigned int GetClassHash() const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Event();
    Asura_Event(Asura_Chunk_Stream &xStream);
    Asura_Event(const Asura_Event &xOther);
    ~Asura_Event();
    Asura_Event &operator=(const Asura_Event &xOther);
    bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    Asura_Event::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Asura_Event::Cache(*this, xContexts); } // match: 0x00EA9B20
    static void DestroyCache(Asura_Event::Cache *&pxCache) { delete pxCache; pxCache = NULL; } // match: 0x00EA7C50
    // match: 0x00CFF680
    const Asura_EventCondition *GetCondition() const { return m_pxCondition; }
    // match: 0x00CFF6C0
    const Asura_EventAction *GetAction() const { return m_pxAction; }
private:
    /* 0x0000 */ Asura_EventCondition *m_pxCondition;
    /* 0x0004 */ Asura_EventAction *m_pxAction;
    static const unsigned int s_uChunkVersion;
};
















// match: 0x00EE48E0
static inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Event &xEvent)
{
    xEvent.ReadFromChunkStream(xStream);
    return xStream;
}
// match: 0x00EE49A0
static inline Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_Event &xEvent)
{
    xEvent.WriteToChunkStream(xStream);
    return xStream;
}
