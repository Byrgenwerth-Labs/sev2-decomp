#include "Entity/Locations/SpawnController/Asura_ServerNode_SpawnController.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_PrimeSearch.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Locations/OrientedNode/SpawnPoint/Asura_ServerNode_SpawnPoint.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_SetMaxInPlay.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_SetMaxToSpawn.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_Spawn.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"

// data: 0x01BA2EB0
Asura_Hashed_List<Asura_ServerNode_SpawnController> Asura_ServerNode_SpawnController::s_xList(5);






























// match: 0x00DF8260
void Asura_SpawnTypeBlueprintAndWeight::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    xStream << m_uBPHashID;
    xStream << m_uBPTypeHashID;
    xStream << m_fWeight;
    xStream << m_uBTHashID;
}
// match: 0x00DF8310
void Asura_SpawnTypeBlueprintAndWeight::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= uCURRENT_CHUNK_VERSION)
    {
        if (uVersion == 1u)
        {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
            xStream >> m_fWeight;
            xStream >> m_uBTHashID;
        }
        else if (uVersion == 0u)
        {
            xStream >> m_uBPHashID;
            xStream >> m_uBPTypeHashID;
            xStream >> m_fWeight;
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_SpawnTypeBlueprintAndWeight::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x00DF84C0
void Asura_SpawnTypeBlueprintAndWeight::Reset()
{
    m_uBPHashID = 0u;
    m_uBPTypeHashID = 0u;
    m_fWeight = 1.0f;
    m_uBTHashID = 0u;
}
// match: 0x00DF8530
void Asura_SpawnTypeBlueprintAndWeight::CopyFrom(const Asura_SpawnTypeBlueprintAndWeight *pxFrom)
{
    m_uBPHashID = pxFrom->m_uBPHashID;
    m_uBPTypeHashID = pxFrom->m_uBPTypeHashID;
    m_fWeight = pxFrom->m_fWeight;
    m_uBTHashID = pxFrom->m_uBTHashID;
}
// match: 0x00DF85B0
const Asura_Blueprint *Asura_SpawnTypeBlueprintAndWeight::GetBlueprint() const
{
    return Asura_Blueprint_System::GetBlueprintByHashID(m_uBPTypeHashID, m_uBPHashID);
}






// match: 0x00DF8610
bool Asura_SpawnTypeSchemeRandomFunctor::PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex)
{
    float fTotalWeighting = 0.0f;
    for (unsigned int u = 0u; u < uNumSpawnTypes; u++) {
        fTotalWeighting += ppxSpawnTypes[u]->m_fWeight;
    }
    if (fTotalWeighting == 0.0f) {
        return false;
    }
    const float fRandomValue = Asura_Random::GetFloat(0.0f, fTotalWeighting);
    fTotalWeighting = 0.0f;
    for (unsigned int u = 0u; u < uNumSpawnTypes; u++) {
        fTotalWeighting += ppxSpawnTypes[u]->m_fWeight;
        if (fTotalWeighting >= fRandomValue) {
            uIndex = u;
            return true;
        }
    }
    return false;
}











// match: 0x00DF8760
Asura_SpawnTypeSchemeCDRandomFunctor::Asura_SpawnTypeSchemeCDRandomFunctor(const unsigned int uNumSpawnTypes)
    : m_pxPrimeSearch(NULL)

{
    m_iSchemeID = Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_CD_RANDOM;
    if (uNumSpawnTypes > 0u) {

        m_pxPrimeSearch = new Asura_PrimeSearch(uNumSpawnTypes);
    }
}
// match: 0x00DF88C0
Asura_SpawnTypeSchemeCDRandomFunctor::~Asura_SpawnTypeSchemeCDRandomFunctor()
{
    delete m_pxPrimeSearch;
}
// match: 0x00DF8940
bool Asura_SpawnTypeSchemeCDRandomFunctor::PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex)
{
    ASURA_ASSERT(m_pxPrimeSearch, "PickBlueprintType() - invalid m_pxPrimeSearch pointer.");
    if (m_pxPrimeSearch == NULL) {
        return false;
    }
    if (m_pxPrimeSearch->Done()) {
        m_pxPrimeSearch->Regenerate();
    }
    uIndex = m_pxPrimeSearch->GetNext();
    return true;
}










// match: 0x00DF8A40
bool Asura_SpawnTypeSchemeSequentialFunctor::PickBlueprintType(const unsigned int uNumSpawnTypes, const Asura_SpawnTypeBlueprintAndWeight *const *ppxSpawnTypes, unsigned int &uIndex)
{
    if (m_uSequentialIndexToUse >= uNumSpawnTypes) {
        m_uSequentialIndexToUse = 0u;
    }
    uIndex = m_uSequentialIndexToUse;
    m_uSequentialIndexToUse++;
    if (m_uSequentialIndexToUse >= uNumSpawnTypes) {
        m_uSequentialIndexToUse = 0u;
    }
    return true;
}














// match: 0x00DF8AD0
bool Asura_SpawnPointSchemeScoreFunctor::CheckCanSpawn(const Asura_ServerNode_SpawnPoint *pxSpawnPoint, const bool bIgnoreOptionalRequirements) const
{
    ASURA_ASSERT(m_pxOwnerController, "CheckCanSpawn() - invalid OwnerController. Seems it has not been instantiated properly.");
    if (m_pxOwnerController == NULL) {
        return false;
    }
    if (!pxSpawnPoint->CanSpawn(false)) {
        return false;
    }
    if (!pxSpawnPoint->DoesTimeAllowForSpawn()) {
        return false;
    }
    if (!bIgnoreOptionalRequirements) {
        float fFOVHalfAngle = Pi / 2.0f;
        const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj = GetPlayer();
        if (pxPlayerPhyObj == NULL) {
            return true;
        }
        GetFOVFromPlayer(fFOVHalfAngle);
        if (m_pxOwnerController->GetShouldTestInsidePlayerFOV() || m_pxOwnerController->GetShouldTestOutsidePlayerFOV()) {
            if (!CanSpawnWithFOVRestriction(pxPlayerPhyObj, pxSpawnPoint, fFOVHalfAngle, m_pxOwnerController->GetShouldTestInsidePlayerFOV())) {
                return false;
            }
        }
        if (m_pxOwnerController->GetShouldTestDistFromPlayer()) {
            if (!CanSpawnWithDistanceFromPlayerRestriction(pxPlayerPhyObj, pxSpawnPoint)) {
                return false;
            }
        }
        if (pxSpawnPoint->GetUseVisibilityCheck()) {
            if (!CanSpawnWithVisibilityCheck(pxPlayerPhyObj, pxSpawnPoint)) {
                return false;
            }
        }
    }
    return true;
}



// match: 0x00DF8EB0
bool Asura_SpawnPointSchemeScoreFunctor::CanSpawnWithVisibilityCheck(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint) const
{
    Asura_Vector_3 xDirection = pxPlayerPhyObj->GetPosition() - pxSpawnPoint->GetPosition();
    float fDistToCheck = xDirection.Normalise();
    Asura_LOS_InputData xInputData(pxSpawnPoint->GetPosition(), xDirection, 0u, fDistToCheck, true);
    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEnvironment(&xInputData);
    if (pxOutputData->m_bHitEnvironment) {
        return true;
    }
    return false;
}





