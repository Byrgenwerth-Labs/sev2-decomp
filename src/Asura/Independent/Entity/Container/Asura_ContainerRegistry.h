#pragma once

class Asura_ClientContainerInstance;
class Asura_ClientEntity_Container;
class Asura_Container;
class Asura_ContainerInterface_ClientInstance;
class Asura_ServerContainerInstance;
class Asura_ServerContainerInstance_Interface;
class Asura_ServerEntity_Container;

#define iCONTAINER_TYPES_MAX_NUMBER 32 // guess: assert text "iIndex<iCONTAINER_TYPES_MAX_NUMBER" in AddAsuraContainer; no global of that name in the PDB

// pdbx: 0x15C77, 392 bytes
class Asura_ContainerRegistry {
public:
    class Entry {
    public:
        Entry() : m_pfnAsuraContainerCreateFn(NULL), m_pfnClientInstanceCreateFn(NULL), m_pfnServerInstanceCreateFn(NULL) { } // match: 0x00EC7B70
        /* 0x0000 */ Asura_Container *(__cdecl *m_pfnAsuraContainerCreateFn)();
        /* 0x0004 */ Asura_ClientContainerInstance *(__cdecl *m_pfnClientInstanceCreateFn)(const Asura_Container &, Asura_ContainerInterface_ClientInstance &, Asura_ClientContainerInstance *);
        /* 0x0008 */ Asura_ServerContainerInstance *(__cdecl *m_pfnServerInstanceCreateFn)(const Asura_Container &, Asura_ServerContainerInstance_Interface &, Asura_ServerContainerInstance *);
    };
    typedef Asura_Container *(__cdecl *PFN_ASURA_CONTAINER_CREATE)();
    typedef Asura_ClientContainerInstance *(__cdecl *PFN_CLIENT_INSTANCE_CREATE)(const Asura_Container &, Asura_ContainerInterface_ClientInstance &, Asura_ClientContainerInstance *);
    typedef Asura_ServerContainerInstance *(__cdecl *PFN_SERVER_INSTANCE_CREATE)(const Asura_Container &, Asura_ServerContainerInstance_Interface &, Asura_ServerContainerInstance *);
    typedef Asura_ClientEntity_Container *(__cdecl *PFN_CLIENT_ENTITY_CREATE)();
    typedef Asura_ServerEntity_Container *(__cdecl *PFN_SERVER_ENTITY_CREATE)(unsigned int);
    void AddAsuraContainer(unsigned int uClassification, Asura_Container *(__cdecl *pfnFunction)(), bool bProjectOverride);
    void AddClientInstance(unsigned int uClassification, Asura_ClientContainerInstance *(__cdecl *pfnFunction)(const Asura_Container &, Asura_ContainerInterface_ClientInstance &, Asura_ClientContainerInstance *), bool bProjectOverride);
    void AddServerInstance(unsigned int uClassification, Asura_ServerContainerInstance *(__cdecl *pfnFunction)(const Asura_Container &, Asura_ServerContainerInstance_Interface &, Asura_ServerContainerInstance *), bool bProjectOverride);
    void AddClientEntity(Asura_ClientEntity_Container *(__cdecl *pfnFunction)(), bool bProjectOverride);
    void AddServerEntity(Asura_ServerEntity_Container *(__cdecl *pfnFunction)(unsigned int), bool bProjectOverride);
    static Asura_Container *CreateAsuraClass(unsigned int uClassification);
    static Asura_ClientContainerInstance *CreateClientInstance(const Asura_Container &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    static Asura_ServerContainerInstance *CreateServerInstance(const Asura_Container &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent);
    static Asura_ClientEntity_Container *CreateClientEntity();
    static Asura_ServerEntity_Container *CreateServerEntity(unsigned int uGuid);
    // match: 0x00EC7A80
    static Asura_ContainerRegistry &GetInstance() { static Asura_ContainerRegistry s_xInstance; return s_xInstance; }
    static int MapClassificationToIndex(unsigned int uClassification);
private:
    // match: 0x00EC7AF0
    Asura_ContainerRegistry() : m_pfnClientEntityCreateFn(NULL), m_pfnServerEntityCreateFn(NULL) { }
public:
private:
    /* 0x0000 */ Asura_ContainerRegistry::Entry m_axRegistry[iCONTAINER_TYPES_MAX_NUMBER];
    /* 0x0180 */ Asura_ClientEntity_Container *(__cdecl *m_pfnClientEntityCreateFn)();
    /* 0x0184 */ Asura_ServerEntity_Container *(__cdecl *m_pfnServerEntityCreateFn)(unsigned int);
};


















































// pdbx: class template (20 instances in PDB)
template <typename T>
class Asura_ContainerRegisterContainer {
public:
    // match: 0x01601530
    Asura_ContainerRegisterContainer(bool bProjectOverride)
    {
        Asura_ContainerRegistry::GetInstance().AddAsuraContainer(T::s_uClassification, Create, bProjectOverride);
    }
    // match: 0x016016F0
    static Asura_Container *Create() { return new T; }
};



// pdbx: class template (2 instances in PDB)

template <typename T>
class Asura_ContainerRegisterClientEntity {
public:
    // match: 0x01601450
    Asura_ContainerRegisterClientEntity(bool bProjectOverride)
    {
        Asura_ContainerRegistry::GetInstance().AddClientEntity(Create, bProjectOverride);
    }
    // match: 0x016015A0
    static Asura_ClientEntity_Container *Create() { return new T; }
};




// pdbx: class template (20 instances in PDB)

template <typename T>
class Asura_ContainerRegisterClientInstance {
public:
    // match: 0x016014C0
    Asura_ContainerRegisterClientInstance(bool bProjectOverride)
    {
        Asura_ContainerRegistry::GetInstance().AddClientInstance(T::ContainerType::s_uClassification, CreateInstance, bProjectOverride);
    }


    // match: 0x01601640
    static Asura_ClientContainerInstance *CreateInstance(const Asura_Container &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    {
        return new T(static_cast<const typename T::ContainerType &>(xContainer), xInterface, pxParent);
    }
};

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_ContainerRegisterServerEntity {
public:



    // match: 0x016038E0
    Asura_ContainerRegisterServerEntity(bool bProjectOverride)
    {
        Asura_ContainerRegistry::GetInstance().AddServerEntity(Create, bProjectOverride);
    }
    // match: 0x01603950
    static Asura_ServerEntity_Container *Create(unsigned int uGuid) { return new T(uGuid); }
};

// pdbx: class template (6 instances in PDB)
template <typename T>
class Asura_ContainerRegisterServerInstance {
public:



    // match: 0x00F22180
    Asura_ContainerRegisterServerInstance(bool bProjectOverride)
    {

        Asura_ContainerRegistry::GetInstance().AddServerInstance(T::ContainerType::s_uClassification, CreateInstance, bProjectOverride);
    }


    // match: 0x00F221F0
    static Asura_ServerContainerInstance *CreateInstance(const Asura_Container &xContainer, Asura_ServerContainerInstance_Interface &xInterface, Asura_ServerContainerInstance *pxParent)
    {
        return new T(static_cast<const typename T::ContainerType &>(xContainer), xInterface, pxParent);
    }
};
