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






















// vtable: 0x0194DBD8
// 0x14FF0: 20 bytes, unique name VAsura_SpawnTypeBlueprintAndWeight@@, property 0x0226
class Asura_SpawnTypeBlueprintAndWeight {
    /* 0x0000 */ // vfptr (<vtshape 5> *)
public:
    // match: 0x00DED220
    // Asura_SpawnTypeBlueprintAndWeight::Asura_SpawnTypeBlueprintAndWeight
    Asura_SpawnTypeBlueprintAndWeight() { m_fWeight = 1.0f; m_uBPHashID = 0u; m_uBPTypeHashID = 0u; m_uBTHashID = 0u; }
    // match: 0x00DED310
    // Asura_SpawnTypeBlueprintAndWeight::~Asura_SpawnTypeBlueprintAndWeight
    virtual ~Asura_SpawnTypeBlueprintAndWeight() { }  // vtable +0x00, pdbx: line 51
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
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};







// vtable: 0x0194EB80
// 0x14FC6: 28 bytes, unique name VAsura_SpawnEntityCreationData@@, property 0x0226
class Asura_SpawnEntityCreationData {
    /* 0x0000 */ // vfptr (<vtshape 1> *)
public:
    Asura_SpawnEntityCreationData();
    // match: 0x00DFA120
    // Asura_SpawnEntityCreationData::~Asura_SpawnEntityCreationData
    virtual ~Asura_SpawnEntityCreationData() { }  // vtable +0x00
    /* 0x0004 */ const Asura_ServerNode_SpawnController *m_pxController;
    /* 0x0008 */ unsigned int m_uBPTypeHashID;
    /* 0x000C */ unsigned int m_uBPHashID;
    /* 0x0010 */ Asura_Blueprint *m_pxBlueprint;
    /* 0x0014 */ unsigned int m_uBTHashID;
    /* 0x0018 */ Asura_ServerNode_SpawnPoint *m_pxSpawnPoint;
};







// vtable: 0x0194EB88
// 0x1504C: 172 bytes, unique name VAsura_ServerNode_SpawnController@@, property 0x0236
class Asura_ServerNode_SpawnController : public Asura_ServerEntity_Node {
    // base Asura_ServerEntity_Node at 0
    typedef Asura_ServerEntity_Node PARENT; // 0x7E7C
public:
    Asura_ServerNode_SpawnController(unsigned short usClassification, const unsigned int uGuid);
    virtual ~Asura_ServerNode_SpawnController();
    virtual void PreDestructionShutdown();
    // match: 0x00DFA410
    // Asura_ServerNode_SpawnController::CanBeSavedToChunk
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    int GetInPlayCount() const;











