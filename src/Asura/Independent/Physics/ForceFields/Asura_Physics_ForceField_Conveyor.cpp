#include "Physics/ForceFields/Asura_Physics_ForceField_Conveyor.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Core/Asura_Timers.h"

















// match: 0x0113AA40
// Asura_Physics_ForceField_Conveyor::Asura_Physics_ForceField_Conveyor
Asura_Physics_ForceField_Conveyor::Asura_Physics_ForceField_Conveyor(const Asura_AVector3 &xVelocity, const Asura_OBB &xVolume)
    : m_xOBB(xVolume)
    , m_xVelocity(xVelocity)
{
}
// match: 0x0113ABB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Physics_ForceField_Conveyor::Update
void Asura_Physics_ForceField_Conveyor::Update()
{
    Asura_Physics_Broadphase_Query xQuery;
    Asura_Bounding_Box xAABB;
    m_xOBB.CalculateEnclosingAABB(xAABB);
    xQuery.MakeQuery(xAABB, false, false, true, true);
    Asura_AVector3 xDisp = m_xVelocity * Asura_Physics_System::GetTimeSlice();
    for (const Asura_Physics_Broadphase_Entry *pxEntry = xQuery.GetFirstEntry(); pxEntry != NULL; pxEntry = pxEntry->GetNextEntry())
    {
        Asura_Physics_RigidBodyInstance *pxBody = pxEntry->GetInstance();
        Asura_OBB xBodyOBB(pxBody->GetHalfExtents(), pxBody->GetCollisionMeshCentre(), pxBody->GetOrientation());
        if (xBodyOBB.Intersects(m_xOBB))
        {
            pxBody->SetPosition(pxBody->GetRenderingPosition() + xDisp);
            pxBody->WakeUp();
        }
    }
}

// match: 0x0113ADB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Physics_ForceField_Conveyor::DebugRender
void Asura_Physics_ForceField_Conveyor::DebugRender()
{
    Asura_Bounding_Box xAABB;
    xAABB.MinX = -m_xOBB.GetHalfExtentX();
    xAABB.MaxX = m_xOBB.GetHalfExtentX();
    xAABB.MinY = -m_xOBB.GetHalfExtentY();
    xAABB.MaxY = m_xOBB.GetHalfExtentY();
    xAABB.MinZ = -m_xOBB.GetHalfExtentZ();
    xAABB.MaxZ = m_xOBB.GetHalfExtentZ();
    Asura_Vector_3 xCentre(m_xOBB.GetCentre());
    Asura_Matrix_3x3 xOrient;
    m_xOBB.GetOrientation().ToMat3(xOrient);
    Asura_DebugLineRender::AddBoundingBox(xAABB, xCentre, xOrient, 0xFFFF0000);

    Asura_RandomGenerator xRandom(0);
    float fLineLength = 0.1f;
    unsigned int uNumberOfLines = 100;
    Asura_AVector3 xOffset = m_xVelocity * Asura_Timers::GetLocalScaledTime() * 0.5f;
    xOffset = m_xOBB.GetOrientation().ApplyTranspose(xOffset);
    Asura_AVector3 xHalfExtents = m_xOBB.GetHalfExtents();
    Asura_Vector_3 xLineOffset(m_xVelocity);
    xLineOffset.Normalise();
    xLineOffset *= fLineLength;

    for (unsigned int u = 0; u < uNumberOfLines; ++u)
    {
        float fX = xRandom.GetFloat() * m_xOBB.GetHalfExtentX() + xOffset.GetX();
        float fY = xRandom.GetFloat() * m_xOBB.GetHalfExtentY() + xOffset.GetY();
        float fZ = xRandom.GetFloat() * m_xOBB.GetHalfExtentZ() + xOffset.GetZ();
        fX = Asura_Maths::FloatMod(fX, m_xOBB.GetHalfExtentX());
        fY = Asura_Maths::FloatMod(fY, m_xOBB.GetHalfExtentY());
        fZ = Asura_Maths::FloatMod(fZ, m_xOBB.GetHalfExtentZ());
        if (fX < 0.0f)
        {
            fX += m_xOBB.GetHalfExtentX();
        }
        if (fY < 0.0f)
        {
            fY += m_xOBB.GetHalfExtentY();
        }
        if (fZ < 0.0f)
        {
            fZ += m_xOBB.GetHalfExtentZ();
        }
        Asura_AVector3 xPointInBox(fX, fY, fZ);
        xPointInBox = xPointInBox * 2.0f - xHalfExtents;
        xPointInBox = xPointInBox * m_xOBB.GetOrientation() + m_xOBB.GetCentre();
        Asura_Vector_3 xStart(xPointInBox);
        unsigned int uColour = xRandom.GetIntU() | 0xFF000000;
        Asura_DebugLineRender::AddLine(xStart, xStart + xLineOffset, uColour);
    }
}

// match: 0x0113B660
// Asura_Physics_ForceField_Conveyor::GetOBB
const Asura_OBB &Asura_Physics_ForceField_Conveyor::GetOBB() const
{
    return m_xOBB;
}

// match: 0x0113B6A0
// Asura_Physics_ForceField_Conveyor::GetVelocity
const Asura_AVector3 &Asura_Physics_ForceField_Conveyor::GetVelocity() const
{
    return m_xVelocity;
}

// match: 0x0113B6E0
// Asura_Physics_ForceField_Conveyor::SetOBB
void Asura_Physics_ForceField_Conveyor::SetOBB(const Asura_OBB &xVolume)
{
    m_xOBB = xVolume;
}

// match: 0x0113B740
// Asura_Physics_ForceField_Conveyor::SetVelocity
void Asura_Physics_ForceField_Conveyor::SetVelocity(const Asura_AVector3 &xVelocity)
{
    m_xVelocity = xVelocity;
}
