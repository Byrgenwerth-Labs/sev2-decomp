#pragma once

#include "Core/Events/Asura_EventContext.h"

class Asura_ClientContainerInstance;
class Asura_ClientEntity_Container;
class Asura_Container_Collection;
class Asura_ServerContainerInstance;
class Asura_ServerEntity_Container;

// pdbx: 0x1E6E9, 8 bytes, vtable 0x01960D60
class Asura_EventContext_ContainerCollection : public Asura_EventContext {
public:
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_ContainerCollection();
    Asura_EventContext_ContainerCollection(const Asura_EventContext_ContainerCollection &xOther);
    void SetCollectionHash(const unsigned int);
    unsigned int GetCollectionHash() const;
    Asura_Container_Collection *GetAsuraContainerCollection() const;
protected:
    /* 0x0004 */ unsigned int m_uCollectionHash;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ContainerCollection &operator=(const Asura_EventContext_ContainerCollection &);
};

// pdbx: 0x1E702, 8 bytes, vtable 0x01960D90
class Asura_EventContext_ClientEntityContainer : public Asura_EventContext {
public:
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_ClientEntityContainer();
    Asura_EventContext_ClientEntityContainer(const Asura_EventContext_ClientEntityContainer &xOther);
    void SetEntity(Asura_ClientEntity_Container &xEntity);
    Asura_ClientEntity_Container *GetEntity();
    const Asura_ClientEntity_Container *GetEntity() const;
    Asura_ClientContainerInstance *FindInstanceFromUniqueID(const unsigned int uUniqueID);
    const Asura_ClientContainerInstance *FindInstanceFromUniqueID(const unsigned int uUniqueID) const;
protected:
    /* 0x0004 */ unsigned int m_uGuid;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ClientEntityContainer &operator=(const Asura_EventContext_ClientEntityContainer &);
};

// pdbx: 0x1E71B, 8 bytes, vtable 0x01960DB0
class Asura_EventContext_ServerEntityContainer : public Asura_EventContext {
public:
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_ServerEntityContainer();
    Asura_EventContext_ServerEntityContainer(const Asura_EventContext_ServerEntityContainer &xOther);
    void SetEntity(Asura_ServerEntity_Container &xEntity);
    Asura_ServerEntity_Container *GetEntity();
    const Asura_ServerEntity_Container *GetEntity() const;
    Asura_ServerContainerInstance *FindInstanceFromUniqueID(const unsigned int);
    const Asura_ServerContainerInstance *FindInstanceFromUniqueID(const unsigned int) const;
protected:
    /* 0x0004 */ unsigned int m_uGuid;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ServerEntityContainer &operator=(const Asura_EventContext_ServerEntityContainer &);
};

// pdbx: 0x1E730, 8 bytes, vtable 0x01960DD0
class Asura_EventContext_ClientContainerInstance : public Asura_EventContext {
public:
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_ClientContainerInstance();
    Asura_EventContext_ClientContainerInstance(const Asura_EventContext_ClientContainerInstance &xOther);
    void SetInstance(Asura_ClientContainerInstance *pxInstance);
    Asura_ClientContainerInstance *GetInstance();
    const Asura_ClientContainerInstance *GetInstance() const;
protected:
    /* 0x0004 */ Asura_ClientContainerInstance *m_pxInstance;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ClientContainerInstance &operator=(const Asura_EventContext_ClientContainerInstance &);
};

// pdbx: 0x1E744, 8 bytes, vtable 0x01960E10
class Asura_EventContext_ClientContainerInstance_Collection : public Asura_EventContext_ClientContainerInstance {
public:
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_ClientContainerInstance_Collection();
    Asura_EventContext_ClientContainerInstance_Collection(const Asura_EventContext_ClientContainerInstance_Collection &xOther);
    Asura_ClientContainerInstance *FindInstanceFromHash(const unsigned int uHash);
    const Asura_ClientContainerInstance *FindInstanceFromHash(const unsigned int) const;
    typedef Asura_EventContext_ClientContainerInstance PARENT;
private:
    Asura_EventContext_ClientContainerInstance_Collection &operator=(const Asura_EventContext_ClientContainerInstance_Collection &);
};

// pdbx: 0x1E759, 8 bytes, vtable 0x01960DF0
class Asura_EventContext_ServerContainerInstance : public Asura_EventContext {
public:
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_ServerContainerInstance();
    Asura_EventContext_ServerContainerInstance(const Asura_EventContext_ServerContainerInstance &xOther);
    void SetInstance(Asura_ServerContainerInstance *pxInstance);
    Asura_ServerContainerInstance *GetInstance();
    const Asura_ServerContainerInstance *GetInstance() const;
protected:
    /* 0x0004 */ Asura_ServerContainerInstance *m_pxInstance;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ServerContainerInstance &operator=(const Asura_EventContext_ServerContainerInstance &);
};

// pdbx: 0x1E76B, 8 bytes, vtable 0x01960E30
class Asura_EventContext_ServerContainerInstance_Collection : public Asura_EventContext_ServerContainerInstance {
public:
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_ServerContainerInstance_Collection();
    Asura_EventContext_ServerContainerInstance_Collection(const Asura_EventContext_ServerContainerInstance_Collection &xOther);
    Asura_ServerContainerInstance *FindInstanceFromHash(const unsigned int uHash);
    Asura_ServerContainerInstance *FindInstanceFromUniqueID(const unsigned int uUniqueID);
    typedef Asura_EventContext_ServerContainerInstance PARENT;
private:
    Asura_EventContext_ServerContainerInstance_Collection &operator=(const Asura_EventContext_ServerContainerInstance_Collection &);
};

// pdbx: 0x1E77D, 8 bytes, vtable 0x01960E50
class Asura_EventContext_ContainerInstance_UniqueID : public Asura_EventContext {
public:
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_ContainerInstance_UniqueID();
    Asura_EventContext_ContainerInstance_UniqueID(const Asura_EventContext_ContainerInstance_UniqueID &xOther);
    unsigned int GetUniqueID() const;
    void SetUniqueID(const unsigned int uUniqueID);
protected:
    /* 0x0004 */ unsigned int m_uUniqueID;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ContainerInstance_UniqueID &operator=(const Asura_EventContext_ContainerInstance_UniqueID &);
};

// pdbx: 0x1E78F, 8 bytes, vtable 0x01960E70
class Asura_EventContext_Container_MeshAnimFinished : public Asura_EventContext {
public:
    typedef Asura_EventContext PARENT;
    static unsigned int GetStaticClassHash();
    virtual unsigned int GetClassHash() const;
    Asura_EventContext_Container_MeshAnimFinished();
    Asura_EventContext_Container_MeshAnimFinished(const Asura_EventContext_Container_MeshAnimFinished &xOther);
    unsigned int GetMeshContainerHash() const;
    void SetMeshContainerHash(const unsigned int uMeshContainerHash);
protected:
    /* 0x0004 */ unsigned int m_uMeshContainerHash;
private:
    Asura_EventContext_Container_MeshAnimFinished &operator=(const Asura_EventContext_Container_MeshAnimFinished &);
};

// guess: Asura_Message_Container_ChangeHealth: read by 2 modules; narrowest common header (6 readers)
// pdbx: 0x1E849, 8 bytes
class Asura_Message_Container_ChangeHealth {
public:
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ float m_fHealth;
};

// guess: Asura_Message_Container_ForceInstanceOff: read by 2 modules; narrowest common header (6 readers)
// pdbx: 0x1E84B, 4 bytes
class Asura_Message_Container_ForceInstanceOff {
public:
    /* 0x0000 */ unsigned int m_uUniqueID;
};
