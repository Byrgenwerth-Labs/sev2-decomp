#pragma once

#include "Core/Events/Asura_EventContext.h"
#include "Network/Asura_Guid.h"

class Asura_ClientContainerInstance;
class Asura_ClientEntity_Container;
class Asura_Container_Collection;
class Asura_ServerContainerInstance;
class Asura_ServerEntity_Container;
// vtable: 0x01960D60
// pdbx: 0x1E6E9, 8 bytes, vtable 0x01960D60
class Asura_EventContext_ContainerCollection : public Asura_EventContext {
public:






































    // match: 0x00F0C600
    static unsigned int GetStaticClassHash() { return 0xB2237722u; }
    // match: 0x00F0C910
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0C6E0
    Asura_EventContext_ContainerCollection() : m_uCollectionHash(0) {}
    // match: 0x00F0CAD0
    Asura_EventContext_ContainerCollection(const Asura_EventContext_ContainerCollection &xOther) : Asura_EventContext(xOther), m_uCollectionHash(xOther.m_uCollectionHash) {}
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











// vtable: 0x01960D90
// pdbx: 0x1E702, 8 bytes, vtable 0x01960D90
class Asura_EventContext_ClientEntityContainer : public Asura_EventContext {
public:








    // match: 0x00ED7140
    static unsigned int GetStaticClassHash() { return 0x828DD956u; }
    // match: 0x00F0CF70
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0CF00
    Asura_EventContext_ClientEntityContainer() : m_uGuid(ASURA_GUID_UNREGISTERED) {}
    // match: 0x00F0D130
    Asura_EventContext_ClientEntityContainer(const Asura_EventContext_ClientEntityContainer &xOther) : Asura_EventContext(xOther), m_uGuid(xOther.m_uGuid) {}
    void SetEntity(Asura_ClientEntity_Container &xEntity);
    Asura_ClientEntity_Container *GetEntity();
    const Asura_ClientEntity_Container *GetEntity() const;
    Asura_ClientContainerInstance *FindInstanceFromUniqueID(const unsigned int uUniqueID);
    // match: 0x00EFD590
    const Asura_ClientContainerInstance *FindInstanceFromUniqueID(const unsigned int uUniqueID) const { return const_cast<Asura_EventContext_ClientEntityContainer *>(this)->FindInstanceFromUniqueID(uUniqueID); }
protected:
    /* 0x0004 */ unsigned int m_uGuid;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ClientEntityContainer &operator=(const Asura_EventContext_ClientEntityContainer &);
};










// vtable: 0x01960DB0
// pdbx: 0x1E71B, 8 bytes, vtable 0x01960DB0
class Asura_EventContext_ServerEntityContainer : public Asura_EventContext {
public:









    // match: 0x00F06650
    static unsigned int GetStaticClassHash() { return 0xA6413EDEu; }
    // match: 0x00F0D4A0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0D430
    Asura_EventContext_ServerEntityContainer() : m_uGuid(ASURA_GUID_UNREGISTERED) {}
    // match: 0x00F0D660
    Asura_EventContext_ServerEntityContainer(const Asura_EventContext_ServerEntityContainer &xOther) : Asura_EventContext(xOther), m_uGuid(xOther.m_uGuid) {}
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











// vtable: 0x01960DD0
// pdbx: 0x1E730, 8 bytes, vtable 0x01960DD0
class Asura_EventContext_ClientContainerInstance : public Asura_EventContext {
public:









    // match: 0x00F0D8C0
    static unsigned int GetStaticClassHash() { return 0x37B89B6Eu; }
    // match: 0x00F0DA10
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0D9A0
    Asura_EventContext_ClientContainerInstance() : m_pxInstance(NULL) {}
    // match: 0x00F0DBD0
    Asura_EventContext_ClientContainerInstance(const Asura_EventContext_ClientContainerInstance &xOther) : Asura_EventContext(xOther), m_pxInstance(xOther.m_pxInstance) {}
    // match: 0x00EA9C10
    void SetInstance(Asura_ClientContainerInstance *pxInstance) { m_pxInstance = pxInstance; }
    // match: 0x00EFDD30
    Asura_ClientContainerInstance *GetInstance() { return m_pxInstance; }
    const Asura_ClientContainerInstance *GetInstance() const;
protected:
    /* 0x0004 */ Asura_ClientContainerInstance *m_pxInstance;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ClientContainerInstance &operator=(const Asura_EventContext_ClientContainerInstance &);
};









// vtable: 0x01960E10
// pdbx: 0x1E744, 8 bytes, vtable 0x01960E10
class Asura_EventContext_ClientContainerInstance_Collection : public Asura_EventContext_ClientContainerInstance {
public:








