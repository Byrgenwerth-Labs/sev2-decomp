#include "Core/Asura_LOS_Penetration.h"
#include "Animation/Asura_Hierarchy.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Deprecated/Asura_FixedArray.h"
#include "Core/Asura_Core.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Debugging/Asura_Logfile.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_Environment.h"

// data: 0x01933CEC
const float fASURA_ADJUST_DISTANCE = 0.01f;

// data: 0x01A2CC98
bool Asura_LOS_Penetration::s_bShouldBeRunningOnMainThread = true;
// data: 0x01A483E8
int Asura_LOS_Penetration::s_iNumHits = 0;
// data: 0x01A483EC
float Asura_LOS_Penetration::s_fMaxDistance = 0.0f;

// data: 0x01A48408
static Asura_FixedArray<Asura_LOS_OutputData, 12> g_axOutputArray;
// data: 0x01A485E8
static Asura_FixedArray<float, 12> g_afStoppingPower;
// data: 0x01A48618
static Asura_FixedArray<int, 12> g_aiSortIndex;

// data: 0x01A48648
static Asura_LOS_InputData g_xInputData(Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3, 0);

































// match: 0x00CABB30
void ResetOutput(Asura_LOS_OutputData &xOutput, float fMaxDistance)
{
    xOutput.Reset(fMaxDistance);
}




// match: 0x00CABB90
// Asura_LOS_Penetration::GetHit
const Asura_LOS_OutputData *Asura_LOS_Penetration::GetHit(int iHitNumber)
{
    if (iHitNumber >= 0 && iHitNumber < s_iNumHits) {
        const int iIndex = g_aiSortIndex[iHitNumber];
        if (iIndex >= 0 && iIndex < 12) {
            return &g_axOutputArray[iIndex];
        }
    }



    ASURA_ASSERT(0, "Invalid LOS hit index");
    return NULL;
}






// match: 0x00CABC90
// Asura_LOS_Penetration::GetTotalStoppingPower
float Asura_LOS_Penetration::GetTotalStoppingPower(int iHitNumber)
{
    if (iHitNumber < 0) {
        return 0.0f;
    }
    if (iHitNumber >= s_iNumHits) {
        return fASURA_MAX_STOPPING_POWER;
    }
    float fTotal = 0.0f;
    for (int i = 0; i <= iHitNumber; i++) {
        const int iIndex = g_aiSortIndex[i];
        if (iIndex >= 0 && iIndex < 12) {
            fTotal += g_afStoppingPower[iIndex];
        } else {








            ASURA_ASSERT(0, "Invalid LOS sort index");
        }
    }

    if (fTotal > fASURA_MAX_STOPPING_POWER * 0.9999f) {
        fTotal = fASURA_MAX_STOPPING_POWER;
    }
    return fTotal;
}






// match: 0x00CABE20
// Asura_LOS_Penetration::HasHitEntity
bool Asura_LOS_Penetration::HasHitEntity(unsigned int uGuid)
{
    for (int i = 0; i < s_iNumHits; i++) {
        const Asura_LOS_OutputData *const pxHit = GetHit(i);
        if (pxHit != NULL && pxHit->m_uHitEntity == uGuid) {
            return true;
        }
    }
    return false;
}








// pdbx: 0x21605, 16 bytes
class Asura_DynamicBVH_Penetration_Functor {
public:
    // match: 0x00CAC570
    // Asura_DynamicBVH_Penetration_Functor::Asura_DynamicBVH_Penetration_Functor
    Asura_DynamicBVH_Penetration_Functor(int iLOSCounter, float fInitialMaxDistance, const Asura_Penetration &xFunctor)
        : m_xFunctor(xFunctor)
        , m_iLOSCounter(iLOSCounter)
    {
        m_fInitialMaxDistance = fInitialMaxDistance;
        m_bStop = (iLOSCounter == 0);
    }
    // match: 0x00CAE9B0
    // Asura_DynamicBVH_Penetration_Functor::ShouldIgnore
    bool ShouldIgnore(const unsigned int uGuid, Asura_Entity_Renderable &xEntity) const
    {
        return uGuid == xEntity.GetGuid();
    }

