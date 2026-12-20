#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"

class Asura_Any_Type;
class Asura_Blueprint;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_PrimeSearch;
class Asura_ServerEntity_PhysicalObject;
class Asura_ServerNode_SpawnController;
class Asura_ServerNode_SpawnPoint;
class Asura_SpawnPointSchemeBaseFunctor;
class Asura_SpawnPointSchemeScoreFunctor;
class Asura_SpawnTypeSchemeBaseFunctor;
class Asura_Vector_3;

// pdbx: 0x14FF0, 20 bytes, vtable 0x0194DBD8
class Asura_SpawnTypeBlueprintAndWeight {
public:
    Asura_SpawnTypeBlueprintAndWeight();
    virtual ~Asura_SpawnTypeBlueprintAndWeight(); // vtable +0x00
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x04
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x08
    virtual void Reset(); // vtable +0x0C
    virtual void CopyFrom(const Asura_SpawnTypeBlueprintAndWeight *pxFrom); // vtable +0x10
    const Asura_Blueprint *GetBlueprint() const;
    /* 0x0004 */ float m_fWeight;
    /* 0x0008 */ unsigned int m_uBPHashID;
    /* 0x000C */ unsigned int m_uBPTypeHashID;
    /* 0x0010 */ unsigned int m_uBTHashID;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x14FC6, 28 bytes, vtable 0x0194EB80
class Asura_SpawnEntityCreationData {
public:
    Asura_SpawnEntityCreationData();
    virtual ~Asura_SpawnEntityCreationData(); // vtable +0x00
    /* 0x0004 */ const Asura_ServerNode_SpawnController *m_pxController;
    /* 0x0008 */ unsigned int m_uBPTypeHashID;
    /* 0x000C */ unsigned int m_uBPHashID;
    /* 0x0010 */ Asura_Blueprint *m_pxBlueprint;
    /* 0x0014 */ unsigned int m_uBTHashID;
    /* 0x0018 */ Asura_ServerNode_SpawnPoint *m_pxSpawnPoint;
};

// pdbx: 0x1504C, 172 bytes, vtable 0x0194EB88
class Asura_ServerNode_SpawnController : public Asura_ServerEntity_Node {
public:
    enum Asura_SpawnScheme {
        ASURA_SPAWN_SCHEME_RANDOM = 0,
        ASURA_SPAWN_SCHEME_CD_RANDOM = 1,
        ASURA_SPAWN_SCHEME_SEQUENTIAL = 2,
        FIRST_PROJECT_ASURA_SPAWN_SCHEMES = 3,
    };
    struct SpawnPointWeightAndScore {
        /* 0x0000 */ unsigned int m_uSpawnerGuid;
        /* 0x0004 */ float m_fWeight;
        /* 0x0008 */ float m_fScore;
    };
    typedef Asura_ServerEntity_Node PARENT;
    Asura_ServerNode_SpawnController(unsigned short usClassification, const unsigned int uGuid);
    virtual ~Asura_ServerNode_SpawnController();
    virtual void PreDestructionShutdown();
    virtual bool CanBeSavedToChunk() const;
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    int GetInPlayCount() const;
    virtual int GetMaxInPlay() const; // vtable +0x84
    virtual int GetNumToSpawnInWave() const; // vtable +0x88
    int GetTotalSpawnedCount() const;
    int GetSpawnTypeSpawnSchemeID() const;
    int GetSpawnPointSpawnSchemeID() const;
    bool GetShouldTestInsidePlayerFOV() const;
    bool GetShouldTestOutsidePlayerFOV() const;
    bool GetShouldTestDistFromPlayer() const;
    float GetTestMinDistFromPlayer() const;
    float GetTestMaxDistFromPlayer() const;
    float GetSpawnTimer() const;
    float GetSpawnPointScore(const unsigned int uIndex);
    float GetSpawnTypeWeight(const unsigned int) const;
    unsigned int GetNumSpawnPoints() const;
    unsigned int GetNumSpawnTypes() const;
    unsigned int GetInPlayGuid(const int iIndex) const;
    unsigned int GetSpawnTypeBPHash(const unsigned int) const;
    unsigned int GetSpawnTypeBPTypeHash(const unsigned int) const;
    unsigned int GetSpawnTypeBTHash(const unsigned int) const;
    virtual int GetMaxToSpawn() const; // vtable +0x8C
    virtual void SetMaxInPlay(int iMaxInPlay); // vtable +0x90
    virtual void SetMaxToSpawn(int iMaxToSpawn); // vtable +0x94
    void ForwardMessageToSpawnedEntities(const Asura_Message *pxMessage) const;
    static Asura_ServerNode_SpawnController *FindEntity(const unsigned int);
    static Asura_Hashed_List<Asura_ServerNode_SpawnController> *GetList();
    static Asura_Entity *Create(const unsigned int uGuid);
    static bool DoSpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages);
    static void DoRenderDebugInfo();
    virtual void RenderDebugInfo();
    static const int iDEFAULT_MAX_TO_SPAWN;
    static const int iDEFAULT_MAX_IN_PLAY;
protected:
    virtual Asura_SpawnEntityCreationData *CreateEntityCreationData(); // vtable +0x98
    virtual void DestroyEntityCreationData(Asura_SpawnEntityCreationData *pxData); // vtable +0x9C
    virtual bool FillEntityCreationData(Asura_SpawnEntityCreationData &xData); // vtable +0xA0
    virtual bool FillEntityCreationDataFromMsg(Asura_SpawnEntityCreationData &xData, const Asura_Message &xMessage); // vtable +0xA4
    virtual void UpdateDataAfterSpawn(Asura_ServerEntity_PhysicalObject &xPhyObj); // vtable +0xA8
    virtual bool HaveValidFunctors() const; // vtable +0xAC
    virtual bool IsReadyToSpawn() const; // vtable +0xB0
    bool IsInManualMode() const;
    bool HasReachedSpawnQuota(const bool bAllowMaxInPlayOverload) const;
    bool CreateSpawnPointSchemeFunctor(const int iScheme);
    bool CreateSpawnTypeSchemeFunctor(const int iSchemeID);
    bool ChooseSpawner(unsigned int &uChosenSpawnPoint);
    bool ChooseBlueprintType(Asura_Blueprint *&pxBlueprintToSpawn, unsigned int &uBPTypeHashID, unsigned int &uChosenSpawnTypeIndex) const;
    virtual bool PickFunctorAndScoreSpawnPoints(const Asura_Blueprint *pxBlueprintToSpawn); // vtable +0xB4
    bool ScoreSpawnPoints(const Asura_SpawnPointSchemeScoreFunctor *pxScoreFunctor, const Asura_Blueprint *pxBlueprintToSpawn, const bool bIgnoreOptionalRequirements);
    virtual void Spawn(const Asura_SpawnEntityCreationData &xEntityCreationData); // vtable +0xB8
    virtual bool SpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages); // vtable +0xBC
    void HandleEntityGuidOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages);
    virtual Asura_SpawnTypeBlueprintAndWeight *CreateSpawnTypeEntry(); // vtable +0xC0
    Asura_SpawnTypeBlueprintAndWeight **CreateSpawnTypeCollective(const unsigned int uEntries);
    const Asura_SpawnTypeBlueprintAndWeight *GetSpawnType(const unsigned int uIndex) const;
    Asura_SpawnTypeBlueprintAndWeight *GetSpawnType(const unsigned int uIndex);