// match: 0x00DF9130
bool Asura_SpawnPointSchemeScoreFunctor::CanSpawnWithDistanceFromPlayerRestriction(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint) const
{
    Asura_Vector_3 xPlayerToSpawnPointVec = pxSpawnPoint->GetPosition() - pxPlayerPhyObj->GetPosition();
    float fDistToPlayerSQ = xPlayerToSpawnPointVec.MagnitudeSquared();
    if (fDistToPlayerSQ < m_pxOwnerController->GetTestMinDistFromPlayer() * m_pxOwnerController->GetTestMinDistFromPlayer()) {
        return false;
    }
    if (fDistToPlayerSQ > m_pxOwnerController->GetTestMaxDistFromPlayer() * m_pxOwnerController->GetTestMaxDistFromPlayer()) {
        return false;
    }
    return true;
}
// match: 0x00DF9310
bool Asura_SpawnPointSchemeScoreFunctor::CanSpawnWithFOVRestriction(const Asura_ServerEntity_PhysicalObject *pxPlayerPhyObj, const Asura_ServerNode_SpawnPoint *pxSpawnPoint, const float fFOVHalfAngle, const bool bInsideFOV) const
{


    Asura_Vector_3 xPlayerPosition(pxPlayerPhyObj->GetPosition());
    GetFOVPositionFromPlayer(xPlayerPosition);
    Asura_Vector_3 xPlayerToSpawnPointVec = pxSpawnPoint->GetPosition() - xPlayerPosition;
    xPlayerToSpawnPointVec.Normalise();

    Asura_Matrix_3x3 xPlayerOri(pxPlayerPhyObj->GetOrientation());
    Asura_Vector_3 xPlayerForwardVec(xPlayerOri.e13, xPlayerOri.e23, xPlayerOri.e33);
    GetFOVForwardVectorFromPlayer(xPlayerForwardVec);

    float fCosAngleToSpawnPoint = xPlayerToSpawnPointVec * xPlayerForwardVec;
    float fAngleToSpawnPoint = Asura_Maths::ArcCosine(fCosAngleToSpawnPoint);

    if (bInsideFOV && fFOVHalfAngle > fAngleToSpawnPoint) return true;
    else if (!bInsideFOV && fAngleToSpawnPoint > fFOVHalfAngle) return true;
    return false;
}
// match: 0x00DF95C0
const Asura_ServerEntity_PhysicalObject *Asura_SpawnPointSchemeScoreFunctor::GetPlayer() const
{
    for (Asura_Hashed_List_ConstIt<Asura_ServerEntity_PhysicalObject> xPhyObjIter(Asura_ServerEntity_PhysicalObject::GetList(), true); !xPhyObjIter.Done(); xPhyObjIter.Next())
    {
        const Asura_ServerEntity_PhysicalObject *pxPhyObj = xPhyObjIter.GetCurrent();
        if (pxPhyObj != NULL && (pxPhyObj->GetGuid() == 1000u || pxPhyObj->GetGuid() == 10000000u))
        {
            return pxPhyObj;
        }
    }

    return NULL;
}





// match: 0x00DF9700
bool Asura_SpawnPointSchemeRandomFunctor::PickSpawner(unsigned int &uSpawnPointIndex)
{
    ASURA_ASSERT(m_pxOwnerController, "PickSpawner() - invalid OwnerController. Seems it has not been instantiated properly.");
    if (m_pxOwnerController == NULL) return false;


    float fTotalScores = 0.0f;
    const unsigned int uNumSpawnPoints = m_pxOwnerController->GetNumSpawnPoints();
    for (unsigned int u = 0u; u < uNumSpawnPoints; u++)
    {
        fTotalScores += m_pxOwnerController->GetSpawnPointScore(u);
    }

    ASURA_ASSERT((fTotalScores > 0.0f), "PickSpawner() - No Spawn Points to choose from. We should not have got this far is thats the case.");
    if (fTotalScores == 0.0f) return false;


    const float fRandomValue = Asura_Random::GetFloat(0.0f, fTotalScores);
    fTotalScores = 0.0f;
    for (unsigned int u = 0u; u < uNumSpawnPoints; u++)
    {
        fTotalScores += m_pxOwnerController->GetSpawnPointScore(u);
        if (fTotalScores >= fRandomValue)
        {
            uSpawnPointIndex = u;
            return true;
        }
    }
    return false;
}






// match: 0x00DF99C0
Asura_SpawnPointSchemeCDRandomFunctor::Asura_SpawnPointSchemeCDRandomFunctor(Asura_ServerNode_SpawnController *pxOwnerController)
    : PARENT(pxOwnerController), m_pxPrimeSearch(NULL)

{
    m_iSchemeID = Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_CD_RANDOM;
    if (pxOwnerController != NULL && pxOwnerController->GetNumSpawnPoints() > 0) {

        m_pxPrimeSearch = new Asura_PrimeSearch(pxOwnerController->GetNumSpawnPoints());
    }
}
// match: 0x00DF9C50
Asura_SpawnPointSchemeCDRandomFunctor::~Asura_SpawnPointSchemeCDRandomFunctor()
{
    delete m_pxPrimeSearch;
}
// match: 0x00DF9CD0
bool Asura_SpawnPointSchemeCDRandomFunctor::PickSpawner(unsigned int &uSpawnPointIndex)
{
    ASURA_ASSERT(m_pxOwnerController, "PickSpawner() - invalid OwnerController. Seems it has not been instantiated properly.");
    if (m_pxOwnerController == NULL) return false;
    ASURA_ASSERTF(m_pxPrimeSearch, "PickSpawner() - invalid m_pxPrimeSearch pointer. Has this controller (GUID:%u) got any SpawnPoint links.", m_pxOwnerController->GetGuid());
    if (m_pxPrimeSearch == NULL) return false;

    unsigned int uSpawnPointChecks = m_pxOwnerController->GetNumSpawnPoints();
    while (uSpawnPointChecks > 0u)
    {
        if (m_pxPrimeSearch->Done())
        {
            m_pxPrimeSearch->Regenerate();
        }

        int iNext = m_pxPrimeSearch->GetNext();
        if (m_pxOwnerController->GetSpawnPointScore(iNext) > 0.0f)
        {
            uSpawnPointIndex = iNext;
            return true;
        }

        uSpawnPointChecks--;
    }
    return false;
}






// match: 0x00DF9EB0
bool Asura_SpawnPointSchemeSequentialFunctor::PickSpawner(unsigned int &uSpawnPointIndex)
{
    ASURA_ASSERT(m_pxOwnerController, "PickSpawner() - invalid OwnerController. Seems it has not been instantiated properly.");
    if (m_pxOwnerController == NULL) {
        return false;
    }
    unsigned int uSpawnPointChecks = m_pxOwnerController->GetNumSpawnPoints();
    while (uSpawnPointChecks > 0u) {
        if (m_uSequentialIndexToUse >= m_pxOwnerController->GetNumSpawnPoints()) {
            m_uSequentialIndexToUse = 0u;
        }
        if (m_pxOwnerController->GetSpawnPointScore(m_uSequentialIndexToUse) > 0.0f) {
            uSpawnPointIndex = m_uSequentialIndexToUse;
            m_uSequentialIndexToUse++;
            return true;
        }
        uSpawnPointChecks--;
        m_uSequentialIndexToUse++;
    }
    return false;
}

















