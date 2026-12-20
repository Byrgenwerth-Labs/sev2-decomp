#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Core/Asura_Mempool.h"
#include "Debugging/Asura_DebugLineRender.h"
























// data: 0x01BD1490
Asura_Physics_CollisionFX_Report *Asura_Physics_CollisionFX_Report_System::s_pxFirstReport = NULL;
// match: 0x010EBB80
Asura_Physics_CollisionFX_Report::Asura_Physics_CollisionFX_Report()
    : m_xPosition(Asura_Maths::ZeroAVector3), m_xRelVelocity(Asura_Maths::ZeroAVector3), m_xNormal(0.0f, -1.0f, 0.0f), m_uEntity1Guid(999), m_uEntity2Guid(0), m_iEntity1PhysicsHandle(-1), m_iEntity2PhysicsHandle(-1), m_uEnvironmentFaceID(0), m_pxNext(NULL)
{
}



// data: 0x01BD1498


static Asura_ResizingMempool g_xCollisionFXReportPool(32, sizeof(Asura_Physics_CollisionFX_Report), __FILE__, __LINE__);


// match: 0x010EBCA0
void Asura_Physics_CollisionFX_Report_System::Initialise()
{
    s_pxFirstReport = NULL;
}
// match: 0x010EBCE0
void Asura_Physics_CollisionFX_Report_System::Reset()
{
    ClearAllReports();
}
// match: 0x010EBD30
void Asura_Physics_CollisionFX_Report_System::Shutdown()
{
    ClearAllReports();
}
// match: 0x010EBD80
void Asura_Physics_CollisionFX_Report_System::DebugRender()
{
    Asura_Physics_CollisionFX_Report_Iterator xIt;
    for (xIt.Start(); xIt.NotFinished(); xIt.Next())
    {
        const Asura_Physics_CollisionFX_Report *pxReport = xIt.GetCurrentReport();
        Asura_Vector_3 xStart(pxReport->GetPosition());
        Asura_Vector_3 xEnd(pxReport->GetPosition() + pxReport->GetRelVelocity());
        unsigned int uColour = 0x7F00FFFF;
        Asura_DebugLineRender::AddArrow(xStart, xEnd, uColour, 0.125f, 0.01f);
    }
}














// match: 0x010EBFC0
void Asura_Physics_CollisionFX_Report_System::AddReport(const Asura_AVector3 &xPosition, const Asura_AVector3 &xRelVelocity, const unsigned int uEntity1Guid, const int iPhysicsHandle1, const unsigned int uEntity2Guid, const int iPhysicsHandle2, const Asura_AVector3 &xCollisionAxis)
{
    Asura_Physics_CollisionFX_Report *pxReport = static_cast<Asura_Physics_CollisionFX_Report *>(g_xCollisionFXReportPool.Allocate());

    if (pxReport == NULL)
    {

        ASURA_ASSERT(pxReport, "Code bug: out of memory?");
        return;
    }

    pxReport->m_xPosition = xPosition;
    pxReport->m_xNormal = xCollisionAxis;
    pxReport->SetRelVelocity(xRelVelocity);
    pxReport->SetEntity1(uEntity1Guid, iPhysicsHandle1);
    pxReport->SetEntity2(uEntity2Guid, iPhysicsHandle2);
    pxReport->SetEnvironmentFaceID(0);
    pxReport->m_pxNext = s_pxFirstReport;
    s_pxFirstReport = pxReport;
}








// match: 0x010EC250
void Asura_Physics_CollisionFX_Report_System::AddReport(const Asura_AVector3 &xPosition, const Asura_AVector3 &xRelVelocity, const Asura_AVector3 &xNormal, const unsigned int uEntityGuid, const int iEntityPhysicsHandle, const unsigned int uEnvironmentFaceID)
{
    Asura_Physics_CollisionFX_Report *pxReport = static_cast<Asura_Physics_CollisionFX_Report *>(g_xCollisionFXReportPool.Allocate());

    if (pxReport == NULL)
    {

        ASURA_ASSERT(pxReport, "Code bug: out of memory?");
        return;
    }

    pxReport->m_xPosition = xPosition;
    pxReport->m_xNormal = xNormal;
    pxReport->SetRelVelocity(xRelVelocity);
    pxReport->SetEnvironmentCollision(uEntityGuid, iEntityPhysicsHandle, uEnvironmentFaceID);
    pxReport->m_pxNext = s_pxFirstReport;
    s_pxFirstReport = pxReport;
}





// match: 0x010EC3F0
void Asura_Physics_CollisionFX_Report_System::ClearAllReports()
{
    g_xCollisionFXReportPool.ForceReset();
    s_pxFirstReport = NULL;
}




// match: 0x010EC500
Asura_Physics_CollisionFX_Report_Iterator::Asura_Physics_CollisionFX_Report_Iterator()
{
    m_pxCurrent = NULL;
}

// match: 0x010EC550
void Asura_Physics_CollisionFX_Report_Iterator::Start()
{
    m_pxCurrent = Asura_Physics_CollisionFX_Report_System::GetFirstReport();
}

// match: 0x010EC5F0
bool Asura_Physics_CollisionFX_Report_Iterator::NotFinished()
{
    return m_pxCurrent != NULL;
}

// match: 0x010EC640
void Asura_Physics_CollisionFX_Report_Iterator::Next()
{
    if (m_pxCurrent != NULL)
    {
        m_pxCurrent = m_pxCurrent->GetNext();
    }
}

// match: 0x010EC6F0
const Asura_Physics_CollisionFX_Report *Asura_Physics_CollisionFX_Report_Iterator::GetCurrentReport()
{
    return m_pxCurrent;
}