public:
protected:
    const Asura_ServerNode_SpawnController::SpawnPointWeightAndScore *GetSpawnPointData(const unsigned int uIndex) const;
    /* 0x004C */ Asura_SpawnPointSchemeBaseFunctor *m_pxSpawnPointSchemeFunctor;
    /* 0x0050 */ Asura_SpawnTypeSchemeBaseFunctor *m_pxSpawnTypeSchemeFunctor;
private:
    void ReallocateSpawneeArray(const int iSize);
    /* 0x0054 */ int m_iMaxInPlay;
    /* 0x0058 */ int m_iMaxToSpawn;
    /* 0x005C */ int m_iNumSpawnInWave;
    /* 0x0060 */ unsigned int m_uNumSpawnTypes;
    /* 0x0064 */ unsigned int m_uNumSpawnPoints;
    /* 0x0068 */ float m_fSpawnPeriodMin;
    /* 0x006C */ float m_fSpawnPeriodMax;
    /* 0x0070 */ Asura_SpawnTypeBlueprintAndWeight **m_ppxSpawnTypes;
    /* 0x0074 */ Asura_ServerNode_SpawnController::SpawnPointWeightAndScore *m_pxSpawnPoints;
    union {
        /* 0x0078 */ unsigned int m_uSpawnControllerFlags;
        struct {
            /* 0x0078:0 */ unsigned int m_bDistanceFromPlayerRestriction : 1;
            /* 0x0078:1 */ unsigned int m_bInsidePlayerFOV : 1;
            /* 0x0078:2 */ unsigned int m_bOutsidePlayerFOV : 1;
            /* 0x0078:3 */ unsigned int m_bSentOnAllDeadMessages : 1;
            /* 0x0078:4 */ unsigned int m_bSentOnAllSpawnedMessages : 1;
            /* 0x0078:5 */ unsigned int m_bInManualMode : 1;
        };
    };
    /* 0x007C */ float m_fMinDistanceFromPlayer;
    /* 0x0080 */ float m_fMaxDistanceFromPlayer;
    /* 0x0084 */ float m_fSpawnTimer;
