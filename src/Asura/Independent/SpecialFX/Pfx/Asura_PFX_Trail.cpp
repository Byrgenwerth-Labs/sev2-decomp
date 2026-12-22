#include "SpecialFX/Pfx/Asura_PFX_Trail.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Spline.h"
#include "Core/Asura_Timers.h"
#include "SpecialFX/Pfx/Asura_PFX_Effect.h"
#include "SpecialFX/Pfx/Asura_PFX_RenderQueue.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Template_Storage.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"

// data: 0x01BF1B88
unsigned int Asura_PFX_Trail::s_uNumTrailElementsRendered = 0u;

// match: 0x01211D00
Asura_PFX_Trail::Asura_PFX_Trail(const Asura_PFX_Trail_Template *pxTemplate)
    : m_fAge(0.0f), m_fReleaseTimer(0.0f), m_fAlpha(1.0f), m_pxTemplate(pxTemplate), m_xElements(0u, ASURA_ALIGN_8_BYTE)
{
    if (m_pxTemplate == NULL) return;
    unsigned int uNumElements = 0u;
    if (m_pxTemplate->m_bUseLength)
        uNumElements = Asura_Maths::FloatToInt_Ceil(m_pxTemplate->m_fTotalLength / m_pxTemplate->m_fSegmentLength) + 1;
    else
        uNumElements = Asura_Maths::FloatToInt_Ceil(pxTemplate->m_fReleaseRate * pxTemplate->m_fElementDuration) + 1;
    m_xElements.Create(uNumElements, ASURA_ALIGN_16_BYTE);
    m_pPlatformRenderData = NULL;
}
// match: 0x01211F50
Asura_PFX_Trail::~Asura_PFX_Trail() {}





























// match: 0x01211FB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_PFX_Trail::InitialiseFromSpline(const Asura_Spline<Asura_Vector_3> *pxSpline)
{
    ASURA_ASSERT(pxSpline, "Missing spline");
    if (pxSpline == NULL)
    {
        return;
    }
    ASURA_ASSERT(m_pxTemplate, "Missing trail template");
    if (m_pxTemplate == NULL) return;
    const float fSplineLength = pxSpline->GetTotalLength();
    const float fSegmentLength = m_pxTemplate->m_fSegmentLength;
    const unsigned int uNumElements = Asura_Maths::FloatToInt_Ceil(fSplineLength / fSegmentLength) + 1;
    m_xElements.Destroy();
    m_xElements.Create(uNumElements, ASURA_ALIGN_16_BYTE);
    for (unsigned int u = 0u; u < uNumElements; ++u)
    {
        Asura_Vector_3 xPos;
        const float fDistance = u * fSegmentLength;
        pxSpline->GetPositionFromDistance(fDistance, xPos);
        if (m_pxTemplate->m_bUseInitialOffset)
        {
            const float fOffsetDistance = Asura_Maths::FloatMod(fDistance * m_pxTemplate->m_fInitialOffsetFrequency, 1.0f);
            Asura_Vector_3 xOffset = m_pxTemplate->m_xInitialOffsetGraph.GetValueAtTime_Discrete(fOffsetDistance);
            Asura_Vector_3 xTangent;
            pxSpline->GetTangentFromDistance(fDistance, xTangent);
            Asura_Matrix_3x3 xOri;
            Asura_Maths::OrientationFromDirection(xOri, xTangent);
            xPos += xOffset * xOri;
        }
        AddElement(Asura_AVector3(xPos), Asura_Maths::ZeroAVector3);
    }
    if (fSplineLength > fSegmentLength) m_fReleaseTimer = 0.0f;
    else m_fReleaseTimer = fSplineLength / fSegmentLength;
}











// match: 0x012124D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_PFX_Trail::InitialiseFromRay(const Asura_AVector3 &xStartPos, const Asura_AVector3 &xDir, const float fLength)
{
    ASURA_ASSERT(m_pxTemplate, "Missing trail template");
    if (m_pxTemplate == NULL) return;
    const float fSegmentLength = m_pxTemplate->m_fSegmentLength;
    const unsigned int uNumElements = Asura_Maths::FloatToInt_Ceil(fLength / fSegmentLength) + 1;
    m_xElements.Destroy();
    m_xElements.Create(uNumElements, ASURA_ALIGN_16_BYTE);
    Asura_Matrix_3x3 xOri;
    Asura_Maths::OrientationFromDirection(xOri, Asura_Vector_3(xDir));
    for (unsigned int u = 0u; u < uNumElements; ++u)
    {
        const float fDistance = u * fSegmentLength;
        Asura_AVector3 xPos = xStartPos + xDir * Asura_Maths::Min<float>(fDistance, fLength);
        if (m_pxTemplate->m_bUseInitialOffset)
        {
            const float fOffsetDistance = Asura_Maths::FloatMod(fDistance * m_pxTemplate->m_fInitialOffsetFrequency, 1.0f);
            Asura_AVector3 xOffset(m_pxTemplate->m_xInitialOffsetGraph.GetValueAtTime_Discrete(fOffsetDistance));
            xPos += xOffset * xOri;
        }
        AddElement(xPos, Asura_Maths::ZeroAVector3);
    }
    if (fLength > fSegmentLength) m_fReleaseTimer = 0.0f;
    else m_fReleaseTimer = fLength / fSegmentLength;
}

