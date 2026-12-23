#include "Entity/Asura_PosAndOriInterpolator.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_Logfile.h"
#include "Interface/Asura_CommandConsole.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Network.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Dynamics/Asura_Collision_Object.h"

// data: 0x01948918
static const float ASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES = 0.1f;
// data: 0x0194891C
static const float fASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES = 0.1f;
// data: 0x01A2D608
static unsigned int dbg_uTestGuid = ASURA_GUID_UNREGISTERED;
// data: 0x01A2D60C
static float dbg_fMaxTimeBetweenServerUpdates = 0.5f;
// data: 0x01A2D610
static float dbg_fMaxExtrapolationTimeNoDynamics = 0.1f;
// data: 0x01A2D614
static float dbg_fMaxExtrapolationTimeWithDynamics = 0.5f;
// data: 0x01A2D618
static float dbg_fMaxExtrapolationTimeProjectile = 0.5f;
// data: 0x01BA21D8
static bool dbg_bPrintPosInput;
// data: 0x01BA21D9
static bool dbg_bPrintPosOutput;
// data: 0x01BA21DA
static bool dbg_bPrintExtrapolateWarning;
// data: 0x01BA21DB
static bool dbg_bDisableInternetPosPrediction;
// data: 0x01BA21DC
unsigned int Asura_PosAndOriInterpolator::s_uNumPosAndOriInterpolators;

#define iNO_POSITIONS (-2) // guess: an assert's text gives the name and the bytes the value; the PDB has no such global



















// match: 0x00DA2320
static bool UseInternetPositionPrediction()
{
    if (dbg_bDisableInternetPosPrediction)
    {
        return false;
    }
    return Asura_Network::IsPlayingOnInternet();
}

// match: 0x00DA23C0
static void OutputFrameAndTime()
{
    ASURA_OUTPUT_TO_DEBUGGER("frame %d: time % 3.4f: ", Asura_Timers::GetFrameNumber(), Asura_Maths::FtoD(Asura_Timers::GetServerAbsoluteTime()));
}

























// match: 0x00DA1AD0
Asura_PosAndOriInterpolator::Asura_PosAndOriInterpolator()
    : m_pxEntries(NULL), m_pxVelocities(NULL), m_uTotalEntries(2u), m_iLatestEntry(iNO_POSITIONS), m_bAllowWrapForHistory(false), m_bUseCentreOfMassOffset(false), m_fProcessNewDataIncrement(fASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES), m_xCurrentPos(Asura_Maths::ZeroVector3), m_xCurrentVel(Asura_Maths::ZeroVector3), m_xCurrentOri(Asura_Maths::IdentityQuat), m_fCurPosTime(0.0f), m_fCurOriTime(0.0f), m_eTimeLagType(Asura_Entity_Renderable::TimeLag_NetworkEntity), m_pxCollisionObject(NULL), m_iDynamicsHandleToIgnore(-1), m_uOwnerGuid(ASURA_GUID_UNREGISTERED)
{

    if (!Asura_CommandConsole::VarExists(L"Entity.PosAndOriInterpolator.TestGuid"))
    {

        Asura_CommandConsole::AddVar(L"Entity.PosAndOriInterpolator.TestGuid", &dbg_uTestGuid, 0u, 0x7FFFFFFF).SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET);
    }

    SetTotalEntries(m_uTotalEntries);


    ++s_uNumPosAndOriInterpolators;

}