    // match: 0x00DFA450
    // Asura_ServerNode_SpawnController::GetMaxInPlay
    virtual int GetMaxInPlay() const { return m_iMaxInPlay; }  // vtable +0x84
    // match: 0x00DFA490
    // Asura_ServerNode_SpawnController::GetNumToSpawnInWave
    virtual int GetNumToSpawnInWave() const { return m_iNumSpawnInWave; }  // vtable +0x88, pdbx: line 130
    // match: 0x01623E20
    // Asura_ServerNode_SpawnController::GetTotalSpawnedCount
    int GetTotalSpawnedCount() const { return m_iTotalSpawnedCount; }  // pdbx: line 131
    int GetSpawnTypeSpawnSchemeID() const;
    int GetSpawnPointSpawnSchemeID() const;
    // match: 0x00DF8D90
    // Asura_ServerNode_SpawnController::GetShouldTestInsidePlayerFOV
    bool GetShouldTestInsidePlayerFOV() const { return m_bInsidePlayerFOV; }  // pdbx: line 134
    // match: 0x00DF8DE0
    // Asura_ServerNode_SpawnController::GetShouldTestOutsidePlayerFOV
    bool GetShouldTestOutsidePlayerFOV() const { return m_bOutsidePlayerFOV; }  // pdbx: line 135
    // match: 0x00DF8E30
    // Asura_ServerNode_SpawnController::GetShouldTestDistFromPlayer
    bool GetShouldTestDistFromPlayer() const { return m_bDistanceFromPlayerRestriction; }  // pdbx: line 136
    // match: 0x00DF9290
    // Asura_ServerNode_SpawnController::GetTestMinDistFromPlayer
    float GetTestMinDistFromPlayer() const { return m_fMinDistanceFromPlayer; }  // pdbx: line 137
    // match: 0x00DF92D0
    // Asura_ServerNode_SpawnController::GetTestMaxDistFromPlayer
    float GetTestMaxDistFromPlayer() const { return m_fMaxDistanceFromPlayer; }  // pdbx: line 138
    float GetSpawnTimer() const;
    // match: 0x00DF9930
    // Asura_ServerNode_SpawnController::GetSpawnPointScore
    float GetSpawnPointScore(const unsigned int uIndex) { return m_pxSpawnPoints[uIndex].m_fScore; }  // pdbx: line 140
    float GetSpawnTypeWeight(const unsigned int) const;
    // match: 0x00DF9980
    // Asura_ServerNode_SpawnController::GetNumSpawnPoints
    unsigned int GetNumSpawnPoints() const { return m_uNumSpawnPoints; }  // pdbx: line 142
    unsigned int GetNumSpawnTypes() const;
    unsigned int GetInPlayGuid(const int iIndex) const;
    unsigned int GetSpawnTypeBPHash(const unsigned int) const;
    unsigned int GetSpawnTypeBPTypeHash(const unsigned int) const;
    unsigned int GetSpawnTypeBTHash(const unsigned int) const;
    // match: 0x00DFA4D0
    // Asura_ServerNode_SpawnController::GetMaxToSpawn
    virtual int GetMaxToSpawn() const { return m_iMaxToSpawn; }  // vtable +0x8C, pdbx: line 148
    // match: 0x00DFA510
    // Asura_ServerNode_SpawnController::SetMaxInPlay
    virtual void SetMaxInPlay(int iMaxInPlay) { m_iMaxInPlay = iMaxInPlay; }  // vtable +0x90, pdbx: line 149
    // match: 0x00DFA560
    // Asura_ServerNode_SpawnController::SetMaxToSpawn
    virtual void SetMaxToSpawn(int iMaxToSpawn) { m_iMaxToSpawn = iMaxToSpawn; }  // vtable +0x94, pdbx: line 150
    void ForwardMessageToSpawnedEntities(const Asura_Message *pxMessage) const;
    static Asura_ServerNode_SpawnController *FindEntity(const unsigned int);
    // match: 0x00DFDFE0
    // Asura_ServerNode_SpawnController::GetList
    static Asura_Hashed_List<Asura_ServerNode_SpawnController> *GetList() { return &s_xList; }  // pdbx: line 155
    static Asura_Entity *Create(const unsigned int uGuid);
    static bool DoSpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages);
    static void DoRenderDebugInfo();
    virtual void RenderDebugInfo();
    // 0x14DCA: 4 bytes, unique name W4Asura_SpawnScheme@Asura_ServerNode_SpawnController@@, property 0x0208
    enum Asura_SpawnScheme /* : int */ {
        ASURA_SPAWN_SCHEME_RANDOM = 0,
        ASURA_SPAWN_SCHEME_CD_RANDOM = 1,
        ASURA_SPAWN_SCHEME_SEQUENTIAL = 2,
        FIRST_PROJECT_ASURA_SPAWN_SCHEMES = 3,
    };
    static const int iDEFAULT_MAX_TO_SPAWN;
    static const int iDEFAULT_MAX_IN_PLAY;
