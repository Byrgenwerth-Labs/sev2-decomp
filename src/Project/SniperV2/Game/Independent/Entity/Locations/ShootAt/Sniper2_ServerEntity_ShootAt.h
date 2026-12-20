#pragma once

#include "Entity/Locations/Asura_ServerEntity_Node.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;

// vtable: 0x019ED890
// pdbx: 0x153D3, 84 bytes, vtable 0x019ED890
class Sniper2_ServerEntity_ShootAt : public Asura_ServerEntity_Node {
public:
    enum {
        CURRENT_CHUNK_VERSION = 1,
    };
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x01624BD0
    virtual bool CanBeSavedToChunk() const { return true; }
    // match: 0x01624C10
    virtual bool IsFilledFromChunkBuffer() const { return false; } // vtable +0x84
    // match: 0x01624C50
    virtual bool HasClientEntities() const { return false; }
    virtual void PostLoadInitialise();
    // match: 0x01464CB0
    bool GetShootAtPlayer() const { return m_bShootAtPlayer; }
    void SetShootAtPlayer(bool);
    // match: 0x014A0A30
    bool GetShouldShootAtLinkedEntity() const { return m_bShootAtLinkedEntity; }
    void SetShouldShootAtLinkedEntity(bool);
    unsigned int GetShootAtEntityGuid() const;
    void SetShootAtEntityGuid(unsigned int);
    static Asura_Entity *Create(const unsigned int uGuid);
    static Sniper2_ServerEntity_ShootAt *FindEntity(unsigned int uGuid);
    static const Asura_Hashed_List<Sniper2_ServerEntity_ShootAt> *GetList();
protected:
    Sniper2_ServerEntity_ShootAt(unsigned short usClassification, const unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_ShootAt();
public:
    typedef Asura_ServerEntity_Node PARENT;
private:
    /* 0x004C */ bool m_bShootAtPlayer;
    /* 0x004D */ bool m_bShootAtLinkedEntity;
    /* 0x0050 */ unsigned int m_uLinkedShootAtEntity;
    static Asura_Hashed_List<Sniper2_ServerEntity_ShootAt> s_xList;
};

// match: 0x014C5560
inline unsigned int Sniper2_ServerEntity_ShootAt::GetShootAtEntityGuid() const { return m_uLinkedShootAtEntity; }



// match: 0x01464CF0
inline Sniper2_ServerEntity_ShootAt *Sniper2_ServerEntity_ShootAt::FindEntity(unsigned int uGuid) { return Sniper2_ServerEntity_ShootAt::s_xList.FindEntity(uGuid, true); }