// match: 0x01212830
void Asura_PFX_Trail::Update(const bool bShouldAge)
{
    if (bShouldAge && m_pxTemplate->m_fTrailDuration > 0.0f)
        m_fAge += Asura_Timers::GetGameTimeSlice() / m_pxTemplate->m_fTrailDuration;
}
// match: 0x012128C0
bool Asura_PFX_Trail::IsFinished() const { return m_fAge > 1.0f; }















// match: 0x01212930
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_PFX_Trail::UpdatePosition(const Asura_AVector3 &xPos, const Asura_Matrix_3x3 *pxOri)
{
    Asura_AVector3 xDir = Asura_Maths::ZeroAVector3;
    if (!m_pxTemplate->m_bCameraFacing && pxOri != NULL)
    {
        xDir = Asura_AVector3(pxOri->GetColumn1());
    }

    const unsigned int uNumElements = m_xElements.GetCount();
    if (uNumElements <= 1u)
    {
        if (uNumElements != 0u)
        {
            if (m_pxTemplate->m_bUseLength)
            {
                const Asura_PFX_Trail_Element *pxPrevElement = m_xElements.Peek(0u);
                Asura_AVector3 xDelta = (pxPrevElement != NULL) ? (pxPrevElement->m_xPosition - xPos) : Asura_Maths::ZeroAVector3;
                const float fDistanceSquared = xDelta.MagnitudeSquared();
                if (fDistanceSquared <= 0.0f)
                {
                    return;
                }
                else
                {
                    const float fDistance = Asura_Maths::Sqrt(fDistanceSquared);
                    m_fReleaseTimer = fDistance / m_pxTemplate->m_fSegmentLength;
                }
            }
            else
            {
                const float fGameTimeSlice = Asura_Timers::GetGameTimeSlice();
                m_fReleaseTimer += fGameTimeSlice * m_pxTemplate->m_fReleaseRate;
            }
        }
        AddElement(xPos, xDir);
        return;
    }

    const Asura_PFX_Trail_Element *pxPrevElement = m_xElements.Peek(uNumElements - 2);


    ASURA_ASSERT(pxPrevElement, "Should always have trail element at this point");
    Asura_AVector3 xDelta = (pxPrevElement != NULL) ? (pxPrevElement->m_xPosition - xPos) : Asura_Maths::ZeroAVector3;

    Asura_HermiteSpline xSpline;
    Asura_HermiteSpline *pxSpline = NULL;
    if (m_pxTemplate->m_bSmoothing)
    {
        Asura_AVector3 xPrevDelta = Asura_Maths::ZeroAVector3;
        if (uNumElements > 2u)
        {
            const Asura_PFX_Trail_Element *pxPrevPrevElement = m_xElements.Peek(uNumElements - 3);
            xPrevDelta = pxPrevPrevElement->m_xPosition - pxPrevElement->m_xPosition;
            if (xPrevDelta.MagnitudeSquared() > 0.0f)
            {
                xPrevDelta.Normalise();
                xPrevDelta *= xDelta.Magnitude();
            }
        }
        xSpline.Recalculate(Asura_Vector_3(xPos), Asura_Vector_3(pxPrevElement->m_xPosition), Asura_Vector_3(xDelta), Asura_Vector_3(xPrevDelta));
        pxSpline = &xSpline;
    }

    if (m_pxTemplate->m_bUseLength)
    {
        const float fDistanceToPrev = xDelta.Magnitude();
        float fDistance = fDistanceToPrev;
        if (fDistance > m_pxTemplate->m_fSegmentLength)
        {
            const float fOneOverDistanceToPrev = 1.0f / fDistanceToPrev;
            while (fDistance > m_pxTemplate->m_fSegmentLength)
            {
                fDistance -= m_pxTemplate->m_fSegmentLength;
                const float fProportionToPrevElement = fDistance * fOneOverDistanceToPrev;
                InsertElement(xPos, xDelta, xDir, pxPrevElement->m_xDirection, fProportionToPrevElement, pxSpline);
            }
        }
        m_fReleaseTimer = fDistance / m_pxTemplate->m_fSegmentLength;
    }
    else
    {
        const float fGameTimeSlice = Asura_Timers::GetGameTimeSlice();
        m_fReleaseTimer += fGameTimeSlice * m_pxTemplate->m_fReleaseRate;
        if (m_fReleaseTimer >= 1.0f)
        {
            const float fOneOverPrevElementAge = 1.0f / m_fReleaseTimer;
            while (m_fReleaseTimer > 1.0f)
            {
                m_fReleaseTimer -= 1.0f;
                const float fProportionToPrevElement = m_fReleaseTimer * fOneOverPrevElementAge;
                InsertElement(xPos, xDelta, xDir, pxPrevElement->m_xDirection, fProportionToPrevElement, pxSpline);
            }
        }
    }

    Asura_PFX_Trail_Element *pxLastElement = GetLastElement();
    if (pxLastElement != NULL)
    {
        pxLastElement->m_xPosition = xPos;
        pxLastElement->m_xDirection = xDir;
    }
}

