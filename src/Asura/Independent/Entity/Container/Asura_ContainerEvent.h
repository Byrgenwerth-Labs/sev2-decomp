#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Events/Asura_Event.h"
#include "Entity/Container/Asura_ContainerState.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_ConstIterator_RandomAccess;
class Asura_EventContextCollection;
template <typename T> class Asura_Iterator_RandomAccess;































// vtable: 0x0195FC8C
class Asura_EventCondition_ContainerCollectionStateChangedTo : public Asura_EventCondition {
public:
    // match: 0x00EFE340
    static unsigned int GetStaticClassHash() { return 0x54D9BA0Cu; }
    // match: 0x00EFE2F0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x0195FB98
    class Cache : public Asura_EventCondition::Cache {
    public:
        // match: 0x00EFD940
        static unsigned int GetStaticClassHash() { return 0x12F250B6u; }
        // match: 0x00EFD8F0
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F072C0
        Cache() : m_uUniqueID(0xFFFFFFFFu), m_uStateHash(0u) { }
        // match: 0x00F07400
        Cache(const Asura_EventCondition_ContainerCollectionStateChangedTo::Cache &xOther) : Asura_EventCondition::Cache(xOther), m_uUniqueID(xOther.m_uUniqueID), m_uStateHash(xOther.m_uStateHash), m_xCurrentStates(xOther.m_xCurrentStates) { }
        Cache(const Asura_EventCondition_ContainerCollectionStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts);
        virtual bool IsConditionMet(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_Collection_Vector<unsigned int> StateCollection;
        typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateIterator;
        typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateConstIterator;
    protected:
        /* 0x0008 */ unsigned int m_uUniqueID;
        /* 0x000C */ unsigned int m_uStateHash;
        /* 0x0010 */ mutable Asura_Collection_Vector<unsigned int> m_xCurrentStates; // guess: mutable: const IsConditionMetOnClient/Server pass it to a non-const reference
        void InitialiseClient(const Asura_EventContextCollection &xContexts);
        void InitialiseServer(const Asura_EventContextCollection &xContexts);
        bool IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const;
        bool IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_EventCondition::Cache PARENT;
    private:
        Asura_EventCondition_ContainerCollectionStateChangedTo::Cache &operator=(const Asura_EventCondition_ContainerCollectionStateChangedTo::Cache &);
    };













    // match: 0x00F07790
    Asura_EventCondition_ContainerCollectionStateChangedTo() : m_uHash(0u), m_uStateHash(0u) { }
    Asura_EventCondition_ContainerCollectionStateChangedTo(const Asura_EventCondition_ContainerCollectionStateChangedTo &xOther);
    Asura_EventCondition_ContainerCollectionStateChangedTo &operator=(const Asura_EventCondition_ContainerCollectionStateChangedTo &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;



    // match: 0x00EFE380
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }
    unsigned int &GetHashRef();
    void SetStateHash(const unsigned int uHash);









    // match: 0x00EFD980
    unsigned int GetStateHash() const { return m_uStateHash; }
protected:
    /* 0x0004 */ unsigned int m_uHash;
    /* 0x0008 */ unsigned int m_uStateHash;
    typedef Asura_EventCondition PARENT;
private:
    static const unsigned int s_uChunkVersion;
};


















// vtable: 0x0195FE04
class Asura_EventCondition_ContainerCollectionParentStateChangedTo : public Asura_EventCondition {
    typedef Asura_EventCondition PARENT;
public:
    // match: 0x00EFF2C0
    static unsigned int GetStaticClassHash() { return 0x8CD41EB6u; }
    // match: 0x00EFF270
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x0195FDB0
    class Cache : public Asura_EventCondition::Cache {
        typedef Asura_EventCondition::Cache PARENT;
    public:
        // match: 0x00EFE910
        static unsigned int GetStaticClassHash() { return 0xBEC738CCu; }
        // match: 0x00EFE8C0
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F07B40
        Cache() : m_uUniqueID(0xFFFFFFFFu), m_uStateHash(0u) { }
        // match: 0x00F07C80
        Cache(const Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache &xOther) : Asura_EventCondition::Cache(xOther), m_uUniqueID(xOther.m_uUniqueID), m_uStateHash(xOther.m_uStateHash), m_xCurrentStates(xOther.m_xCurrentStates) { }
        Cache(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts);
        // match: 0x00EFEA00
        virtual ~Cache() { }
        virtual bool IsConditionMet(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_Collection_Vector<unsigned int> StateCollection;
        typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateIterator;
        typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateConstIterator;
    protected:
        /* 0x0008 */ unsigned int m_uUniqueID;
        /* 0x000C */ unsigned int m_uStateHash;
        /* 0x0010 */ mutable Asura_Collection_Vector<unsigned int> m_xCurrentStates; // guess: mutable: const IsConditionMetOnClient/Server pass it to a non-const reference
        void InitialiseClient(const Asura_EventContextCollection &xContexts);
        void InitialiseServer(const Asura_EventContextCollection &xContexts);
        bool IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const;
        bool IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const;
    private:
        Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache &operator=(const Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache &);
    };











