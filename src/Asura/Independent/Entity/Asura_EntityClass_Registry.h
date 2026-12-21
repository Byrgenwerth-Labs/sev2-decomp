#pragma once

class Asura_Chunk_Stream;
class Asura_Entity;
class Asura_Message;

// pdbx: 0x73E3, 8 bytes
class Asura_EntityClass_Registration {
public:
    // match: 0x00DA1110
    Asura_EntityClass_Registration(unsigned short usClassification, const char *szDescription)
        : m_usClassification(usClassification)
        , m_szDescription(szDescription)
    {
    }
    // match: 0x00DA0AC0
    const char *GetDescription() const { return m_szDescription; }
    unsigned short GetClassification() const;
protected:
    /* 0x0000 */ unsigned short m_usClassification;
    /* 0x0004 */ const char *m_szDescription;
};

// pdbx: 0x73F3, 20 bytes
class Asura_EntityClass_Registration_Client : public Asura_EntityClass_Registration {
public:
    typedef Asura_EntityClass_Registration PARENT;
    Asura_EntityClass_Registration_Client(unsigned short usClassification, const char *szDescription, Asura_Entity *(__cdecl *pfnCreateFromUpdateMsg)(const Asura_Message *), Asura_Entity *(__cdecl *pfnCreateFromCreateMsg)(const Asura_Message *), Asura_Entity *(__cdecl *pfnCreateFromChunkStream)(unsigned int, Asura_Chunk_Stream &));
    Asura_Entity *CreateFromUpdateMessage(const Asura_Message *pxUpdateMsg) const;
    Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxCreateMsg) const;
    Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream) const;
    // match: 0x00D72B70
    bool UsesCreateMessage() const { return m_pfnCreateFromCreateMsg != NULL; }
private:
    /* 0x0008 */ Asura_Entity *(__cdecl *m_pfnCreateFromUpdateMsg)(const Asura_Message *);
    /* 0x000C */ Asura_Entity *(__cdecl *m_pfnCreateFromCreateMsg)(const Asura_Message *);
    /* 0x0010 */ Asura_Entity *(__cdecl *m_pfnCreateFromChunkStream)(unsigned int, Asura_Chunk_Stream &);
};
// guess: Asura_EntityClass_Registration_Server: out-of-line functions in Asura_EntityClass_Registry.cpp (3)
// pdbx: 0x1643A, 16 bytes
class Asura_EntityClass_Registration_Server : public Asura_EntityClass_Registration {
public:
    typedef Asura_EntityClass_Registration PARENT;
    Asura_EntityClass_Registration_Server(unsigned short usClassification, const char *szDescription, Asura_Entity *(__cdecl *pfnCreateServer)(unsigned int), bool (__cdecl *pfnRegisterFieldsForUpdateMsg)(unsigned short, unsigned short));
    Asura_Entity *CreateServer(unsigned int uGuid) const;
    bool RegisterFieldsForUpdateMessage(unsigned short usMsgID, unsigned short usClassification) const;
private:
    /* 0x0008 */ Asura_Entity *(__cdecl *m_pfnCreateServer)(unsigned int);
    /* 0x000C */ bool (__cdecl *m_pfnRegisterFieldsForUpdateMsg)(unsigned short, unsigned short);
};

// guess: Asura_EntityClass_Registry: out-of-line functions in Asura_EntityClass_Registry.cpp (25)
// pdbx: 0x24DE4, 1 bytes
class Asura_EntityClass_Registry {
public:
    class RecentGuidList {
    public:
        RecentGuidList();
        bool IsInList(unsigned int uGuid) const;
        void AddToList(unsigned int uGuid);
        void Reset();
        bool HasExpired() const;
    private:
        /* 0x0000 */ unsigned int m_axGuids[64];
        /* 0x0100 */ unsigned int m_uNumGuids;
        /* 0x0104 */ unsigned int m_uExpiryTime;
    };
    static void Initialise();
    static void Shutdown();
    static void Reset();
    static void ResetRecentGuidLists();
    static bool CreateClientEntityFromMessage(const Asura_Message *pxMsg);
    static Asura_Entity *CreateClientEntityFromChunkStream(unsigned short usClassification, unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *CreateServerEntityFromChunkStream(unsigned short usClassification, unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_Entity *CreateServerEntity(unsigned short usClassification, unsigned int uGuid);
    static bool RegisterFieldsForUpdateMessage(unsigned short usMsgID, unsigned short usClassification);
    static bool GetEntityClassificationDescription(unsigned short usEntityClassification, const char **pszDesc);
    static const Asura_EntityClass_Registration_Server *GetServerRegistration(unsigned short usClassification);
    static const Asura_EntityClass_Registration_Client *GetClientRegistration(unsigned short usClassification);
private:
    static void RegisterEntityClasses();
    static void Project_RegisterEntityClasses();
    static bool RegisterEntityClass_Server(unsigned short usClassification, const char *szDescription, Asura_Entity *(__cdecl *pfnCreateServer)(unsigned int), bool (__cdecl *pfnRegisterFieldsForUpdateMsg)(unsigned short, unsigned short));
    static bool RegisterEntityClass_Client(unsigned short usClassification, const char *szDescription, Asura_Entity *(__cdecl *pfnCreateFromUpdateMsg)(const Asura_Message *), Asura_Entity *(__cdecl *pfnCreateFromCreateMsg)(const Asura_Message *), Asura_Entity *(__cdecl *pfnCreateFromChunkStream)(unsigned int, Asura_Chunk_Stream &));
    static Asura_EntityClass_Registration_Server *&AddOrFindServerRegistration(unsigned short usClassification);
    static Asura_EntityClass_Registration_Client *&AddOrFindClientRegistration(unsigned short usClassification);
    static void RequestCreateMessage(const Asura_Message *pxMsg);
    static bool ShouldSendRequestCreateMessage(unsigned int uGuid);
    static unsigned int ConvertEntityClassToIndex(unsigned short usClassification);
    static void AllocateStorage(unsigned int uNumEntityClasses);
    static Asura_EntityClass_Registration_Server **s_ppxServerClassRegister;
    static Asura_EntityClass_Registration_Client **s_ppxClientClassRegister;
    static unsigned int s_uEntityClassRegisterSize;
    static bool s_bWarnIfAlreadyRegistered;
    static Asura_EntityClass_Registry::RecentGuidList s_axRecentGuidLists[2];
    static unsigned int s_uCurrentRecentList;
};
