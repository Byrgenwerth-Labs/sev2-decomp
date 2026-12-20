#pragma once

#include "Entity/Asura_Entity.h"
#include "Entity/Intangible/Asura_ClientEntity_ConsoleVar.h"
#include "Interface/Asura_CommandConsole.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// pdbx: 0x1FBC1, 56 bytes, vtable 0x0194B4C0
class Asura_ServerEntity_ConsoleVar : public Asura_Entity_Server {
public:
    enum FLAGS {
        FLAG_TIME_COUNT_UP = 1,
        FLAG_PREVIOUS_BOOLEAN_VALUE = 2,
    };
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    typedef Asura_Entity_Server PARENT;
    Asura_ServerEntity_ConsoleVar(unsigned short usClassification, unsigned int uGuid);
private:
    Asura_ServerEntity_ConsoleVar();
    Asura_ServerEntity_ConsoleVar(const Asura_ServerEntity_ConsoleVar &);
public:
    virtual ~Asura_ServerEntity_ConsoleVar();
    static Asura_Entity *Create(unsigned int uGuid);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00DC7FA0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    // match: 0x00DC89C0
    bool IsTimeCountUp() const { return (m_uFlags & FLAG_TIME_COUNT_UP) != 0; }
protected:
    const Asura_CommandConsole_VarRepository::Var *GetVar() const;
    void UpdateFromTrackedEntity();
    void SetData(int iData);
    void SetData(float fData, bool bChangesEveryFrame);
    void SendChangeMessage(float fData, bool bGuarantee);
private:
    Asura_ServerEntity_ConsoleVar &operator=(const Asura_ServerEntity_ConsoleVar &);
public:
private:
    /* 0x0028 */ Asura_ClientEntity_ConsoleVar::TYPE m_eType;
    /* 0x002C */ unsigned int m_uEntityToTrackGuid;
    /* 0x0030 */ unsigned int m_uFlags;
    /* 0x0034 */ float m_fTimeOfLastChangeMessage;
public:
    static Asura_ServerEntity_ConsoleVar *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_ConsoleVar> *GetList();
private:
    static Asura_Hashed_List<Asura_ServerEntity_ConsoleVar> s_xList;
};