    // match: 0x00EC0C90
    static unsigned int GetStaticClassHash() { return 0xFBD1980Fu; }
    // match: 0x00F0E4A0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0E440
    Asura_EventContext_ClientContainerInstance_Collection() {}
    // match: 0x00F0E660
    Asura_EventContext_ClientContainerInstance_Collection(const Asura_EventContext_ClientContainerInstance_Collection &xOther) : Asura_EventContext_ClientContainerInstance(xOther) {}
    Asura_ClientContainerInstance *FindInstanceFromHash(const unsigned int uHash);
    const Asura_ClientContainerInstance *FindInstanceFromHash(const unsigned int) const;
    typedef Asura_EventContext_ClientContainerInstance PARENT;
private:
    Asura_EventContext_ClientContainerInstance_Collection &operator=(const Asura_EventContext_ClientContainerInstance_Collection &);
};











// vtable: 0x01960DF0
// pdbx: 0x1E759, 8 bytes, vtable 0x01960DF0
class Asura_EventContext_ServerContainerInstance : public Asura_EventContext {
public:






    // match: 0x00F0DE30
    static unsigned int GetStaticClassHash() { return 0x3C28BEF6u; }
    // match: 0x00F0DF80
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0DF10
    Asura_EventContext_ServerContainerInstance() : m_pxInstance(NULL) {}
    // match: 0x00F0E140
    Asura_EventContext_ServerContainerInstance(const Asura_EventContext_ServerContainerInstance &xOther) : Asura_EventContext(xOther), m_pxInstance(xOther.m_pxInstance) {}
    // match: 0x00F2FC40
    void SetInstance(Asura_ServerContainerInstance *pxInstance) { m_pxInstance = pxInstance; }
    // match: 0x00EFE060
    Asura_ServerContainerInstance *GetInstance() { return m_pxInstance; }
    const Asura_ServerContainerInstance *GetInstance() const;
protected:
    /* 0x0004 */ Asura_ServerContainerInstance *m_pxInstance;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ServerContainerInstance &operator=(const Asura_EventContext_ServerContainerInstance &);
};









// vtable: 0x01960E30
// pdbx: 0x1E76B, 8 bytes, vtable 0x01960E30
class Asura_EventContext_ServerContainerInstance_Collection : public Asura_EventContext_ServerContainerInstance {
public:







    // match: 0x00F06090
    static unsigned int GetStaticClassHash() { return 0x315D6F87u; }
    // match: 0x00F0E9B0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0E950
    Asura_EventContext_ServerContainerInstance_Collection() {}
    // match: 0x00F0EB70
    Asura_EventContext_ServerContainerInstance_Collection(const Asura_EventContext_ServerContainerInstance_Collection &xOther) : Asura_EventContext_ServerContainerInstance(xOther) {}
    Asura_ServerContainerInstance *FindInstanceFromHash(const unsigned int uHash);
    Asura_ServerContainerInstance *FindInstanceFromUniqueID(const unsigned int uUniqueID);
    typedef Asura_EventContext_ServerContainerInstance PARENT;
private:
    Asura_EventContext_ServerContainerInstance_Collection &operator=(const Asura_EventContext_ServerContainerInstance_Collection &);
};











// vtable: 0x01960E50
// pdbx: 0x1E77D, 8 bytes, vtable 0x01960E50
class Asura_EventContext_ContainerInstance_UniqueID : public Asura_EventContext {
public:




    // match: 0x00EC0E80
    static unsigned int GetStaticClassHash() { return 0x1C433812u; }
    // match: 0x00F0EED0
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0EE60
    Asura_EventContext_ContainerInstance_UniqueID() : m_uUniqueID(0) {}

    // match: 0x00F0F090
    Asura_EventContext_ContainerInstance_UniqueID(const Asura_EventContext_ContainerInstance_UniqueID &xOther) : Asura_EventContext(xOther), m_uUniqueID(xOther.m_uUniqueID) {}
    // match: 0x00EFDD70
    unsigned int GetUniqueID() const { return m_uUniqueID; }
    void SetUniqueID(const unsigned int uUniqueID) { m_uUniqueID = uUniqueID; } // match: 0x00EAADC0
protected:
    /* 0x0004 */ unsigned int m_uUniqueID;
public:
    typedef Asura_EventContext PARENT;
private:
    Asura_EventContext_ContainerInstance_UniqueID &operator=(const Asura_EventContext_ContainerInstance_UniqueID &);
};










// vtable: 0x01960E70
// pdbx: 0x1E78F, 8 bytes, vtable 0x01960E70
class Asura_EventContext_Container_MeshAnimFinished : public Asura_EventContext {
public:



    // match: 0x00EC0B50
    static unsigned int GetStaticClassHash() { return 0xA5DE394Bu; }
    // match: 0x00F0F400
    virtual unsigned int GetClassHash() const { return GetStaticClassHash(); }
    // match: 0x00F0F390
    Asura_EventContext_Container_MeshAnimFinished() : m_uMeshContainerHash(0) {}

    // match: 0x00F0F5C0
    Asura_EventContext_Container_MeshAnimFinished(const Asura_EventContext_Container_MeshAnimFinished &xOther) : Asura_EventContext(xOther), m_uMeshContainerHash(xOther.m_uMeshContainerHash) {}
    // match: 0x00F00E60
    unsigned int GetMeshContainerHash() const { return m_uMeshContainerHash; }
    void SetMeshContainerHash(const unsigned int uMeshContainerHash) { m_uMeshContainerHash = uMeshContainerHash; } // match: 0x00EA9290
protected:
    /* 0x0004 */ unsigned int m_uMeshContainerHash;
public:
    typedef Asura_EventContext PARENT;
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
