#pragma once

#include "Entity/Asura_Entity.h"

#define ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS 2

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// pdbx: 0x1BF06, 64 bytes, vtable 0x0194BE28
class Asura_ServerEntity_Teleporter : public Asura_Entity_Server {
public:
    static Asura_Entity *Create(const unsigned int uGuid);
    // match: 0x00DD0BB0
    virtual bool HasClientEntities() const { return false; }
    virtual bool SetActive(const bool bActive); // vtable +0x7C
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    // match: 0x00DD0BF0
    virtual bool CanBeSavedToChunk() const { return true; }
    // match: 0x00DD1270
    bool IsActive() const { return static_cast<bool>(m_bActive); }
    void SetPerformFade(const bool);
    bool CanPerformFade() const;
    static Asura_ServerEntity_Teleporter *FindEntity(const unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_Teleporter> *GetList();
    static const unsigned int uTELEPORT_CHUNK_VERSION = 1;
protected:
    union {
        /* 0x0028 */ unsigned int m_uFlags;
        struct {
            /* 0x0028:0 */ unsigned int m_bActive : 1;
            /* 0x0028:1 */ unsigned int m_bPerformFade : 1;
        };
    };
    /* 0x002C */ float m_fFadeOutDuration;
    /* 0x0030 */ float m_fFadeInDuration;
    /* 0x0034 */ unsigned int m_uFadeColour;
    /* 0x0038 */ unsigned int m_auDestinationGuids[2];
    Asura_ServerEntity_Teleporter(unsigned short usClassification, const unsigned int uGuid);
private:
    Asura_ServerEntity_Teleporter();
    Asura_ServerEntity_Teleporter(const Asura_ServerEntity_Teleporter &);
protected:
    virtual ~Asura_ServerEntity_Teleporter();
public:
    typedef Asura_Entity_Server PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_Teleporter> s_xList;
    Asura_ServerEntity_Teleporter &operator=(const Asura_ServerEntity_Teleporter &);
};

// guess: Asura_TeleportedPlayerData: read by 1 modules; narrowest common header (4 readers)
// pdbx: 0x1091B, 36 bytes
struct Asura_TeleportedPlayerData {
    /* 0x0000 */ unsigned int m_uPlayerGuid;
    /* 0x0004 */ Asura_Vector_3 m_xPosition;
    /* 0x0010 */ Asura_Quat m_xOrientation;
    /* 0x0020 */ bool m_bValid;
};

#define ASURA_TELEPORTER_ENTITY_MAX_DESTINATIONS 2