    // match: 0x00F07FA0
    Asura_EventCondition_ContainerCollectionParentStateChangedTo() : m_uStateHash(0u), m_uParentCollectionHash(0u) { }
    Asura_EventCondition_ContainerCollectionParentStateChangedTo(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xOther);
    // match: 0x00EFF420
    virtual ~Asura_EventCondition_ContainerCollectionParentStateChangedTo() { }
    Asura_EventCondition_ContainerCollectionParentStateChangedTo &operator=(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;


    // match: 0x00EFF300
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }
    void SetStateHash(const unsigned int uHash);








    // match: 0x00EFE950
    unsigned int GetStateHash() const { return m_uStateHash; }
    void SetParentCollectionHash(unsigned int);
    unsigned int GetParentCollectionHash() const;
protected:
    /* 0x0004 */ unsigned int m_uStateHash;
    /* 0x0008 */ unsigned int m_uParentCollectionHash;
private:
    static const unsigned int s_uChunkVersion;
};

















// vtable: 0x01960040
class Asura_EventCondition_ContainerCollectionChildStateChangedTo : public Asura_EventCondition {
public:
    // match: 0x00F00690
    static unsigned int GetStaticClassHash() { return 0xC0E2404Cu; }
    // match: 0x00F00640
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x0195FEC8
    class Cache : public Asura_EventCondition::Cache {
    public:
        // match: 0x00EFF860
        static unsigned int GetStaticClassHash() { return 0x32AD21u; }
        // match: 0x00EFF810
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F08350
        Cache() : m_uChildUniqueID(0xFFFFFFFFu), m_uStateHash(0u) { }
        // match: 0x00F08490
        Cache(const Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache &xOther) : Asura_EventCondition::Cache(xOther), m_uChildUniqueID(xOther.m_uChildUniqueID), m_uStateHash(xOther.m_uStateHash), m_xCurrentStates(xOther.m_xCurrentStates) { }
        Cache(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts);
        virtual bool IsConditionMet(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_Collection_Vector<unsigned int> StateCollection;
        typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateIterator;
        typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateConstIterator;
    protected:
        /* 0x0008 */ unsigned int m_uChildUniqueID;
        /* 0x000C */ unsigned int m_uStateHash;
        /* 0x0010 */ mutable Asura_Collection_Vector<unsigned int> m_xCurrentStates; // guess: mutable: const IsConditionMetOnClient/Server pass it to a non-const reference
        void InitialiseClient(const Asura_EventContextCollection &xContexts);
        void InitialiseServer(const Asura_EventContextCollection &xContexts);
        bool IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const;
        bool IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_EventCondition::Cache PARENT;
    private:
        Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache &operator=(const Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache &);
    };













    // match: 0x00F087B0
    Asura_EventCondition_ContainerCollectionChildStateChangedTo() : m_uChildHash(0u), m_uStateHash(0u) { }
    Asura_EventCondition_ContainerCollectionChildStateChangedTo(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xOther);
    Asura_EventCondition_ContainerCollectionChildStateChangedTo &operator=(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;



    // match: 0x00F006D0
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }
    void SetChildHash(const unsigned int);