    // match: 0x00CAEA20
    // Asura_DynamicBVH_Penetration_Functor::TestRay
    bool TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData)
    {
        const int iNumHits = Asura_LOS_Penetration::GetNumberOfHits();
        const bool bHit = xEntity.LOSTest(&xInputData, &g_axOutputArray[iNumHits]);
        if (bHit) {






            ASURA_ASSERTF(g_axOutputArray[iNumHits].m_fDistanceToIntersection <= xInputData.m_fInitialMaximumRange, "LOSTest for entity class '%s' (%d) is not respecting maximum range. Dist to intersection: %3.3f; Max Range: %3.3f.", Asura_Network::GetEntityClassificationDesc(xEntity.GetClassification()), xEntity.GetClassification(), g_axOutputArray[iNumHits].m_fDistanceToIntersection, xInputData.m_fInitialMaximumRange);
            if (!Asura_LOS_Penetration::RegisterHit(m_xFunctor, xEntity.GetClassification())) {
                m_bStop = true;
            }
            if (m_iLOSCounter > 0) {
                m_iLOSCounter--;
                if (m_iLOSCounter == 0) {
                    m_bStop = true;
                }
            }
        }
        return bHit;
    }






    // match: 0x00CAEC90
    // Asura_DynamicBVH_Penetration_Functor::GetInitialMaxDistance
    float GetInitialMaxDistance() const
    {
        return m_fInitialMaxDistance;
    }
    // match: 0x00CAECD0
    // Asura_DynamicBVH_Penetration_Functor::GetMaxDistance
    float GetMaxDistance()
    {
        return Asura_LOS_Penetration::GetMaxDistance();
    }
    // match: 0x00CAED20
    // Asura_DynamicBVH_Penetration_Functor::ShouldStop
    bool ShouldStop() const
    {
        return m_bStop;
    }
private:
    /* 0x0000 */ const Asura_Penetration &m_xFunctor;
    /* 0x0004 */ int m_iLOSCounter;
    /* 0x0008 */ float m_fInitialMaxDistance;
    /* 0x000C */ bool m_bStop;
};


// match: 0x00CABEC0
// Asura_LOS_Penetration::TestAgainstEverything
void Asura_LOS_Penetration::TestAgainstEverything(const Asura_LOS_InputData *const pxData, const Asura_Penetration &xFunctor)
{
    TestAgainstEnvironment(pxData, xFunctor);
    if (pxData == NULL)
        return;
    if (s_iNumHits >= 12) {





        ASURA_ASSERT(0, "Error ran out of space in the LOS array");
        return;
    }

    ResetOutput(g_axOutputArray[s_iNumHits], GetMaxDistance());

    const unsigned int uIgnore = pxData->m_uEntityToIgnore;
    int iLoSHitCounter = xFunctor.GetMaxEntityLoSHits();
    if (Asura_Network::IsClient()) {
        Asura_DynamicBVH_Penetration_Functor xCallback(iLoSHitCounter, GetMaxDistance(), xFunctor);
        Asura_Entity_Renderable::GetLineOfSightBVH().TestRay_Functor<Asura_DynamicBVH_Penetration_Functor>(*pxData, xCallback);
    } else {
        for (Asura_Hashed_List_It<Asura_ServerEntity_PhysicalObject> xIt(Asura_ServerEntity_PhysicalObject::GetList(), true); !xIt.Done() && iLoSHitCounter != 0; xIt.Next()) {
            const Asura_ServerEntity_PhysicalObject *const pxEntity = xIt.GetCurrent();
            if (!pxEntity->IsEntityActive()) {
                continue;
            }
            if (uIgnore == 0u || uIgnore != pxEntity->GetGuid()) {
                if (pxEntity->LOSTest(pxData, &g_axOutputArray[s_iNumHits])) {
                    if (!RegisterHit(xFunctor, pxEntity->GetClassification())) {
                        break;
                    }
                    if (iLoSHitCounter > 0) {
                        iLoSHitCounter--;
                    }
                }
            }
        }
    }

    float fStoppingPower = 0.0f;
    for (int i = 0; i < s_iNumHits; i++) {
        const int iIndex = g_aiSortIndex[i];
        const float fThisDistance = g_axOutputArray[iIndex].m_fDistanceToIntersection;


















































        ASURA_ASSERT(s_fMaxDistance >= fThisDistance, "Error: bad max distance in LOS");
        if (i > 0) {
            const int iPrev = g_aiSortIndex[i - 1];
            const float fPrevDistance = g_axOutputArray[iPrev].m_fDistanceToIntersection;

            ASURA_ASSERT(fPrevDistance <= fThisDistance, "Error: badly sorted LOS array");
        }
        fStoppingPower += g_afStoppingPower[iIndex];
        if (fStoppingPower >= fASURA_MAX_STOPPING_POWER) {
            s_iNumHits = i + 1;







            ASURA_ASSERT(s_fMaxDistance == fThisDistance, "Error: wrong max distance in LOS");
            s_fMaxDistance = fThisDistance;
            return;
        }
    }
}