// match: 0x00DA1C90
Asura_PosAndOriInterpolator::~Asura_PosAndOriInterpolator()
{

    --s_uNumPosAndOriInterpolators;


    delete[] m_pxEntries;
    delete[] m_pxVelocities;
}
// match: 0x00DA1D30
// stop: relocation CRC: ucIgnore scope 40, ours 39; one more scope before the assert, no PDB block or line entry shows whose
void Asura_PosAndOriInterpolator::GetCurrentPosition(Asura_Vector_3 &xOutputPos, Asura_Vector_3 &xOutputVel) const
{
    float fCurrentTime = Asura_Timers::GetServerAbsoluteTime();
    if (fCurrentTime == m_fCurPosTime)
    {
        xOutputPos = m_xCurrentPos;
        xOutputVel = m_xCurrentVel;
        return;
    }


    ASURA_ASSERT(m_iLatestEntry != iNO_POSITIONS, "no positions stored yet");
    if (m_iLatestEntry == iNO_POSITIONS)
    {
        xOutputPos = Asura_Maths::ZeroVector3;
        xOutputVel = Asura_Maths::ZeroVector3;
        m_xCurrentPos = xOutputPos;
        m_xCurrentVel = xOutputVel;
        m_fCurPosTime = fCurrentTime;
        return;
    }
    else if (m_iLatestEntry == -1)
    {
        m_xCurrentPos = m_pxEntries->m_xPosition;
        if (m_pxVelocities != NULL)
        {
            const float fInvGameTimeScale = Asura_Timers::GetGameTimeScale() > 0.001f ? 1.0f / Asura_Timers::GetGameTimeScale() : 0.0f;
            m_xCurrentVel = *m_pxVelocities * fInvGameTimeScale;
        }
        else
        {
            m_xCurrentVel.Zero();
        }
        m_fCurPosTime = fCurrentTime;
        xOutputPos = m_xCurrentPos;
        xOutputVel = m_xCurrentVel;

        if (ShouldPrintOutput())
        {
            OutputFrameAndTime();
            ASURA_OUTPUT_TO_DEBUGGER("pos (% 3.4f,% 3.4f,% 3.4f), vel % 3.4f m/s (% 3.4f,% 3.4f,% 3.4f). single entry.\n", Asura_Maths::FtoD(xOutputPos.x), Asura_Maths::FtoD(xOutputPos.y), Asura_Maths::FtoD(xOutputPos.z), Asura_Maths::FtoD(xOutputVel.Magnitude()), Asura_Maths::FtoD(xOutputVel.x), Asura_Maths::FtoD(xOutputVel.y), Asura_Maths::FtoD(xOutputVel.z));
        }

        return;
    }

    float fMaxExtrapolationTime;
    if (!UseInternetPositionPrediction())
    {
        fMaxExtrapolationTime = dbg_fMaxExtrapolationTimeNoDynamics;
    }
    else
    {
        switch (m_eTimeLagType)
        {
        case Asura_Entity_Renderable::TimeLag_LocalPlayer:

            fMaxExtrapolationTime = m_pxCollisionObject != NULL ? dbg_fMaxExtrapolationTimeWithDynamics : dbg_fMaxExtrapolationTimeNoDynamics;

            break;

        default:

            ASURA_ASSERT(false, "unknown time lag type");

        case Asura_Entity_Renderable::TimeLag_NetworkEntity:
        {
            fMaxExtrapolationTime = m_pxCollisionObject != NULL ? dbg_fMaxExtrapolationTimeWithDynamics : dbg_fMaxExtrapolationTimeNoDynamics;
            break;
        }

        case Asura_Entity_Renderable::TimeLag_Projectile:
        {
            fMaxExtrapolationTime = dbg_fMaxExtrapolationTimeProjectile;
            break;
        }
        }
    }

    GetPosAndVel(m_xCurrentPos, m_xCurrentVel, fCurrentTime, fMaxExtrapolationTime);
    m_fCurPosTime = fCurrentTime;
    xOutputPos = m_xCurrentPos;
    xOutputVel = m_xCurrentVel;
}
// match: 0x00DA2430
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_PosAndOriInterpolator::GetPosAndVel(Asura_Vector_3 &xPosOutput, Asura_Vector_3 &xVelOutput, float fTime, float fMaxExtrapolation) const
{

    bool bExtrapolatingForward = false;
    bool bExtrapolatingBack = false;

    int iLatestEntry = m_iLatestEntry;
    int iPrevEntry = m_iLatestEntry - 1;
    if (iPrevEntry < 0)
    {
        iPrevEntry = m_uTotalEntries - 1;
    }

    if (fTime > m_pxEntries[m_iLatestEntry].m_fServerTime)
    {

        bExtrapolatingForward = true;
    }
    else
    {
        unsigned int uItr = 0;
        while (m_pxEntries[iPrevEntry].m_fServerTime > fTime && uItr < m_uTotalEntries - 2 && (m_bAllowWrapForHistory || iPrevEntry > 0))
        {
            iLatestEntry--;
            if (iLatestEntry < 0)
            {
                iLatestEntry = m_uTotalEntries - 1;
            }

            iPrevEntry = iLatestEntry - 1;
            if (iPrevEntry < 0)
            {
                iPrevEntry = m_uTotalEntries - 1;
            }

            uItr++;
        }

        if (m_pxEntries[iPrevEntry].m_fServerTime > fTime)
        {
            bExtrapolatingBack = true;



            if (ShouldPrintOutput() || ShouldPrintInput())
            {
                OutputFrameAndTime();
                ASURA_OUTPUT_TO_DEBUGGER("back extrapolation: % 3.4f < % 3.4f\n", Asura_Maths::FtoD(fTime), Asura_Maths::FtoD(m_pxEntries[iPrevEntry].m_fServerTime));
            }
        }
    }


    const Asura_Vector_3 &xLastReportedPosition = m_pxEntries[iLatestEntry].m_xPosition;
    const Asura_Vector_3 &xPrevReportedPosition = m_pxEntries[iPrevEntry].m_xPosition;
    const float fLastReportedServerTimestamp = m_pxEntries[iLatestEntry].m_fServerTime;
    const float fPrevReportedServerTimestamp = m_pxEntries[iPrevEntry].m_fServerTime;





    float fTimeDelta2 = fLastReportedServerTimestamp - fPrevReportedServerTimestamp;
    if (fTimeDelta2 > dbg_fMaxTimeBetweenServerUpdates)
    {
        xPosOutput = xLastReportedPosition;
        xVelOutput.Zero();

        if (ShouldPrintOutput())
        {
            OutputFrameAndTime();
            ASURA_OUTPUT_TO_DEBUGGER("pos (% 3.4f,% 3.4f,% 3.4f), td2 % 3.4f. stopped?\n", Asura_Maths::FtoD(xPosOutput.x), Asura_Maths::FtoD(xPosOutput.y), Asura_Maths::FtoD(xPosOutput.z), Asura_Maths::FtoD(fTimeDelta2));
        }

        return;
    }




    float fTimeDelta = fTime - fLastReportedServerTimestamp;




    if (fTimeDelta > fMaxExtrapolation)
    {


        if (dbg_bPrintExtrapolateWarning || ShouldPrintOutput())
        {
            ASURA_OUTPUT_TO_DEBUGGER("extrapolating too far (% 3.4f) into future.\n", Asura_Maths::FtoD(fTimeDelta - fMaxExtrapolation));
        }


        fTimeDelta = fMaxExtrapolation;
    }

    if (fTimeDelta2 > 0.0f)
    {
        const float fInvTD2 = 1.0f / fTimeDelta2;
        const float fTimeRatio = fTimeDelta * fInvTD2;

        const float fInvGameTimeScale = Asura_Timers::GetGameTimeScale() > 0.001f ? 1.0f / Asura_Timers::GetGameTimeScale() : 0.0f;
        Asura_Vector_3 xPrevToLast = xLastReportedPosition - xPrevReportedPosition;
        Asura_Vector_3 xDelta;
        if (m_pxVelocities != NULL)
        {
            if (bExtrapolatingForward)
            {
                xVelOutput = m_pxVelocities[iLatestEntry];
                xDelta = xVelOutput * fTimeDelta2 * fTimeRatio;
            }
            else if (bExtrapolatingBack)
            {
                xVelOutput = m_pxVelocities[iPrevEntry];
                xDelta = xVelOutput * fTimeDelta2 * (1.0f + fTimeRatio) - xPrevToLast;
            }
            else
            {
                Asura_HermiteSpline xSpline;

                xSpline.Recalculate(xPrevReportedPosition, xLastReportedPosition, m_pxVelocities[iPrevEntry] * fTimeDelta2, m_pxVelocities[iLatestEntry] * fTimeDelta2);
                xSpline.GetPosition(1.0f + fTimeRatio, xPosOutput);
                xDelta = xPosOutput - xLastReportedPosition;
                xSpline.GetVelocity(1.0f + fTimeRatio, xVelOutput);


                xVelOutput *= fInvTD2;
            }
        }
        else
        {



            xDelta = xPrevToLast * fTimeRatio;
            xVelOutput = xPrevToLast * fInvTD2;
        }


        xVelOutput *= fInvGameTimeScale;


        if (IsUsingCentreOfMassOffset() && m_pxCollisionObject != NULL)
        {



            ASURA_ASSERT(!m_pxVelocities, "Can't use cubic spline interpolation when doing c.o.m. offset!");

            const Asura_Bounding_Box &xBB = m_pxCollisionObject->GetBoundingBox();
            Asura_Vector_3 xCentre = xBB.CalculateCentre();




            const Asura_Quat &xLastReportedOrientation = m_pxEntries[iLatestEntry].m_xQuat;
            const Asura_Quat &xPrevReportedOrientation = m_pxEntries[iPrevEntry].m_xQuat;

            Asura_Vector_3 xLastPosCOM = xLastReportedOrientation.RotateVector(xCentre) + xLastReportedPosition;
            Asura_Vector_3 xPrevPosCOM = xPrevReportedOrientation.RotateVector(xCentre) + xPrevReportedPosition;


            Asura_Vector_3 xPrevToLastCOM = xLastPosCOM - xPrevPosCOM;
            Asura_Vector_3 xDeltaCOM = xPrevToLastCOM * fTimeRatio;


            Asura_Vector_3 xPosOutputCOM = xLastPosCOM + xDeltaCOM;


            Asura_Matrix_3x3 xCurrentOutputMat;
            GetCurrentOrientation(xCurrentOutputMat);
            // guess: two ifs on one line: with && the scope number of the last assert's static is one short (relocation CRC)

            if (bExtrapolatingForward) if (xDeltaCOM.MagnitudeSquared() != 0.0f)
            {
                Asura_AVector3 xStartPos(xLastPosCOM);
                Asura_AVector3 xDisplacement(xDeltaCOM);


                Asura_OBB xOBB(m_pxCollisionObject->GetBoundingBox());
                xOBB.SetCentre(Asura_Maths::ZeroAVector3);
                xOBB.SetOrientation(Asura_AMatrix3x3(xCurrentOutputMat));



                Asura_Physics_MovementQuery xQuery(xStartPos, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_OBB, AsuraPolygonFlag_NoCollisions, false, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                Asura_Physics_MovementQuery_Results xResult(xQuery);


                xPosOutputCOM = xResult.GetEndPosition();
            }


            xPosOutput = xPosOutputCOM - m_xCurrentOri.RotateVector(xCentre);
        }
        else if (bExtrapolatingForward && m_pxCollisionObject != NULL)
        {

            if (xDelta.MagnitudeSquared() != 0.0f)
            {
                Asura_AVector3 xStartPos(xLastReportedPosition);
                Asura_AVector3 xDisplacement(xDelta);
                Asura_OBB xOBB(m_pxCollisionObject->GetBoundingBox());

                Asura_Physics_MovementQuery xQuery(xStartPos, xDisplacement, xOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_OBB, AsuraPolygonFlag_NoCollisions, false, false, false, false, true, false, 0xFFFFFFFF, 0xFFFFFFFF);
                Asura_Physics_MovementQuery_Results xResult(xQuery);

                xPosOutput = xResult.GetEndPosition();
            }
        }
        else
        {
            xPosOutput = xLastReportedPosition + xDelta;
        }


        if (ShouldPrintOutput())
        {
            OutputFrameAndTime();
            ASURA_OUTPUT_TO_DEBUGGER("output pos: {% 3.4f,% 3.4f,% 3.4f}, last = {% 3.4f,% 3.4f,% 3.4f}:% 3.4f, prev = {% 3.4f,% 3.4f,% 3.4f}:% 3.4f, speed = % 3.4f, td1 = % 3.4f, td2 = % 3.4f.\n", Asura_Maths::FtoD(xPosOutput.x), Asura_Maths::FtoD(xPosOutput.y), Asura_Maths::FtoD(xPosOutput.z), Asura_Maths::FtoD(xLastReportedPosition.x), Asura_Maths::FtoD(xLastReportedPosition.y), Asura_Maths::FtoD(xLastReportedPosition.z), fLastReportedServerTimestamp, Asura_Maths::FtoD(xPrevReportedPosition.x), Asura_Maths::FtoD(xPrevReportedPosition.y), Asura_Maths::FtoD(xPrevReportedPosition.z), fPrevReportedServerTimestamp, Asura_Maths::FtoD(xVelOutput.Magnitude()), Asura_Maths::FtoD(fTimeDelta), Asura_Maths::FtoD(fTimeDelta2));
        }
    }

    else
    {
        ASURA_ASSERT(false, "out-of-order or duplicate entry, this shouldn't happen");
        xPosOutput = xLastReportedPosition;
        xVelOutput.Zero();
    }
}
// match: 0x00DA3B60
void Asura_PosAndOriInterpolator::GetCurrentOrientation(Asura_Matrix_3x3 &xOutputMat) const
{
    GetCurrentOrientation();
    m_xCurrentOri.ToMatrix(xOutputMat);
}
// match: 0x00DA3BD0
const Asura_Quat &Asura_PosAndOriInterpolator::GetCurrentOrientation() const
{
    const float fCurrentTime = Asura_Timers::GetServerAbsoluteTime();
    if (fCurrentTime == m_fCurOriTime)
    {
        return m_xCurrentOri;
    }

    ASURA_ASSERT(m_iLatestEntry != iNO_POSITIONS, "no positions stored yet");
    if (m_iLatestEntry == iNO_POSITIONS)
    {
        m_xCurrentOri.Identity();
        m_fCurPosTime = fCurrentTime;
        return m_xCurrentOri;
    }
    if (m_iLatestEntry == -1)
    {

        if (ShouldPrintOutput())
        {
            OutputFrameAndTime();
            ASURA_OUTPUT_TO_DEBUGGER("ori { % 3.4f, % 3.4f, % 3.4f: % 3.4f ). single entry.\n", Asura_Maths::FtoD(m_pxEntries->m_xQuat.x), Asura_Maths::FtoD(m_pxEntries->m_xQuat.y), Asura_Maths::FtoD(m_pxEntries->m_xQuat.z), Asura_Maths::FtoD(m_pxEntries->m_xQuat.w));
        }

        m_xCurrentOri = m_pxEntries->m_xQuat;
        m_fCurOriTime = fCurrentTime;
        return m_xCurrentOri;
    }


    int iLatestEntry = m_iLatestEntry;
    int iPrevEntry = m_iLatestEntry - 1;
    if (iPrevEntry < 0)
    {
        iPrevEntry = m_uTotalEntries - 1;
    }

    unsigned int uItr = 0;
    if (m_pxEntries[iLatestEntry].m_fServerTime >= fCurrentTime)
    {
        while (m_pxEntries[iPrevEntry].m_fServerTime > fCurrentTime && uItr < m_uTotalEntries - 2 && (m_bAllowWrapForHistory || iPrevEntry > 0))
        {
            iLatestEntry--;
            if (iLatestEntry < 0)
            {
                iLatestEntry = m_uTotalEntries - 1;
            }

            iPrevEntry = iLatestEntry - 1;
            if (iPrevEntry < 0)
            {
                iPrevEntry = m_uTotalEntries - 1;
            }

            uItr++;
        }
    }

    Asura_Quat xLastReportedOrientation = m_pxEntries[iLatestEntry].m_xQuat;
    Asura_Quat xPrevReportedOrientation = m_pxEntries[iPrevEntry].m_xQuat;
    float fLastReportedServerTimestamp = m_pxEntries[iLatestEntry].m_fServerTime;
    float fPrevReportedServerTimestamp = m_pxEntries[iPrevEntry].m_fServerTime;




    float fTimeDelta = fCurrentTime - fLastReportedServerTimestamp;





    float fTimeDelta2 = fLastReportedServerTimestamp - fPrevReportedServerTimestamp;
    if (fTimeDelta2 > dbg_fMaxTimeBetweenServerUpdates)
    {

        if (ShouldPrintOutput())
        {
            OutputFrameAndTime();
            ASURA_OUTPUT_TO_DEBUGGER("ori { % 3.4f, % 3.4f, % 3.4f: % 3.4f ), td2 % 3.4f. stopped?\n", Asura_Maths::FtoD(xLastReportedOrientation.x), Asura_Maths::FtoD(xLastReportedOrientation.y), Asura_Maths::FtoD(xLastReportedOrientation.z), Asura_Maths::FtoD(xLastReportedOrientation.w), Asura_Maths::FtoD(fTimeDelta2));
        }

        m_xCurrentOri = xLastReportedOrientation;
        m_fCurOriTime = fCurrentTime;
        return m_xCurrentOri;
    }





    m_xCurrentOri = xLastReportedOrientation;

    ASURA_ASSERT(fTimeDelta2 > 0.0f, "out-of-order or duplicate entry, this shouldn't happen");

    if (fTimeDelta2 > 0.0f)
    {
        float fTimeRatio = fTimeDelta / fTimeDelta2;

        fTimeRatio = Asura_Maths::ClampToRange<float>(fTimeRatio, -1.0f, 0.0f);
        m_xCurrentOri.Slerp(xPrevReportedOrientation, xLastReportedOrientation, 1.0f + fTimeRatio);
    }


    if (ShouldPrintOutput())
    {
        OutputFrameAndTime();
        ASURA_OUTPUT_TO_DEBUGGER("output ori: { % 3.4f, % 3.4f, % 3.4f: % 3.4f }, last = { % 3.4f, % 3.4f, % 3.4f: % 3.4f } : % 3.4f, prev = { % 3.4f, % 3.4f, % 3.4f: % 3.4f } : % 3.4f, td1 = % 3.4f, td2 = % 3.4f.\n", Asura_Maths::FtoD(m_xCurrentOri.x), Asura_Maths::FtoD(m_xCurrentOri.y), Asura_Maths::FtoD(m_xCurrentOri.z), Asura_Maths::FtoD(m_xCurrentOri.w), Asura_Maths::FtoD(xLastReportedOrientation.x), Asura_Maths::FtoD(xLastReportedOrientation.y), Asura_Maths::FtoD(xLastReportedOrientation.z), Asura_Maths::FtoD(xLastReportedOrientation.w), fLastReportedServerTimestamp, Asura_Maths::FtoD(xPrevReportedOrientation.x), Asura_Maths::FtoD(xPrevReportedOrientation.y), Asura_Maths::FtoD(xPrevReportedOrientation.z), Asura_Maths::FtoD(xPrevReportedOrientation.w), fPrevReportedServerTimestamp, Asura_Maths::FtoD(fTimeDelta), Asura_Maths::FtoD(fTimeDelta2));
    }


    m_fCurOriTime = fCurrentTime;
    return m_xCurrentOri;
}
// match: 0x00DA44D0
void Asura_PosAndOriInterpolator::GetCurrentAngularVelocity(Asura_Euler_3 &xOutputEuler) const
{
    if (m_iLatestEntry < 0)
    {

        xOutputEuler.Zero();
    }
    else
    {

        const Asura_PosAndOriArrayEntry *pxEntry0 = &m_pxEntries[m_iLatestEntry];
        int iPrevEntry = m_iLatestEntry - 1;
        if (iPrevEntry < 0)
        {
            iPrevEntry = m_uTotalEntries - 1;
        }
        const Asura_PosAndOriArrayEntry *pxEntry1 = &m_pxEntries[iPrevEntry];
        float fTimeDifference = pxEntry0->m_fServerTime - pxEntry1->m_fServerTime;
        ASURA_ASSERT(fTimeDifference != 0.0f, "2 orientation entries with same timestamp");
        ASURA_ASSERT(fTimeDifference > 0.0f, "2 orientation entries with out-of-order timestamps");

        if (fTimeDifference > dbg_fMaxTimeBetweenServerUpdates)
        {
            xOutputEuler.Zero();
        }
        else
        {
            Asura_Euler_3 xEuler0;
            Asura_Euler_3 xEuler1;

            pxEntry0->m_xQuat.ToEuler(xEuler0);
            pxEntry1->m_xQuat.ToEuler(xEuler1);

            xOutputEuler = xEuler0 - xEuler1;

            if (-Asura_Maths::Deg180 > xOutputEuler.x) xOutputEuler.x += Asura_Maths::Deg360;
            else if (xOutputEuler.x > Asura_Maths::Deg180) xOutputEuler.x -= Asura_Maths::Deg360;
            if (-Asura_Maths::Deg180 > xOutputEuler.y) xOutputEuler.y += Asura_Maths::Deg360;
            else if (xOutputEuler.y > Asura_Maths::Deg180) xOutputEuler.y -= Asura_Maths::Deg360;
            if (-Asura_Maths::Deg180 > xOutputEuler.z) xOutputEuler.z += Asura_Maths::Deg360;
            else if (xOutputEuler.z > Asura_Maths::Deg180) xOutputEuler.z -= Asura_Maths::Deg360;

            xOutputEuler /= fTimeDifference;


            float fGameTimeScale = Asura_Timers::GetGameTimeScale();
            if (fGameTimeScale > 0.001f)
            {
                xOutputEuler *= 1.0f / fGameTimeScale;
            }
        }
    }

}




// match: 0x00DA4AD0
void Asura_PosAndOriInterpolator::ProcessNewData(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation, float fServerTimestamp, const Asura_Vector_3 *pxActualVel)
{

    fServerTimestamp += m_fProcessNewDataIncrement;


    m_fCurPosTime = 0.0f;
    m_fCurOriTime = 0.0f;

    const float fGameTimeScale = Asura_Timers::GetGameTimeScale();



    if (ShouldPrintInput())
    {
        OutputFrameAndTime();
        ASURA_OUTPUT_TO_DEBUGGER("input for % 3.4f: pos: { % 3.4f, % 3.4f, % 3.4f } ori { % 3.4f, % 3.4f, % 3.4f: % 3.4f }", Asura_Maths::FtoD(fServerTimestamp), Asura_Maths::FtoD(xPosition.x), Asura_Maths::FtoD(xPosition.y), Asura_Maths::FtoD(xPosition.z), Asura_Maths::FtoD(xOrientation.x), Asura_Maths::FtoD(xOrientation.y), Asura_Maths::FtoD(xOrientation.z), Asura_Maths::FtoD(xOrientation.w));
        if (pxActualVel != NULL)
        {
            ASURA_OUTPUT_TO_DEBUGGER(", vel: { % 3.4f, % 3.4f, % 3.4f }", Asura_Maths::FtoD(pxActualVel->x), Asura_Maths::FtoD(pxActualVel->y), Asura_Maths::FtoD(pxActualVel->z));
        }
        ASURA_OUTPUT_TO_DEBUGGER("\n");
    }


    if (m_iLatestEntry == iNO_POSITIONS)
    {
        m_pxEntries->m_xPosition = xPosition;
        m_pxEntries->m_xQuat = xOrientation;
        m_pxEntries->m_fServerTime = fServerTimestamp;
        m_iLatestEntry = -1;
        if (m_pxVelocities != NULL)
        {
            if (pxActualVel != NULL)
            {
                *m_pxVelocities = *pxActualVel;
            }
            else
            {
                *m_pxVelocities = Asura_Maths::ZeroVector3;
            }
        }



        m_pxEntries->m_xQuat.Normalise();
    }
    else if (m_iLatestEntry == -1)
    {

        if (fServerTimestamp > m_pxEntries->m_fServerTime)
        {

            m_iLatestEntry = 0;
        }
    }

    if (m_iLatestEntry >= 0)
    {
        if (m_pxEntries[m_iLatestEntry].m_fServerTime >= fServerTimestamp)
        {




            if (ShouldPrintInput())
            {
                ASURA_OUTPUT_TO_DEBUGGER("out of order packet % 3.4f <= % 3.4f\n", Asura_Maths::FtoD(fServerTimestamp), Asura_Maths::FtoD(m_pxEntries[m_iLatestEntry].m_fServerTime));
            }

            return;
        }

        const Asura_PosAndOriArrayEntry &xPrev = m_pxEntries[m_iLatestEntry];

        m_iLatestEntry++;
        if (m_iLatestEntry == static_cast<int>(m_uTotalEntries))
        {
            m_iLatestEntry = 0;
            m_bAllowWrapForHistory = true;
        }

        Asura_PosAndOriArrayEntry &xLatest = m_pxEntries[m_iLatestEntry];
        xLatest.m_xPosition = xPosition;
        xLatest.m_xQuat = xOrientation;
        xLatest.m_fServerTime = fServerTimestamp;
        if (m_pxVelocities != NULL)
        {
            if (pxActualVel != NULL)
            {
                m_pxVelocities[m_iLatestEntry] = *pxActualVel * fGameTimeScale;
            }
            else
            {
                m_pxVelocities[m_iLatestEntry] = (xPosition - xPrev.m_xPosition) / (fServerTimestamp - xPrev.m_fServerTime);
            }
        }



        xLatest.m_xQuat.Normalise();


        float fPrevTimeStamp = xPrev.m_fServerTime;


        float fTimeDelta = fServerTimestamp - fPrevTimeStamp;

        if (fTimeDelta > dbg_fMaxTimeBetweenServerUpdates || (xLatest.m_xPosition.ApproximatelyEquals(xPrev.m_xPosition) && xLatest.m_xQuat.ApproximatelyEquals(xPrev.m_xQuat)))
        {
            if (ShouldPrintInput())
            {
                if (fTimeDelta > dbg_fMaxTimeBetweenServerUpdates)
                {
                    ASURA_OUTPUT_TO_DEBUGGER("long time between updates (% 3.4fs)\n", Asura_Maths::FtoD(fTimeDelta));
                }
                else
                {
                    ASURA_OUTPUT_TO_DEBUGGER("not moving.\n");
                }
            }
        }
    }

}



// match: 0x00DA50F0
bool Asura_PosAndOriInterpolator::IsMoving() const
{
    if (m_iLatestEntry >= 0)
    {
        int iPrevEntry = m_iLatestEntry - 1;
        if (iPrevEntry < 0)
        {
            iPrevEntry = m_uTotalEntries - 1;
        }

        if (!m_pxEntries[m_iLatestEntry].m_xPosition.ApproximatelyEquals(m_pxEntries[iPrevEntry].m_xPosition))
        {
            return true;
        }

        if (!m_pxEntries[m_iLatestEntry].m_xQuat.ApproximatelyEquals(m_pxEntries[iPrevEntry].m_xQuat))
        {
            return true;
        }

        return false;
    }


    return true;
}

// match: 0x00DA5200
void Asura_PosAndOriInterpolator::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    InvalidateCache();
    float fFakeServerTime = Asura_Timers::GetServerAbsoluteTime();
    Asura_Quat xQuat;
    xQuat.FromMatrix(xOrientation);
    ProcessNewData(xPosition, xQuat, fFakeServerTime, NULL);
}