    // match: 0x00EFFEA0
    unsigned int GetChildHash() const { return m_uChildHash; }
    unsigned int &GetChildHashRef();
    void SetStateHash(const unsigned int uHash);
    // match: 0x00EFF8A0
    unsigned int GetStateHash() const { return m_uStateHash; }
protected:
    /* 0x0004 */ unsigned int m_uChildHash;
    /* 0x0008 */ unsigned int m_uStateHash;
    typedef Asura_EventCondition PARENT;
private:
    static const unsigned int s_uChunkVersion;
};
















// vtable: 0x01960118
class Asura_EventCondition_ContainerMeshAnimFinished : public Asura_EventCondition {
public:
    // match: 0x00F00F70
    static unsigned int GetStaticClassHash() { return 0x4E114120u; }
    // match: 0x00F00F20
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x01960104
    class Cache : public Asura_EventCondition::Cache {
    public:
        // match: 0x00F00BF0
        static unsigned int GetStaticClassHash() { return 0x7A1C6B22u; }
        // match: 0x00F00BA0
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F08B60
        Cache() { }
        // match: 0x00F08C70
        Cache(const Asura_EventCondition_ContainerMeshAnimFinished::Cache &xOther) : Asura_EventCondition::Cache(xOther) { }
        Cache(const Asura_EventCondition_ContainerMeshAnimFinished &xCondition, const Asura_EventContextCollection &xContexts);
        // match: 0x00F00CA0
        virtual ~Cache() { }
        virtual bool IsConditionMet(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_EventCondition::Cache PARENT;
    private:
        Asura_EventCondition_ContainerMeshAnimFinished::Cache &operator=(const Asura_EventCondition_ContainerMeshAnimFinished::Cache &);
    };
    // match: 0x00F08F60
    Asura_EventCondition_ContainerMeshAnimFinished() : m_uChildHash(0u) { }
    Asura_EventCondition_ContainerMeshAnimFinished(const Asura_EventCondition_ContainerMeshAnimFinished &xOther);
    // match: 0x00F010D0
    virtual ~Asura_EventCondition_ContainerMeshAnimFinished() { }
    Asura_EventCondition_ContainerMeshAnimFinished &operator=(const Asura_EventCondition_ContainerMeshAnimFinished &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    // match: 0x00F00FB0
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }
    void SetChildHash(const unsigned int);









    // match: 0x00F00E20
    unsigned int GetChildHash() const { return m_uChildHash; }
    unsigned int &GetChildHashRef();
protected:
    /* 0x0004 */ unsigned int m_uChildHash;
    typedef Asura_EventCondition PARENT;
private:
    static const unsigned int s_uChunkVersion;
};













// vtable: 0x01960214
class Asura_EventAction_ContainerCollectionApplyDamageTo : public Asura_EventAction {
public:
    // match: 0x00F01AA0
    static unsigned int GetStaticClassHash() { return 0x6DABF855u; }
    // match: 0x00F01A50
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x019601B8
    class Cache : public Asura_EventAction::Cache {
    public:
        // match: 0x00F014C0
        static unsigned int GetStaticClassHash() { return 0xF1F41E4Du; }
        // match: 0x00F01470
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F09300
        Cache() : m_uUniqueID(0xFFFFFFFFu) { }
        // match: 0x00F09420
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageTo::Cache &xOther) : Asura_EventAction::Cache(xOther), m_uUniqueID(xOther.m_uUniqueID) { }
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageTo &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    protected:
        // guess: mutable: Execute() const assigns it
        /* 0x0008 */ mutable unsigned int m_uUniqueID;
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerCollectionApplyDamageTo::Cache &operator=(const Asura_EventAction_ContainerCollectionApplyDamageTo::Cache &);
    };







    // match: 0x00F09720
    Asura_EventAction_ContainerCollectionApplyDamageTo() : m_uHash(0u), m_fMinDamage(50.0f), m_fMaxDamage(50.0f) { }
    Asura_EventAction_ContainerCollectionApplyDamageTo(const Asura_EventAction_ContainerCollectionApplyDamageTo &xOther);
    Asura_EventAction_ContainerCollectionApplyDamageTo &operator=(const Asura_EventAction_ContainerCollectionApplyDamageTo &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;



    // match: 0x00F01AE0
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }
    unsigned int &GetHashRef();
    void SetDamage(const float);
    void SetDamage(const float, const float);









    // match: 0x00F01880
    float GetMinDamage() const { return m_fMinDamage; }
    // match: 0x00F018C0
    float GetMaxDamage() const { return m_fMaxDamage; }
protected:
    /* 0x0004 */ unsigned int m_uHash;
    /* 0x0008 */ float m_fMinDamage;
    /* 0x000C */ float m_fMaxDamage;
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};
















// vtable: 0x01960364
class Asura_EventAction_ContainerCollectionApplyDamageToParent : public Asura_EventAction {
public:
    // match: 0x00F025C0
    static unsigned int GetStaticClassHash() { return 0xA3353973u; }
    // match: 0x00F02570
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x019602CC
    class Cache : public Asura_EventAction::Cache {
    public:
        // match: 0x00F02020
        static unsigned int GetStaticClassHash() { return 0x58D1EE23u; }
        // match: 0x00F01FD0
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F09AF0
        Cache() { }
        // match: 0x00F09C00
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache &xOther) : Asura_EventAction::Cache(xOther) { }
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache &operator=(const Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache &);
    };






