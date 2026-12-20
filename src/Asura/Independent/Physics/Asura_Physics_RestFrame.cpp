#include "Physics/Asura_Physics_RestFrame.h"
#include "Physics/Asura_Physics_RigidBody.h"

// data: 0x01BD17E0
Asura_Physics_RestFrame *Asura_Physics_RestFrame::s_pxHeadOfList = NULL;











// match: 0x0111C5E0
// Asura_Physics_RestFrame::Initialise
void Asura_Physics_RestFrame::Initialise()
{
    ASURA_ASSERT(s_pxHeadOfList == 0, "Code bug: Already been Initialised?");
    s_pxHeadOfList = NULL;
}
// match: 0x0111C690
// Asura_Physics_RestFrame::Reset
void Asura_Physics_RestFrame::Reset()
{
    Asura_Physics_RestFrame *pxRestFrame = s_pxHeadOfList;
    while (pxRestFrame != NULL)
    {
        Asura_Physics_RestFrame *pxNextRestFrame = pxRestFrame->m_pxNext;
        delete pxRestFrame;
        pxRestFrame = pxNextRestFrame;
    }
    s_pxHeadOfList = NULL;
}
// match: 0x0111C810
// Asura_Physics_RestFrame::Shutdown
void Asura_Physics_RestFrame::Shutdown()
{
    Reset();
}
// match: 0x0111C860
// Asura_Physics_RestFrame::UpdateAll
void Asura_Physics_RestFrame::UpdateAll()
{
    Asura_Physics_RestFrame **ppxNextRestFrame = &s_pxHeadOfList;
    while (*ppxNextRestFrame != NULL)
    {
        Asura_Physics_RestFrame *pxRestFrame = *ppxNextRestFrame;
        if (pxRestFrame->IsValid())
        {
            pxRestFrame->Update();
            ppxNextRestFrame = &pxRestFrame->m_pxNext;
        }
        else if (!pxRestFrame->IsUsed())
        {
            *ppxNextRestFrame = pxRestFrame->m_pxNext;
            delete pxRestFrame;
        }
        else
        {
            ppxNextRestFrame = &pxRestFrame->m_pxNext;
        }
    }
}










// match: 0x0111CA20
// Asura_Physics_RestFrame::Create
Asura_Physics_RestFrame *Asura_Physics_RestFrame::Create(const Asura_Physics_RigidBodyInstance *pxParent)
{
    Asura_Physics_RestFrame *pxFrame = new Asura_Physics_RestFrame;

    if (pxFrame == NULL)
    {
        ASURA_ASSERT(false, "Allocation failed");
        return NULL;
    }

    pxFrame->m_pxNext = s_pxHeadOfList;
    s_pxHeadOfList = pxFrame;

    pxFrame->m_uReferenceCount = 0;

    pxFrame->m_pxParentObject = pxParent;

    pxFrame->m_xLastPosition = pxParent->GetCentreOfMass();
    pxFrame->m_xLastOrientationTransposed = pxParent->GetOrientation();
    pxFrame->m_xLastOrientationTransposed.Transpose();

    return pxFrame;
}
// match: 0x0111CC30
// Asura_Physics_RestFrame::Destroy
void Asura_Physics_RestFrame::Destroy(Asura_Physics_RestFrame *pxRestFrame)
{
    if (pxRestFrame != NULL)
    {
        pxRestFrame->m_pxParentObject = NULL;
    }
}
// match: 0x0111CC80
// Asura_Physics_RestFrame::Link
void Asura_Physics_RestFrame::Link() { ++m_uReferenceCount; }


// match: 0x0111CCD0
// Asura_Physics_RestFrame::Unlink
void Asura_Physics_RestFrame::Unlink()
{
    if (m_uReferenceCount != 0)
    {
        --m_uReferenceCount;
    }
    else
    {
        ASURA_ASSERT(false, "Code bug: reference count already zero");
    }
}

// match: 0x0111CDA0
// Asura_Physics_RestFrame::SetParent
void Asura_Physics_RestFrame::SetParent(const Asura_Physics_RigidBodyInstance *pxParent)
{
    m_pxParentObject = pxParent;
}

// match: 0x0111CDF0
// Asura_Physics_RestFrame::TransformPosition
void Asura_Physics_RestFrame::TransformPosition(Asura_AVector3 &xPosition) const
{
    xPosition -= m_xLastPosition;
    xPosition = xPosition * m_xLastOrientationTransposed;
    xPosition = xPosition * m_xOrientation;
    xPosition += m_xPosition;
}

// match: 0x0111CEB0
// Asura_Physics_RestFrame::TransformOrientation
void Asura_Physics_RestFrame::TransformOrientation(Asura_AMatrix3x3 &xOrient) const
{
    xOrient = xOrient * m_xLastOrientationTransposed * m_xOrientation;
}

// match: 0x0111CF40
// Asura_Physics_RestFrame::Update
void Asura_Physics_RestFrame::Update()
{
    m_xLastPosition = m_xPosition;
    m_xPosition = m_pxParentObject->GetCentreOfMass();
    m_xLastOrientationTransposed = m_xOrientation;
    m_xLastOrientationTransposed.Transpose();
    m_xOrientation = m_pxParentObject->GetOrientation();
}

// match: 0x0111D000
// Asura_Physics_RestFrame::GetDisplacement
void Asura_Physics_RestFrame::GetDisplacement(Asura_Vector_3 &xDisplacement) const
{
    xDisplacement = m_xPosition - m_xLastPosition;
}