// match: 0x00DA52D0
const Asura_Vector_3 &Asura_PosAndOriInterpolator::GetLastReportedPosition() const
{
    if (m_iLatestEntry == iNO_POSITIONS)
    {
        ASURA_ASSERT(false, "no positions stored");
        return Asura_Maths::ZeroVector3;
    }
    else if (m_iLatestEntry == -1)
    {
        return m_pxEntries->m_xPosition;
    }
    else
    {
        return m_pxEntries[m_iLatestEntry].m_xPosition;
    }
}

// match: 0x00DA53C0
const Asura_Quat &Asura_PosAndOriInterpolator::GetLastReportedOrientation() const
{
    if (m_iLatestEntry == iNO_POSITIONS)
    {
        ASURA_ASSERT(false, "no orientations stored");
        return Asura_Maths::IdentityQuat;
    }
    else if (m_iLatestEntry == -1)
    {
        return m_pxEntries->m_xQuat;
    }
    else
    {
        return m_pxEntries[m_iLatestEntry].m_xQuat;
    }
}

// match: 0x00DA54B0
float Asura_PosAndOriInterpolator::GetLastReportedServerTime() const
{
    if (m_iLatestEntry == iNO_POSITIONS)
    {
        return 0.0f;
    }
    else if (m_iLatestEntry == -1)
    {
        return m_pxEntries->m_fServerTime;
    }
    else
    {
        return m_pxEntries[m_iLatestEntry].m_fServerTime;
    }
}




