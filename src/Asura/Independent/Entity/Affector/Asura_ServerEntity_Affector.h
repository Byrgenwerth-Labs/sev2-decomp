#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Affector;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;








































// vtable: 0x01949870
// pdbx: 0x1FD70, 44 bytes
class Asura_ServerEntity_Affector : public Asura_Entity_Server {
public:

    // match: 0x00DA9CE0
    // Asura_ServerEntity_Affector::HasClientEntities
    virtual bool HasClientEntities() const { return false; }
    static Asura_Entity *Create(unsigned int uGuid);


    // match: 0x00DA9D20
    // Asura_ServerEntity_Affector::CanBeSavedToChunk
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Affector *GetAffector();
    const Asura_Affector *GetAffector() const;
    static Asura_ServerEntity_Affector *FindEntity(const unsigned int);
    static Asura_Hashed_List<Asura_ServerEntity_Affector> *GetList();
    static const unsigned int uAFFECTOR_CHUNK_VERSION;
protected:
    /* 0x0028 */ int m_iAffectorHandle;
    Asura_ServerEntity_Affector(unsigned short usClassification, const unsigned int uGuid);
private:
    Asura_ServerEntity_Affector();
    Asura_ServerEntity_Affector(const Asura_ServerEntity_Affector &);
protected:
    virtual ~Asura_ServerEntity_Affector();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void MakeClientUpdateMessage();
public:
    typedef Asura_Entity_Server PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_Affector> s_xList;
    Asura_ServerEntity_Affector &operator=(const Asura_ServerEntity_Affector &);
};
