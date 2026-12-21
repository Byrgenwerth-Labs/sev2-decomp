#include "Input/Asura_ControlMapping_Axis.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_Input.h"
#include "Core/Asura_Timers.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Graph.h"





























































// match: 0x00FF9DA0
Asura_ControlMapping_Axis::Asura_ControlMapping_Axis(const Asura_ControlMappingSetup &xMappingSetup)
    : Asura_ControlMapping(xMappingSetup.m_fScale),
      m_uPositiveID(xMappingSetup.GetKeyID()),
      m_uNegativeID(xMappingSetup.m_uNegativeID),
      m_bUseRelatedAxis(xMappingSetup.m_bUseRelatedAxis),
      m_fReportedMagnitude(0.0f),
      m_xReportedVector(0.0f, 0.0f),
      m_fRotateTime(xMappingSetup.m_fRotateTime),
      m_pfRotateTime(&m_fRotateTime),
      m_fActivateThreshold(xMappingSetup.m_fMinActivateThreshold),
      m_fThreshold(xMappingSetup.m_fMinThreshold),
      m_fAccelerationThreshold(xMappingSetup.m_fAccelerationThreshold),
      m_fAccelerationDuration(xMappingSetup.m_fAccelerationDuration),
      m_uAccelerationGraph(xMappingSetup.m_uAccelerationGraph),
      m_fCurrentAccelerationTime(0.0f),
      m_fValueToReport(0.0f),
      m_fResponseTime(xMappingSetup.m_fResponseTime),
      m_fDecayTime(xMappingSetup.m_fDecayTime),
      m_fExponent(xMappingSetup.m_fExponent),
      m_pfResponseTime(&m_fResponseTime),
      m_pfDecayTime(&m_fDecayTime),
      m_pfExponent(&m_fExponent)
{
    SetPauseWhileInactive(xMappingSetup.m_bPauseWhileInactive);
}