// match: 0x00DFA020
Asura_SpawnEntityCreationData::Asura_SpawnEntityCreationData()
    : m_pxController(NULL), m_uBPTypeHashID(0u), m_uBPHashID(0u), m_pxBlueprint(NULL), m_uBTHashID(0u), m_pxSpawnPoint(NULL)
{
}

// data: 0x0194E7F8
const int Asura_ServerNode_SpawnController::iDEFAULT_MAX_TO_SPAWN = 6;
// data: 0x0194E7FC
const int Asura_ServerNode_SpawnController::iDEFAULT_MAX_IN_PLAY = 3;




// match: 0x00DFA160
Asura_ServerNode_SpawnController::Asura_ServerNode_SpawnController(unsigned short usClassification, const unsigned int uGuid)
    : Asura_ServerEntity_Node(usClassification, uGuid)
    , m_pxSpawnPointSchemeFunctor(NULL)
    , m_pxSpawnTypeSchemeFunctor(NULL)
    , m_iMaxInPlay(iDEFAULT_MAX_IN_PLAY)
    , m_iMaxToSpawn(iDEFAULT_MAX_TO_SPAWN)
    , m_iNumSpawnInWave(1)
    , m_uNumSpawnTypes(0u)
    , m_uNumSpawnPoints(0u)
    , m_fSpawnPeriodMin(1.0f)
    , m_fSpawnPeriodMax(1.0f)
    , m_ppxSpawnTypes(NULL)
    , m_pxSpawnPoints(NULL)
    , m_uSpawnControllerFlags(0u)
    , m_fMinDistanceFromPlayer(1.0f)
    , m_fMaxDistanceFromPlayer(100.0f)
    , m_fSpawnTimer(0.0f)
    , m_xCachedSpawnRequests()
    , m_iInPlayArraySize(0)
    , m_iInPlayCount(0)
    , m_iTotalSpawnedCount(0)
    , m_iTotalSpawnedDeadCount(0)
    , m_pxInPlayGuids(NULL)
{
    SetNeverUpdates(false);


    m_pxSpawnPointSchemeFunctor = new Asura_SpawnPointSchemeRandomFunctor(this);
    m_pxSpawnTypeSchemeFunctor = new Asura_SpawnTypeSchemeRandomFunctor;

    s_xList.AddToList(this, true);
}
// match: 0x00DFA8C0
Asura_ServerNode_SpawnController::~Asura_ServerNode_SpawnController()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00DFA940
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ServerNode_SpawnController::PreDestructionShutdown() {
    for (SpawnRequestCollection::Iterator xIter = m_xCachedSpawnRequests.GetBegin(); xIter.IsIterating(); xIter.Next()) {
        DestroyEntityCreationData(xIter.GetData());
    }
    m_xCachedSpawnRequests.Clear();
    for (unsigned int u = 0u; u < m_uNumSpawnTypes; u++) {
        delete m_ppxSpawnTypes[u];
    }
    delete[] m_ppxSpawnTypes;
    delete[] m_pxSpawnPoints;
    delete m_pxSpawnPointSchemeFunctor;
    delete m_pxSpawnTypeSchemeFunctor;
    delete[] m_pxInPlayGuids;
    m_ppxSpawnTypes = NULL;
    m_pxSpawnPoints = NULL;
    m_pxSpawnPointSchemeFunctor = NULL;
    m_pxSpawnTypeSchemeFunctor = NULL;
    m_pxInPlayGuids = NULL;
    Asura_Entity::PreDestructionShutdown();
}