// match: 0x012131B0
// Asura_PFX_Trail::InsertElement
void Asura_PFX_Trail::InsertElement(const Asura_AVector3 &xPos, const Asura_AVector3 &xDelta, const Asura_AVector3 &xDir, const Asura_AVector3 &xPrevDir, const float fProportion, const Asura_HermiteSpline *pxSpline)
{
    Asura_AVector3 xSpawnPos;
    if (pxSpline != NULL)
    {
        Asura_Vector_3 xSplinePos;
        pxSpline->GetPosition(fProportion, xSplinePos);
        xSpawnPos = xSplinePos;
    }
    else
    {
        xSpawnPos = xPos + xDelta * fProportion;
    }

    Asura_AVector3 xSpawnDir = Asura_Maths::ZeroAVector3;
    if (!m_pxTemplate->m_bCameraFacing)
    {
        xSpawnDir.Lerp(xDir, xPrevDir, fProportion);
        xSpawnDir.Normalise();
    }

    Asura_PFX_Trail_Element *pxLastElement = GetLastElement();
    if (pxLastElement != NULL)
    {
        pxLastElement->m_xPosition = xSpawnPos;
        pxLastElement->m_xDirection = xSpawnDir;
    }

    m_xElements.Alloc_Overwrite();
}

// match: 0x012133B0
// Asura_PFX_Trail::Reset
void Asura_PFX_Trail::Reset(const Asura_AVector3 &xStartPos, const Asura_AVector3 &xDir)
{
    m_fAge = 0.0f;
    m_fReleaseTimer = 0.0f;
    m_xElements.Reset();
    AddElement(xStartPos, xDir);
}

// match: 0x01213440
void Asura_PFX_Trail::Restart()
{
    m_fAge = 0.0f;
}
















