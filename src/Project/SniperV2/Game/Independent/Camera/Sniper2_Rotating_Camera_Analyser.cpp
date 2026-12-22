#include "Camera/Sniper2_Rotating_Camera_Analyser.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_LOS.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/Container/Sniper2_ClientEntity_Container.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
// data: 0x01A3A300
static float dbg_fCameraRadius = 0.08f;
// data: 0x01A3A304
static float dbg_fAngleIncrement = 0.05f;
// data: 0x01E68308
Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> *Sniper2_Rotating_Camera_Analyser::s_pxBestRotationRangesList = NULL;
// data: 0x01E6830C
unsigned int Sniper2_Rotating_Camera_Analyser::s_uLastNumSteps = 0;
// data: 0x01A0D9C8
const float fEPSILON = 1.0e-6f;

// data: 0x01E68324
Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> Sniper2_Rotating_Camera_Analyser::s_xPositiveRotationRangesList;
// data: 0x01E68344
Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> Sniper2_Rotating_Camera_Analyser::s_xNegativeRotationRangesList;


// data: 0x01E68370
Sniper2_Rotating_Camera_Analyser::StepDebugInfo Sniper2_Rotating_Camera_Analyser::s_axLastDebugInfo[MAX_DEBUG_STEPS];
// data: 0x01E68364
Asura_Vector_3 Sniper2_Rotating_Camera_Analyser::s_xLastOrigin;










// match: 0x01790100
// Sniper2_Rotating_Camera_Analyser::Analyse
void Sniper2_Rotating_Camera_Analyser::Analyse(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xInitialDirection, const float fRotationRange, const float fInitialOffsetDistance, const float fFinalOffsetDistance, const unsigned int uEntityToIgnore, const bool bTestPositive, const bool bTestNegative)
{
    float fAbsoluteRange = Asura_Maths::Abs(fRotationRange);
    if (bTestPositive)
    {

        Analyse_Internal(xOrigin, xInitialDirection, fAbsoluteRange, fInitialOffsetDistance, fFinalOffsetDistance, uEntityToIgnore);
    }
    if (bTestNegative)
    {

        Analyse_Internal(xOrigin, xInitialDirection, -fAbsoluteRange, fInitialOffsetDistance, fFinalOffsetDistance, uEntityToIgnore);
    }

    PickBestRotationRangesList();
}
// data: 0x01E69C70
static Asura_Vector_3 xDOWN(0.0f, 1.0f, 0.0f);