// match: 0x00DFAC50
void Asura_ServerNode_SpawnController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);


    xStream << m_iMaxInPlay;
    xStream << m_iMaxToSpawn;
    xStream << m_iNumSpawnInWave;
    xStream << m_fSpawnPeriodMin;
    xStream << m_fSpawnPeriodMax;


    xStream << m_uNumSpawnTypes;
    for (unsigned int u = 0u; u < m_uNumSpawnTypes; u++)
    {
        m_ppxSpawnTypes[u]->WriteToChunkStream(xStream);
    }
    ASURA_ASSERT(m_pxSpawnTypeSchemeFunctor, "WriteToChunkStream() - NULL m_pxSpawnTypeSchemeFunctor pointer.");
    int iSchemeID = m_pxSpawnTypeSchemeFunctor ? m_pxSpawnTypeSchemeFunctor->GetSchemeID() : ASURA_SPAWN_SCHEME_RANDOM;
    xStream << iSchemeID;


    xStream << m_uNumSpawnPoints;
    for (unsigned int u = 0u; u < m_uNumSpawnPoints; u++)
    {
        xStream << m_pxSpawnPoints[u].m_uSpawnerGuid;
        xStream << m_pxSpawnPoints[u].m_fWeight;
        xStream << m_pxSpawnPoints[u].m_fScore;
    }
    ASURA_ASSERT(m_pxSpawnPointSchemeFunctor, "WriteToChunkStream() - NULL m_pxSpawnPointSchemeFunctor pointer.");
    iSchemeID = m_pxSpawnPointSchemeFunctor ? m_pxSpawnPointSchemeFunctor->GetSchemeID() : ASURA_SPAWN_SCHEME_RANDOM;
    xStream << iSchemeID;

    xStream << m_fMaxDistanceFromPlayer;
    xStream << m_fMinDistanceFromPlayer;
    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xFlagsBitfield(m_uSpawnControllerFlags);
    xFlagsBitfield.Add(m_bDistanceFromPlayerRestriction, 1u);
    xFlagsBitfield.Add(m_bInsidePlayerFOV, 1u);
    xFlagsBitfield.Add(m_bOutsidePlayerFOV, 1u);
    xFlagsBitfield.Add(m_bSentOnAllDeadMessages, 1u);
    xFlagsBitfield.Add(m_bSentOnAllSpawnedMessages, 1u);
    xFlagsBitfield.Add(m_bInManualMode, 1u);
    xStream << xFlagsBitfield;

    xStream << m_fSpawnTimer;


    xStream << m_iInPlayCount;
    xStream << m_iTotalSpawnedCount;


    xStream << m_iTotalSpawnedDeadCount;


    for (int i = 0; i < m_iInPlayCount; i++)
    {
        xStream << m_pxInPlayGuids[i];
    }
}
// match: 0x00DFB1E0
void Asura_ServerNode_SpawnController::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion <= uCURRENT_CHUNK_VERSION)
    {
        if (uVersion <= 2u)
        {

            xStream >> m_iMaxInPlay;
            xStream >> m_iMaxToSpawn;
            xStream >> m_iNumSpawnInWave;
            xStream >> m_fSpawnPeriodMin;
            xStream >> m_fSpawnPeriodMax;


            m_fSpawnPeriodMin = Asura_Maths::ClampToRange(m_fSpawnPeriodMin, 0.0f, m_fSpawnPeriodMax);
            m_fSpawnPeriodMax = Asura_Maths::ClampToRange(m_fSpawnPeriodMax, m_fSpawnPeriodMin, LargeFloat);


            xStream >> m_uNumSpawnTypes;
            if (m_uNumSpawnTypes > 0u)
            {
                m_ppxSpawnTypes = CreateSpawnTypeCollective(m_uNumSpawnTypes);
                for (unsigned int u = 0u; u < m_uNumSpawnTypes; u++)
                {
                    m_ppxSpawnTypes[u] = CreateSpawnTypeEntry();
                    xStream >> m_ppxSpawnTypes[u]->m_uBPHashID;
                    xStream >> m_ppxSpawnTypes[u]->m_uBPTypeHashID;
                    xStream >> m_ppxSpawnTypes[u]->m_fWeight;
                }
            }
            int iTypeScheme = ASURA_SPAWN_SCHEME_RANDOM;
            xStream >> iTypeScheme;
            CreateSpawnTypeSchemeFunctor(iTypeScheme);


            xStream >> m_uNumSpawnPoints;
            if (m_uNumSpawnPoints > 0u)
            {
                m_pxSpawnPoints = new SpawnPointWeightAndScore[m_uNumSpawnPoints];
                for (unsigned int u = 0u; u < m_uNumSpawnPoints; u++)
                {
                    xStream >> m_pxSpawnPoints[u].m_uSpawnerGuid;
                    xStream >> m_pxSpawnPoints[u].m_fWeight;
                    xStream >> m_pxSpawnPoints[u].m_fScore;
                }
            }
            int iPointScheme = ASURA_SPAWN_SCHEME_RANDOM;
            xStream >> iPointScheme;
            CreateSpawnPointSchemeFunctor(iPointScheme);

            xStream >> m_fMaxDistanceFromPlayer;
            xStream >> m_fMinDistanceFromPlayer;
            Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfieldWrapper(m_uSpawnControllerFlags);
            xStream >> xBitfieldWrapper;

            xStream >> m_fSpawnTimer;


            if (uVersion >= 1u)
            {
                xStream >> m_iInPlayCount;
                xStream >> m_iTotalSpawnedCount;
            }


            if (uVersion >= 2u)
            {


                int iDummy;
                xStream >> iDummy;

                ReallocateSpawneeArray(m_iInPlayCount);
                for (int i = 0; i < m_iInPlayCount; i++)
                {
                    xStream >> m_pxInPlayGuids[i];
                }
            }
        } else


            if (uVersion >= 3u)
            {

                xStream >> m_iMaxInPlay;
                xStream >> m_iMaxToSpawn;
                xStream >> m_iNumSpawnInWave;
                xStream >> m_fSpawnPeriodMin;
                xStream >> m_fSpawnPeriodMax;


                m_fSpawnPeriodMin = Asura_Maths::ClampToRange(m_fSpawnPeriodMin, 0.0f, m_fSpawnPeriodMax);
                m_fSpawnPeriodMax = Asura_Maths::ClampToRange(m_fSpawnPeriodMax, m_fSpawnPeriodMin, LargeFloat);


                xStream >> m_uNumSpawnTypes;
                if (m_uNumSpawnTypes > 0u)
                {
                    m_ppxSpawnTypes = CreateSpawnTypeCollective(m_uNumSpawnTypes);
                    for (unsigned int u = 0u; u < m_uNumSpawnTypes; u++)
                    {
                        m_ppxSpawnTypes[u] = CreateSpawnTypeEntry();
                        m_ppxSpawnTypes[u]->ReadFromChunkStream(xStream);
                    }
                }
                int iTypeScheme = ASURA_SPAWN_SCHEME_RANDOM;
                xStream >> iTypeScheme;
                CreateSpawnTypeSchemeFunctor(iTypeScheme);


                xStream >> m_uNumSpawnPoints;
                if (m_uNumSpawnPoints > 0u)
                {
                    m_pxSpawnPoints = new SpawnPointWeightAndScore[m_uNumSpawnPoints];
                    for (unsigned int u = 0u; u < m_uNumSpawnPoints; u++)
                    {
                        xStream >> m_pxSpawnPoints[u].m_uSpawnerGuid;
                        xStream >> m_pxSpawnPoints[u].m_fWeight;
                        xStream >> m_pxSpawnPoints[u].m_fScore;
                    }
                }
                int iPointScheme = ASURA_SPAWN_SCHEME_RANDOM;
                xStream >> iPointScheme;
                CreateSpawnPointSchemeFunctor(iPointScheme);

                xStream >> m_fMaxDistanceFromPlayer;
                xStream >> m_fMinDistanceFromPlayer;
                Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfieldWrapper(m_uSpawnControllerFlags);
                xStream >> xBitfieldWrapper;

                xStream >> m_fSpawnTimer;


                if (uVersion >= 1u)
                {
                    xStream >> m_iInPlayCount;
                    xStream >> m_iTotalSpawnedCount;
                }


                if (uVersion >= 6u)
                {
                    xStream >> m_iTotalSpawnedDeadCount;
                }


                if (uVersion >= 2u)
                {


                    if (uVersion <= 3u)
                    {
                        int iDummy;
                        xStream >> iDummy;
                    }

                    ReallocateSpawneeArray(m_iInPlayCount);

                    for (int i = 0; i < m_iInPlayCount; i++)
                    {
                        xStream >> m_pxInPlayGuids[i];
                    }
                }
            }


        if (uVersion <= 4u)
        {
            m_fSpawnTimer = 0.0f;
        }
    }
    else
    {
        ASURA_ASSERTF(false, "Asura_ServerNode_SpawnController::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

    if (m_bInManualMode)
    {
        SetNeverUpdates(true);
    }
}
// match: 0x00DFBD90
Asura_Entity *Asura_ServerNode_SpawnController::Create(const unsigned int uGuid)
{
    return new Asura_ServerNode_SpawnController(AsuraEntityClass_SpawnController, uGuid);
}
// match: 0x00DFBE40
bool Asura_ServerNode_SpawnController::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID())
    {
    case ASURA_MSG_SPAWNER_DESTROY_SPAWNED:
        {
            for (int i = 0; i < m_iInPlayCount; i++)
            {
                Asura_Message *pxDestructMessage = Asura_Network::CreateMessage(ASURA_MSG_DESTRUCT, 0u, 0, NULL);
                if (pxDestructMessage != NULL)
                {
                    pxDestructMessage->SetToGuid(m_pxInPlayGuids[i]);
                    pxDestructMessage->SetFromGuid(GetGuid());
                    Asura_Network::Send(pxDestructMessage, true, true);
                }
            }

            return true;
        }

    case ASURA_MSG_SPAWN:
        {
            const Asura_Message_Spawn *pxSpawnMessage = static_cast<const Asura_Message_Spawn *>(pxMessage->GetData());
            if (pxSpawnMessage == NULL)
            {
                return true;
            }

            if (!IsEntityActive() && !pxSpawnMessage->AllowSpawnWhenInactive())
            {
                ASURA_ASSERTF(false, "ASURA_MSG_SPAWN - spawn controller %d is currently inactive", GetGuid());
                return true;
            }

            Asura_SpawnEntityCreationData *pxECD = CreateEntityCreationData();
            if (pxECD == NULL)
            {
                ASURA_ASSERT(false, "ASURA_MSG_SPAWN - could not create EntityCreationData");
                return true;
            }

            if (!FillEntityCreationDataFromMsg(*pxECD, *pxMessage))
            {
                DestroyEntityCreationData(pxECD);
                return true;
            }

            if (HasReachedSpawnQuota(pxSpawnMessage->AllowMaxInPlayOverload()))
            {

                m_xCachedSpawnRequests.Reserve(m_xCachedSpawnRequests.GetSize() + 1);
                m_xCachedSpawnRequests.PushBack(pxECD);
            }
            else
            {
                Spawn(*pxECD);
                DestroyEntityCreationData(pxECD);
            }

            return true;
        }

    case ASURA_MSG_SPAWNER_SET_MAX_TO_SPAWN:
        {
            const Asura_Message_SetMaxToSpawn *pxData = static_cast<const Asura_Message_SetMaxToSpawn *>(pxMessage->GetData());
            if (!pxData->GetMode())
            {
                SetMaxToSpawn(pxData->GetMaxSpawnCount());
            }
            else
            {




                const int iNewMaxToSpawn = Asura_Maths::ClampToRange(GetMaxToSpawn() + pxData->GetMaxSpawnCount(), Asura_Message_SetMaxToSpawn::iMAX_TO_SPAWN_MIN, Asura_Message_SetMaxToSpawn::iMAX_TO_SPAWN_MAX);
                SetMaxToSpawn(iNewMaxToSpawn);
            }

            if (!m_bSentOnAllDeadMessages)
            {


                const int iMaxToSpawn = GetMaxToSpawn() == -1 ? 0x7FFFFFFF : GetMaxToSpawn();
                const int iTotalLeftToSpawn = iMaxToSpawn - m_iTotalSpawnedCount;
                if (iTotalLeftToSpawn <= 0 && m_iInPlayCount == 0)
                {
                    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLDEAD);
                    m_bSentOnAllDeadMessages = true;
                }
            }

            if (!m_bSentOnAllSpawnedMessages)
            {


                if (m_iTotalSpawnedCount >= GetMaxToSpawn())
                {
                    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLSPAWNED);
                    m_bSentOnAllSpawnedMessages = true;
                }
            }

            return true;
        }

    case ASURA_MSG_SPAWNER_SET_MAX_IN_PLAY:
        {
            if (m_bInManualMode)
            {
                ASURA_ASSERT(false, "HandleMessage - cannot handle a 'set max in play' message when in manual mode");
            }
            else
            {
                const Asura_Message_SetMaxInPlay *pxData = static_cast<const Asura_Message_SetMaxInPlay *>(pxMessage->GetData());
                if (!pxData->GetMode())
                {
                    SetMaxInPlay(pxData->GetMaxInPlay());
                }
                else
                {




                    const int iNewMaxInPlay = Asura_Maths::ClampToRange(GetMaxInPlay() + pxData->GetMaxInPlay(), Asura_Message_SetMaxInPlay::iMAX_IN_PLAY_MIN, Asura_Message_SetMaxInPlay::iMAX_IN_PLAY_MAX);
                    SetMaxInPlay(iNewMaxInPlay);
                }
            }

            return true;
        }

    case ASURA_MSG_SPAWNER_RESET_SPAWN_COUNTER:
        {
            m_iTotalSpawnedCount = 0;
            m_iTotalSpawnedDeadCount = 0;

            m_bSentOnAllDeadMessages = false;
            m_bSentOnAllSpawnedMessages = false;

            return true;
        }

    default:
        {
            return PARENT::HandleMessage(pxMessage);
        }
    }
}


