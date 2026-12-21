#pragma once

#include "Entity/Asura_Entity.h"

class Asura_Affector_Global;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;







































// vtable: 0x01949A68
// pdbx: 0x1FD38, 44 bytes
class Asura_ServerEntity_Affector_Wind : public Asura_Entity_Server {
public:

    // match: 0x00DAAE40
    // Asura_ServerEntity_Affector_Wind::HasClientEntities
    virtual bool HasClientEntities() const { return false; }
    static Asura_Entity *Create(unsigned int uGuid);


    // match: 0x00DAAE80
    // Asura_ServerEntity_Affector_Wind::CanBeSavedToChunk
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    Asura_Affector_Global *GetAffector();
    const Asura_Affector_Global *GetAffector() const;
    static Asura_ServerEntity_Affector_Wind *FindEntity(const unsigned int);
    static Asura_Hashed_List<Asura_ServerEntity_Affector_Wind> *GetList();
protected:
    /* 0x0028 */ int m_iAffectorHandle;
    Asura_ServerEntity_Affector_Wind(unsigned short usClassification, const unsigned int uGuid);
private:
    Asura_ServerEntity_Affector_Wind();
    Asura_ServerEntity_Affector_Wind(const Asura_ServerEntity_Affector_Wind &);
protected:
    virtual ~Asura_ServerEntity_Affector_Wind();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void MakeClientUpdateMessage();
public:
    typedef Asura_Entity_Server PARENT;
private:
    static Asura_Hashed_List<Asura_ServerEntity_Affector_Wind> s_xList;
    Asura_ServerEntity_Affector_Wind &operator=(const Asura_ServerEntity_Affector_Wind &);
};