    // match: 0x00F09EF0
    Asura_EventAction_ContainerCollectionApplyDamageToParent() : m_fMinDamage(50.0f), m_fMaxDamage(50.0f) { }
    Asura_EventAction_ContainerCollectionApplyDamageToParent(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xOther);
    Asura_EventAction_ContainerCollectionApplyDamageToParent &operator=(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;



    // match: 0x00F02600
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }
    void SetDamage(const float);
    void SetDamage(const float, const float);









    // match: 0x00F02460
    float GetMinDamage() const { return m_fMinDamage; }
    // match: 0x00F024A0
    float GetMaxDamage() const { return m_fMaxDamage; }
protected:
    /* 0x0004 */ float m_fMinDamage;
    /* 0x0008 */ float m_fMaxDamage;
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};















// vtable: 0x01960584
class Asura_EventAction_ContainerCollectionApplyDamageToChild : public Asura_EventAction {
public:
    // match: 0x00F03530
    static unsigned int GetStaticClassHash() { return 0x2DBEE9E7u; }
    // match: 0x00F034E0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x01960420
    class Cache : public Asura_EventAction::Cache {
    public:
        // match: 0x00F02B20
        static unsigned int GetStaticClassHash() { return 0x2A8850FCu; }
        // match: 0x00F02AD0
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F0A2B0
        Cache() { }
        // match: 0x00F0A3D0
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache &xOther) : Asura_EventAction::Cache(xOther), m_xChildUniqueIDs(xOther.m_xChildUniqueIDs) { }
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    protected:
        // guess: mutable: Execute() const assigns it
        /* 0x0008 */ mutable Asura_Collection_Vector<unsigned int> m_xChildUniqueIDs;
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache &operator=(const Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache &);
    };









    // match: 0x00F0A6D0
    Asura_EventAction_ContainerCollectionApplyDamageToChild() : m_fMinDamage(50.0f), m_fMaxDamage(50.0f) { }
    Asura_EventAction_ContainerCollectionApplyDamageToChild(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xOther);
    Asura_EventAction_ContainerCollectionApplyDamageToChild &operator=(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;




    // match: 0x00F03570
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }








    // match: 0x00F03380
    const Asura_Collection_Vector<unsigned int> &GetChildHashVector() const { return m_xChildHashes; }
    Asura_Collection_Vector<unsigned int> &GetChildHashVector();
    void SetDamage(const float);
    void SetDamage(const float, const float);
    // match: 0x00F033C0
    float GetMinDamage() const { return m_fMinDamage; }
    // match: 0x00F03400
    float GetMaxDamage() const { return m_fMaxDamage; }
protected:
    /* 0x0004 */ Asura_Collection_Vector<unsigned int> m_xChildHashes;
    /* 0x0014 */ float m_fMinDamage;
    /* 0x0018 */ float m_fMaxDamage;
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};



















// vtable: 0x019608BC
class Asura_EventAction_ContainerAttachmentPlayOneshotPFX : public Asura_EventAction {
public:
    // match: 0x00F045C0
    static unsigned int GetStaticClassHash() { return 0xFFA9F5BEu; }
    // match: 0x00F04570
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x01960640
    class Cache : public Asura_EventAction::Cache {
    public:
        // match: 0x00F03B90
        static unsigned int GetStaticClassHash() { return 0xBE0AE8C4u; }
        // match: 0x00F03B40
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F0AAA0
        Cache() : m_uParentCollectionUniqueID(0xFFFFFFFFu), m_uAttachmentIndex(0u) { }
        // match: 0x00F0ABD0
        Cache(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache &xOther) : Asura_EventAction::Cache(xOther), m_uParentCollectionUniqueID(xOther.m_uParentCollectionUniqueID), m_uAttachmentIndex(xOther.m_uAttachmentIndex) { }
        Cache(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    protected:
        // guess: mutable: Execute() const assigns it
        /* 0x0008 */ mutable unsigned int m_uParentCollectionUniqueID;
        /* 0x000C */ mutable unsigned int m_uAttachmentIndex;
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache &operator=(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache &);
    };







    // match: 0x00F0AEE0
    Asura_EventAction_ContainerAttachmentPlayOneshotPFX() : m_uAttachmentHash(0u), m_uPFXHash(0u), m_bCreatePFXUp(false) { }
    Asura_EventAction_ContainerAttachmentPlayOneshotPFX(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xOther);
    Asura_EventAction_ContainerAttachmentPlayOneshotPFX &operator=(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;



    // match: 0x00F04600
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }
    void SetAttachmentHash(const unsigned int);








