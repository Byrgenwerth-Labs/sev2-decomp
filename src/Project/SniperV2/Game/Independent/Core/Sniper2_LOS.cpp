#include "Core/Sniper2_LOS.h"
#include "Core/Asura_DynamicBVH.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Asura_Entity_System.h"
#include "Network/Asura_Network.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
























// data: 0x01E63008
unsigned int Sniper2_LOS::s_uLOSTestCount = 0;
// data: 0x01E6301C
Asura_LOS_OutputData Sniper2_LOS::s_xOutData;





// match: 0x014FD020
const Asura_LOS_OutputData *Sniper2_LOS::TestAgainstEnvPlusPhysicsAndLiftsObj(const Asura_LOS_InputData *pxInputData, unsigned int uNumGuidExceptions, const unsigned int *auGuid)
{
    ++s_uLOSTestCount;
    s_xOutData = *Asura_LOS::TestAgainstEnvironment(pxInputData);

    PhysicsAndLiftsObjFunctor xFunctor(s_xOutData, uNumGuidExceptions, auGuid);

    if (s_xOutData.m_bHitEnvironment) {

        Asura_LOS_InputData xRefinedInputData(*pxInputData);



        xRefinedInputData.m_fInitialMaximumRange = s_xOutData.m_fDistanceToIntersection;
        Asura_Entity_System::TestEntitiesWithLOSFunctor(&xRefinedInputData, xFunctor);
        if (s_xOutData.m_uHitEntity != 0) {

            s_xOutData.m_bHitEnvironment = false;
        }

    } else {

        Asura_Entity_System::TestEntitiesWithLOSFunctor(pxInputData, xFunctor);
    }

    return &s_xOutData;
}
// match: 0x014FD180
const Asura_LOS_OutputData *Sniper2_LOS::TestAgainstPhysicsAndLiftsObjects(const Asura_LOS_InputData *pxInputData, unsigned int uNumGuidExceptions, const unsigned int *auGuid)
{
    ++s_uLOSTestCount;
    s_xOutData.Reset(pxInputData->m_fInitialMaximumRange);

    PhysicsAndLiftsObjFunctor xFunctor(s_xOutData, uNumGuidExceptions, auGuid);
    Asura_Entity_System::TestEntitiesWithLOSFunctor(pxInputData, xFunctor);
    if (s_xOutData.m_uHitEntity != 0) {

        s_xOutData.m_bHitEnvironment = false;
    }

    return &s_xOutData;
}
// match: 0x014FD270
const Asura_LOS_OutputData *Sniper2_LOS::TestAgainstAlmostEverything(const Asura_LOS_InputData *pxInputData, const unsigned int uNumClassificationExceptions, const unsigned short *ausClassification, const unsigned int uNumGuidExceptions, const unsigned int *auGuid)
{
    ++s_uLOSTestCount;
    s_xOutData = *Asura_LOS::TestAgainstEnvironment(pxInputData);

    ExceptionFunctor xFunctor(s_xOutData, uNumClassificationExceptions, ausClassification, uNumGuidExceptions, auGuid);

    if (s_xOutData.m_bHitEnvironment) {

        Asura_LOS_InputData xRefinedInputData(*pxInputData);



        xRefinedInputData.m_fInitialMaximumRange = s_xOutData.m_fDistanceToIntersection;
        Asura_Entity_System::TestEntitiesWithLOSFunctor(&xRefinedInputData, xFunctor);
        if (s_xOutData.m_uHitEntity != 0) {

            s_xOutData.m_bHitEnvironment = false;
        }

    } else {

        Asura_Entity_System::TestEntitiesWithLOSFunctor(pxInputData, xFunctor);
    }

    Asura_LOS::AddPrimitiveRenderArrow(pxInputData, 0x20FF8000);

    return &s_xOutData;
}
// match: 0x014FD3F0
const Asura_LOS_OutputData *Sniper2_LOS::TestAgainstEverythingBarRagdolls(const Asura_LOS_InputData *pxInputData)
{
    ++s_uLOSTestCount;
    s_xOutData = *Asura_LOS::TestAgainstEnvironment(pxInputData);

    IgnoreRagdollsFunctor xFunctor(s_xOutData);

    if (s_xOutData.m_bHitEnvironment) {

        Asura_LOS_InputData xRefinedInputData(*pxInputData);



        xRefinedInputData.m_fInitialMaximumRange = s_xOutData.m_fDistanceToIntersection;
        Asura_Entity_System::TestEntitiesWithLOSFunctor(&xRefinedInputData, xFunctor);
        if (s_xOutData.m_uHitEntity != 0) {

            s_xOutData.m_bHitEnvironment = false;
        }

    } else {

        Asura_Entity_System::TestEntitiesWithLOSFunctor(pxInputData, xFunctor);
    }

    return &s_xOutData;
}
// match: 0x014FD540
Sniper2_LOS::ExceptionFunctor::ExceptionFunctor(Asura_LOS_OutputData &xOutputData, const unsigned int uNumClassificationExceptions, const unsigned short *ausClassification, const unsigned int uNumGuidExceptions, const unsigned int *auGuid)
    : m_rxOutData(xOutputData),
      m_uNumClassificationExceptions(uNumClassificationExceptions),
      m_ausClassification(ausClassification),
      m_uNumGuidExceptions(uNumGuidExceptions),
      m_auGuid(auGuid)
{
    ASURA_ASSERT(uNumClassificationExceptions == 0 || ausClassification != NULL, "Improper usage");
    ASURA_ASSERT(uNumGuidExceptions == 0 || auGuid != NULL, "Improper usage");
}
// match: 0x014FD690
bool Sniper2_LOS::ExceptionFunctor::ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const
{
    return uGuid == xEntity.GetGuid();
}
// match: 0x014FD700
bool Sniper2_LOS::ExceptionFunctor::TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData)
{
    bool bDoTest = true;
    if (m_ausClassification) {

        for (unsigned int uClassificationItr = 0; uClassificationItr < m_uNumClassificationExceptions && bDoTest; ++uClassificationItr) {

            if (xEntity.GetClassification() == m_ausClassification[uClassificationItr]) {

                bDoTest = false;
            }
        }
    }

    if (m_auGuid && bDoTest) {

        for (unsigned int uGuidItr = 0; uGuidItr < m_uNumGuidExceptions && bDoTest; ++uGuidItr) {

            if (xEntity.GetGuid() == m_auGuid[uGuidItr]) {

                bDoTest = false;
            }
        }
    }

    if (bDoTest) {

        return xEntity.LOSTest(&xInputData, &m_rxOutData);
    }
    return false;
}

