#pragma once

#include "Core/Asura_HashedList.h"
#include "Entity/Triggers/Asura_ClientEntity_Activatable.h"
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
// vtable: 0x01963E20
// vtable: 0x01963E90
// pdbx: 0x1E468, 96 bytes
class Asura_ClientEntity_FMVSpeaker : public Asura_ClientEntity_ActivatableWithPosition {
    friend class Asura_ClientEntity_FMVController;
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    typedef Asura_ClientEntity_ActivatableWithPosition PARENT;
    Asura_ClientEntity_FMVSpeaker(unsigned short usClassification, unsigned int uGuid);
private:
    Asura_ClientEntity_FMVSpeaker();
public:
    virtual ~Asura_ClientEntity_FMVSpeaker();
    static Asura_Entity *CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    // match: 0x00F35D40
    static Asura_ClientEntity_FMVSpeaker *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
    static Asura_Hashed_List<Asura_ClientEntity_FMVSpeaker> *GetList();
protected:
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void OnDestruction();
    /* 0x003C */ float m_fInnerRange;
    /* 0x0040 */ float m_fOuterRange;
public:
private:
    static Asura_Hashed_List<Asura_ClientEntity_FMVSpeaker> s_xList;
};