// match: 0x00DA5530
void Asura_PosAndOriInterpolator::InitialiseMovingObject(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientQuat, const Asura_Vector_3 &xVelocity, float fServerTime)
{

    if (ShouldPrintInput())
    {
        OutputFrameAndTime();
        ASURA_OUTPUT_TO_DEBUGGER("InitialiseMovingObject for % 3.4f: { % 3.4f, % 3.4f, % 3.4f }, vel { % 3.4f, % 3.4f, % 3.4f }\n", Asura_Maths::FtoD(fServerTime), Asura_Maths::FtoD(xPosition.x), Asura_Maths::FtoD(xPosition.y), Asura_Maths::FtoD(xPosition.z), Asura_Maths::FtoD(xVelocity.x), Asura_Maths::FtoD(xVelocity.y), Asura_Maths::FtoD(xVelocity.z));
    }

    InvalidateCache();

    float fTimeBetweenUpdates = ASURA_NETWORK_TIME_BETWEEN_ENTITY_UPDATES;
    float fServerTime0 = fServerTime - fTimeBetweenUpdates;
    float fServerTime1 = fServerTime;


    Asura_Vector_3 xPrevPos = xPosition - xVelocity * (Asura_Timers::GetGameTimeScale() * fTimeBetweenUpdates);
    ProcessNewData(xPrevPos, xOrientQuat, fServerTime0, &xVelocity);
    ProcessNewData(xPosition, xOrientQuat, fServerTime1, &xVelocity);
}

