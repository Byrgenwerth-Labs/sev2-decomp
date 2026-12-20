#pragma once

#include "Entity/Locations/OrientedNode/SpawnPoint/Asura_ServerNode_SpawnPoint.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_ServerEntity_PhysicalObject;
class Asura_SpawnEntityCreationData;
class Asura_SpawnTypeBlueprintAndWeight;
class Sniper2_SpawnTypeBlueprintAndWeight;

// vtable: 0x019ED280
class Sniper2_ServerNode_SpawnPoint : public Asura_ServerNode_SpawnPoint {
public:
    typedef Asura_ServerNode_SpawnPoint PARENT;
    Sniper2_ServerNode_SpawnPoint(unsigned short usClassification, const unsigned int uGuid);
    virtual ~Sniper2_ServerNode_SpawnPoint();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    // match: 0x0161F730
    virtual bool GetVerifySpawnMessageToTypes() const { return false; }
    unsigned int GetSpawnTypeBPHash(const unsigned int) const;
    unsigned int GetSpawnTypeBPTypeHash(const unsigned int) const;
    static Asura_Entity *Create(unsigned int uGUID);
    static Sniper2_ServerNode_SpawnPoint *FindEntity(const unsigned int);
    static Asura_Hashed_List<Sniper2_ServerNode_SpawnPoint> *GetList();
    void SetSquadGuid(unsigned int);
    // match: 0x01620400
    unsigned int GetSquadGuid() const { return m_uSquadGuid; }
    // match: 0x01620440
    unsigned int GetAnchorGuid() const { return m_uAnchorGuid; }
protected:
    virtual Asura_SpawnEntityCreationData *CreateEntityCreationData();
    virtual void DestroyEntityCreationData(Asura_SpawnEntityCreationData *pxData);
    virtual bool FillEntityCreationDataFromMsg(Asura_SpawnEntityCreationData &xData, const Asura_Message &xMessage);
    virtual void InitialiseSpawnedEntity(Asura_ServerEntity_PhysicalObject &xPhyObj, const Asura_SpawnEntityCreationData &xEntityCreationData);
    virtual Asura_SpawnTypeBlueprintAndWeight *CreateSpawnTypeEntry();
    const Sniper2_SpawnTypeBlueprintAndWeight *GetSniper2SpawnType(const unsigned int uIndex) const;
    Sniper2_SpawnTypeBlueprintAndWeight *GetSniper2SpawnType(const unsigned int uIndex);
    /* 0x0088 */ unsigned int m_uSquadGuid;
    /* 0x008C */ unsigned int m_uAnchorGuid;
private:
    static Asura_Hashed_List<Sniper2_ServerNode_SpawnPoint> s_xList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1002;
};
