#pragma once

#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"
#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicsObject.h"
class Asura_Any_Type;
class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_ServerEntity_PhysicalObject;
class Asura_SpawnEntityCreationData;
class Asura_SpawnTypeBlueprintAndWeight;
class Asura_SpawnTypeSchemeBaseFunctor;
class Asura_Vector_3;

// vtable: 0x0194D600
class Asura_ServerNode_SpawnPoint : public Asura_ServerNode_OrientedNode {
public:
    typedef Asura_ServerNode_OrientedNode PARENT;
    Asura_ServerNode_SpawnPoint(unsigned short usClassification, const unsigned int uGuid);
    virtual ~Asura_ServerNode_SpawnPoint();



























    // match: 0x00DEA970
    virtual bool HasClientEntities() const { return false; }
    // match: 0x00DEA9B0
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void PostLoadInitialise();
    virtual bool CanSpawnBPHash(const Asura_Blueprint *pxBlueprint) const; // vtable +0x84
    virtual Asura_ServerEntity_PhysicalObject *Spawn(const Asura_SpawnEntityCreationData &xEntityCreationData); // vtable +0x88
    virtual void PostSpawn(Asura_ServerEntity_PhysicalObject &xSpawnee, const Asura_SpawnEntityCreationData &xEntityCreationData); // vtable +0x8C
    bool CanSpawn(const bool bAllowMaxInPlayOverload) const;
    virtual bool SpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages); // vtable +0x90
    bool DoesTimeAllowForSpawn() const;
    // match: 0x00DEA9F0
    virtual bool GetVerifySpawnMessageToTypes() const { return true; } // vtable +0x94
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual void RenderSpawnPointDebugInfo(const unsigned int uColour); // vtable +0x98
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    int GetTotalSpawnedCount() const;
    int GetInPlayCount() const;












    // match: 0x00DEEC10
    bool GetLinkedFromContoller() const { return m_bLinkedFromController; }
    // match: 0x00DF8E70
    bool GetUseVisibilityCheck() const { return m_bUseVisibilityTest; }
    bool ShouldTeleportSpawneesToInitialGS2Node() const;
    // match: 0x00DEDB00
    unsigned int GetNumSpawnTypes() const { return m_uNumSpawnTypes; }
    unsigned int GetInPlayGuid(const int iIndex) const;
    unsigned int GetLinkedGS2NodeGuid() const;
    void SetLinkedFromController(const bool);

    // match: 0x00DFD590
    static Asura_ServerNode_SpawnPoint *FindEntity(const unsigned int uGuid) { return s_xList.FindEntity(uGuid); }
    // match: 0x00DEE820
    static Asura_Hashed_List<Asura_ServerNode_SpawnPoint> *GetList() { return &s_xList; }
    // match: 0x00E37B30
    static bool IsGuidInSpawnedList(const unsigned int uGuid) { return s_xSpawnedEntityList.FindEntity(uGuid, false) != NULL; }
    // match: 0x00E37B90
    static void RemoveFromSpawnedList(Asura_ServerEntity_PhysicalObject *pxPhyObj) { s_xSpawnedEntityList.RemoveFromList(pxPhyObj); }
    static Asura_Entity *Create(const unsigned int uGuid);
    static bool DoSpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages);
    static void DoRenderDebugInfo();
protected:
    virtual Asura_SpawnEntityCreationData *CreateEntityCreationData(); // vtable +0x9C
    virtual void DestroyEntityCreationData(Asura_SpawnEntityCreationData *pxData); // vtable +0xA0
    virtual bool FillEntityCreationDataFromMsg(Asura_SpawnEntityCreationData &xData, const Asura_Message &xMessage); // vtable +0xA4
    virtual void InitialiseSpawnedEntity(Asura_ServerEntity_PhysicalObject &xPhyObj, const Asura_SpawnEntityCreationData &xEntityCreationData); // vtable +0xA8
    virtual void UpdateDataAfterSpawn(Asura_ServerEntity_PhysicalObject &xPhyObj); // vtable +0xAC
    void HandleEntityGuidOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages);
    bool CreateSpawnTypeSchemeFunctor();
    Asura_Entity *CreateEntityToSpawn(const Asura_Blueprint *pxBlueprintToSpawn);
    virtual Asura_SpawnTypeBlueprintAndWeight *CreateSpawnTypeEntry(); // vtable +0xB0
    virtual void GetSpawnPosAndOri(Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation, const unsigned int uSpawnedFromController) const; // vtable +0xB4
    Asura_SpawnTypeBlueprintAndWeight **CreateSpawnTypeCollective(const unsigned int uEntries);


    // match: 0x00DEDB40
    const Asura_SpawnTypeBlueprintAndWeight *const *GetSpawnTypes() const { return m_ppxSpawnTypes; }
    // match: 0x01620700
    const Asura_SpawnTypeBlueprintAndWeight *GetSpawnType(const unsigned int uIndex) const { return m_ppxSpawnTypes[uIndex]; }
    // match: 0x00DEDB80
    Asura_SpawnTypeBlueprintAndWeight *GetSpawnType(const unsigned int uIndex) { return m_ppxSpawnTypes[uIndex]; }

    /* 0x0050 */ Asura_SpawnTypeSchemeBaseFunctor *m_pxSpawnTypeSchemeFunctor;
private:
    void ReallocateSpawneeArray(const int iSize);
    union {
        /* 0x0054 */ unsigned int m_uSpawnPointChunkedFlags;
        struct {
            /* 0x0054:0 */ unsigned int m_bUseVisibilityTest : 1;
            /* 0x0054:1 */ unsigned int m_bLinkedFromController : 1;
            /* 0x0054:2 */ unsigned int m_bSentOnAllDeadMessages : 1;
            /* 0x0054:3 */ unsigned int m_bSentOnAllSpawnedMessages : 1;
            /* 0x0054:4 */ unsigned int m_bTeleportToInitialGS2Node : 1;
        };
    };
    /* 0x0058 */ unsigned int m_uGS2NodeGuid;
    /* 0x005C */ unsigned int m_uNumSpawnTypes;
    /* 0x0060 */ Asura_SpawnTypeBlueprintAndWeight **m_ppxSpawnTypes;
    /* 0x0064 */ int m_iMaxToSpawn;
    /* 0x0068 */ int m_iMaxInPlay;
    /* 0x006C */ float m_fMinTimeBetweenSpawns;
    /* 0x0070 */ float m_fLastSpawnTime;
    /* 0x0074 */ int m_iSpawnTypesScheme;
    /* 0x0078 */ int m_iInPlayArraySize;
    /* 0x007C */ int m_iInPlayCount;
    /* 0x0080 */ int m_iTotalSpawnedCount;
    /* 0x0084 */ unsigned int *m_pxInPlayGuids;
    static Asura_Hashed_List<Asura_ServerNode_SpawnPoint> s_xList;
    static Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> s_xSpawnedEntityList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 4;
};