// match: 0x00CAC5F0
// Asura_LOS_Penetration::RegisterHit
bool Asura_LOS_Penetration::RegisterHit(const Asura_Penetration &xFunctor, unsigned short usClassification)
{
    if (s_iNumHits >= 12) {


        ASURA_ASSERT(0, "Error: trying to write past end of LOS penetration arrays");
        return false;
    }

    const Asura_LOS_OutputData &xOutput = g_axOutputArray[s_iNumHits];
    const float fThisStoppingPower = xFunctor.GetStoppingPower(xOutput, usClassification);
    g_afStoppingPower[s_iNumHits] = fThisStoppingPower;
    g_aiSortIndex[s_iNumHits] = s_iNumHits;

    const float fThisDistance = xOutput.m_fDistanceToIntersection;
    float fTotalStoppingPower = 0.0f;
    bool bInserted = false;
    for (int i = 0; i <= s_iNumHits; i++) {
        const int iIndex = g_aiSortIndex[i];
        const Asura_LOS_OutputData &xSortedOutput = g_axOutputArray[iIndex];
        float fSortedDistance = xSortedOutput.m_fDistanceToIntersection;
        if (bInserted || fThisDistance >= fSortedDistance) {
            fTotalStoppingPower += g_afStoppingPower[iIndex];
        } else {
            if (s_iNumHits > 0) {
                for (int j = s_iNumHits - 1; j >= i; j--) {
                    g_aiSortIndex[j + 1] = g_aiSortIndex[j];
                }
                g_aiSortIndex[i] = s_iNumHits;
                bInserted = true;
            }
            fTotalStoppingPower += fThisStoppingPower;
            fSortedDistance = fThisDistance;
        }
        if (fTotalStoppingPower >= fASURA_MAX_STOPPING_POWER) {
            s_fMaxDistance = fSortedDistance;
            break;
        }
    }

    s_iNumHits++;
    if (s_iNumHits >= 12) {
        const int iMaxEnvHits = xFunctor.GetMaxEnvironmentLoSHits();
        const int iMaxEntHits = xFunctor.GetMaxEntityLoSHits();
        const bool bCantOverflow = (iMaxEnvHits >= 0 && iMaxEntHits >= 0 && iMaxEnvHits + iMaxEntHits <= 12);




























        ASURA_ASSERT(bCantOverflow, "Warning: ran out of space in the LOS array");
        return false;
    }

    ResetOutput(g_axOutputArray[s_iNumHits], GetMaxDistance());
    return true;
}