// match: 0x00DFC600
bool Asura_ServerNode_SpawnController::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {
    case 0x00D43258:
        xValue = GetMaxInPlay();
        return true;
    case 0xC57159AD:
        xValue = GetMaxToSpawn();
        return true;
    case 0x4C84F67A:
        xValue = m_iInPlayCount;
        return true;
    case 0x6AE47A44:
        xValue = m_iTotalSpawnedCount;
        return true;
    }
    return PARENT::GetProperty(uProperty, xValue, xAdditionalData);
}


















// match: 0x00DFC780
bool Asura_ServerNode_SpawnController::SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData)
{
    switch (uProperty)
    {
    case 0x00D43258:
        {
            int iValue = 0;
            if (xValue.CopyTo(iValue))
            {
                SetMaxInPlay(iValue);
            }

            return true;
        }

    case 0xC57159AD:
        {
            int iValue = 0;
            if (xValue.CopyTo(iValue))
            {
                SetMaxToSpawn(iValue);

                if (!m_bSentOnAllDeadMessages)
                {


                    const int iMaxToSpawn = GetMaxToSpawn() == -1 ? 0x7FFFFFFF : GetMaxToSpawn();
                    const int iTotalLeftToSpawn = iMaxToSpawn - m_iTotalSpawnedCount;
                    if (iTotalLeftToSpawn <= 0 && m_iInPlayCount == 0)
                    {
                        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLDEAD);
                        m_bSentOnAllDeadMessages = true;
                    }
                }

                if (!m_bSentOnAllSpawnedMessages)
                {


                    if (m_iTotalSpawnedCount >= GetMaxToSpawn())
                    {
                        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLSPAWNED);
                        m_bSentOnAllSpawnedMessages = true;
                    }
                }
            }

            return true;
        }

    default:
        {
            return Asura_Entity::SetProperty(uProperty, xValue, xAdditionalData);
        }
    }
}
// match: 0x00DFCA30
bool Asura_ServerNode_SpawnController::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return usClassification == AsuraEntityClass_SpawnController ? true : PARENT::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x00DFCAB0
void Asura_ServerNode_SpawnController::Update()
{
    Asura_Entity::Update();
    m_fSpawnTimer -= Asura_Timers::GetGameTimeSlice();
    if (!IsReadyToSpawn()) {
        return;
    }
    for (int i = 0; i < GetNumToSpawnInWave(); i++) {
        if (HasReachedSpawnQuota(false)) {
            return;
        }
        Asura_SpawnEntityCreationData *pxECD;
        if (m_xCachedSpawnRequests.GetSize() > 0) {
            pxECD = *m_xCachedSpawnRequests.GetFront();
            m_xCachedSpawnRequests.PopFront();
        } else {
            pxECD = CreateEntityCreationData();
            if (pxECD == NULL) {
                continue;
            }
            if (!FillEntityCreationData(*pxECD)) {
                DestroyEntityCreationData(pxECD);
                continue;
            }
        }
        Spawn(*pxECD);
        DestroyEntityCreationData(pxECD);
    }
}