// match: 0x014FD870
Sniper2_LOS::PhysicsAndLiftsObjFunctor::PhysicsAndLiftsObjFunctor(Asura_LOS_OutputData &xOutputData, const unsigned int uNumGuidExceptions, const unsigned int *auGuid)
    : m_rxOutData(xOutputData),
      m_uNumGuidExceptions(uNumGuidExceptions),
      m_auGuid(auGuid)
{
    ASURA_ASSERT(uNumGuidExceptions == 0 || auGuid != NULL, "Improper usage");
}
// match: 0x014FD940
bool Sniper2_LOS::PhysicsAndLiftsObjFunctor::ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const
{
    return uGuid == xEntity.GetGuid();
}
// match: 0x014FD9B0
bool Sniper2_LOS::PhysicsAndLiftsObjFunctor::TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData)
{
    bool bDoTest = true;
    if (xEntity.GetClassification() != AsuraEntityClass_PhysicsObject && xEntity.GetClassification() != AsuraEntityClass_Lift) {

        bDoTest = false;
    }

    if (m_auGuid && bDoTest) {

        for (unsigned int uGuidItr = 0; uGuidItr < m_uNumGuidExceptions && bDoTest; ++uGuidItr) {

            if (xEntity.GetGuid() == m_auGuid[uGuidItr]) {

                bDoTest = false;
            }
        }
    }

    if (bDoTest) {

        return xEntity.LOSTest(&xInputData, &m_rxOutData);
    }
    return false;
}

// match: 0x014FDB00
Sniper2_LOS::IgnoreRagdollsFunctor::IgnoreRagdollsFunctor(Asura_LOS_OutputData &xOutputData) : m_pxOutData(xOutputData)
{

}
// match: 0x014FDB50
bool Sniper2_LOS::IgnoreRagdollsFunctor::ShouldIgnore(const unsigned int uGuid, const Asura_Entity_Renderable &xEntity) const
{
    return uGuid == xEntity.GetGuid();
}
// match: 0x014FDBC0
bool Sniper2_LOS::IgnoreRagdollsFunctor::TestRay(Asura_Entity_Renderable &xEntity, const Asura_LOS_InputData &xInputData)
{
    if (Sniper2_ClientEntity_Actor::GetRagdolledList()->FindEntity(xEntity.GetGuid(), true)) {

        return false;
    }
    else {

        return xEntity.LOSTest(&xInputData, &m_pxOutData);
    }
}