// match: 0x01213490
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void *Asura_PFX_Trail::PrepareRenderData(const unsigned int uCameraFlags, ASURA_PFX_RENDER_TYPE eRenderType, void *pUser, Asura_AVector3 &xCameraPos, void *(__cdecl *AllocateCallback)(void *, unsigned int, unsigned int), void (__cdecl *AddTrailVerticesCallback)(void *, const Asura_AVector3 &, Asura_AVector3 &, const float, const float)) const
{
    const Asura_RingBuffer<Asura_PFX_Trail_Element, 0> &xElements = GetElements();
    const unsigned int uNumElements = xElements.GetCount();
    if (uNumElements <= 1u)
    {
        return NULL;
    }
    if (m_pxTemplate == NULL)
    {
        return NULL;
    }

    void *pRenderData = AllocateCallback(pUser, uNumElements * 2, uCameraFlags);
    if (pRenderData == NULL)
    {
        return NULL;
    }

    const float fNumSegments = (uNumElements - 2) + GetReleaseTimer();




    ASURA_ASSERT(fNumSegments > 0.f, "We should always have a non-zero release timer and/or more than two elements");
    const float fProportionalDistBetweenSegments = 1.0f / Asura_Maths::Max<float>(0.0001f, fNumSegments);
    const float fProportionalDistOffset = GetReleaseTimer() / (uNumElements - 1);
    const float fDistBetweenSegments = 1.0f / Asura_Maths::Max<unsigned int>(xElements.GetCapacity() - 2, 1u);
    const float fDistOffset = GetReleaseTimer() * fDistBetweenSegments;
    const float fTurbulenceTime = m_pxTemplate->m_fTurbulenceTimeScale * Asura_Timers::GetLocalScaledTime();
    const bool bUniform = m_pxTemplate->m_bUniform;
    const bool bProportionalMovement = m_pxTemplate->m_bProportionalMovement;
    const float fTrailAge = GetAge();

    for (int iCam = 0; iCam < Asura_Camera::GetNumberOfCameras(); ++iCam)
    {
        if ((uCameraFlags & (1 << iCam)) == 0)
        {
            continue;
        }
        if (!Asura_Camera::IsCameraActive(iCam))
        {
            continue;
        }

        const Asura_CameraData &xCameraData = Asura_Camera::GetCameraData(iCam);
        xCameraPos = xCameraData.m_xPosition;

        Asura_AVector3 xSkyboxOffset;
        if (eRenderType == ASURA_PFX_RENDER_SKYBOX)
        {
            xSkyboxOffset = xCameraPos;
        }
        else
        {
            xSkyboxOffset.Zero();
        }

        const Asura_PFX_Trail_Element *pxCurrElement = xElements.Peek(0u);
        const Asura_PFX_Trail_Element *pxNextElement = xElements.Peek(1u);
        Asura_AVector3 xPrevPos;
        Asura_AVector3 xCurrPos = pxCurrElement->m_xPosition;
        Asura_AVector3 xNextPos = pxNextElement->m_xPosition;

        float fCurrDist = (uNumElements - 2) * fDistBetweenSegments + fDistOffset;
        if (fCurrDist > 1.0f)
        {
            const float fProportionPastEnd = fCurrDist - 1.0f;
            fCurrDist = 1.0f;
            xCurrPos.Lerp(xNextPos, fProportionPastEnd / fDistBetweenSegments);
        }

        float fDistForPosition;
        if (bProportionalMovement)
        {
            fDistForPosition = 1.0f;
        }
        else if (bUniform)
        {
            fDistForPosition = fTrailAge;
        }
        else
        {
            fDistForPosition = fCurrDist;
        }
        Asura_PFX_Effect::CalculateTrailElementPosition(xCurrPos, fDistForPosition, fTurbulenceTime, m_pxTemplate, xSkyboxOffset);

        float fNextDist = 0.0f;
        if (uNumElements > 2u)
        {
            fNextDist = (uNumElements - 3) * fDistBetweenSegments + fDistOffset;
        }

        if (bProportionalMovement)
        {
            if (uNumElements > 2u)
            {
                fDistForPosition = (uNumElements - 3) * fProportionalDistBetweenSegments + fProportionalDistOffset;
            }
            else
            {
                fDistForPosition = 0.0f;
            }
        }
        else if (bUniform)
        {
            fDistForPosition = fTrailAge;
        }
        else
        {
            fDistForPosition = fNextDist;
        }
        Asura_PFX_Effect::CalculateTrailElementPosition(xNextPos, fDistForPosition, fTurbulenceTime, m_pxTemplate, xSkyboxOffset);

        Asura_AVector3 xAxis = m_pxTemplate->m_bCameraFacing ? (xNextPos - xCurrPos) : pxCurrElement->m_xDirection;
        AddTrailVerticesCallback(pUser, xCurrPos, xAxis, fCurrDist, fTrailAge);

        for (unsigned int u = 1u; u < uNumElements - 1; ++u)
        {
            pxCurrElement = pxNextElement;
            xPrevPos = xCurrPos;
            xCurrPos = xNextPos;
            fCurrDist = fNextDist;
            pxNextElement = xElements.Peek(u + 1);
            xNextPos = pxNextElement->m_xPosition;

            if (u < uNumElements - 2)
            {
                fNextDist = (uNumElements - u - 3) * fDistBetweenSegments + fDistOffset;
                if (bProportionalMovement)
                {
                    fDistForPosition = (uNumElements - u - 3) * fProportionalDistBetweenSegments + fProportionalDistOffset;
                }
                else if (bUniform)
                {
                    fDistForPosition = fTrailAge;
                }
                else
                {
                    fDistForPosition = fNextDist;
                }
            }
            else
            {
                fNextDist = 0.0f;
                fDistForPosition = 0.0f;
            }
            Asura_PFX_Effect::CalculateTrailElementPosition(xNextPos, fDistForPosition, fTurbulenceTime, m_pxTemplate, xSkyboxOffset);

            xAxis = m_pxTemplate->m_bCameraFacing ? (xNextPos - xPrevPos) : pxCurrElement->m_xDirection;
            AddTrailVerticesCallback(pUser, xCurrPos, xAxis, fCurrDist, fTrailAge);
        }

        pxCurrElement = pxNextElement;
        xPrevPos = xCurrPos;
        xCurrPos = xNextPos;
        xAxis = m_pxTemplate->m_bCameraFacing ? (xCurrPos - xPrevPos) : pxCurrElement->m_xDirection;
        AddTrailVerticesCallback(pUser, xCurrPos, xAxis, 0.0f, fTrailAge);
    }

    return pRenderData;
}


// match: 0x01214110
// Asura_PFX_Trail::AddElement
void Asura_PFX_Trail::AddElement(const Asura_AVector3 &xPos, const Asura_AVector3 &xDir)
{
    Asura_PFX_Trail_Element *pxNewElement = m_xElements.Alloc_Overwrite();
    if (pxNewElement == NULL)
    {
        return;
    }
    Asura_PFX_Trail_Element &xNewElement = *pxNewElement;
    xNewElement.m_xPosition = xPos;
    xNewElement.m_xDirection = xDir;
}

