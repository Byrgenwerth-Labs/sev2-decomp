#include "Camera/Sniper2_Tracking_Camera_Path_Correcter.h"

#include "Camera/Sniper2_Tracking_Camera_Path.h"
#include "Camera/Sniper2_Tracking_Camera_Step.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
// data: 0x01A3A440
static float dbg_fCameraRadius = 0.08f;

// data: 0x01A3A444
static float dbg_fTimeIncrement = 0.02f;









// data: 0x01E6A52C
Asura_Collection_LinkedList<Sniper2_Tracking_Camera_Interpolator *> Sniper2_Tracking_Camera_Path_Correcter::s_xInterpolatorsList;
// data: 0x01E6A54C
Asura_Collection_LinkedList<Sniper2_Tracking_Camera_Step *> Sniper2_Tracking_Camera_Path_Correcter::s_xStepsList;
// match: 0x01799090
void Sniper2_Tracking_Camera_Path_Correcter::AddInterpolator(Sniper2_Tracking_Camera_Interpolator *pxInterpolator)
{
    s_xInterpolatorsList.PushBack(pxInterpolator);
}

// match: 0x017990E0
bool Sniper2_Tracking_Camera_Path_Correcter::DetectCorrectSteps()
{
    Asura_Collection_LinkedList<Sniper2_Tracking_Camera_Interpolator *>::Iterator xItr = s_xInterpolatorsList.BeginIteration();
    Sniper2_Tracking_Camera_Step *pxPreviousStep = NULL;

    while (!xItr.IsDone())
    {
        Sniper2_Tracking_Camera_Interpolator *pxIterpolator = xItr.GetData();
        Sniper2_Tracking_Camera_Step *pxStep = new Sniper2_Tracking_Camera_Step(*pxIterpolator, pxPreviousStep);
        s_xStepsList.PushBack(pxStep);

        pxStep->FindCollisionFreeStepVariations();
        if (!pxStep->GetStepResults())
        {
            return false;
        }

        if (pxPreviousStep != NULL)
        {
            pxPreviousStep->SetNextStep(pxStep);
        }
        pxPreviousStep = pxStep;

        xItr.Next();
    }

    return true;
}

// match: 0x01799300
bool Sniper2_Tracking_Camera_Path_Correcter::CorrectPath()
{
    Asura_Collection_LinkedList<Sniper2_Tracking_Camera_Step *>::Iterator xItr = s_xStepsList.GetEnd();
    xItr.Previous();
    while (!xItr.IsDone())
    {
        Sniper2_Tracking_Camera_Step *pxStep = xItr.GetData();
        pxStep->FindCorrectResult();
        if (!pxStep->GetHighPriorityCorrectResults().GetSize()
            && !pxStep->GetMediumPriorityCorrectResults().GetSize()
            && !pxStep->GetLowPriorityCorrectResults().GetSize())
        {
            return false;
        }
        pxStep->CorrectInterpolator();
        xItr.Previous();
    }
    return true;
}

// match: 0x017994F0
void Sniper2_Tracking_Camera_Path_Correcter::Shutdown()
{
    Asura_Collection_LinkedList<Sniper2_Tracking_Camera_Step *>::Iterator xItr = s_xStepsList.BeginIteration();
    while (!xItr.IsDone())
    {
        delete xItr.GetData();
        xItr.Next();
    }
    s_xStepsList.Clear();
    s_xInterpolatorsList.Clear();
}

// match: 0x017996F0
bool Sniper2_Tracking_Camera_Path_Correcter::IsCameraCollidingInPath(float fStartTime, float fEndTime)
{
    float fTime = fStartTime;
    do
    {
        Asura_AVector3 xStartPosition(Sniper2_Tracking_Camera_Path::GetPosition(true, fTime));
        fTime += dbg_fTimeIncrement;
        if (fTime > fEndTime)
        {
            fTime = fEndTime;
        }
        Asura_AVector3 xEndPosition(Sniper2_Tracking_Camera_Path::GetPosition(true, fTime));
        Asura_AVector3 xDisplacement = xEndPosition - xStartPosition;
        Asura_OBB xOBB(dbg_fCameraRadius);
        Asura_Physics_MovementQuery xMoveQuery(xStartPosition, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_OBB, 4, true, false, false, false, true, false, 0xFFFFFFFFu, 0xFFFFFFFFu);
        xMoveQuery.SetCollideWithStaticObjects(true);
        xMoveQuery.SetCollideWithEnvironment(true);
        xMoveQuery.SetStopAtFirstCollision(true);
        xMoveQuery.SetCollideWithExternalControlObjects(true);
        xMoveQuery.SetCollideWithActorObjects(true);
        xMoveQuery.SetCollideWithDynamicObjects(true);
        Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);
        float fEpsilon = 0.000001f;
        if (xMoveResults.GetAllowedDisplacement().MagnitudeSquared() < xDisplacement.MagnitudeSquared() - fEpsilon)
        {
            return true;
        }
    } while (fTime < fEndTime);
    return false;
}