// match: 0x00DA5750
void Asura_PosAndOriInterpolator::SetUseCubicSplineInterpolation(bool bEnable)
{
    if (bEnable)
    {
        if (m_pxVelocities == NULL)
        {
            m_pxVelocities = new Asura_Vector_3[m_uTotalEntries];
        }

        return;
    }
    if (m_pxVelocities != NULL)
    {
        delete[] m_pxVelocities;
        m_pxVelocities = NULL;
    }

}

// match: 0x00DA58A0
void Asura_PosAndOriInterpolator::SetTotalEntries(const unsigned int uNumEntries) {
    ASURA_ASSERT(uNumEntries > 1, "Seriously? You want less than 2 points in an interpolator? Doesn't sound very interpolatory to me, I'm going to go with 2 anyway.");
    m_uTotalEntries = Asura_Maths::Max<unsigned int>(2, uNumEntries);
    Asura_PosAndOriArrayEntry *pxOldEntries = m_pxEntries;
    m_pxEntries = new Asura_PosAndOriArrayEntry[m_uTotalEntries];
    delete[] pxOldEntries;

    if (m_pxVelocities != NULL)
    {
        Asura_Vector_3 *pxOldVels = m_pxVelocities;
        m_pxVelocities = new Asura_Vector_3[m_uTotalEntries];
        delete[] pxOldVels;
    }

    m_iLatestEntry = iNO_POSITIONS;
}
// match: 0x00DA5BA0
void Asura_PosAndOriInterpolator::InvalidateCache()
{
    m_iLatestEntry = iNO_POSITIONS;
    m_bAllowWrapForHistory = false;
    m_fCurPosTime = 0.0f;
    m_fCurOriTime = 0.0f;
}
// match: 0x00DA5C20
void Asura_PosAndOriInterpolator::ForceOrientation(const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Quat xQuat(xOrientation);
    for (unsigned int u = 0; u < m_uTotalEntries; u++)
    {
        m_pxEntries[u].m_xQuat = xQuat;
    }
}

// match: 0x00DA5D10
bool Asura_PosAndOriInterpolator::ShouldPrintInput() const
{
    return dbg_bPrintPosInput && dbg_uTestGuid == m_uOwnerGuid && dbg_uTestGuid != ASURA_GUID_UNREGISTERED;
}
// match: 0x00DA5DA0
bool Asura_PosAndOriInterpolator::ShouldPrintOutput() const
{
    return dbg_bPrintPosOutput && dbg_uTestGuid == m_uOwnerGuid && dbg_uTestGuid != ASURA_GUID_UNREGISTERED;
}