public:
    typedef Asura_Collection_Vector<Asura_SpawnEntityCreationData *> SpawnRequestCollection;
private:
    /* 0x0088 */ Asura_Collection_Vector<Asura_SpawnEntityCreationData *> m_xCachedSpawnRequests;
    /* 0x0098 */ int m_iInPlayArraySize;
    /* 0x009C */ int m_iInPlayCount;
    /* 0x00A0 */ int m_iTotalSpawnedCount;
    /* 0x00A4 */ int m_iTotalSpawnedDeadCount;
    /* 0x00A8 */ unsigned int *m_pxInPlayGuids;
    static Asura_Hashed_List<Asura_ServerNode_SpawnController> s_xList;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// pdbx: 0x15001, 8 bytes, vtable 0x0194D9CC
class Asura_SpawnTypeSchemeBaseFunctor {
public:
    Asura_SpawnTypeSchemeBaseFunctor();
    virtual ~Asura_SpawnTypeSchemeBaseFunctor(); // vtable +0x00
    virtual bool PickBlueprintType(const unsigned int, const Asura_SpawnTypeBlueprintAndWeight *const *, unsigned int &) = 0; // vtable +0x04
    int GetSchemeID() const;
protected:
    /* 0x0004 */ int m_iSchemeID;
};

// pdbx: 0x150DD, 8 bytes, vtable 0x0194D9C0
class Asura_SpawnTypeSchemeRandomFunctor : public Asura_SpawnTypeSchemeBaseFunctor {
public:
    typedef Asura_SpawnTypeSchemeBaseFunctor PARENT;
    Asura_SpawnTypeSchemeRandomFunctor();
    virtual ~Asura_SpawnTypeSchemeRandomFunctor();
    virtual bool PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex);
};

// pdbx: 0x150EC, 12 bytes, vtable 0x0194D9D8
class Asura_SpawnTypeSchemeSequentialFunctor : public Asura_SpawnTypeSchemeBaseFunctor {
public:
    typedef Asura_SpawnTypeSchemeBaseFunctor PARENT;
    Asura_SpawnTypeSchemeSequentialFunctor();
    virtual ~Asura_SpawnTypeSchemeSequentialFunctor();
    virtual bool PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex);
protected:
    /* 0x0008 */ unsigned int m_uSequentialIndexToUse;
};