// match: 0x012141A0
// Asura_PFX_Trail::GetLastElement
Asura_PFX_Trail_Element *Asura_PFX_Trail::GetLastElement()
{
    const unsigned int uNumElements = m_xElements.GetCount();
    Asura_PFX_Trail_Element *pxLastElement = (uNumElements != 0u) ? m_xElements.Peek(uNumElements - 1) : NULL;
    return pxLastElement;
}

// match: 0x01214240
// Asura_PFX_Trail::Teleport
void Asura_PFX_Trail::Teleport(const Asura_AVector3 &xDelta)
{
    const unsigned int uNumElements = m_xElements.GetCount();
    for (unsigned int u = 0u; u < uNumElements; ++u)
    {
        m_xElements.Peek(u)->m_xPosition += xDelta;
    }
}



// match: 0x012142E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_PFX_Trail::SetPath
void Asura_PFX_Trail::SetPath(const Asura_Vector_3 *pxPositions, const unsigned int uNumPositions, const Asura_Vector_3 *pxDirections)
{
    ASURA_ASSERT(uNumPositions <= m_xElements.GetCapacity(), "Too many positions passed to SetPath");
    const unsigned int uNumPositionsToCopy = Asura_Maths::Min<unsigned int>(uNumPositions, m_xElements.GetCapacity());
    m_xElements.Reset();
    for (unsigned int u = 0u; u < uNumPositionsToCopy; ++u)
    {
        AddElement(Asura_AVector3(pxPositions[u]), (pxDirections != NULL) ? Asura_AVector3(pxDirections[u]) : Asura_Maths::ZeroAVector3);
    }
    m_fReleaseTimer = 1.0f;
}


// match: 0x01214490
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_PFX_Trail_Source::Asura_PFX_Trail_Source(Asura_PFX_Effect *pxEffect, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xDirection, unsigned int uTemplateNameHash)
    : Asura_PFX_Source(pxEffect, xPosition, xDirection, uTemplateNameHash), m_ppxTrails(NULL), m_uNumTrails(0u), m_uNumActiveTrails(0u), m_bSpawningFromParticles(false), m_bSpawnedFromSpline(false), m_bSetExternally(false), m_pxTemplate(NULL)
{









    ASURA_ASSERT(pxEffect, "No parent effect given for source");
    const Asura_PFX_Trail_Template *pxTemplate = Asura_PFX_TemplateStorage<Asura_PFX_Trail_Template, 6>::GetTemplateByHash(uTemplateNameHash, true);


    ASURA_ASSERTF(pxTemplate, "No template for source '0x%x'", uTemplateNameHash);
    if (pxTemplate == NULL) return;
    m_pxTemplate = pxTemplate;
    SetMaxTrails(1u);
    m_uNumActiveTrails = 1u;
    m_ppxTrails[0]->Reset(Asura_AVector3(xPosition), Asura_AVector3(xDirection.GetColumn1()));
}

// match: 0x012147B0
Asura_PFX_Trail_Source::~Asura_PFX_Trail_Source() { DeleteTrails(); }

// match: 0x01214820
void Asura_PFX_Trail_Source::ClaimPlatformRenderdata(unsigned int uIndex)
{
    const unsigned int uCameraFlags = m_pxEffect->GetCameraFlags();
    const Asura_RGBA &xLightColour = m_pxEffect->GetLightingColour();
    ASURA_PFX_RENDER_TYPE eRenderType = m_pxEffect->GetRenderType();
    Asura_PFX_Trail *pxTrail = m_ppxTrails[uIndex];
    if (pxTrail != NULL)
    {
        unsigned int uNumElements = pxTrail->GetElements().GetCount();
        if (uNumElements <= 1u) { pxTrail->SetPlatformRenderData(NULL); return; }
        if (uCameraFlags == 0u) { pxTrail->SetPlatformRenderData(NULL); return; }
        pxTrail->Platform_PrepareRenderData(uCameraFlags, eRenderType, xLightColour);
    }
}





















