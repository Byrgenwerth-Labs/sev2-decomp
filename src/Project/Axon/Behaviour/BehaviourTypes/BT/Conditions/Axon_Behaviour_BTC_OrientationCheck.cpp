#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_OrientationCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_OrientationCheck.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"




























// match: 0x0183C200
// Axon_Behaviour_BTC_OrientationCheck::Axon_Behaviour_BTC_OrientationCheck
Axon_Behaviour_BTC_OrientationCheck::Axon_Behaviour_BTC_OrientationCheck(Axon_Brain &xBrain)
    : PARENT(913u, xBrain)
{
}
// match: 0x0183C330
bool Axon_Behaviour_BTC_OrientationCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == 913u) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0183C3B0
// stop: relocation CRC only (bytes, lines and referents exact; $LN base +1: $LN7..$LN9 -> $LN8..$LN10, compiler-internal label numbering)
void Axon_Behaviour_BTC_OrientationCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_OrientationCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);




}
// match: 0x0183C4E0
void Axon_Behaviour_BTC_OrientationCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}
// match: 0x0183C550
bool Axon_Behaviour_BTC_OrientationCheck::CheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(913u)) {

        return false;
    }


    const Axon_BehaviourParams_BTC_OrientationCheck &xOCParams = static_cast<const Axon_BehaviourParams_BTC_OrientationCheck &>(xParams);

    Asura_Any_Type xAnyType;
    float fTolerance;
    if (!xOCParams.m_xTolerance.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(fTolerance)) {


        return false;

    } else {

        fTolerance = Asura_Maths::ClampToRange<float>(fTolerance, 0.0f, 180.0f);
        fTolerance = Asura_Maths::Cosine(Asura_Maths::DegToRad(fTolerance));
    }

    if (xOCParams.m_iOrientationCheckMode == 0) {

        Asura_Vector_3 xPosition;
        if (!xOCParams.m_xPositionOrOrientation.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Vector_3>(xPosition)) {


            return false;
        }

        Asura_Vector_3 xOwnerPosition;
        GetBrain().GetPosition(xOwnerPosition, 0u);

        Asura_Matrix_3x3 xOwnerOrientM;
        GetBrain().GetOrientation(xOwnerOrientM);

        Asura_Vector_3 xToPosition = xPosition - xOwnerPosition;
        if (xOCParams.m_bResolveToPlane) {

            Asura_Vector_3 xOwnerNormal = xOwnerOrientM.GetColumn1().operator-();
            xToPosition -= xOwnerNormal * (xToPosition * xOwnerNormal);
        }

        const float fDot = xToPosition * xOwnerOrientM.GetColumn2() / xToPosition.Magnitude();
        return fDot > fTolerance;

    } else {

        Asura_Quat xOrientQ;
        if (!xOCParams.m_xPositionOrOrientation.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Quat>(xOrientQ)) {


            return false;
        }
        Asura_Matrix_3x3 xOrientM;
        xOrientQ.ToMatrix(xOrientM);

        Asura_Matrix_3x3 xOwnerOrientM;
        GetBrain().GetOrientation(xOwnerOrientM);

        Asura_Vector_3 xDirection = xOrientM.GetColumn2();
        if (xOCParams.m_bResolveToPlane) {

            Asura_Vector_3 xOwnerNormal = xOwnerOrientM.GetColumn1().operator-();
            xDirection -= xOwnerNormal * (xDirection * xOwnerNormal);
        }

        const float fDot = xDirection * xOwnerOrientM.GetColumn2() / xDirection.Magnitude();
        return fDot > fTolerance;
    }
}