// match: 0x00FFA130
Asura_ControlMapping_Axis::Asura_ControlMapping_Axis(
    const unsigned int uPositiveID,
    const unsigned int uNegativeID,
    const float fScale,
    const float *const pfResponseTime,
    const float *const pfDecayTime,
    const float *const pfRotateTime,
    const bool bUseRelated,
    const float *const pfExponent)
    : Asura_ControlMapping(fScale),
      m_uPositiveID(uPositiveID),
      m_uNegativeID(uNegativeID),
      m_bUseRelatedAxis(bUseRelated),
      m_fReportedMagnitude(0.0f),
      m_xReportedVector(0.0f, 0.0f),
      m_fRotateTime(0.0f),
      m_pfRotateTime(pfRotateTime),
      m_fActivateThreshold(0.0f),
      m_fThreshold(0.0f),
      m_fAccelerationThreshold(0.0f),
      m_fAccelerationDuration(0.0f),
      m_uAccelerationGraph(0),
      m_fCurrentAccelerationTime(0.0f),
      m_fValueToReport(0.0f),
      m_fResponseTime(0.0f),
      m_fDecayTime(0.0f),
      m_fExponent(0.0f),
      m_pfResponseTime(pfResponseTime),
      m_pfDecayTime(pfDecayTime),
      m_pfExponent(pfExponent)
{
}
// match: 0x00FFA2F0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ControlMapping_Axis::UpdateValue(const bool bActive, float &fValue)
{
    m_bActive = bActive;
    if (!m_bActive && GetPauseWhileInactive()) {
        fValue = m_fValueToReport;
        return;
    }

    Asura_Vector_2 xVector(Asura_Input::GetAxisValue(m_pxOwner->GetControllerIndex(), m_uPositiveID, m_uNegativeID), 0.0f);
    if (m_bUseRelatedAxis) {
        xVector.y = Asura_Input::GetRelatedAxisValue(m_pxOwner->GetControllerIndex(), m_uPositiveID);
    }

    float fMagnitude = xVector.Normalise();
    if (fMagnitude < m_fActivateThreshold && m_fReportedMagnitude <= 0.0f) {
        fMagnitude = 0.0f;
    }

    float fDeadZone = m_fThreshold;
    if (!GetIgnoreDeadZone()) {
        if (xVector.x >= 0.0f) {
            fDeadZone = Asura_Maths::Max(fDeadZone, Asura_Input::GetDeadZoneForKey(m_pxOwner->GetControllerIndex(), m_uPositiveID));
        } else {
            fDeadZone = Asura_Maths::Max(fDeadZone, Asura_Input::GetDeadZoneForKey(m_pxOwner->GetControllerIndex(), m_uNegativeID));
        }
    }

    fMagnitude = Asura_Maths::ClampToRange((fMagnitude - fDeadZone) / (1.0f - fDeadZone), 0.0f, 1.0f);
    if (fMagnitude == 0.0f) {
        xVector.Zero();
    }

    if (m_pfExponent && *m_pfExponent != 1.0f) {
        fMagnitude = Asura_Maths::Power(fMagnitude, *m_pfExponent);
    }

    const float fTimeStep = Asura_Timers::GetFrameTime();

    if ((!m_pfResponseTime || *m_pfResponseTime <= 0.0f) && (!m_pfDecayTime || *m_pfDecayTime <= 0.0f)) {
        m_fReportedMagnitude = fMagnitude;
        m_xReportedVector = xVector;
    } else {
        if (m_xReportedVector * xVector < 0.0f) {
            fMagnitude *= -1.0f;
            xVector *= -1.0f;
        }

        float fRate = 1.0f;
        if ((fMagnitude > 0.0f && fMagnitude > m_fReportedMagnitude) || (fMagnitude < 0.0f && fMagnitude < m_fReportedMagnitude)) {
            if (m_pfResponseTime && *m_pfResponseTime > 0.0f) {
                fRate = Asura_Maths::Min(fTimeStep / *m_pfResponseTime, 1.0f);
            }
        } else {
            if (m_pfDecayTime) {
                if (*m_pfDecayTime > 0.0f) {
                    fRate = Asura_Maths::Min(fTimeStep / *m_pfDecayTime, 1.0f);
                } else if (m_pfResponseTime && *m_pfDecayTime < 0.0f) {
                    fRate = Asura_Maths::Min(fTimeStep / *m_pfResponseTime, 1.0f);
                }
            }
        }

        float fDifference = fMagnitude - m_fReportedMagnitude;
        if (Asura_Maths::Abs(fDifference) < 0.01f) {
            m_fReportedMagnitude = fMagnitude;
        } else {
            m_fReportedMagnitude += fDifference * fRate;
        }

        if (m_xReportedVector.MagnitudeSquared() < 0.01f || !m_pfRotateTime || *m_pfRotateTime <= 0.0f) {
            m_xReportedVector = xVector;
        } else if (xVector.MagnitudeSquared() > 0.01f) {
            float fReportedAngle = Asura_Maths::ArcTangent(m_xReportedVector.x, m_xReportedVector.y);
            float fTargetAngle = Asura_Maths::ArcTangent(xVector.x, xVector.y);
            float fTurnRate = Asura_Maths::Min(fTimeStep / *m_pfRotateTime, 1.0f);
            if (fMagnitude < 0.0f) {
                fTurnRate *= -1.0f;
            }
            float fAngularDifference = Asura_Maths::RadiansToZeroCentredRange(fTargetAngle - fReportedAngle);
            if (Asura_Maths::Abs(fAngularDifference) < 0.01f) {
                fReportedAngle = fTargetAngle;
            } else {
                fReportedAngle += fAngularDifference * fTurnRate;
            }
            Asura_Maths::SinCos(fReportedAngle, m_xReportedVector.x, m_xReportedVector.y);
        }

        if (m_fReportedMagnitude < 0.0f) {
            m_fReportedMagnitude *= -1.0f;
            m_xReportedVector *= -1.0f;
        }
    }

    if (m_fAccelerationDuration > 0.0f && m_uAccelerationGraph != 0) {
        if (m_fReportedMagnitude > m_fAccelerationThreshold) {
            m_fCurrentAccelerationTime += fTimeStep;
            float fParametric = Asura_Maths::Min(m_fCurrentAccelerationTime / m_fAccelerationDuration, 1.0f);
            const Asura_Graph<float> *pxAccelGraph = Asura_Blueprint_System::GetGraph<float>(0xA0D660D1, m_uAccelerationGraph);
            if (pxAccelGraph) {
                m_fReportedMagnitude *= pxAccelGraph->GetValueAtTime(fParametric);
            }
        } else {
            m_fCurrentAccelerationTime = 0.0f;
        }
    }

    m_fValueToReport = m_xReportedVector.x * m_fReportedMagnitude;
    fValue = m_fValueToReport;
}

// match: 0x00FFB290
void Asura_ControlMapping_Axis::GetKeyIds(unsigned int &uPositiveID, unsigned int &uNegativeID) const
{
    uPositiveID = m_uPositiveID;
    uNegativeID = m_uNegativeID;
}

// match: 0x00FFB2F0
void Asura_ControlMapping_Axis::SetKeyId(unsigned int &uID, bool bNegative)
{
    if (!bNegative) {
        m_uPositiveID = uID;
    } else {
        m_uNegativeID = uID;
    }
}

// match: 0x00FFB350
void Asura_ControlMapping_Axis::ResetValue()
{
    m_bActive = false;
    m_fValueToReport = 0.0f;
}
