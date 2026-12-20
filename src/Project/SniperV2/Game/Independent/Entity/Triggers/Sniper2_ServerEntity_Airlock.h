#pragma once

#include "Entity/Triggers/Asura_ServerEntity_VolumeTrigger.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// pdbx: 0x23A07, 112 bytes, vtable 0x019DD180
class Sniper2_ServerEntity_Airlock : public Asura_ServerEntity_VolumeTrigger {
public:
    Sniper2_ServerEntity_Airlock(unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_Airlock();
    static const Asura_Hashed_List<Sniper2_ServerEntity_Airlock> *GetList();
    static Sniper2_ServerEntity_Airlock *FindEntity(unsigned int);
    static Asura_Entity *Create(unsigned int uGuid);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool HasClientEntities() const;
    virtual bool GetHasCreateMessage() const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
protected:
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual unsigned int GetOccupierGuid() const;
    virtual int GetNumOccupiers() const;
    virtual void OnTrigger();
    virtual void OnUnTrigger();
    virtual bool ShouldTrigger();
    virtual bool ShouldUnTrigger();
    virtual bool ShouldSkipUpdate() const;
    /* 0x0060 */ Asura_Vector_3 m_xDirection;
    /* 0x006C */ bool m_bBlocker;
    /* 0x006D */ bool m_bReversed;
private:
    static Asura_Hashed_List<Sniper2_ServerEntity_Airlock> s_xList;
    static const unsigned int uCHUNK_VERSION;
public:
    typedef Asura_ServerEntity_VolumeTrigger PARENT;
};
