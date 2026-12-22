#include "Axon_Behaviour_BTA_TurnTo.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_TurnTo.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Rendering/Asura_Font_System.h"
































// match: 0x018221A0
Axon_Behaviour_BTA_TurnTo::Axon_Behaviour_BTA_TurnTo(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_TURN_TO, xBrain)
    , m_xAbsolutePosition(LargeFloat, 0.0f, 0.0f)
    , m_fAbsoluteTolerance(LargeFloat), m_iExitOnAlignment(-1), m_iFlattenToLocalSpace(-1)
{
}
// match: 0x01822320
bool Axon_Behaviour_BTA_TurnTo::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_TURN_TO) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018223A0
bool Axon_Behaviour_BTA_TurnTo::Activate()
{
    bool bOk = PARENT::Activate();
    if (!bOk) {

        return false;
    }


    Asura_Vector_3 xTurnToPosition;
    float fTolerance;
    bool bExitOnAlignment;
    bOk = GetTurnToPosition(xTurnToPosition);
    bOk &= GetTolerance(fTolerance);
    bOk &= GetExitOnAlignment(bExitOnAlignment);

    if (bOk) {

        fTolerance = Asura_Maths::Cosine(Asura_Maths::DegToRad(fTolerance));
        const float fCosingAngleDiff = OrientateToPosition(xTurnToPosition);
        SetFinished(bExitOnAlignment && fCosingAngleDiff > fTolerance);
    }

    return bOk;
}
// match: 0x01822620
void Axon_Behaviour_BTA_TurnTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_TurnTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 5)
    {
        xStream >> m_xAbsolutePosition;
        xStream >> m_fAbsoluteTolerance;
        xStream >> m_iExitOnAlignment;
        xStream >> m_iFlattenToLocalSpace;
    }
    else if (uVersion == 4)
    {
        xStream >> m_xAbsolutePosition;
        xStream >> m_fAbsoluteTolerance;
        xStream >> m_iExitOnAlignment;
    }
    else if (uVersion == 3)
    {
        xStream >> m_xAbsolutePosition;
        xStream >> m_fAbsoluteTolerance;
    }
    else if (uVersion == 2)
    {
        xStream >> m_xAbsolutePosition;
    }
    else if (uVersion == 1)
    {
        Axon_MetaValue xDummyTurnToValue;
        xDummyTurnToValue.ReadFromChunkStream(xStream);
        unsigned int uDummyTurnToGuid;
        xStream >> uDummyTurnToGuid;
    }
    else if (uVersion == 0)
    {
        unsigned int uDummyTurnToGuid;
        xStream >> uDummyTurnToGuid;
    }
}
// match: 0x01822900
void Axon_Behaviour_BTA_TurnTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xAbsolutePosition;
    xStream << m_fAbsoluteTolerance;
    xStream << m_iExitOnAlignment;
    xStream << m_iFlattenToLocalSpace;
}
// match: 0x018229C0
void Axon_Behaviour_BTA_TurnTo::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    Asura_Vector_3 xPositionToTurnTo;
    float fTolerance;
    bool bExitOnAlignment;
    if (GetTurnToPosition(xPositionToTurnTo) && GetTolerance(fTolerance) && GetExitOnAlignment(bExitOnAlignment)) {

        fTolerance = Asura_Maths::Cosine(Asura_Maths::DegToRad(fTolerance));
        const float fCosingAngleDiff = OrientateToPosition(xPositionToTurnTo);
        SetFinished(bExitOnAlignment && fCosingAngleDiff > fTolerance);

    } else {

        SetInError(true);
        SetFinished(true);
    }
}
// match: 0x01822BA0
float Axon_Behaviour_BTA_TurnTo::OrientateToPosition(Asura_Vector_3 xPositionToTurnTo)
{

    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    Asura_Vector_3 xVecToTarget = xPositionToTurnTo - xOwnerPosition;
    xVecToTarget.Normalise();

    return OrientateToDirection(xVecToTarget);
}

// match: 0x01822D80
float Axon_Behaviour_BTA_TurnTo::OrientateToDirection(Asura_Vector_3 xDirectionToTurnTo) {

    Asura_Matrix_3x3 xOwnerOrient(Asura_Maths::IdentityMatrix3x3);
    GetBrain().GetOrientation(xOwnerOrient);

    Asura_Matrix_3x3 xDesiredOrienM(Asura_Maths::IdentityMatrix3x3);
    if (GetFlattenToLocalSpace()) {

        Asura_Maths::OrientationFromNormal(xDesiredOrienM, xOwnerOrient.GetColumn1() * -1.0f, xDirectionToTurnTo);

    } else {

        Asura_Maths::OrientationFromDirection(xDesiredOrienM, xDirectionToTurnTo);
    }
    const float fDot = xOwnerOrient.GetColumn2() * xDesiredOrienM.GetColumn2();
    GetBrain().SetOrientation(xDesiredOrienM, Axon_Brain::SetParams(false, 3));

    return fDot;
}