// match: 0x00DFCCC0
bool Asura_ServerNode_SpawnController::HaveValidFunctors() const
{
    if (m_pxSpawnPointSchemeFunctor == NULL || m_pxSpawnTypeSchemeFunctor == NULL)
    {
        ASURA_ASSERT(false, "HaveValidFunctors() - NULL functor/s. Won't update.");
        return false;
    }
    return true;
}
// match: 0x00DFCD90
bool Asura_ServerNode_SpawnController::IsReadyToSpawn() const
{
    const int iNumAvailableEntriesToSpawn = GetMaxInPlay() - m_iInPlayCount;

    if (!IsEntityActive() || m_uNumSpawnPoints == 0u || m_uNumSpawnTypes == 0u || m_fSpawnTimer > 0.0f || !HaveValidFunctors() || GetNumToSpawnInWave() > iNumAvailableEntriesToSpawn)
    {
        return false;
    }

    return true;
}
// match: 0x00DFCEA0
bool Asura_ServerNode_SpawnController::HasReachedSpawnQuota(const bool bAllowMaxInPlayOverload) const
{
    const bool bTooManyInPlay = !bAllowMaxInPlayOverload && m_iInPlayCount >= GetMaxInPlay();
    const bool bTooManySpawned = GetMaxToSpawn() != -1 && m_iTotalSpawnedCount >= GetMaxToSpawn();
    return bTooManyInPlay || bTooManySpawned;
}

// match: 0x00DFCFF0
bool Asura_ServerNode_SpawnController::ChooseBlueprintType(Asura_Blueprint *&pxBlueprintToSpawn, unsigned int &uBPTypeHashID, unsigned int &uChosenSpawnTypeIndex) const
{
    uChosenSpawnTypeIndex = 0u;
    if (!m_pxSpawnTypeSchemeFunctor->PickBlueprintType(m_uNumSpawnTypes, m_ppxSpawnTypes, uChosenSpawnTypeIndex)) {
        return false;
    }
    pxBlueprintToSpawn = Asura_Blueprint_System::GetBlueprintByHashID(m_ppxSpawnTypes[uChosenSpawnTypeIndex]->m_uBPTypeHashID, m_ppxSpawnTypes[uChosenSpawnTypeIndex]->m_uBPHashID);
    uBPTypeHashID = m_ppxSpawnTypes[uChosenSpawnTypeIndex]->m_uBPTypeHashID;
    return pxBlueprintToSpawn != NULL;
}

// match: 0x00DFD100
bool Asura_ServerNode_SpawnController::ChooseSpawner(unsigned int &uChosenSpawnPoint)
{
    return m_pxSpawnPointSchemeFunctor->PickSpawner(uChosenSpawnPoint);
}
// match: 0x00DFD170
bool Asura_ServerNode_SpawnController::PickFunctorAndScoreSpawnPoints(const Asura_Blueprint *pxBlueprintToSpawn)
{
    Asura_SpawnPointSchemeScoreFunctor pxSpawnPointSchemeScoreFunctor(this);
    return ScoreSpawnPoints(&pxSpawnPointSchemeScoreFunctor, pxBlueprintToSpawn, false);
}


// match: 0x00DFD420
bool Asura_ServerNode_SpawnController::ScoreSpawnPoints(const Asura_SpawnPointSchemeScoreFunctor *pxScoreFunctor, const Asura_Blueprint *pxBlueprintToSpawn, const bool bIgnoreOptionalRequirements)
{
    bool bFoundAnyValidSpawnPoints = false;
    for (unsigned int u = 0u; u < m_uNumSpawnPoints; u++) {
        m_pxSpawnPoints[u].m_fScore = 0.0f;
        Asura_ServerNode_SpawnPoint *pxSpawnPoint = Asura_ServerNode_SpawnPoint::FindEntity(m_pxSpawnPoints[u].m_uSpawnerGuid);
        if (pxSpawnPoint != NULL && pxSpawnPoint->IsEntityActive()) {
            if (!pxSpawnPoint->CanSpawnBPHash(pxBlueprintToSpawn)) {
                continue;
            }
            if (pxScoreFunctor->CheckCanSpawn(pxSpawnPoint, bIgnoreOptionalRequirements)) {
                m_pxSpawnPoints[u].m_fScore = m_pxSpawnPoints[u].m_fWeight;
                bFoundAnyValidSpawnPoints = true;
            }
        }
    }
    return bFoundAnyValidSpawnPoints;
}





// match: 0x00DFD5F0
bool Asura_ServerNode_SpawnController::FillEntityCreationData(Asura_SpawnEntityCreationData &xData)
{
    xData.m_pxController = this;
    unsigned int uChosenSpawnTypeIndex = 0u;
    if (!ChooseBlueprintType(xData.m_pxBlueprint, xData.m_uBPTypeHashID, uChosenSpawnTypeIndex)) {
        return false;
    }
    xData.m_uBPHashID = xData.m_pxBlueprint->GetHashID();
    xData.m_uBTHashID = GetSpawnType(uChosenSpawnTypeIndex)->m_uBTHashID;
    unsigned int uChosenSpawnPointIndex = 0u;
    if (PickFunctorAndScoreSpawnPoints(xData.m_pxBlueprint) && ChooseSpawner(uChosenSpawnPointIndex)) {
        xData.m_pxSpawnPoint = Asura_ServerNode_SpawnPoint::FindEntity(GetSpawnPointData(uChosenSpawnPointIndex)->m_uSpawnerGuid);
    }
    if (xData.m_pxSpawnPoint == NULL) {
        return false;
    }
    return true;
}







// match: 0x00DFD850
bool Asura_ServerNode_SpawnController::FillEntityCreationDataFromMsg(Asura_SpawnEntityCreationData &xData, const Asura_Message &xMessage)
{
    const Asura_Message_Spawn *pxSpawnMsg = static_cast<const Asura_Message_Spawn *>(xMessage.GetData());

    xData.m_pxController = this;
    xData.m_uBPTypeHashID = pxSpawnMsg->GetBlueprintTypeHashID();
    xData.m_uBPHashID = pxSpawnMsg->GetBlueprintHashID();
    xData.m_pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xData.m_uBPTypeHashID, xData.m_uBPHashID);

    if (xData.m_pxBlueprint == NULL)
    {
        unsigned int uChosenSpawnTypeIndex = 0u;
        if (!ChooseBlueprintType(xData.m_pxBlueprint, xData.m_uBPTypeHashID, uChosenSpawnTypeIndex))
        {


            ASURA_ASSERTF(false, "FillEntityCreationDataFromMsg - message didn't supply a blueprint and we failed to pick one (controller %u)", GetGuid());
            return false;
        }
        xData.m_uBPHashID = xData.m_pxBlueprint->GetHashID();
    }

    xData.m_uBTHashID = pxSpawnMsg->GetBTHash();


    xData.m_pxSpawnPoint = Asura_ServerNode_SpawnPoint::FindEntity(pxSpawnMsg->GetSpawnPointGuid());
    if (xData.m_pxSpawnPoint != NULL)
    {

        if (!xData.m_pxSpawnPoint->IsAvailable())
        {
            return false;
        }
    }
    else
    {


        unsigned int uChosenSpawnPointIndex = 0u;
        if (PickFunctorAndScoreSpawnPoints(xData.m_pxBlueprint) && ChooseSpawner(uChosenSpawnPointIndex))
        {
            xData.m_pxSpawnPoint = Asura_ServerNode_SpawnPoint::FindEntity(GetSpawnPointData(uChosenSpawnPointIndex)->m_uSpawnerGuid);
        }
        if (xData.m_pxSpawnPoint == NULL)
        {


            ASURA_ASSERTF(false, "FillEntityCreationDataFromMsg - message didn't supply a spawn point and we failed to pick one (controller %u)", GetGuid());
            return false;
        }
    }

    return true;
}
// match: 0x00DFDC20
void Asura_ServerNode_SpawnController::Spawn(const Asura_SpawnEntityCreationData &xEntityCreationData)
{
    if (xEntityCreationData.m_pxSpawnPoint != NULL) {
        Asura_ServerEntity_PhysicalObject *pxPhyObj = xEntityCreationData.m_pxSpawnPoint->Spawn(xEntityCreationData);
        if (pxPhyObj != NULL) {
            UpdateDataAfterSpawn(*pxPhyObj);
            xEntityCreationData.m_pxSpawnPoint->PostSpawn(*pxPhyObj, xEntityCreationData);
            SendMessagesForEvent(ASURA_ENTITY_EVENT_ONSPAWNED);
        }
    }
}