    // match: 0x00F04410
    unsigned int GetAttachmentHash() const { return m_uAttachmentHash; }
    unsigned int &GetAttachmentHashRef();
    void SetPFXHash(const unsigned int);
    // match: 0x00F04450
    unsigned int GetPFXHash() const { return m_uPFXHash; }
    // match: 0x00F04490
    bool CanCreatePFXUp() const { return m_bCreatePFXUp; }
protected:
    /* 0x0004 */ unsigned int m_uAttachmentHash;
    /* 0x0008 */ unsigned int m_uPFXHash;
    /* 0x000C */ bool m_bCreatePFXUp;
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};



















// vtable: 0x019609E0
class Asura_EventAction_ContainerEntitySendMessages : public Asura_EventAction {
    typedef Asura_EventAction PARENT;
public:
    // match: 0x00F04EC0
    static unsigned int GetStaticClassHash() { return 0xCA7B34BCu; }
    // match: 0x00F04E70
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x01960974
    class Cache : public Asura_EventAction::Cache {
        typedef Asura_EventAction::Cache PARENT;
    public:
        // match: 0x00F04B30
        static unsigned int GetStaticClassHash() { return 0xF0627006u; }
        // match: 0x00F04AE0
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F0B290
        Cache() { }
        // match: 0x00F0B3A0
        Cache(const Asura_EventAction_ContainerEntitySendMessages::Cache &xOther) : Asura_EventAction::Cache(xOther) { }
        Cache(const Asura_EventAction_ContainerEntitySendMessages &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    private:
        Asura_EventAction_ContainerEntitySendMessages::Cache &operator=(const Asura_EventAction_ContainerEntitySendMessages::Cache &);
    };


    // match: 0x00F0B690
    Asura_EventAction_ContainerEntitySendMessages() : m_iEventID(-1) { }
    Asura_EventAction_ContainerEntitySendMessages(const Asura_EventAction_ContainerEntitySendMessages &xOther);
    Asura_EventAction_ContainerEntitySendMessages &operator=(const Asura_EventAction_ContainerEntitySendMessages &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;


    // match: 0x00F04F00
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }
    void SetEntityEventID(int);











    // match: 0x00F04DB0
    int GetEntityEventID() const { return m_iEventID; }
protected:
    /* 0x0004 */ int m_iEventID;
private:
    static const unsigned int s_uChunkVersion;
};











// vtable: 0x01960B44
class Asura_EventAction_ContainerCollectionChangeInputState : public Asura_EventAction {
public:
    // match: 0x00F058D0
    static unsigned int GetStaticClassHash() { return 0x89F594DAu; }
    // match: 0x00F05880
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // vtable: 0x01960A94
    class Cache : public Asura_EventAction::Cache {
    public:
        // match: 0x00F053E0
        static unsigned int GetStaticClassHash() { return 0x50DF5228u; }
        // match: 0x00F05390
        virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
        // match: 0x00F0BA30
        Cache() : m_uUniqueID(0xFFFFFFFFu) { }
        // match: 0x00F0BB50
        Cache(const Asura_EventAction_ContainerCollectionChangeInputState::Cache &xOther) : Asura_EventAction::Cache(xOther), m_uUniqueID(xOther.m_uUniqueID) { }
        Cache(const Asura_EventAction_ContainerCollectionChangeInputState &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    protected:
        // guess: mutable: Execute() const assigns it
        /* 0x0008 */ mutable unsigned int m_uUniqueID;
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerCollectionChangeInputState::Cache &operator=(const Asura_EventAction_ContainerCollectionChangeInputState::Cache &);
    };






    // match: 0x00F0BE50
    Asura_EventAction_ContainerCollectionChangeInputState() : m_bPermanentOverride(true) { m_xInputState.Reset(); }
    Asura_EventAction_ContainerCollectionChangeInputState(const Asura_EventAction_ContainerCollectionChangeInputState &xOther);
    Asura_EventAction_ContainerCollectionChangeInputState &operator=(const Asura_EventAction_ContainerCollectionChangeInputState &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;


    // match: 0x00F05910
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const { return new Cache(*this, xContexts); }








    // match: 0x00F05750
    const Asura_Container_InputState &GetInputState() const { return m_xInputState; }
    // match: 0x00F05790
    bool IsPermanentOverride() const { return m_bPermanentOverride; }
protected:
    /* 0x0004 */ Asura_Container_InputState m_xInputState;
    /* 0x0028 */ bool m_bPermanentOverride;
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};
