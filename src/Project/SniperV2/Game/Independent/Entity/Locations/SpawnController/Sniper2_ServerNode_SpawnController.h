#pragma once

#include "Core/Asura_Any_Type.h"
#include "Entity/Locations/SpawnController/Asura_ServerNode_SpawnController.h"

class Asura_Chunk_Stream;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_ServerEntity_PhysicalObject;






























// vtable: 0x019ED464
class Sniper2_SpawnTypeBlueprintAndWeight : public Asura_SpawnTypeBlueprintAndWeight {
public:
    typedef Asura_SpawnTypeBlueprintAndWeight PARENT;
    // match: 0x01620530
    Sniper2_SpawnTypeBlueprintAndWeight() : m_xAlertState(Asura_Enum_Wrapper(0, 0xD36B84F3)), m_bPlayerKnowledge(true) {}
    // match: 0x01620630
    virtual ~Sniper2_SpawnTypeBlueprintAndWeight() {}
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Reset();
    virtual void CopyFrom(const Asura_SpawnTypeBlueprintAndWeight *pxFrom);
    /* 0x0014 */ Asura_Any_Type m_xAlertState;
    /* 0x0018 */ bool m_bPlayerKnowledge;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1001;
};

// guess: Sniper2_SpawnEntityCreationData: out-of-line functions in Sniper2_ServerNode_SpawnController.cpp (1)
// vtable: 0x019ED6F8
// pdbx: 0x15437, 36 bytes, vtable 0x019ED6F8
class Sniper2_SpawnEntityCreationData : public Asura_SpawnEntityCreationData {
public:
    Sniper2_SpawnEntityCreationData();
    /* 0x001C */ Asura_Any_Type m_xAlertState;
    /* 0x0020 */ bool m_bPlayerKnowledge;
};




















// vtable: 0x019ED700
// pdbx: 0x15427, 208 bytes, vtable 0x019ED700
class Sniper2_ServerNode_SpawnController : public Asura_ServerNode_SpawnController {
public:
    typedef Asura_ServerNode_SpawnController PARENT;
    Sniper2_ServerNode_SpawnController(unsigned short usClassification, const unsigned int uGuid);
    virtual ~Sniper2_ServerNode_SpawnController();
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    // match: 0x0157F4D0
    static Sniper2_ServerNode_SpawnController *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    static Asura_Hashed_List<Sniper2_ServerNode_SpawnController> *GetList();
    static Asura_Entity *Create(const unsigned int uGuid);
    void SetSquadGuid(unsigned int);
    // match: 0x01620380
    unsigned int GetSquadGuid() const { return m_uSquadGuid; }
    // match: 0x016203C0
    unsigned int GetAnchorGuid() const { return m_uAnchorGuid; }
    virtual int GetMaxInPlay() const;
    virtual int GetNumToSpawnInWave() const;
    virtual int GetMaxToSpawn() const;
    virtual void SetMaxInPlay(int iMaxInPlay);
    virtual void SetMaxToSpawn(int iMaxToSpawn);
protected:
    // match: 0x016231E0
    virtual Asura_SpawnEntityCreationData *CreateEntityCreationData() { return new Sniper2_SpawnEntityCreationData; }
    // match: 0x01623280
    virtual void DestroyEntityCreationData(Asura_SpawnEntityCreationData *pxData) { delete static_cast<Sniper2_SpawnEntityCreationData *>(pxData); }
    virtual bool FillEntityCreationData(Asura_SpawnEntityCreationData &xData);
    virtual bool FillEntityCreationDataFromMsg(Asura_SpawnEntityCreationData &xData, const Asura_Message &xMessage);
    virtual void UpdateDataAfterSpawn(Asura_ServerEntity_PhysicalObject &xPhyObj);
    virtual bool IsReadyToSpawn() const;
    virtual Asura_SpawnTypeBlueprintAndWeight *CreateSpawnTypeEntry();
    const Sniper2_SpawnTypeBlueprintAndWeight *GetSniper2SpawnType(const unsigned int uIndex) const;
    Sniper2_SpawnTypeBlueprintAndWeight *GetSniper2SpawnType(const unsigned int uIndex);
    bool UseCoopParams() const;
    /* 0x00AC */ unsigned int m_uSquadGuid;
    /* 0x00B0 */ unsigned int m_uAnchorGuid;
    /* 0x00B4 */ int m_iMaxInPlay_Coop;
    /* 0x00B8 */ int m_iMaxToSpawn_Coop;
    /* 0x00BC */ int m_iNumSpawnInWave_Coop;
    /* 0x00C0 */ bool m_bUseCoopSpawnValues;
    /* 0x00C4 */ float m_fSpawnDelayMin;
    /* 0x00C8 */ float m_fSpawnDelayMax;
    /* 0x00CC */ float m_fSpawnDelayTimer;
private:
    static Asura_Hashed_List<Sniper2_ServerNode_SpawnController> s_xList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1005;
};
