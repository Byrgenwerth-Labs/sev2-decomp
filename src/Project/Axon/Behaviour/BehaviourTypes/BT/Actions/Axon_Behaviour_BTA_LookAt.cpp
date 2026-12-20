#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_LookAt.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_LookAt.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Debugging/Asura_DebugLineRender.h"


































// match: 0x0181A2B0
Axon_Behaviour_BTA_LookAt::Axon_Behaviour_BTA_LookAt(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_LOOK_AT, xBrain)
    , m_xAbsolutePosition(LargeFloat, 0.0f, 0.0f)
    , m_fAbsoluteTolerance(LargeFloat)
    , m_iExitOnAlignment(-1)
{
}
// match: 0x0181A3E0
bool Axon_Behaviour_BTA_LookAt::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_LOOK_AT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0181A460
void Axon_Behaviour_BTA_LookAt::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_LookAt::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 3) {
        xStream >> m_xAbsolutePosition;
        xStream >> m_fAbsoluteTolerance;
        xStream >> m_iExitOnAlignment;
    } else if (uVersion == 2) {
        xStream >> m_xAbsolutePosition;
        xStream >> m_fAbsoluteTolerance;
    } else if (uVersion == 1) {
        Axon_MetaValue xMV;
        xMV.ReadFromChunkStream(xStream);
        xStream.Skip(sizeof(float));
        xStream.Skip(sizeof(float));
    } else if (uVersion == 0) {
        xStream.Skip(sizeof(float));
        xStream.Skip(sizeof(float));
        xStream.Skip(sizeof(float));
    }
}








// match: 0x0181A6F0
void Axon_Behaviour_BTA_LookAt::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_xAbsolutePosition;
    xStream << m_fAbsoluteTolerance;
    xStream << m_iExitOnAlignment;
}

































// match: 0x0181A790
bool Axon_Behaviour_BTA_LookAt::Activate()
{
    bool bOk = Axon_Behaviour::Activate();
    if (!bOk) {
        return false;
    }

    Asura_Vector_3 xLookAtPosition;
    float fTolerance;
    bool bExit;
    bOk = GetLookAtPosition(xLookAtPosition);
    bOk &= GetTolerance(fTolerance);
    bOk &= GetExitOnAlignment(bExit);

    if (bOk) {
        UpdateLookDirection(xLookAtPosition, fTolerance, bExit);
    }

    return bOk;
}



// match: 0x0181A900
void Axon_Behaviour_BTA_LookAt::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);
    Asura_Vector_3 xLookAtPosition;
    float fTolerance;
    bool bExitOnAlignment;
    if (GetLookAtPosition(xLookAtPosition) && GetTolerance(fTolerance) && GetExitOnAlignment(bExitOnAlignment)) {
        UpdateLookDirection(xLookAtPosition, fTolerance, bExitOnAlignment);
    } else {
        SetInError(true);
        SetFinished(true);
    }
}




// match: 0x0181AA80
void Axon_Behaviour_BTA_LookAt::UpdateLookDirection(const Asura_Vector_3 &xLookAtPosition, float fTolerance, bool bExitOnAlignment)
{
    fTolerance = Asura_Maths::Cosine(Asura_Maths::DegToRad(fTolerance));
    Asura_Vector_3 xEyesPosition;
    GetBrain().GetPosition(xEyesPosition, 0x2FBC62u);
    Asura_Vector_3 xDesiredLookDirection = xLookAtPosition - xEyesPosition;
    xDesiredLookDirection.Normalise();
    Asura_Vector_3 xCurrentLookDirection;
    GetBrain().GetLookDirection(xCurrentLookDirection);
    const float fDot = xDesiredLookDirection * xCurrentLookDirection;
    GetBrain().SetLookDirection(xDesiredLookDirection, Axon_Brain::SetParams(false, 4u));
    SetFinished(bExitOnAlignment && fDot > fTolerance);
}







// match: 0x0181AE10
void Axon_Behaviour_BTA_LookAt::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Vector_3 xLookAtPosition;
    if (GetLookAtPosition(xLookAtPosition)) {
        const char *pszName = Axon_BehaviourParams_BTA_LookAt::GetTypeNameStatic();
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_LOOK_AT)) {
            pszName = xParams.GetName();
        }
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s: Position(%.2f, %.2f, %.2f)", pszName, xLookAtPosition.x, xLookAtPosition.y, xLookAtPosition.z);
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        Asura_Vector_3 xEyesPosition;
        GetBrain().GetPosition(xEyesPosition, 0x2FBC62u);
        Asura_DebugLineRender::AddArrow(xEyesPosition, xLookAtPosition, GetDebugTextColour(), 0.125f, 0.0f);
    }
}








// match: 0x0181B0E0
// stop: CRC: 100% byte-exact, $LN RTC label numbering differs
bool Axon_Behaviour_BTA_LookAt::GetLookAtPosition(Asura_Vector_3 &xPosition) const
{
    if (m_xAbsolutePosition.x == LargeFloat) {
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_LOOK_AT)) {
            const Axon_BehaviourParams_BTA_LookAt &xLAParams = static_cast<const Axon_BehaviourParams_BTA_LookAt &>(xParams);
            Asura_Any_Type xAnyType;
            if (xLAParams.m_xLookAt.ResolveToValue(*this, xAnyType, Asura_Hash_ID_Wrapper(xLAParams.m_uMarkerHashID)) && xAnyType.CopyTo(xPosition)) {
                return true;
            }
        }
        return false;
    } else {
        xPosition = m_xAbsolutePosition;
        return true;
    }
}





















// match: 0x0181B300
// stop: CRC: 100% byte-exact, $LN RTC label numbering differs
bool Axon_Behaviour_BTA_LookAt::GetTolerance(float &fTolerance) const
{
    if (m_fAbsoluteTolerance == LargeFloat) {
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_LOOK_AT)) {
            const Axon_BehaviourParams_BTA_LookAt &xLAParams = static_cast<const Axon_BehaviourParams_BTA_LookAt &>(xParams);
            Asura_Any_Type xAnyType;
            if (xLAParams.m_xTolerance.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(fTolerance)) {
                return true;
            }
        }
        return false;
    } else {
        fTolerance = m_fAbsoluteTolerance;
        return true;
    }
}





















// match: 0x0181B480
bool Axon_Behaviour_BTA_LookAt::GetExitOnAlignment(bool &bExit)
{
    if (m_iExitOnAlignment == -1) {
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_LOOK_AT)) {
            const Axon_BehaviourParams_BTA_LookAt &xLAParams = static_cast<const Axon_BehaviourParams_BTA_LookAt &>(xParams);
            bExit = xLAParams.m_bExitOnAlignment;
            m_iExitOnAlignment = bExit ? 1 : 0;
            return true;
        } else {
            return false;
        }
    } else {
        bExit = m_iExitOnAlignment > 0;
        return true;
    }
}
