#pragma once

#include "Collections/Deprecated/Asura_List.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Asura_Entity_Classification.h"
class Asura_Any_Type;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
// vtable: 0x019ED498
class Sniper2_ServerEntity_TacticalNode : public Asura_ServerEntity_Node {
public:
    enum {
        CURRENT_CHUNK_VERSION = 2,
    };
    typedef Asura_ServerEntity_Node PARENT;
    static Asura_Entity *Create(unsigned int uGuid);




















    // match: 0x01443120
    static Sniper2_ServerEntity_TacticalNode *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    // match: 0x01442780
    static const Asura_Hashed_List<Sniper2_ServerEntity_TacticalNode> *GetList() { return &s_xList; }
    // match: 0x01443850
    const Asura_List<unsigned int> &GetConnectionList() const { return m_xConnections; }
    Asura_List<unsigned int> &GetConnectionList();
    const Asura_List<unsigned int> &GetObservationNodeList() const;
    // match: 0x0149BAF0
    Asura_List<unsigned int> &GetObservationNodeList() { return m_xObservationNodes; }
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;








protected:
    Sniper2_ServerEntity_TacticalNode(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_TacticalNode();
    // match: 0x01621790
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
private:
    /* 0x004C */ Asura_List<unsigned int> m_xConnections;
    /* 0x0058 */ Asura_List<unsigned int> m_xObservationNodes;
    static Asura_Hashed_List<Sniper2_ServerEntity_TacticalNode> s_xList;
public:
};
