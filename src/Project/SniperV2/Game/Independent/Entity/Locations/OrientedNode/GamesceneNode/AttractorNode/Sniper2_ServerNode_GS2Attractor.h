#pragma once

#include "Entity/Locations/OrientedNode/GamesceneNode/AttractorNode/Asura_ServerNode_GS2Attractor.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Sniper2_ServerNode_GS2Node.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;

// guess: Sniper2_ServerNode_GS2Attractor: out-of-line functions in Sniper2_ServerNode_GS2Attractor.cpp (8)
// pdbx: 0x15575, 168 bytes, vtable 0x019ECD78
#pragma warning(push)
#pragma warning(disable : 4250)
class Sniper2_ServerNode_GS2Attractor : public Sniper2_ServerNode_GS2Node, public Asura_ServerNode_GS2Attractor {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Sniper2_ServerNode_GS2Node PARENT;
    typedef Asura_ServerNode_GS2Attractor PARENT_ASURA;
    Sniper2_ServerNode_GS2Attractor(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerNode_GS2Attractor();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    static Asura_Entity *Create(unsigned int uGuid);
    static Sniper2_ServerNode_GS2Attractor *FindEntity(unsigned int);
    static Asura_Hashed_List<Sniper2_ServerNode_GS2Attractor> *GetList();
protected:
    virtual void SendAttractionPulse();
public:
private:
    static Asura_Hashed_List<Sniper2_ServerNode_GS2Attractor> s_xList;
};
#pragma warning(pop)