// match: 0x00DFDD10
void Asura_ServerNode_SpawnController::UpdateDataAfterSpawn(Asura_ServerEntity_PhysicalObject &xPhyObj)
{
    m_iInPlayCount++;
    m_iTotalSpawnedCount++;
    m_fSpawnTimer = Asura_Random::GetFloat(m_fSpawnPeriodMin, m_fSpawnPeriodMax);
    ReallocateSpawneeArray(m_iInPlayCount);
    m_pxInPlayGuids[m_iInPlayCount - 1] = xPhyObj.GetGuid();
    if (m_iTotalSpawnedCount <= 100) {
        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONNUMSPAWNED_1 + m_iTotalSpawnedCount - 1);
    }
    if (!m_bSentOnAllSpawnedMessages) {
        if (m_iTotalSpawnedCount == GetMaxToSpawn()) {
            SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLSPAWNED);
            m_bSentOnAllSpawnedMessages = true;
        }
    }
}




// match: 0x00DFDEA0
bool Asura_ServerNode_SpawnController::DoSpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages)
{


    for (Asura_Hashed_List_It<Asura_ServerNode_SpawnController> pxSpawnControllerList(GetList(), true); !pxSpawnControllerList.Done(); pxSpawnControllerList.Next())
    {
        Asura_ServerNode_SpawnController *pxSpawnController = pxSpawnControllerList.GetCurrent();
        if (pxSpawnController != NULL)
        {
            if (pxSpawnController->SpawnedEntityOutOfPlay(uGuid, bSendOnDeathMessages))
            {
                return true;
            }
        }
    }
    return false;
}
// match: 0x00DFE020
bool Asura_ServerNode_SpawnController::SpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages)
{
    for (int i = 0; i < m_iInPlayCount; i++)
    {
        if (m_pxInPlayGuids[i] == uGuid)
        {





            m_pxInPlayGuids[i] = m_pxInPlayGuids[--m_iInPlayCount];

            HandleEntityGuidOutOfPlay(uGuid, bSendOnDeathMessages);
            return true;
        }
    }
    return false;
}
// match: 0x00DFE110
void Asura_ServerNode_SpawnController::HandleEntityGuidOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages)
{
    if (!IsEntityActive()) {
        return;
    }
    const int iMaxToSpawn = GetMaxToSpawn() == -1 ? 0x7FFFFFFF : GetMaxToSpawn();
    const int iTotalLeftToSpawn = iMaxToSpawn - m_iTotalSpawnedCount;
    if (iTotalLeftToSpawn <= 0 && m_iInPlayCount == 0) {
        ReallocateSpawneeArray(GetMaxInPlay());
        if (bSendOnDeathMessages) {
            SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDEATH);
        }
        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLDEAD);
        m_bSentOnAllDeadMessages = true;
    } else if (bSendOnDeathMessages) {
        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDEATH);
    }
    m_iTotalSpawnedDeadCount++;
    if (bSendOnDeathMessages && m_iTotalSpawnedDeadCount <= 100) {
        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONNUMSPAWNEDDEAD_1 + m_iTotalSpawnedDeadCount - 1);
    }
}










// match: 0x00DFE2D0
void Asura_ServerNode_SpawnController::ForwardMessageToSpawnedEntities(const Asura_Message *pxMessage) const
{
    for (int i = 0; i < m_iInPlayCount; i++) {
        Asura_Network::Forward(pxMessage, m_pxInPlayGuids[i], ASURA_GUID_UNREGISTERED, false, true);
    }
}

// match: 0x00DFE370
Asura_SpawnTypeBlueprintAndWeight *Asura_ServerNode_SpawnController::CreateSpawnTypeEntry()
{
    return new Asura_SpawnTypeBlueprintAndWeight;
}
// match: 0x00DFE420
Asura_SpawnTypeBlueprintAndWeight **Asura_ServerNode_SpawnController::CreateSpawnTypeCollective(const unsigned int uEntries)
{
    return new Asura_SpawnTypeBlueprintAndWeight *[uEntries];
}
// match: 0x00DFE4B0
bool Asura_ServerNode_SpawnController::CreateSpawnPointSchemeFunctor(const int iScheme)
{
    if (m_pxSpawnPointSchemeFunctor != NULL)
    {
        if (m_pxSpawnPointSchemeFunctor->GetSchemeID() == iScheme)
        {
            return true;
        }
        delete m_pxSpawnPointSchemeFunctor;
        m_pxSpawnPointSchemeFunctor = NULL;
    }

    switch (iScheme)
    {
    case ASURA_SPAWN_SCHEME_RANDOM:
        {
            m_pxSpawnPointSchemeFunctor = new Asura_SpawnPointSchemeRandomFunctor(this);
            return true;
        }
    case ASURA_SPAWN_SCHEME_CD_RANDOM:
        {
            m_pxSpawnPointSchemeFunctor = new Asura_SpawnPointSchemeCDRandomFunctor(this);
            return true;
        }
    case ASURA_SPAWN_SCHEME_SEQUENTIAL:
        {
            m_pxSpawnPointSchemeFunctor = new Asura_SpawnPointSchemeSequentialFunctor(this);
            return true;
        }
    default:
        {
            ASURA_ASSERT(false, "Unable to Create SpawnPointScheme Functor");
            return false;
        }
    }
}
// match: 0x00DFE8E0
bool Asura_ServerNode_SpawnController::CreateSpawnTypeSchemeFunctor(const int iSchemeID)
{
    if (m_pxSpawnTypeSchemeFunctor != NULL)
    {
        if (m_pxSpawnTypeSchemeFunctor->GetSchemeID() == iSchemeID)
        {
            return true;
        }
        delete m_pxSpawnTypeSchemeFunctor;
        m_pxSpawnTypeSchemeFunctor = NULL;
    }

    switch (iSchemeID)
    {
    case ASURA_SPAWN_SCHEME_RANDOM:
        {
            m_pxSpawnTypeSchemeFunctor = new Asura_SpawnTypeSchemeRandomFunctor;
            return true;
        }
    case ASURA_SPAWN_SCHEME_CD_RANDOM:
        {
            m_pxSpawnTypeSchemeFunctor = new Asura_SpawnTypeSchemeCDRandomFunctor(m_uNumSpawnTypes);
            return true;
        }
    case ASURA_SPAWN_SCHEME_SEQUENTIAL:
        {
            m_pxSpawnTypeSchemeFunctor = new Asura_SpawnTypeSchemeSequentialFunctor;
            return true;
        }
    default:
        {
            ASURA_ASSERT(false, "Unable to Create SpawnTypeScheme Functor");
            return false;
        }
    }
}
// match: 0x00DFEBB0
int Asura_ServerNode_SpawnController::GetSpawnTypeSpawnSchemeID() const
{
    ASURA_ASSERT(m_pxSpawnTypeSchemeFunctor, "GetSpawnTypeSpawnSchemeID() - We do not have a SpawnType Scheme Functor. This should not happen");
    return m_pxSpawnTypeSchemeFunctor ? m_pxSpawnTypeSchemeFunctor->GetSchemeID() : ASURA_SPAWN_SCHEME_RANDOM;
}
// match: 0x00DFEC90
int Asura_ServerNode_SpawnController::GetSpawnPointSpawnSchemeID() const
{
    ASURA_ASSERT(m_pxSpawnTypeSchemeFunctor, "GetSpawnPointSpawnSchemeID() - We do not have a SpawnPoint Scheme Functor. This should not happen");
    return m_pxSpawnPointSchemeFunctor ? m_pxSpawnPointSchemeFunctor->GetSchemeID() : ASURA_SPAWN_SCHEME_RANDOM;
}
// match: 0x00DFED70
unsigned int Asura_ServerNode_SpawnController::GetInPlayGuid(const int iIndex) const
{
    ASURA_ASSERTF((iIndex >= 0 && iIndex < m_iInPlayCount), "GetInPlayGuid() - iIndex (%d) out of range", iIndex);
    if (iIndex < 0 || iIndex >= m_iInPlayCount) {
        return ASURA_GUID_UNREGISTERED;
    }
    return m_pxInPlayGuids[iIndex];
}