// match: 0x01790250
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Sniper2_Rotating_Camera_Analyser::Analyse_Internal
void Sniper2_Rotating_Camera_Analyser::Analyse_Internal(const Asura_Vector_3 &xOrigin, const Asura_Vector_3 &xInitialDirection, const float fRotation, const float fInitialOffsetDistance, const float fFinalOffsetDistance, const unsigned int uEntityToIgnore)
{
    unsigned int uLOSIgnoreGuid = uEntityToIgnore;
    int iPhysicsIgnoreHandle = -1;


    const Sniper2_ClientEntity_PhysicalObject *pxPhysObjToIgnore = Sniper2_ClientEntity_PhysicalObject::FindEntity(uEntityToIgnore, true);
    if (pxPhysObjToIgnore != NULL)
    {
        uLOSIgnoreGuid = pxPhysObjToIgnore->GetGuid();
        iPhysicsIgnoreHandle = pxPhysObjToIgnore->GetPhysicsObjectHandle();
        if (iPhysicsIgnoreHandle == -1)
        {


            const Sniper2_ServerEntity_PhysicalObject *pxServer = Sniper2_ServerEntity_PhysicalObject::FindEntity(uLOSIgnoreGuid);
            if (pxServer != NULL)
            {
                iPhysicsIgnoreHandle = pxServer->GetPhysicsObjectHandle();
            }
        }
    }
    else
    {


        const Sniper2_ClientEntity_Container *pxContainer = Sniper2_ClientEntity_Container::FindEntity(uEntityToIgnore);
        if (pxContainer != NULL)
        {
            iPhysicsIgnoreHandle = pxContainer->GetPhysicsObjectHandle(0u);
        }
    }

    const float fRotationLimit = Asura_Maths::Abs(fRotation);
    const float fAngleMultiplier = Asura_Maths::Sign(fRotation);
    const float fOffsetRange = fFinalOffsetDistance - fInitialOffsetDistance;

    bool bContinue = true;
    float fStartAngle = 0.0f;
    float fEndAngle = 0.0f;
    bool bLSClearVictimToCamera = false;
    bool bLSClearCameraToVictim = false;
    bool bCreateRange = true;
    bool bCollided = false;
    Sniper2_Rotating_Camera_Range *pxCurrentRange = NULL;

    Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> &xRangesList = fRotation >= 0.0f ? s_xPositiveRotationRangesList : s_xNegativeRotationRangesList;

    Asura_OBB xOBB(dbg_fCameraRadius);
    Asura_Physics_MovementQuery xMoveQuery(Asura_Maths::ZeroAVector3, Asura_Maths::ZeroAVector3, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_OBB, AsuraPolygonFlag_NoCollisions, true, false, false, false, true, false, 0xFFFFFFFFu, 0xFFFFFFFFu);
    xMoveQuery.SetCollisionProxy(Asura_Physics_MovementQuery::ASURA_PMQCP_OBB);
    xMoveQuery.SetCollideWithStaticObjects(true);
    xMoveQuery.SetCollideWithEnvironment(true);
    xMoveQuery.SetStopAtFirstCollision(true);
    xMoveQuery.SetCollideWithExternalControlObjects(true);
    xMoveQuery.SetCollideWithActorObjects(true);
    xMoveQuery.SetCollideWithDynamicObjects(true);
    xMoveQuery.SetHandleToIgnore(iPhysicsIgnoreHandle);


    ClearDebugInfo();
    s_xLastOrigin = xOrigin;


    do
    {

        s_axLastDebugInfo[s_uLastNumSteps].m_bOutwardLOSFailed = false;
        s_axLastDebugInfo[s_uLastNumSteps].m_bInwardLOSFailed = false;
        s_axLastDebugInfo[s_uLastNumSteps].m_bForwardMQFailed = false;
        s_axLastDebugInfo[s_uLastNumSteps].m_bBackwardMQFailed = false;
        s_axLastDebugInfo[s_uLastNumSteps].m_bRegionStart = false;
        s_axLastDebugInfo[s_uLastNumSteps].m_bRegionEnd = false;


        fStartAngle = fEndAngle;
        Asura_Quat xRotationQuat;
        xRotationQuat.FromRotation(fStartAngle * fAngleMultiplier, xDOWN);
        Asura_Vector_3 xDirection = xRotationQuat.RotateVector(xInitialDirection);
        float fProportion = fRotationLimit > fEPSILON ? fStartAngle / fRotationLimit : 0.0f;
        float fStartOffsetDistance = fOffsetRange * fProportion + fInitialOffsetDistance;
        Asura_Vector_3 xUAStartPosition = xOrigin + xDirection * fStartOffsetDistance;

        bLSClearVictimToCamera = DoLOSTest(xOrigin, xDirection, fStartOffsetDistance, uLOSIgnoreGuid);
        if (bLSClearVictimToCamera)
        {
            bLSClearCameraToVictim = DoLOSTest(xUAStartPosition, -xDirection, fStartOffsetDistance, uLOSIgnoreGuid);
        }


        s_axLastDebugInfo[s_uLastNumSteps].m_xLOSPosition = xUAStartPosition;
        s_axLastDebugInfo[s_uLastNumSteps].m_bOutwardLOSFailed = !bLSClearVictimToCamera;
        s_axLastDebugInfo[s_uLastNumSteps].m_bInwardLOSFailed = bLSClearVictimToCamera && !bLSClearCameraToVictim;


        fEndAngle += dbg_fAngleIncrement;
        if (fEndAngle > fRotationLimit)
        {
            fEndAngle = fRotationLimit;
            bContinue = false;
        }

        if (bLSClearVictimToCamera && bLSClearCameraToVictim)
        {
            Asura_AVector3 xStartPosition(xUAStartPosition);

            xRotationQuat.FromRotation(fEndAngle * fAngleMultiplier, xDOWN);
            xDirection = xRotationQuat.RotateVector(xInitialDirection);
            fProportion = fRotationLimit > fEPSILON ? fEndAngle / fRotationLimit : 0.0f;
            float fEndOffsetDistance = fOffsetRange * fProportion + fInitialOffsetDistance;
            Asura_Vector_3 xUAEndPosition = xOrigin + xDirection * fEndOffsetDistance;

            Asura_AVector3 xEndPosition(xUAEndPosition);
            Asura_AVector3 xDisplacement = xEndPosition - xStartPosition;

            xMoveQuery.SetStartPosition(xStartPosition);
            xMoveQuery.SetDisplacement(xDisplacement);

            float fDispMagSquared = xDisplacement.MagnitudeSquared();
            Asura_Physics_MovementQuery_Results xMoveResults(xMoveQuery);

            const bool bForwardQueryFailed = xMoveResults.GetAllowedDisplacement().MagnitudeSquared() < fDispMagSquared - fEPSILON;
            if (bForwardQueryFailed)
            {
                bCollided = true;
            }
            else
            {
                xMoveQuery.SetStartPosition(xEndPosition);
                xMoveQuery.SetDisplacement(-xDisplacement);
                Asura_Physics_MovementQuery_Results xReverseMoveResults(xMoveQuery);
                if (xReverseMoveResults.GetAllowedDisplacement().MagnitudeSquared() < fDispMagSquared - fEPSILON)
                {
                    bCollided = true;
                }
                else
                {
                    bCollided = false;
                }
            }


            s_axLastDebugInfo[s_uLastNumSteps].m_bForwardMQFailed = bForwardQueryFailed;
            s_axLastDebugInfo[s_uLastNumSteps].m_bBackwardMQFailed = bCollided && !bForwardQueryFailed;
            s_axLastDebugInfo[s_uLastNumSteps].m_xMQSecondPosition = xUAEndPosition;

        }

        if (!bLSClearVictimToCamera || !bLSClearCameraToVictim || bCollided)
        {

            s_axLastDebugInfo[s_uLastNumSteps].m_bRegionEnd = !bCreateRange;

            bCreateRange = true;
        }

        if (bCreateRange && !bCollided && bLSClearVictimToCamera && bLSClearCameraToVictim)
        {
            Sniper2_Rotating_Camera_Range *pxRange = new Sniper2_Rotating_Camera_Range;
            pxRange->m_fAngleStart = fStartAngle;
            pxRange->m_fAngleEnd = fStartAngle;
            pxRange->m_fInitialOffsetDistance = fStartOffsetDistance;
            pxRange->m_fFinalOffsetDistance = fStartOffsetDistance;
            pxRange->m_uNumberOfClearLinesOfSight = 1u;
            xRangesList.PushBack(pxRange);
            pxCurrentRange = pxRange;
            bCreateRange = false;

            s_axLastDebugInfo[s_uLastNumSteps].m_bRegionStart = true;
        }


        if (pxCurrentRange != NULL)
        {
            if (!bCreateRange)
            {
                pxCurrentRange->m_fAngleEnd = fStartAngle;
                pxCurrentRange->m_fFinalOffsetDistance = fStartOffsetDistance;
                pxCurrentRange->m_uNumberOfClearLinesOfSight++;
            }
        }


        if (s_uLastNumSteps < MAX_DEBUG_STEPS)
        {
            s_uLastNumSteps++;
        }


    } while (bContinue);
}
// match: 0x017912E0
// Sniper2_Rotating_Camera_Analyser::GetEndAngle
float Sniper2_Rotating_Camera_Analyser::GetEndAngle(const Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> &xRangeList)
{

    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *>,Sniper2_Rotating_Camera_Range *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_Rotating_Camera_Range *> > xItr = xRangeList.GetEnd();
    xItr.Previous();
    if (!xItr.IsDone())
    {
        const Sniper2_Rotating_Camera_Range *pxRange = xItr.GetData();
        return pxRange->m_fAngleEnd;
    }

    return 0.0f;
}
// match: 0x017913A0
// Sniper2_Rotating_Camera_Analyser::GetTotalClearLSInList
unsigned int Sniper2_Rotating_Camera_Analyser::GetTotalClearLSInList(const Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *> &xRangeList)
{
    unsigned int uTotalClearLS = 0u;
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *>,Sniper2_Rotating_Camera_Range *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_Rotating_Camera_Range *> > xItr = xRangeList.BeginIteration();
    while (!xItr.IsDone())
    {
        const Sniper2_Rotating_Camera_Range *pxRange = xItr.GetData();
        uTotalClearLS += pxRange->m_uNumberOfClearLinesOfSight;
        xItr.Next();
    }

    return uTotalClearLS;
}
// match: 0x01791470
void Sniper2_Rotating_Camera_Analyser::PickBestRotationRangesList()
{
    unsigned int uPositiveTotalClearLS = GetTotalClearLSInList(s_xPositiveRotationRangesList);
    unsigned int uNegativeTotalClearLS = GetTotalClearLSInList(s_xNegativeRotationRangesList);
    if (uPositiveTotalClearLS > uNegativeTotalClearLS)
    {
        s_pxBestRotationRangesList = &s_xPositiveRotationRangesList;
    }
    else if (uPositiveTotalClearLS < uNegativeTotalClearLS)
    {
        s_pxBestRotationRangesList = &s_xNegativeRotationRangesList;
    }
    else
    {

        s_pxBestRotationRangesList = !Asura_Random::GetInt(0, 1) ? &s_xPositiveRotationRangesList : &s_xNegativeRotationRangesList;
    }
}
// match: 0x01791550
float Sniper2_Rotating_Camera_Analyser::GetCorrectAngle(float fCurrentAngle)
{
    if (s_pxBestRotationRangesList != NULL)
    {

        Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *>,Sniper2_Rotating_Camera_Range *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_Rotating_Camera_Range *> > xItr(s_pxBestRotationRangesList->BeginIteration());
        while (!xItr.IsDone())
        {
            const Sniper2_Rotating_Camera_Range *pxRange = xItr.GetData();
            if (s_pxBestRotationRangesList == &s_xPositiveRotationRangesList)
            {
                if (fCurrentAngle >= pxRange->m_fAngleStart && pxRange->m_fAngleEnd >= fCurrentAngle)
                {
                    return fCurrentAngle;
                }
            }
            else
            {
                if (pxRange->m_fAngleStart >= fCurrentAngle && fCurrentAngle >= pxRange->m_fAngleEnd)
                {
                    return fCurrentAngle;
                }
            }
            xItr.Next();
        }


        xItr = s_pxBestRotationRangesList->BeginIteration();
        while (!xItr.IsDone())
        {
            const Sniper2_Rotating_Camera_Range *pxRange = xItr.GetData();
            if (s_pxBestRotationRangesList == &s_xPositiveRotationRangesList)
            {
                if (pxRange->m_fAngleStart >= fCurrentAngle)
                {
                    return pxRange->m_fAngleStart;
                }
            }
            else
            {
                if (fCurrentAngle >= pxRange->m_fAngleStart)
                {
                    return pxRange->m_fAngleStart;
                }
            }
            xItr.Next();
        }

        return GetEndAngle(*s_pxBestRotationRangesList);
    }

    return 0.0f;
}
// match: 0x01791740
const Sniper2_Rotating_Camera_Range *Sniper2_Rotating_Camera_Analyser::GetGreatestValidRange()
{
    const Sniper2_Rotating_Camera_Range *pxBestRange = NULL;

    if (s_pxBestRotationRangesList != NULL)
    {
        float fGreatestSize = -1.0f;


        Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *>,Sniper2_Rotating_Camera_Range *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_Rotating_Camera_Range *> > xItr(s_pxBestRotationRangesList->BeginIteration());

        while (!xItr.IsDone())
        {
            const Sniper2_Rotating_Camera_Range *pxRange = xItr.GetData();
            xItr.Next();

            float fRangeSize = Asura_Maths::Abs(pxRange->m_fAngleEnd - pxRange->m_fAngleStart);
            if (fRangeSize > fGreatestSize)
            {
                pxBestRange = pxRange;
                fGreatestSize = fRangeSize;
            }
        }
    }

    return pxBestRange;
}
// match: 0x01791880
void Sniper2_Rotating_Camera_Analyser::Shutdown()
{

    Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_Rotating_Camera_Range *>,Sniper2_Rotating_Camera_Range *,Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_Rotating_Camera_Range *> > xItr = s_xPositiveRotationRangesList.BeginIteration();
    while (!xItr.IsDone())
    {
        delete xItr.GetData();
        xItr.Next();
    }

    xItr = s_xNegativeRotationRangesList.BeginIteration();
    while (!xItr.IsDone())
    {
        delete xItr.GetData();
        xItr.Next();
    }

    s_xPositiveRotationRangesList.Clear();
    s_xNegativeRotationRangesList.Clear();
}

