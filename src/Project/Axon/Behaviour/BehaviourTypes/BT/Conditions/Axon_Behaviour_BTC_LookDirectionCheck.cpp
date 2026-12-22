#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_LookDirectionCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LookDirectionCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"






























// match: 0x01839D40
Axon_Behaviour_BTC_LookDirectionCheck::Axon_Behaviour_BTC_LookDirectionCheck(Axon_Brain &xBrain) : PARENT(AXON_BEHAVIOUR_TYPE_BTC_LOOK_DIRECTION_CHECK, xBrain)
{
}
// match: 0x01839E70
bool Axon_Behaviour_BTC_LookDirectionCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_LOOK_DIRECTION_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01839EF0
void Axon_Behaviour_BTC_LookDirectionCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_LookDirectionCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION)
    { // RULE-EXCEPTION: R17, compiled-out block of the current version: the $LN labels count it, the lines 61..63 leave its gap and the CRC is exact only with it
    }
}
// match: 0x0183A020
void Axon_Behaviour_BTC_LookDirectionCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}




























































// match: 0x0183A090
bool Axon_Behaviour_BTC_LookDirectionCheck::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_LOOK_DIRECTION_CHECK)) {

        return false;
    }


    const Axon_BehaviourParams_BTC_LookDirectionCheck &xLDCParams = static_cast<const Axon_BehaviourParams_BTC_LookDirectionCheck &>(xParams);

    Asura_Any_Type xAnyType;
    float fTolerance;
    if (!xLDCParams.m_xTolerance.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(fTolerance)) {


        return false;

    } else {

        fTolerance = Asura_Maths::ClampToRange<float>(fTolerance, 0.0f, 180.0f);
        fTolerance = Asura_Maths::Cosine(Asura_Maths::DegToRad(fTolerance));
    }

    Asura_Vector_3 xDirection;
    if (!xLDCParams.m_xPosition.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xDirection)) {


        return false;
    }
    Asura_Vector_3 xEyesPos;
    GetBrain().GetPosition(xEyesPos, 0x2FBC62);
    xDirection -= xEyesPos;
    xDirection.Normalise();

    Asura_Vector_3 xCurrentLookDirection;
    GetBrain().GetLookDirection(xCurrentLookDirection);

    const float fDot = xDirection * xCurrentLookDirection;
    return fDot > fTolerance;
}