// match: 0x012149C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_PFX_Trail_Source::Update(bool bVisible, const Asura_Spline<Asura_Vector_3> *pxSpline)
{
    const Asura_PFX_Trail_Template *pxTemplate = GetTrailTemplate();
    if (pxTemplate == NULL)
    {
        return;
    }

    if (!m_bSpawnedFromSpline && !m_bSpawningFromParticles && !m_bSetExternally)
    {
        ASURA_ASSERT(m_uNumTrails == 1, "Unexpected number of trails");
        if (pxSpline != NULL)
        {
            m_ppxTrails[0]->InitialiseFromSpline(pxSpline);
            m_bSpawnedFromSpline = true;
        }
        else if (pxTemplate->m_bInstant)
        {
            m_ppxTrails[0]->InitialiseFromRay(Asura_AVector3(m_xPosition), Asura_AVector3(m_xDirection.GetColumn2()), pxTemplate->m_fTotalLength);
            m_bSpawnedFromSpline = true;
        }
        else if (m_uNumActiveTrails != 0u)
        {
            m_ppxTrails[0]->UpdatePosition(Asura_AVector3(m_xPosition), &m_xDirection);
        }
    }

    unsigned int u = 0u;
    while (u < m_uNumActiveTrails)
    {
        bool bShouldAge = true;
        if (pxTemplate->m_bDontAgeWhileActive)
        {
            bShouldAge = m_pxEffect->GetState() != 0;
        }
        m_ppxTrails[u]->Update(bShouldAge);
        if (m_bSpawningFromParticles)
        {
            ++u;
        }
        else if (m_ppxTrails[u]->IsFinished())
        {
            RemoveTrail(u);
        }
        else
        {
            ClaimPlatformRenderdata(u);
            ++u;
        }
    }
}

// match: 0x01214C90
// Asura_PFX_Trail_Source::Render
void Asura_PFX_Trail_Source::Render()
{
    for (unsigned int u = 0u; u < m_uNumActiveTrails; ++u)
    {
        m_pxEffect->RenderTrail(m_ppxTrails[u]);
        m_ppxTrails[u]->SetPlatformRenderData(NULL);
    }
}

// match: 0x01214D40
// Asura_PFX_Trail_Source::SetAlpha
void Asura_PFX_Trail_Source::SetAlpha(float fAlpha)
{
    for (unsigned int u = 0u; u < m_uNumActiveTrails; ++u)
    {
        m_ppxTrails[u]->SetAlpha(fAlpha);
    }
}

// match: 0x01214E20
// Asura_PFX_Trail_Source::Stop
void Asura_PFX_Trail_Source::Stop(bool bImmediate)
{
    const Asura_PFX_Trail_Template *pxTemplate = GetTrailTemplate();
    if (pxTemplate != NULL && pxTemplate->m_bStopInstantly)
    {
        bImmediate = true;
    }
    if (bImmediate)
    {
        RemoveAllTrails();
    }
}
// match: 0x01214EB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_PFX_Trail_Source::Restart
void Asura_PFX_Trail_Source::Restart() {
    if (!GetTrailTemplate())
    {
        return;
    }
    if (!m_bSpawningFromParticles)
    {
        ASURA_ASSERT(m_uNumTrails == 1, "Unexpected number of trails");
        if (m_uNumActiveTrails != 0u)
        {
            m_ppxTrails[0]->Restart();
            return;
        }
        m_bSpawnedFromSpline = false;
        m_uNumActiveTrails = 1u;
        m_ppxTrails[0]->Reset(Asura_AVector3(m_xPosition), Asura_AVector3(m_xDirection.GetColumn1()));
    }
}

// match: 0x01215010
// Asura_PFX_Trail_Source::ExpandBoundingBox
void Asura_PFX_Trail_Source::ExpandBoundingBox(Asura_Bounding_Box &xOutputBB, const float fEffectLifeTime) const
{
    const Asura_PFX_Trail_Template *pxTemplate = GetTrailTemplate();
    if (pxTemplate == NULL)
    {
        return;
    }

    Asura_Bounding_Box xSourceBB;
    xSourceBB.Zero();

    if (pxTemplate->m_bInstant)
    {
        if (pxTemplate->m_bUseInitialOffset)
        {
            const Asura_Graph<Asura_Vector_3> &xGraph = pxTemplate->m_xInitialOffsetGraph;
            Asura_Vector_3 xOffsetMin(Asura_Maths::ZeroVector3);
            Asura_Vector_3 xOffsetMax(Asura_Maths::ZeroVector3);
            for (unsigned int u = 0u; u < xGraph.GetNumDiscreteSamples(); ++u)
            {
                Asura_Vector_3 xOffset = xGraph.GetDiscreteSample(u);
                xSourceBB.MinX = Asura_Maths::Min<float>(xSourceBB.MinX, xOffset.x);
                xSourceBB.MaxX = Asura_Maths::Max<float>(xSourceBB.MaxX, xOffset.x);
                xSourceBB.MinY = Asura_Maths::Min<float>(xSourceBB.MinY, xOffset.y);
                xSourceBB.MaxY = Asura_Maths::Max<float>(xSourceBB.MaxY, xOffset.y);
                xSourceBB.MinZ = Asura_Maths::Min<float>(xSourceBB.MinZ, xOffset.z);
                xSourceBB.MaxZ = Asura_Maths::Max<float>(xSourceBB.MaxZ, xOffset.z);
            }
        }
        xSourceBB.MaxZ += pxTemplate->m_fTotalLength;
    }

    if (pxTemplate->m_bUseGravity)
    {
        const float fMaxOffset = pxTemplate->m_xGravityStrength.GetMaxDiscreteValue(1.0f);
        xSourceBB.Set(pxTemplate->m_xGravityDirection * fMaxOffset);
    }

    if (pxTemplate->m_bUseTurbulence)
    {
        const float fMaxOffset = pxTemplate->m_xTurbulenceStrength.GetMaxDiscreteValue(1.0f);
        xSourceBB.Grow(fMaxOffset);
    }

    const float fMaxWidth = pxTemplate->m_xWidth.GetMaxDiscreteValue(1.0f);
    xSourceBB.Grow(fMaxWidth * 0.5f);

    if (pxTemplate->m_bInstant)
    {
        xSourceBB.FromOBB(xSourceBB, m_xDirection, false);
    }

    xSourceBB.Displace(m_xPosition);
    xOutputBB.Set(xSourceBB);
}