// match: 0x017919D0
bool Sniper2_Rotating_Camera_Analyser::DoLOSTest(const Asura_Vector_3 &xPos, const Asura_Vector_3 &xDir, float fLength, unsigned int uIgnoreGuid)
{
    Asura_LOS_InputData xInputData(xPos, xDir, uIgnoreGuid, fLength);
    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);

    if (pxOutputData->m_bHitEnvironment || pxOutputData->m_uHitEntity != Asura_LOS::uNO_ENTITY)
    {
        return false;
    }

    return true;
}

// match: 0x01791AA0
// Sniper2_Rotating_Camera_Analyser::RenderDebugInfo
void Sniper2_Rotating_Camera_Analyser::RenderDebugInfo() {
    for (unsigned int u = 0; u < s_uLastNumSteps; u++)
    {


        unsigned int uColour = s_axLastDebugInfo[u].m_bOutwardLOSFailed ? 0xFFFF4444 : (s_axLastDebugInfo[u].m_bInwardLOSFailed ? 0xFF4444FF : 0xFF44FF44);
        Asura_DebugLineRender::AddLine(s_xLastOrigin, s_axLastDebugInfo[u].m_xLOSPosition, uColour);

        Asura_DebugLineRender::AddLine(s_axLastDebugInfo[u].m_xLOSPosition, s_axLastDebugInfo[u].m_xLOSPosition + xDOWN * 0.5f, uColour);


        if (!s_axLastDebugInfo[u].m_bOutwardLOSFailed && !s_axLastDebugInfo[u].m_bInwardLOSFailed)
        {

            uColour = s_axLastDebugInfo[u].m_bForwardMQFailed ? 0xFFFF4444 : (s_axLastDebugInfo[u].m_bBackwardMQFailed ? 0xFF4444FF : 0xFF44FF44);

            Asura_DebugLineRender::AddLine(s_axLastDebugInfo[u].m_xLOSPosition, s_axLastDebugInfo[u].m_xMQSecondPosition, uColour);

            Asura_DebugLineRender::AddLine(s_axLastDebugInfo[u].m_xMQSecondPosition, s_axLastDebugInfo[u].m_xMQSecondPosition - xDOWN * 0.5f, uColour);
        }


        if (s_axLastDebugInfo[u].m_bRegionStart || s_axLastDebugInfo[u].m_bRegionEnd)
        {
            uColour = s_axLastDebugInfo[u].m_bRegionStart ? 0xFF44FF44 : 0xFFFF4444;
            Asura_Vector_3 xDir = s_axLastDebugInfo[u].m_xLOSPosition - s_xLastOrigin;
            xDir.Normalise();

            Asura_DebugLineRender::AddLine(s_axLastDebugInfo[u].m_xLOSPosition, s_axLastDebugInfo[u].m_xLOSPosition + xDir * 0.5f, uColour);
        }
    }
}