// pdbx: 0x1507B, 8 bytes, vtable 0x0194EF80
class Asura_SpawnPointSchemeScoreFunctor {
public:
    Asura_SpawnPointSchemeScoreFunctor(Asura_ServerNode_SpawnController *pxOwnerController);
    virtual ~Asura_SpawnPointSchemeScoreFunctor(); // vtable +0x00
    virtual bool CheckCanSpawn(const Asura_ServerNode_SpawnPoint *pxSpawnPoint, const bool bIgnoreOptionalRequirements) const; // vtable +0x04
protected:
    virtual bool CanSpawnWithFOVRestriction(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint, const float fFOVHalfAngle, const bool bInsideFOV) const; // vtable +0x08
    virtual bool CanSpawnWithDistanceFromPlayerRestriction(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint) const; // vtable +0x0C
    virtual bool CanSpawnWithVisibilityCheck(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint) const; // vtable +0x10
    virtual const Asura_ServerEntity_PhysicalObject *GetPlayer() const; // vtable +0x14
    virtual void GetFOVFromPlayer(float &fHalfFOV) const; // vtable +0x18
    virtual void GetFOVForwardVectorFromPlayer(Asura_Vector_3 &xForwardVec) const; // vtable +0x1C
    virtual void GetFOVPositionFromPlayer(Asura_Vector_3 &xPosition) const; // vtable +0x20
    /* 0x0004 */ Asura_ServerNode_SpawnController *m_pxOwnerController;
};

// pdbx: 0x1508D, 12 bytes, vtable 0x0194EAF4
class Asura_SpawnPointSchemeBaseFunctor {
public:
    Asura_SpawnPointSchemeBaseFunctor(Asura_ServerNode_SpawnController *pxOwnerController);
    virtual ~Asura_SpawnPointSchemeBaseFunctor(); // vtable +0x00
    virtual bool PickSpawner(unsigned int &) = 0; // vtable +0x04
    int GetSchemeID() const;
protected:
    /* 0x0004 */ Asura_ServerNode_SpawnController *m_pxOwnerController;
    /* 0x0008 */ int m_iSchemeID;
};

// pdbx: 0x150FB, 12 bytes, vtable 0x0194ED00
class Asura_SpawnPointSchemeRandomFunctor : public Asura_SpawnPointSchemeBaseFunctor {
public:
    typedef Asura_SpawnPointSchemeBaseFunctor PARENT;
    Asura_SpawnPointSchemeRandomFunctor(Asura_ServerNode_SpawnController *pxOwnerController);
    virtual ~Asura_SpawnPointSchemeRandomFunctor();
    virtual bool PickSpawner(unsigned int &uSpawnPointIndex);
};

// pdbx: 0x1510A, 16 bytes, vtable 0x0194F0F0
class Asura_SpawnPointSchemeSequentialFunctor : public Asura_SpawnPointSchemeBaseFunctor {
public:
    typedef Asura_SpawnPointSchemeBaseFunctor PARENT;
    Asura_SpawnPointSchemeSequentialFunctor(Asura_ServerNode_SpawnController *pxOwnerController);
    virtual ~Asura_SpawnPointSchemeSequentialFunctor();
    virtual bool PickSpawner(unsigned int &uSpawnPointIndex);
protected:
    /* 0x000C */ unsigned int m_uSequentialIndexToUse;
};

// guess: Asura_SpawnPointSchemeCDRandomFunctor: out-of-line functions in Asura_ServerNode_SpawnController.cpp (3)
// pdbx: 0x1F957, 16 bytes, vtable 0x0194EAE8
class Asura_SpawnPointSchemeCDRandomFunctor : public Asura_SpawnPointSchemeBaseFunctor {
public:
    typedef Asura_SpawnPointSchemeBaseFunctor PARENT;
    Asura_SpawnPointSchemeCDRandomFunctor(Asura_ServerNode_SpawnController *pxOwnerController);
    virtual ~Asura_SpawnPointSchemeCDRandomFunctor();
    virtual bool PickSpawner(unsigned int &uSpawnPointIndex);
protected:
    /* 0x000C */ Asura_PrimeSearch *m_pxPrimeSearch;
};

// guess: Asura_SpawnTypeSchemeCDRandomFunctor: out-of-line functions in Asura_ServerNode_SpawnController.cpp (3)
// pdbx: 0x1F948, 12 bytes, vtable 0x0194E900
class Asura_SpawnTypeSchemeCDRandomFunctor : public Asura_SpawnTypeSchemeBaseFunctor {
public:
    typedef Asura_SpawnTypeSchemeBaseFunctor PARENT;
    Asura_SpawnTypeSchemeCDRandomFunctor(const unsigned int uNumSpawnTypes);
    virtual ~Asura_SpawnTypeSchemeCDRandomFunctor();
    virtual bool PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex);
protected:
    /* 0x0008 */ Asura_PrimeSearch *m_pxPrimeSearch;
};