protected:
    // match: 0x00DFA5B0
    // Asura_ServerNode_SpawnController::CreateEntityCreationData
    virtual Asura_SpawnEntityCreationData *CreateEntityCreationData() { return new Asura_SpawnEntityCreationData; }  // vtable +0x98, pdbx: line 177
    // match: 0x00DFA650
    // Asura_ServerNode_SpawnController::DestroyEntityCreationData
    virtual void DestroyEntityCreationData(Asura_SpawnEntityCreationData *pxData) { delete pxData; }  // vtable +0x9C, pdbx: line 178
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
    // match: 0x01623F70
    // Asura_ServerNode_SpawnController::GetSpawnType
    const Asura_SpawnTypeBlueprintAndWeight *GetSpawnType(const unsigned int uIndex) const { return m_ppxSpawnTypes[uIndex]; }  // pdbx: line 201
    // match: 0x00DFD7B0
    // Asura_ServerNode_SpawnController::GetSpawnType
    Asura_SpawnTypeBlueprintAndWeight *GetSpawnType(const unsigned int uIndex) { return m_ppxSpawnTypes[uIndex]; }  // pdbx: line 202
    struct SpawnPointWeightAndScore { /* 0x0000 */ unsigned int m_uSpawnerGuid; /* 0x0004 */ float m_fWeight; /* 0x0008 */ float m_fScore; };
    // match: 0x00DFD800
    // Asura_ServerNode_SpawnController::GetSpawnPointData
    const Asura_ServerNode_SpawnController::SpawnPointWeightAndScore *GetSpawnPointData(const unsigned int uIndex) const { return &m_pxSpawnPoints[uIndex]; }  // pdbx: line 210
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
    typedef Asura_Collection_Vector<Asura_SpawnEntityCreationData *> SpawnRequestCollection; // 0x15046
    /* 0x0088 */ Asura_Collection_Vector<Asura_SpawnEntityCreationData *> m_xCachedSpawnRequests;
    /* 0x0098 */ int m_iInPlayArraySize;
    /* 0x009C */ int m_iInPlayCount;
    /* 0x00A0 */ int m_iTotalSpawnedCount;
    /* 0x00A4 */ int m_iTotalSpawnedDeadCount;
    /* 0x00A8 */ unsigned int *m_pxInPlayGuids;
    static Asura_Hashed_List<Asura_ServerNode_SpawnController> s_xList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 6;
};


// vtable: 0x0194D9CC
// 0x15001: 8 bytes, unique name VAsura_SpawnTypeSchemeBaseFunctor@@, property 0x0226
class Asura_SpawnTypeSchemeBaseFunctor {
    /* 0x0000 */ // vfptr (<vtshape 2> *)
public:
    // match: 0x00DECA30
    // Asura_SpawnTypeSchemeBaseFunctor::Asura_SpawnTypeSchemeBaseFunctor
    Asura_SpawnTypeSchemeBaseFunctor() : m_iSchemeID(-1) { }
    // match: 0x00DECAF0
    // Asura_SpawnTypeSchemeBaseFunctor::~Asura_SpawnTypeSchemeBaseFunctor
    virtual ~Asura_SpawnTypeSchemeBaseFunctor() { }  // vtable +0x00, pdbx: line 275
    virtual bool PickBlueprintType(const unsigned int, const Asura_SpawnTypeBlueprintAndWeight *const *, unsigned int &) = 0; // vtable +0x04
    // match: 0x00DFB160
    // Asura_SpawnTypeSchemeBaseFunctor::GetSchemeID
    int GetSchemeID() const { return m_iSchemeID; }  // pdbx: line 278
protected:
    /* 0x0004 */ int m_iSchemeID;
};


// vtable: 0x0194D9C0
// 0x150DD: 8 bytes, unique name VAsura_SpawnTypeSchemeRandomFunctor@@, property 0x0236
class Asura_SpawnTypeSchemeRandomFunctor : public Asura_SpawnTypeSchemeBaseFunctor {
    // base Asura_SpawnTypeSchemeBaseFunctor at 0
    typedef Asura_SpawnTypeSchemeBaseFunctor PARENT; // 0x14FB3
public:
    // match: 0x00DEC9C0
    // Asura_SpawnTypeSchemeRandomFunctor::Asura_SpawnTypeSchemeRandomFunctor
    Asura_SpawnTypeSchemeRandomFunctor() { m_iSchemeID = Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_RANDOM; }
    // match: 0x00DECBA0
    // Asura_SpawnTypeSchemeRandomFunctor::~Asura_SpawnTypeSchemeRandomFunctor
    virtual ~Asura_SpawnTypeSchemeRandomFunctor() { }  // pdbx: line 296
    virtual bool PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex);
};


// guess: Asura_SpawnTypeSchemeCDRandomFunctor: its out-of-line functions are in asura_servernode_spawncontroller.cpp (3)
// vtable: 0x0194E900
// 0x1F948: 12 bytes, unique name VAsura_SpawnTypeSchemeCDRandomFunctor@@, property 0x0236
class Asura_SpawnTypeSchemeCDRandomFunctor : public Asura_SpawnTypeSchemeBaseFunctor {
    // base Asura_SpawnTypeSchemeBaseFunctor at 0
    typedef Asura_SpawnTypeSchemeBaseFunctor PARENT; // 0x14FB3
public:
    Asura_SpawnTypeSchemeCDRandomFunctor(const unsigned int uNumSpawnTypes);
    virtual ~Asura_SpawnTypeSchemeCDRandomFunctor();
    virtual bool PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex);
