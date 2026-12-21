#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Events/Asura_Event.h"
#include "Entity/Container/Asura_ContainerState.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_ConstIterator_RandomAccess;
class Asura_EventContextCollection;
template <typename T> class Asura_Iterator_RandomAccess;

// pdbx: 0x1E531, 12 bytes, vtable 0x0195FC8C
class Asura_EventCondition_ContainerCollectionStateChangedTo : public Asura_EventCondition {
public:
    class Cache : public Asura_EventCondition::Cache {
    public:
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventCondition_ContainerCollectionStateChangedTo::Cache &xOther);
        Cache(const Asura_EventCondition_ContainerCollectionStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts);
        virtual bool IsConditionMet(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_Collection_Vector<unsigned int> StateCollection;
        typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateIterator;
        typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateConstIterator;
    protected:
        /* 0x0008 */ unsigned int m_uUniqueID;
        /* 0x000C */ unsigned int m_uStateHash;
        /* 0x0010 */ Asura_Collection_Vector<unsigned int> m_xCurrentStates;
        void InitialiseClient(const Asura_EventContextCollection &xContexts);
        void InitialiseServer(const Asura_EventContextCollection &xContexts);
        bool IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const;
        bool IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const;
    public:
        typedef Asura_EventCondition::Cache PARENT;
    private:
        Asura_EventCondition_ContainerCollectionStateChangedTo::Cache &operator=(const Asura_EventCondition_ContainerCollectionStateChangedTo::Cache &);
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventCondition_ContainerCollectionStateChangedTo();
    Asura_EventCondition_ContainerCollectionStateChangedTo(const Asura_EventCondition_ContainerCollectionStateChangedTo &xOther);
    Asura_EventCondition_ContainerCollectionStateChangedTo &operator=(const Asura_EventCondition_ContainerCollectionStateChangedTo &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    unsigned int &GetHashRef();
    void SetStateHash(unsigned int);
    unsigned int GetStateHash() const;
protected:
    /* 0x0004 */ unsigned int m_uHash;
    /* 0x0008 */ unsigned int m_uStateHash;
public:
    typedef Asura_EventCondition PARENT;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E55D, 12 bytes, vtable 0x0195FE04
class Asura_EventCondition_ContainerCollectionParentStateChangedTo : public Asura_EventCondition {
public:
    class Cache : public Asura_EventCondition::Cache {
    public:
        typedef Asura_EventCondition::Cache PARENT;
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache &xOther);
        Cache(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts);
        virtual ~Cache();
        virtual bool IsConditionMet(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_Collection_Vector<unsigned int> StateCollection;
        typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateIterator;
        typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateConstIterator;
    protected:
        /* 0x0008 */ unsigned int m_uUniqueID;
        /* 0x000C */ unsigned int m_uStateHash;
        /* 0x0010 */ Asura_Collection_Vector<unsigned int> m_xCurrentStates;
        void InitialiseClient(const Asura_EventContextCollection &xContexts);
        void InitialiseServer(const Asura_EventContextCollection &xContexts);
        bool IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const;
        bool IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const;
    private:
        Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache &operator=(const Asura_EventCondition_ContainerCollectionParentStateChangedTo::Cache &);
    };
    typedef Asura_EventCondition PARENT;
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventCondition_ContainerCollectionParentStateChangedTo();
    Asura_EventCondition_ContainerCollectionParentStateChangedTo(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xOther);
    virtual ~Asura_EventCondition_ContainerCollectionParentStateChangedTo();
    Asura_EventCondition_ContainerCollectionParentStateChangedTo &operator=(const Asura_EventCondition_ContainerCollectionParentStateChangedTo &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    void SetStateHash(unsigned int);
    unsigned int GetStateHash() const;
    void SetParentCollectionHash(unsigned int);
    unsigned int GetParentCollectionHash() const;
protected:
    /* 0x0004 */ unsigned int m_uStateHash;
    /* 0x0008 */ unsigned int m_uParentCollectionHash;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E589, 12 bytes, vtable 0x01960040
class Asura_EventCondition_ContainerCollectionChildStateChangedTo : public Asura_EventCondition {
public:
    class Cache : public Asura_EventCondition::Cache {
    public:
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache &xOther);
        Cache(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xCondition, const Asura_EventContextCollection &xContexts);
        virtual bool IsConditionMet(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_Collection_Vector<unsigned int> StateCollection;
        typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateIterator;
        typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > StateConstIterator;
    protected:
        /* 0x0008 */ unsigned int m_uChildUniqueID;
        /* 0x000C */ unsigned int m_uStateHash;
        /* 0x0010 */ Asura_Collection_Vector<unsigned int> m_xCurrentStates;
        void InitialiseClient(const Asura_EventContextCollection &xContexts);
        void InitialiseServer(const Asura_EventContextCollection &xContexts);
        bool IsConditionMetOnClient(const Asura_EventContextCollection &xContexts) const;
        bool IsConditionMetOnServer(const Asura_EventContextCollection &xContexts) const;
    public:
        typedef Asura_EventCondition::Cache PARENT;
    private:
        Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache &operator=(const Asura_EventCondition_ContainerCollectionChildStateChangedTo::Cache &);
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventCondition_ContainerCollectionChildStateChangedTo();
    Asura_EventCondition_ContainerCollectionChildStateChangedTo(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xOther);
    Asura_EventCondition_ContainerCollectionChildStateChangedTo &operator=(const Asura_EventCondition_ContainerCollectionChildStateChangedTo &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    void SetChildHash(unsigned int);
    unsigned int GetChildHash() const;
    unsigned int &GetChildHashRef();
    void SetStateHash(unsigned int);
    unsigned int GetStateHash() const;
protected:
    /* 0x0004 */ unsigned int m_uChildHash;
    /* 0x0008 */ unsigned int m_uStateHash;
public:
    typedef Asura_EventCondition PARENT;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E5B5, 8 bytes, vtable 0x01960118
class Asura_EventCondition_ContainerMeshAnimFinished : public Asura_EventCondition {
public:
    class Cache : public Asura_EventCondition::Cache {
    public:
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventCondition_ContainerMeshAnimFinished::Cache &xOther);
        Cache(const Asura_EventCondition_ContainerMeshAnimFinished &xCondition, const Asura_EventContextCollection &xContexts);
        virtual ~Cache();
        virtual bool IsConditionMet(const Asura_EventContextCollection &xContexts) const;
        typedef Asura_EventCondition::Cache PARENT;
    private:
        Asura_EventCondition_ContainerMeshAnimFinished::Cache &operator=(const Asura_EventCondition_ContainerMeshAnimFinished::Cache &);
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventCondition_ContainerMeshAnimFinished();
    Asura_EventCondition_ContainerMeshAnimFinished(const Asura_EventCondition_ContainerMeshAnimFinished &xOther);
    virtual ~Asura_EventCondition_ContainerMeshAnimFinished();
    Asura_EventCondition_ContainerMeshAnimFinished &operator=(const Asura_EventCondition_ContainerMeshAnimFinished &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventCondition::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    void SetChildHash(unsigned int);
    unsigned int GetChildHash() const;
    unsigned int &GetChildHashRef();
protected:
    /* 0x0004 */ unsigned int m_uChildHash;
public:
    typedef Asura_EventCondition PARENT;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E5E3, 16 bytes, vtable 0x01960214
class Asura_EventAction_ContainerCollectionApplyDamageTo : public Asura_EventAction {
public:
    class Cache : public Asura_EventAction::Cache {
    public:
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageTo::Cache &xOther);
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageTo &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    protected:
        /* 0x0008 */ unsigned int m_uUniqueID;
    public:
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerCollectionApplyDamageTo::Cache &operator=(const Asura_EventAction_ContainerCollectionApplyDamageTo::Cache &);
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventAction_ContainerCollectionApplyDamageTo();
    Asura_EventAction_ContainerCollectionApplyDamageTo(const Asura_EventAction_ContainerCollectionApplyDamageTo &xOther);
    Asura_EventAction_ContainerCollectionApplyDamageTo &operator=(const Asura_EventAction_ContainerCollectionApplyDamageTo &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    unsigned int &GetHashRef();
    void SetDamage(float);
    void SetDamage(float, float);
    float GetMinDamage() const;
    float GetMaxDamage() const;
protected:
    /* 0x0004 */ unsigned int m_uHash;
    /* 0x0008 */ float m_fMinDamage;
    /* 0x000C */ float m_fMaxDamage;
public:
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E610, 12 bytes, vtable 0x01960364
class Asura_EventAction_ContainerCollectionApplyDamageToParent : public Asura_EventAction {
public:
    class Cache : public Asura_EventAction::Cache {
    public:
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache &xOther);
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache &operator=(const Asura_EventAction_ContainerCollectionApplyDamageToParent::Cache &);
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventAction_ContainerCollectionApplyDamageToParent();
    Asura_EventAction_ContainerCollectionApplyDamageToParent(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xOther);
    Asura_EventAction_ContainerCollectionApplyDamageToParent &operator=(const Asura_EventAction_ContainerCollectionApplyDamageToParent &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    void SetDamage(float);
    void SetDamage(float, float);
    float GetMinDamage() const;
    float GetMaxDamage() const;
protected:
    /* 0x0004 */ float m_fMinDamage;
    /* 0x0008 */ float m_fMaxDamage;
public:
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E640, 28 bytes, vtable 0x01960584
class Asura_EventAction_ContainerCollectionApplyDamageToChild : public Asura_EventAction {
public:
    class Cache : public Asura_EventAction::Cache {
    public:
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache &xOther);
        Cache(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    protected:
        /* 0x0008 */ Asura_Collection_Vector<unsigned int> m_xChildUniqueIDs;
    public:
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache &operator=(const Asura_EventAction_ContainerCollectionApplyDamageToChild::Cache &);
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventAction_ContainerCollectionApplyDamageToChild();
    Asura_EventAction_ContainerCollectionApplyDamageToChild(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xOther);
    Asura_EventAction_ContainerCollectionApplyDamageToChild &operator=(const Asura_EventAction_ContainerCollectionApplyDamageToChild &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    const Asura_Collection_Vector<unsigned int> &GetChildHashVector() const;
    Asura_Collection_Vector<unsigned int> &GetChildHashVector();
    void SetDamage(float);
    void SetDamage(float, float);
    float GetMinDamage() const;
    float GetMaxDamage() const;
protected:
    /* 0x0004 */ Asura_Collection_Vector<unsigned int> m_xChildHashes;
    /* 0x0014 */ float m_fMinDamage;
    /* 0x0018 */ float m_fMaxDamage;
public:
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E66C, 16 bytes, vtable 0x019608BC
class Asura_EventAction_ContainerAttachmentPlayOneshotPFX : public Asura_EventAction {
public:
    class Cache : public Asura_EventAction::Cache {
    public:
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache &xOther);
        Cache(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    protected:
        /* 0x0008 */ unsigned int m_uParentCollectionUniqueID;
        /* 0x000C */ unsigned int m_uAttachmentIndex;
    public:
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache &operator=(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX::Cache &);
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventAction_ContainerAttachmentPlayOneshotPFX();
    Asura_EventAction_ContainerAttachmentPlayOneshotPFX(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xOther);
    Asura_EventAction_ContainerAttachmentPlayOneshotPFX &operator=(const Asura_EventAction_ContainerAttachmentPlayOneshotPFX &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    void SetAttachmentHash(unsigned int);
    unsigned int GetAttachmentHash() const;
    unsigned int &GetAttachmentHashRef();
    void SetPFXHash(unsigned int);
    unsigned int GetPFXHash() const;
    bool CanCreatePFXUp() const;
protected:
    /* 0x0004 */ unsigned int m_uAttachmentHash;
    /* 0x0008 */ unsigned int m_uPFXHash;
    /* 0x000C */ bool m_bCreatePFXUp;
public:
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E697, 8 bytes, vtable 0x019609E0
class Asura_EventAction_ContainerEntitySendMessages : public Asura_EventAction {
public:
    class Cache : public Asura_EventAction::Cache {
    public:
        typedef Asura_EventAction::Cache PARENT;
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventAction_ContainerEntitySendMessages::Cache &xOther);
        Cache(const Asura_EventAction_ContainerEntitySendMessages &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    private:
        Asura_EventAction_ContainerEntitySendMessages::Cache &operator=(const Asura_EventAction_ContainerEntitySendMessages::Cache &);
    };
    typedef Asura_EventAction PARENT;
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventAction_ContainerEntitySendMessages();
    Asura_EventAction_ContainerEntitySendMessages(const Asura_EventAction_ContainerEntitySendMessages &xOther);
    Asura_EventAction_ContainerEntitySendMessages &operator=(const Asura_EventAction_ContainerEntitySendMessages &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    void SetEntityEventID(int);
    int GetEntityEventID() const;
protected:
    /* 0x0004 */ int m_iEventID;
private:
    static const unsigned int s_uChunkVersion;
};

// pdbx: 0x1E6C2, 44 bytes, vtable 0x01960B44
class Asura_EventAction_ContainerCollectionChangeInputState : public Asura_EventAction {
public:
    class Cache : public Asura_EventAction::Cache {
    public:
        static unsigned int GetStaticClassHash();
        virtual unsigned int GetClassHash() const;
        Cache();
        Cache(const Asura_EventAction_ContainerCollectionChangeInputState::Cache &xOther);
        Cache(const Asura_EventAction_ContainerCollectionChangeInputState &xAction, const Asura_EventContextCollection &xContexts);
        virtual void Execute(Asura_EventContextCollection &xContexts) const;
    protected:
        /* 0x0008 */ unsigned int m_uUniqueID;
    public:
        typedef Asura_EventAction::Cache PARENT;
    private:
        Asura_EventAction_ContainerCollectionChangeInputState::Cache &operator=(const Asura_EventAction_ContainerCollectionChangeInputState::Cache &);
    };
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    virtual bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_EventAction_ContainerCollectionChangeInputState();
    Asura_EventAction_ContainerCollectionChangeInputState(const Asura_EventAction_ContainerCollectionChangeInputState &xOther);
    Asura_EventAction_ContainerCollectionChangeInputState &operator=(const Asura_EventAction_ContainerCollectionChangeInputState &xOther);
    virtual bool CanCreateCache(const Asura_EventContextCollection &xContexts) const;
    virtual Asura_EventAction::Cache *CreateCache(const Asura_EventContextCollection &xContexts) const;
    const Asura_Container_InputState &GetInputState() const;
    bool IsPermanentOverride() const;
protected:
    /* 0x0004 */ Asura_Container_InputState m_xInputState;
    /* 0x0028 */ bool m_bPermanentOverride;
public:
    typedef Asura_EventAction PARENT;
private:
    static const unsigned int s_uChunkVersion;
};
