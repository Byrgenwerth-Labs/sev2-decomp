#pragma once

#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;

// vtable: 0x019ECBB0
class Sniper2_ServerNode_GS2Node : virtual public Asura_ServerNode_GS2Node {
public:
    enum {
        uCURRENT_CHUNK_VERSION = 1000000,
    };
    typedef Asura_ServerNode_GS2Node PARENT;
    Sniper2_ServerNode_GS2Node(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerNode_GS2Node();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    static Asura_Entity *Create(const unsigned int uGuid);
    static Sniper2_ServerNode_GS2Node *FindEntity(const unsigned int);




























    // match: 0x0160F0A0
    static Asura_Hashed_List<Sniper2_ServerNode_GS2Node> *GetList() { return &s_xList; }
private:
    static Asura_Hashed_List<Sniper2_ServerNode_GS2Node> s_xList;
};