protected:
    /* 0x0008 */ Asura_PrimeSearch *m_pxPrimeSearch;
};








// vtable: 0x0194D9D8
// 0x150EC: 12 bytes, unique name VAsura_SpawnTypeSchemeSequentialFunctor@@, property 0x0236
class Asura_SpawnTypeSchemeSequentialFunctor : public Asura_SpawnTypeSchemeBaseFunctor {
    // base Asura_SpawnTypeSchemeBaseFunctor at 0
    typedef Asura_SpawnTypeSchemeBaseFunctor PARENT; // 0x14FB3
public:
    // match: 0x00DECC00
    // Asura_SpawnTypeSchemeSequentialFunctor::Asura_SpawnTypeSchemeSequentialFunctor
    Asura_SpawnTypeSchemeSequentialFunctor() : m_uSequentialIndexToUse(0u) { m_iSchemeID = Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_SEQUENTIAL; }
    // match: 0x00DECCF0
    // Asura_SpawnTypeSchemeSequentialFunctor::~Asura_SpawnTypeSchemeSequentialFunctor
    virtual ~Asura_SpawnTypeSchemeSequentialFunctor() { }  // pdbx: line 333
    virtual bool PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex);
protected:
    /* 0x0008 */ unsigned int m_uSequentialIndexToUse;
};




// vtable: 0x0194EF80
// 0x1507B: 8 bytes, unique name VAsura_SpawnPointSchemeScoreFunctor@@, property 0x0226
class Asura_SpawnPointSchemeScoreFunctor {
    /* 0x0000 */ // vfptr (<vtshape 9> *)
public:
    // match: 0x00DFD250
    // Asura_SpawnPointSchemeScoreFunctor::Asura_SpawnPointSchemeScoreFunctor
    Asura_SpawnPointSchemeScoreFunctor(Asura_ServerNode_SpawnController *pxOwnerController) : m_pxOwnerController(pxOwnerController) { }
    // match: 0x00DFD2B0
    // Asura_SpawnPointSchemeScoreFunctor::~Asura_SpawnPointSchemeScoreFunctor
    virtual ~Asura_SpawnPointSchemeScoreFunctor() { }  // vtable +0x00, pdbx: line 352
    virtual bool CheckCanSpawn(const Asura_ServerNode_SpawnPoint *pxSpawnPoint, const bool bIgnoreOptionalRequirements) const; // vtable +0x04
protected:
    virtual bool CanSpawnWithFOVRestriction(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint, const float fFOVHalfAngle, const bool bInsideFOV) const; // vtable +0x08
    virtual bool CanSpawnWithDistanceFromPlayerRestriction(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint) const; // vtable +0x0C
    virtual bool CanSpawnWithVisibilityCheck(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint) const; // vtable +0x10
    virtual const Asura_ServerEntity_PhysicalObject *GetPlayer() const; // vtable +0x14
    // match: 0x00DFD2F0
    // Asura_SpawnPointSchemeScoreFunctor::GetFOVFromPlayer
    virtual void GetFOVFromPlayer(float &fHalfFOV) const { }  // vtable +0x18, pdbx: line 361
    // match: 0x00DFD330
    // Asura_SpawnPointSchemeScoreFunctor::GetFOVForwardVectorFromPlayer
    virtual void GetFOVForwardVectorFromPlayer(Asura_Vector_3 &xForwardVec) const { }  // vtable +0x1C, pdbx: line 362
    // match: 0x00DFD370
    // Asura_SpawnPointSchemeScoreFunctor::GetFOVPositionFromPlayer
    virtual void GetFOVPositionFromPlayer(Asura_Vector_3 &xPosition) const { }  // vtable +0x20, pdbx: line 363
    /* 0x0004 */ Asura_ServerNode_SpawnController *m_pxOwnerController;
};
// vtable: 0x0194EAF4
// 0x1508D: 12 bytes, unique name VAsura_SpawnPointSchemeBaseFunctor@@, property 0x0226
class Asura_SpawnPointSchemeBaseFunctor {
    /* 0x0000 */ // vfptr (<vtshape 2> *)
public:
    // match: 0x00DF9AD0
    // Asura_SpawnPointSchemeBaseFunctor::Asura_SpawnPointSchemeBaseFunctor
    Asura_SpawnPointSchemeBaseFunctor(Asura_ServerNode_SpawnController *pxOwnerController) : m_pxOwnerController(pxOwnerController), m_iSchemeID(-1) { }  // pdbx: line 378
    // match: 0x00DF9BA0
    // Asura_SpawnPointSchemeBaseFunctor::~Asura_SpawnPointSchemeBaseFunctor
    virtual ~Asura_SpawnPointSchemeBaseFunctor() { }  // vtable +0x00, pdbx: line 379
    virtual bool PickSpawner(unsigned int &) = 0; // vtable +0x04
    // match: 0x00DFB1A0
    // Asura_SpawnPointSchemeBaseFunctor::GetSchemeID
    int GetSchemeID() const { return m_iSchemeID; }  // pdbx: line 382
protected:
    /* 0x0004 */ Asura_ServerNode_SpawnController *m_pxOwnerController;
    /* 0x0008 */ int m_iSchemeID;
};