// match: 0x00CACA00
// Asura_LOS_Penetration::TestAgainstEnvironment
void Asura_LOS_Penetration::TestAgainstEnvironment(const Asura_LOS_InputData *const pxData, const Asura_Penetration &xFunctor)
{
    if (s_bShouldBeRunningOnMainThread) {








        ASURA_ASSERT(Asura_Core::IsMainThread(), "Asura_LOS_Penetration thinks  its only safe for the main thread at present.");
    } else {


        ASURA_ASSERT(!Asura_Core::IsMainThread(), "Asura_LOS_Penetration thinks its only safe for running on one non main thread at present.");
    }

    s_iNumHits = 0;
    s_fMaxDistance = 0.0f;


    ASURA_ASSERT(pxData, "Null input data pointer");
    if (pxData == NULL) {
        return;
    }

    float fTotalStoppingPower = 0.0f;
    const Asura_LOS_InputData *pxInputData = pxData;
    int iLoSHitCounter = xFunctor.GetMaxEnvironmentLoSHits();

    {
        typedef Asura_Collection_SortedVector<Asura_Physics_Environment_LOSPenetrationData, Asura_Physics_Environment_LOSPenetrationData, Asura_GeneralPurposeFunctors::LessThan<Asura_Physics_Environment_LOSPenetrationData> > LOSPenetrationData;
        LOSPenetrationData xLOSPenetrationData(12u, NULL);
        Asura_Physics_Environment::FindALLPolysInLOSPenetration(pxInputData, xLOSPenetrationData);

        LOSPenetrationData::Iterator xIt = xLOSPenetrationData.GetBegin();
        while (xIt.IsIterating() && fASURA_MAX_STOPPING_POWER > fTotalStoppingPower) {
            const Asura_Physics_Environment_LOSPenetrationData &xLOSPenetration = xIt.GetData();
            const float fDistance = xLOSPenetration.GetDistance();
            const unsigned int uFaceIndex = xLOSPenetration.GetFaceIndex();
            const unsigned int uMaterialHash = Asura_Physics_Environment::GetFaceMaterialResponse(uFaceIndex);

            if (s_iNumHits > 0 && Asura_Maths::ApproximatelyEquals(fDistance, xLOSPenetrationData[s_iNumHits - 1].GetDistance(), fASURA_ADJUST_DISTANCE)) {
                xLOSPenetrationData.Erase(xIt);
            } else {
                const unsigned short usPolyFlags = static_cast<unsigned short>(Asura_Physics_Environment::GetFaceFlags(uFaceIndex));
                const float fStoppingPower = xFunctor.GetStoppingPower(uMaterialHash);
                Asura_LOS_OutputData &xLOSOutput = g_axOutputArray[s_iNumHits];
                xLOSOutput.Reset(fDistance);
                Asura_Physics_Environment::CalculateFaceNormal(uFaceIndex, xLOSOutput.m_xNormal);
                if (usPolyFlags & 1) {
                    const float fDotProduct = xLOSOutput.m_xNormal * pxInputData->m_xDirection;
                    if (fDotProduct > 0.0f) {
                        xLOSOutput.m_xNormal = -xLOSOutput.m_xNormal;
                    }
                }
                xLOSOutput.m_bHitEnvironment = true;
                xLOSOutput.m_uMaterialResponseHashID = uMaterialHash;
                xLOSOutput.m_usPolyFlags = usPolyFlags;

                g_aiSortIndex[s_iNumHits] = s_iNumHits;
                g_afStoppingPower[s_iNumHits] = fStoppingPower;
                fTotalStoppingPower += fStoppingPower;
                s_iNumHits++;
                if (s_iNumHits >= 11) {
                    g_afStoppingPower[s_iNumHits - 1] = fASURA_MAX_STOPPING_POWER;
                    fTotalStoppingPower = fASURA_MAX_STOPPING_POWER;
                }
                xIt.Next();
            }
        }

        s_iNumHits = Asura_Maths::Min<int>(s_iNumHits, iLoSHitCounter);
        if (s_iNumHits > 0) {
            s_fMaxDistance = g_axOutputArray[s_iNumHits - 1].m_fDistanceToIntersection;
        }
    }

    if (fASURA_MAX_STOPPING_POWER > fTotalStoppingPower) {
        if (s_iNumHits != 0) {
            s_fMaxDistance = g_xInputData.m_fInitialMaximumRange + fASURA_ADJUST_DISTANCE + s_fMaxDistance;
            s_fMaxDistance = Asura_Maths::Min<float>(s_fMaxDistance, pxData->m_fInitialMaximumRange);
        } else {
            s_fMaxDistance = pxData->m_fInitialMaximumRange;
        }
    }
}


















































// match: 0x00CAD540
// Asura_LOS_Penetration::Dump
void Asura_LOS_Penetration::Dump()
{
    __Asura_OutputToDebugger("LOS: NumHits = %d  MaxDistance = %f\n", s_iNumHits, Asura_Maths::FtoD(s_fMaxDistance));
    float fStop = 0.0f;
    for (int i = 0; i < s_iNumHits; i++) {
        const int iIndex = g_aiSortIndex[i];
        const float fDist = g_axOutputArray[iIndex].m_fDistanceToIntersection;
        const unsigned int uGuid = g_axOutputArray[iIndex].m_uHitEntity;
        fStop += g_afStoppingPower[iIndex];
        if (g_axOutputArray[iIndex].m_bHitEnvironment) {
            __Asura_OutputToDebugger("%3d: (%d)  dist=%11.6f   stop=%.3f  total=%.3f\n", i, iIndex, Asura_Maths::FtoD(fDist), Asura_Maths::FtoD(g_afStoppingPower[iIndex]), Asura_Maths::FtoD(fStop));
        } else {
            __Asura_OutputToDebugger("%3d: (%d)  dist=%11.6f   stop=%.3f  total=%.3f  guid=%u\n", i, iIndex, Asura_Maths::FtoD(fDist), Asura_Maths::FtoD(g_afStoppingPower[iIndex]), Asura_Maths::FtoD(fStop), uGuid);
        }
    }
}