// match: 0x012153B0
bool Asura_PFX_Trail_Source::IsRunning() const { return m_uNumActiveTrails > 0u; }
// match: 0x01215400
void Asura_PFX_Trail_Source::SetAge(const float fAgeInSeconds) {}
// match: 0x01215440
void Asura_PFX_Trail_Source::SetPosAndOri(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 *pxOri, const bool bForceMoveParticles)
{
    if (!GetTrailTemplate()) return;
    if (bForceMoveParticles)
    {
        Asura_AVector3 xDelta(xPos - m_xPosition);
        for (unsigned int u = 0u; u < m_uNumActiveTrails; ++u) m_ppxTrails[u]->Teleport(xDelta);
    }
    m_xPosition = xPos;
    if (pxOri != NULL) m_xDirection = *pxOri;
}














// match: 0x01215580
void Asura_PFX_Trail_Source::SetMaxTrails(unsigned int uNumTrails)
{
    DeleteTrails();
    const Asura_PFX_Trail_Template *pxTemplate = GetTrailTemplate();
    m_ppxTrails = new Asura_PFX_Trail *[uNumTrails];
    for (unsigned int u = 0u; u < uNumTrails; ++u)
    {
        m_ppxTrails[u] = new Asura_PFX_Trail(pxTemplate);
    }
    m_uNumTrails = uNumTrails;
    m_uNumActiveTrails = 0u;
}
// match: 0x012156E0
void Asura_PFX_Trail_Source::DeleteTrails()
{
    for (unsigned int uTrail = 0u; uTrail < m_uNumTrails; ++uTrail) delete m_ppxTrails[uTrail];
    delete[] m_ppxTrails;
    m_ppxTrails = NULL;
}
// match: 0x01215850
const Asura_PFX_Trail_Template *Asura_PFX_Trail_Source::GetTrailTemplate() const { return m_pxTemplate; }










// match: 0x01215890
void Asura_PFX_Trail_Source::AddTrail(const Asura_AVector3 &xPosition)
{
    ASURA_ASSERT(m_uNumActiveTrails < m_uNumTrails, "Too many trails");
    if (m_uNumActiveTrails >= m_uNumTrails) return;
    Asura_PFX_Trail *pxNewTrail = m_ppxTrails[m_uNumActiveTrails];
    pxNewTrail->Reset(xPosition, Asura_Maths::ZeroAVector3);
    ++m_uNumActiveTrails;
}
// match: 0x01215990
void Asura_PFX_Trail_Source::RemoveTrail(unsigned int uTrailIndex)
{
    --m_uNumActiveTrails;
    Asura_PFX_Trail *pxTrailToRemove = m_ppxTrails[uTrailIndex];
    Asura_Mem::Move(&m_ppxTrails[uTrailIndex], &m_ppxTrails[uTrailIndex + 1], (m_uNumActiveTrails - uTrailIndex) * sizeof(Asura_PFX_Trail *));
    m_ppxTrails[m_uNumActiveTrails] = pxTrailToRemove;
}
// match: 0x01215A50
void Asura_PFX_Trail_Source::RemoveAllTrails() { m_uNumActiveTrails = 0u; }










// match: 0x01215AA0
void Asura_PFX_Trail_Source::UpdateTrail(unsigned int uTrailIndex, const Asura_AVector3 &xPosition)
{
    Asura_PFX_Trail *pxTrail = m_ppxTrails[uTrailIndex];
    ASURA_ASSERT(pxTrail, "Missing trail");
    if (pxTrail != NULL)
    {
        pxTrail->UpdatePosition(xPosition, NULL);
        ClaimPlatformRenderdata(uTrailIndex);
    }
}

