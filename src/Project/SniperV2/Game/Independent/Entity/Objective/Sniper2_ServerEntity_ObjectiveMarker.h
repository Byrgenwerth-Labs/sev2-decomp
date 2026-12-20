#pragma once

#include "Entity/Objective/Asura_ServerEntity_ObjectiveMarker.h"
#include "Entity/Objective/Sniper2_ClientEntity_ObjectiveMarker.h"

class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;

// pdbx: 0x24D6D, 72 bytes, vtable 0x019F0670
class Sniper2_ServerEntity_ObjectiveMarker : public Asura_ServerEntity_ObjectiveMarker {
public:
    typedef Asura_ServerEntity_ObjectiveMarker PARENT;
    Sniper2_ServerEntity_ObjectiveMarker(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_ObjectiveMarker();
    static Asura_Entity *Create(unsigned int uGuid);
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    virtual bool CanBeSavedToChunk() const;
    virtual bool GetHasCreateMessage() const;
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static Sniper2_ServerEntity_ObjectiveMarker *FindEntity(const unsigned int);
    static Asura_Hashed_List<Sniper2_ServerEntity_ObjectiveMarker> *GetList();
private:
    void SetMarkerType(Sniper2_ClientEntity_ObjectiveMarker::MARKER_TYPE);
    Sniper2_ClientEntity_ObjectiveMarker::MARKER_TYPE GetMarkerType() const;
protected:
    /* 0x0044 */ Sniper2_ClientEntity_ObjectiveMarker::MARKER_TYPE m_eMarkerType;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION;
    static Asura_Hashed_List<Sniper2_ServerEntity_ObjectiveMarker> s_xList;
};