// vtable: 0x0194ED00
// 0x150FB: 12 bytes, unique name VAsura_SpawnPointSchemeRandomFunctor@@, property 0x0236
class Asura_SpawnPointSchemeRandomFunctor : public Asura_SpawnPointSchemeBaseFunctor {
    // base Asura_SpawnPointSchemeBaseFunctor at 0
    typedef Asura_SpawnPointSchemeBaseFunctor PARENT; // 0x15042
public:
    // match: 0x00DFA700
    // Asura_SpawnPointSchemeRandomFunctor::Asura_SpawnPointSchemeRandomFunctor
    Asura_SpawnPointSchemeRandomFunctor(Asura_ServerNode_SpawnController *pxOwnerController) : PARENT(pxOwnerController) { m_iSchemeID = Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_RANDOM; }
    // match: 0x00DFA7F0
    // Asura_SpawnPointSchemeRandomFunctor::~Asura_SpawnPointSchemeRandomFunctor
    virtual ~Asura_SpawnPointSchemeRandomFunctor() { }  // pdbx: line 401
    virtual bool PickSpawner(unsigned int &uSpawnPointIndex);
};

// guess: Asura_SpawnPointSchemeCDRandomFunctor: its out-of-line functions are in asura_servernode_spawncontroller.cpp (3)
// vtable: 0x0194EAE8
// 0x1F957: 16 bytes, unique name VAsura_SpawnPointSchemeCDRandomFunctor@@, property 0x0236
class Asura_SpawnPointSchemeCDRandomFunctor : public Asura_SpawnPointSchemeBaseFunctor {
    // base Asura_SpawnPointSchemeBaseFunctor at 0
    typedef Asura_SpawnPointSchemeBaseFunctor PARENT; // 0x15042
public:
    Asura_SpawnPointSchemeCDRandomFunctor(Asura_ServerNode_SpawnController *pxOwnerController);
    virtual ~Asura_SpawnPointSchemeCDRandomFunctor();
    virtual bool PickSpawner(unsigned int &uSpawnPointIndex);
protected:
    /* 0x000C */ Asura_PrimeSearch *m_pxPrimeSearch;
};









// vtable: 0x0194F0F0
// 0x1510A: 16 bytes, unique name VAsura_SpawnPointSchemeSequentialFunctor@@, property 0x0236
class Asura_SpawnPointSchemeSequentialFunctor : public Asura_SpawnPointSchemeBaseFunctor {
    // base Asura_SpawnPointSchemeBaseFunctor at 0
    typedef Asura_SpawnPointSchemeBaseFunctor PARENT; // 0x15042
public:
    // match: 0x00DFE790
    // Asura_SpawnPointSchemeSequentialFunctor::Asura_SpawnPointSchemeSequentialFunctor
    Asura_SpawnPointSchemeSequentialFunctor(Asura_ServerNode_SpawnController *pxOwnerController) : PARENT(pxOwnerController), m_uSequentialIndexToUse(0u) { m_iSchemeID = Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_SEQUENTIAL; }
    // match: 0x00DFE880
    // Asura_SpawnPointSchemeSequentialFunctor::~Asura_SpawnPointSchemeSequentialFunctor
    virtual ~Asura_SpawnPointSchemeSequentialFunctor() { }  // pdbx: line 438
    virtual bool PickSpawner(unsigned int &uSpawnPointIndex);
protected:
    /* 0x000C */ unsigned int m_uSequentialIndexToUse;
};
