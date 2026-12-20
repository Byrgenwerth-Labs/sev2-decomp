#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Quat;
class Asura_Vector_3;

// vtable: 0x01955FC8
// pdbx: 0x1BF38, 68 bytes, vtable 0x01955FC8
class Asura_ServerEntity_TeleportDestination : public Asura_Entity_Server {
public:
    static Asura_Entity *Create(const unsigned int uGuid);
    // match: 0x00E691A0
    virtual bool HasClientEntities() const { return false; }
    // match: 0x00E691E0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void TeleportTo(const Asura_Vector_3 &, const Asura_Quat &);
    const Asura_Vector_3 &GetPosition() const;
    const Asura_Quat &GetOrientation() const;
    static Asura_ServerEntity_TeleportDestination *FindEntity(const unsigned int uGuid);
    static const Asura_Hashed_List<Asura_ServerEntity_TeleportDestination> *GetList();
    static const unsigned int uTELEPORTDEST_CHUNK_VERSION;
protected:
    Asura_ServerEntity_TeleportDestination(unsigned short usClassification, const unsigned int uGuid);
private:
    Asura_ServerEntity_TeleportDestination();
    Asura_ServerEntity_TeleportDestination(const Asura_ServerEntity_TeleportDestination &);
protected:
    virtual ~Asura_ServerEntity_TeleportDestination();
public:
    typedef Asura_Entity_Server PARENT;
private:
    /* 0x0028 */ Asura_Vector_3 m_xPosition;
    /* 0x0034 */ Asura_Quat m_xOrientation;
    static Asura_Hashed_List<Asura_ServerEntity_TeleportDestination> s_xList;
    Asura_ServerEntity_TeleportDestination &operator=(const Asura_ServerEntity_TeleportDestination &);
};
