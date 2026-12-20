#pragma once

#include "Core/Asura_HashedList.h"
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
    // match: 0x0164DF90
    virtual bool CanBeSavedToChunk() const { return true; }
    // match: 0x0164DFD0
    virtual bool GetHasCreateMessage() const { return true; }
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
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
    static const unsigned int uMIN_SUPPORTED_CHUNK_VERSION = 0;
    static Asura_Hashed_List<Sniper2_ServerEntity_ObjectiveMarker> s_xList;
};