// match: 0x01215B80
// Asura_PFX_Trail_Source::GetRandomSpawnPosition
bool Asura_PFX_Trail_Source::GetRandomSpawnPosition(Asura_Vector_3 &xPosition, float fTime) const
{
    if (m_uNumActiveTrails == 0u)
    {
        return false;
    }
    const unsigned int uTrail = GetRNG()->GetInt(0, m_uNumActiveTrails - 1);
    const Asura_RingBuffer<Asura_PFX_Trail_Element, 0> &xElements = m_ppxTrails[uTrail]->GetElements();
    const unsigned int uNumElements = xElements.GetCount();
    if (uNumElements == 0u)
    {
        return false;
    }
    const Asura_PFX_Trail_Template *pxTemplate = GetTrailTemplate();
    const float fTurbulenceTime = Asura_Timers::GetLocalScaledTime() * pxTemplate->m_fTurbulenceTimeScale;
    if (uNumElements == 1u)
    {
        Asura_AVector3 xPos = xElements.Peek(0u)->m_xPosition;
        Asura_PFX_Effect::CalculateTrailElementPosition(xPos, 0.0f, fTurbulenceTime, pxTemplate, Asura_Maths::ZeroAVector3);
        xPosition = xPos;
    }
    else
    {
        const unsigned int uElement = GetRNG()->GetInt(0, uNumElements - 2);
        const float fDelta = GetRNG()->GetFloat(0.0f, 1.0f);
        const float fTimeBetweenSegments = 1.0f / xElements.GetCapacity();
        const float fTimeOffset = m_ppxTrails[uTrail]->GetReleaseTimer() * fTimeBetweenSegments;
        const Asura_PFX_Trail_Element *pxElement0 = xElements.Peek(uElement);
        const Asura_PFX_Trail_Element *pxElement1 = xElements.Peek(uElement + 1);
        const float fAge0 = (uNumElements - uElement - 1) * fTimeBetweenSegments + fTimeOffset;
        const float fAge1 = (uNumElements - uElement) * fTimeBetweenSegments + fTimeOffset;
        Asura_AVector3 xPos0 = pxElement0->m_xPosition;
        Asura_AVector3 xPos1 = pxElement1->m_xPosition;
        Asura_PFX_Effect::CalculateTrailElementPosition(xPos0, fAge0, fTurbulenceTime, pxTemplate, Asura_Maths::ZeroAVector3);
        Asura_PFX_Effect::CalculateTrailElementPosition(xPos1, fAge1, fTurbulenceTime, pxTemplate, Asura_Maths::ZeroAVector3);
        Asura_AVector3 xPos;
        xPos.Lerp(xPos0, xPos1, fDelta);
        xPosition = xPos;
    }
    return true;
}

// match: 0x01215FB0
unsigned int Asura_PFX_Trail_Source::GetRenderSortKey(const unsigned int uSourceIndex) const
{
    const Asura_PFX_Trail_Template *pxTemplate = GetTrailTemplate();
    if (pxTemplate == NULL) return 0u;
    ASURA_TRANSLUCENCY_MODE eTranslucency = pxTemplate->m_xTextureInfo.m_eTranslucency;
    const int iTexID = pxTemplate->m_xTextureInfo.m_iTextureHandle;
    return Asura_PFX_RenderQueue::CalculateSortKey(m_xPosition, eTranslucency, iTexID, false, uSourceIndex);
}



// match: 0x01216050
void Asura_PFX_Trail_Source::SetPath(const Asura_Vector_3 *pxPositions, const unsigned int uNumPositions, const Asura_Vector_3 *pxDirections)
{
    ASURA_ASSERT(!m_bSpawningFromParticles, "Should not use SetPath if spawning from particles");
    if (m_ppxTrails != NULL && m_ppxTrails[0] != NULL && m_uNumActiveTrails > 0u)
    {
        ASURA_ASSERT(!m_ppxTrails[0]->GetPlatformRenderData(), "Already calculated trail render data this frame");
        m_ppxTrails[0]->SetPath(pxPositions, uNumPositions, pxDirections);
    }
    m_bSetExternally = true; }
// match: 0x01216390
// Asura_PFX_Trail_Source::SetRay
void Asura_PFX_Trail_Source::SetRay(const Asura_Vector_3 &xStart, const Asura_Vector_3 &xPath)
{
    ASURA_ASSERT(!m_bSpawningFromParticles, "Should not use SetRay if spawning from particles");
    if (m_ppxTrails != NULL && m_ppxTrails[0] != NULL && m_uNumActiveTrails > 0u)
    {
        ASURA_ASSERT(!m_ppxTrails[0]->GetPlatformRenderData(), "Already calculated trail render data this frame");
        Asura_AVector3 xDir(xPath);
        const float fDistance = xDir.NormaliseReturningMagnitude();
        m_ppxTrails[0]->InitialiseFromRay(Asura_AVector3(xStart), xDir, fDistance);
    }
    m_bSetExternally = true;
}
