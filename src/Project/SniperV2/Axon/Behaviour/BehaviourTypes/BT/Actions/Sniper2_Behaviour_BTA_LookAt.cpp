#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_LookAt.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"

// data: 0x01A32028
static float dbg_fLookPosnTooCloseDistSq = 0.25f;

























// match: 0x0148B490
Sniper2_Behaviour_BTA_LookAt::Sniper2_Behaviour_BTA_LookAt(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_LookAt(xBrain), m_xCachedPosition(Asura_Maths::ZeroVector3), m_xProjectedPosition(Asura_Maths::ZeroVector3), m_bPositionTooClose(false)
{
}

// match: 0x0148B640
void Sniper2_Behaviour_BTA_LookAt::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uPeekedVersion = xStream.PeekUInt();
    if (uPeekedVersion < 1000u)
    {
        Axon_Behaviour_BTA_LookAt::ReadFromChunkStream(xStream);
        return;
    }

    Asura_Chunk_Stream_ReadHelper<1000> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION, 0xFFFFFFFFu))
    {
        return;
    }

    Axon_Behaviour_BTA_LookAt::ReadFromChunkStream(xStream);

    xReadHelper.Read<bool>(uCURRENT_CHUNK_VERSION, m_bPositionTooClose, false);
    xReadHelper.Read<Asura_Vector_3>(uCURRENT_CHUNK_VERSION, m_xCachedPosition, Asura_Maths::ZeroVector3);
    xReadHelper.Read<Asura_Vector_3>(uCURRENT_CHUNK_VERSION, m_xProjectedPosition, Asura_Maths::ZeroVector3);
}
// match: 0x0148B7B0
void Sniper2_Behaviour_BTA_LookAt::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_bPositionTooClose;
    xStream << m_xCachedPosition;
    xStream << m_xProjectedPosition;
}
// match: 0x0148B850
bool Sniper2_Behaviour_BTA_LookAt::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    GetBrain().PushOwnerPhysicsObjectType(1);

    if (!bOk)
    {
        return false;
    }

    m_bPositionTooClose = false;
    m_xCachedPosition = Asura_Maths::ZeroVector3;
    m_xProjectedPosition = Asura_Maths::ZeroVector3;


    Asura_Vector_3 xLookAtPosition;
    float fTolerance;
    bool bExit;
    bOk = GetLookAtPosition(xLookAtPosition);
    bOk &= GetTolerance(fTolerance);
    bOk &= GetExitOnAlignment(bExit);

    bOk &= TestLookAtPositionForProximity(xLookAtPosition);

    if (bOk)
    {
        UpdateLookDirection(xLookAtPosition, fTolerance, bExit);
    }

    return bOk;
}
// match: 0x0148BA50
void Sniper2_Behaviour_BTA_LookAt::Deactivate()
{
    GetBrain().PopOwnerPhysicsObjectType();

    Axon_Behaviour::Deactivate();
}
// match: 0x0148BAE0
void Sniper2_Behaviour_BTA_LookAt::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    Asura_Vector_3 xLookAtPosition;

    float fTolerance;
    bool bExitOnAlignment;


    if (GetLookAtPosition(xLookAtPosition) && GetTolerance(fTolerance) && GetExitOnAlignment(bExitOnAlignment)) if (TestLookAtPositionForProximity(xLookAtPosition)) // RULE-EXCEPTION: R35, PDB L124 holds all four calls, yet a single && chain is one label short (match.exe --diff: CRC, $LN base +1)
    {
        UpdateLookDirection(xLookAtPosition, fTolerance, bExitOnAlignment);

        return;
    }
    SetInError(true);
    SetFinished(true);

}
// match: 0x0148BC80
// stop: incomplete: the two y-component copies compile to fld/fstp (12 bytes) where the target has a movss pair (16 bytes); no plain-copy spelling reproduces the target's SSE copy
bool Sniper2_Behaviour_BTA_LookAt::TestLookAtPositionForProximity(Asura_Vector_3 &xLookAtPosition) {
    Asura_Vector_3 xOwnerEyesPosition;
    GetProjectBrain().GetPosition(xOwnerEyesPosition, 0x2FBC62);

    if (m_bPositionTooClose)
    {
        if (xLookAtPosition.ApproximatelyEquals(m_xCachedPosition, 1.0e-6f))
        {
            xLookAtPosition = m_xProjectedPosition;
            return true;
        }
        else
        {
            m_xCachedPosition = xLookAtPosition;


            Asura_Vector_3 xFlattenedPosition(xLookAtPosition.x, xOwnerEyesPosition.y, xLookAtPosition.z);
            if ((xFlattenedPosition - xOwnerEyesPosition).MagnitudeSquared() >= dbg_fLookPosnTooCloseDistSq)
            {
                m_bPositionTooClose = false;
                m_xCachedPosition = Asura_Maths::ZeroVector3;
                m_xProjectedPosition = Asura_Maths::ZeroVector3;
            }
            else
            {
                Asura_Vector_3 xOutVector = xFlattenedPosition - xOwnerEyesPosition;
                if (xOutVector.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1.0e-6f))
                {
                    return false;
                }

                xOutVector.Normalise();
                xOutVector *= 2.0f;

                m_xProjectedPosition.x = xLookAtPosition.x + xOutVector.x;
                m_xProjectedPosition.y = xLookAtPosition.y;
                m_xProjectedPosition.z = xLookAtPosition.z + xOutVector.z;

                xLookAtPosition = m_xProjectedPosition;
            }
        }
    }
    else
    {

        Asura_Vector_3 xFlattenedPosition(xLookAtPosition.x, xOwnerEyesPosition.y, xLookAtPosition.z);
        if (dbg_fLookPosnTooCloseDistSq > (xFlattenedPosition - xOwnerEyesPosition).MagnitudeSquared())
        {
            m_xCachedPosition = xLookAtPosition;


            Asura_Vector_3 xOutVector = xFlattenedPosition - xOwnerEyesPosition;
            if (xOutVector.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1.0e-6f))
            {
                return false;
            }

            xOutVector.Normalise();
            xOutVector *= 2.0f;

            m_xProjectedPosition.x = xLookAtPosition.x + xOutVector.x;
            m_xProjectedPosition.y = xLookAtPosition.y;
            m_xProjectedPosition.z = xLookAtPosition.z + xOutVector.z;

            m_bPositionTooClose = true;

            xLookAtPosition = m_xProjectedPosition;
        }
    }

    return true;
}