// match: 0x01822F80
bool Axon_Behaviour_BTA_TurnTo::GetTurnToPosition(Asura_Vector_3 &xPosition) const
{
    if (m_xAbsolutePosition.x == LargeFloat)
    {
        Asura_Any_Type xAnyType;
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_TURN_TO))
        {
            const Axon_BehaviourParams_BTA_TurnTo &xTTParams = static_cast<const Axon_BehaviourParams_BTA_TurnTo &>(xParams);

            if (xTTParams.m_xTurnTo.ResolveToValue(*this, xAnyType, Asura_Hash_ID_Wrapper(xTTParams.m_uMarkerHashID)) && xAnyType.CopyTo<Asura_Vector_3>(xPosition))
            {
                return true;
            }
            else
            { // RULE-EXCEPTION: R17, original has empty else blocks (PDB gap L206..224) that advance the $LN labels





            }
        }
        else
        { // RULE-EXCEPTION: R17, original has an empty else block (PDB gap L206..224) that advances the $LN labels




        }
        return false;
    }
    else
    {
        xPosition = m_xAbsolutePosition;
        return true;
    }
}
// match: 0x018231B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTA_TurnTo::GetTolerance(float &fTolerance) {
    if (m_fAbsoluteTolerance == LargeFloat)
    {
        Asura_Any_Type xAnyType;
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_TURN_TO))
        {
            const Axon_BehaviourParams_BTA_TurnTo &xTTParams = static_cast<const Axon_BehaviourParams_BTA_TurnTo &>(xParams);
            if (xTTParams.m_xTolerance.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fTolerance))
            {
                fTolerance = Asura_Maths::ClampToRange<float>(fTolerance, 0.0f, 180.0f);
                return true;
            }
            else
            { // RULE-EXCEPTION: R17, original has empty else blocks (PDB gap L245..263) that advance the $LN labels





            }
        }
        else
        { // RULE-EXCEPTION: R17, original has an empty else block (PDB gap L245..263) that advances the $LN labels




        }
        return false;
    }
    else
    {
        fTolerance = Asura_Maths::ClampToRange<float>(m_fAbsoluteTolerance, 0.0f, 180.0f);
        return true;
    }
}
// match: 0x018233D0
bool Axon_Behaviour_BTA_TurnTo::GetExitOnAlignment(bool &bExit)
{
    if (m_iExitOnAlignment == -1) {

        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_TURN_TO)) {

            const Axon_BehaviourParams_BTA_TurnTo &xTTParams = static_cast<const Axon_BehaviourParams_BTA_TurnTo &>(xParams);


            bExit = xTTParams.m_bExitOnAlignment;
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
// match: 0x018234C0
bool Axon_Behaviour_BTA_TurnTo::GetFlattenToLocalSpace()
{
    if (m_iFlattenToLocalSpace == -1) {

        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_TURN_TO)) {

            const Axon_BehaviourParams_BTA_TurnTo &xTTParams = static_cast<const Axon_BehaviourParams_BTA_TurnTo &>(xParams);

            bool bFlatten;
            bFlatten = xTTParams.m_bFlattenToLocalSpace;
            m_iFlattenToLocalSpace = bFlatten ? 1 : 0;
            return bFlatten;

        } else {





            return false;
        }

    } else {

        return m_iFlattenToLocalSpace > 0;
    }
}

// match: 0x018235A0
void Axon_Behaviour_BTA_TurnTo::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Vector_3 xTurnToPosition(Asura_Maths::ZeroVector3);
    if (GetTurnToPosition(xTurnToPosition)) {


        const char *pszName = Axon_BehaviourParams_BTA_TurnTo::GetTypeNameStatic();
        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_TURN_TO)) {

            pszName = xParams.GetName();
        }



        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s: Position(%.2f, %.2f, %.2f)", pszName, xTurnToPosition.x, xTurnToPosition.y, xTurnToPosition.z);
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

        Asura_Vector_3 xBasePosition;
        GetBrain().GetPosition(xBasePosition, 0u);

        Asura_DebugLineRender::AddArrow(xBasePosition, xTurnToPosition, GetDebugTextColour(), 0.125f, 0.0f);
    }
}