// match: 0x00DFEE80
void Asura_ServerNode_SpawnController::ReallocateSpawneeArray(const int iSize)
{
    if (iSize == 0)
    {
        m_iInPlayArraySize = 0;
        delete[] m_pxInPlayGuids;
        m_pxInPlayGuids = NULL;
        m_iInPlayCount = 0;
    }
    else
    {

        enum { ARRAY_ROUNDUP_SIZE = 4 };

        const int iRoundedUpSize = ((iSize / ARRAY_ROUNDUP_SIZE) + 1) * ARRAY_ROUNDUP_SIZE;
        if (iRoundedUpSize == m_iInPlayArraySize)
        {
            return;
        }

        unsigned int *pxNewArray = new unsigned int[iRoundedUpSize];

        if (m_pxInPlayGuids != NULL)
        {
            for (int i = 0; i < m_iInPlayCount && i < iRoundedUpSize; i++)
            {
                pxNewArray[i] = m_pxInPlayGuids[i];
            }
        }

        m_iInPlayArraySize = iRoundedUpSize;
        delete[] m_pxInPlayGuids;
        m_pxInPlayGuids = pxNewArray;
        m_iInPlayCount = Asura_Maths::Min(m_iInPlayCount, m_iInPlayArraySize);
    }
}

// match: 0x00DFF080
void Asura_ServerNode_SpawnController::DoRenderDebugInfo()
{
    for (Asura_Hashed_List_It<Asura_ServerNode_SpawnController> pxSpawnControllerList(GetList(), true); !pxSpawnControllerList.Done(); pxSpawnControllerList.Next()) {
        Asura_ServerNode_SpawnController *pxSpawnController = pxSpawnControllerList.GetCurrent();
        if (pxSpawnController != NULL && pxSpawnController->IsEntityActive()) {
            pxSpawnController->RenderDebugInfo();
        }
    }
}


// match: 0x00DFF190
void Asura_ServerNode_SpawnController::RenderDebugInfo()
{
    PARENT::RenderDebugInfo();
    Asura_RandomGenerator xRandom(GetGuid());
    unsigned char ucAlpha = 255;
    unsigned char ucFullColourIndex = static_cast<unsigned char>(xRandom.GetInt(1, 3));
    unsigned char ucRed = ucFullColourIndex == 1 ? 255 : static_cast<char>(xRandom.GetInt(0, 255));
    unsigned char ucGreen = ucFullColourIndex == 2 ? 255 : static_cast<char>(xRandom.GetInt(0, 255));
    unsigned char ucBlue = ucFullColourIndex == 3 ? 255 : static_cast<char>(xRandom.GetInt(0, 255));
    unsigned int uColour = (ucAlpha << 24) + (ucRed << 16) + (ucGreen << 8) + ucBlue;
    int iFormat = 12290;
    if (DebugTextPosOnScreen()) {
        Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 0.75f, uColour, iFormat, "GUID: ( %u )", GetGuid());
        GetDebugTextPos().y += Asura_Font_System::GetFontHeight();
        Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 0.75f, uColour, iFormat, "InPlay: ( %d ), MaxInPlay: ( %d )", m_iInPlayCount, GetMaxInPlay());
        GetDebugTextPos().y += Asura_Font_System::GetFontHeight();
        Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 0.75f, uColour, iFormat, "Total Spawned: ( %d ), MaxToSpawn: ( %d )", m_iTotalSpawnedCount, GetMaxToSpawn());
        GetDebugTextPos().y += Asura_Font_System::GetFontHeight();
        Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 0.75f, uColour, iFormat, "( %0.2f ) : Time Between Spawns : ( %0.2f )", m_fSpawnPeriodMin, m_fSpawnPeriodMax);
        GetDebugTextPos().y += Asura_Font_System::GetFontHeight();
    }
    for (unsigned int u = 0u; u < m_uNumSpawnPoints; u++) {
        Asura_ServerNode_SpawnPoint *pxSpawnPoint = Asura_ServerNode_SpawnPoint::FindEntity(m_pxSpawnPoints[u].m_uSpawnerGuid);
        if (pxSpawnPoint != NULL && pxSpawnPoint->IsEntityActive()) {
            Asura_Render::RenderLine(GetPosition(), pxSpawnPoint->GetPosition(), uColour);
            pxSpawnPoint->RenderSpawnPointDebugInfo(uColour);
        }
    }
}

































// match: 0x00DFF710
void Asura_ServerNode_SpawnController::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT::EnumerateProperties(xEnumerator);
    xEnumerator.Enumerate(0x00D43258, GetMaxInPlay(), 3u, 3u, "Max In Play", "The max number of entities spawned from this controller allowed in play at a time.");
    xEnumerator.Enumerate(0xC57159AD, GetMaxToSpawn(), 3u, 3u, "Max To Spawn", "The max number of entities spawned from this controller in total.");
    xEnumerator.Enumerate(0x4C84F67A, m_iInPlayCount, 3u, 1u, "Num In Play", "The number of spawned entities currently in play.");
    xEnumerator.Enumerate(0x6AE47A44, m_iTotalSpawnedCount, 3u, 1u, "Total Num Spawned", "The total number of entities this object has spawned.");
}
