#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_TeleportTo.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_TeleportTo.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Rendering/Asura_Font_System.h"
































// match: 0x01821700
Axon_Behaviour_BTA_TeleportTo::Axon_Behaviour_BTA_TeleportTo(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_TELEPORT_TO, xBrain), m_xTeleportToPosition(LargeFloat, 0.0f, 0.0f)
{
}
// match: 0x01821860
bool Axon_Behaviour_BTA_TeleportTo::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_TELEPORT_TO) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018218E0
bool Axon_Behaviour_BTA_TeleportTo::Activate()
{
    bool bOk = Axon_Behaviour::Activate();
    if (!bOk)
    {
        return false;
    }

    Asura_Vector_3 xTeleportPosition;
    Asura_Matrix_3x3 xTeleportOrientation;
    bOk = GetTeleportToPosition(xTeleportPosition);
    bOk &= GetTeleportToOrientation(xTeleportOrientation);

    Teleport(xTeleportPosition, xTeleportOrientation);

    SetFinished(true);

    return bOk;
}
// match: 0x01821A20
void Axon_Behaviour_BTA_TeleportTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_TeleportTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);


}
// match: 0x01821B50
void Axon_Behaviour_BTA_TeleportTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);


}
// match: 0x01821BC0
bool Axon_Behaviour_BTA_TeleportTo::GetTeleportToPosition(Asura_Vector_3 &xPosition) const
{
    Asura_Any_Type xAnyType;
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_TELEPORT_TO))
    {
        const Axon_BehaviourParams_BTA_TeleportTo &xTTParams = static_cast<const Axon_BehaviourParams_BTA_TeleportTo &>(xParams);
        if (xTTParams.m_xTeleportToPosition.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xPosition))
        {
            return true;
        }
        else
        { // RULE-EXCEPTION: R17, an else without code (no line entries L106..122); its $LN labels make the relocation CRC





        }
    }
    else
    { // RULE-EXCEPTION: R17, an else without code (no line entries L106..122); its $LN labels make the relocation CRC




    }
    return false;
}
// match: 0x01821D10
bool Axon_Behaviour_BTA_TeleportTo::GetTeleportToOrientation(Asura_Matrix_3x3 &xOrientation) const
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_TELEPORT_TO))
    {
        const Axon_BehaviourParams_BTA_TeleportTo &xTTParams = static_cast<const Axon_BehaviourParams_BTA_TeleportTo &>(xParams);

        if (!xTTParams.m_bUseOrientation)
        {


            Asura_ServerEntity_PhysicalObject *pxOwnerPhysObject = Asura_ServerEntity_PhysicalObject::FindEntity(GetBrain().GetOwnerGuid());
            if (pxOwnerPhysObject != NULL)
            {
                xOrientation = pxOwnerPhysObject->GetOrientation();
                return true;
            }
        }


        Asura_Any_Type xAnyType;
        Asura_Quat xOriQuat;
        if (xTTParams.m_xTeleportToOrientation.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Quat>(xOriQuat))
        {
            xOriQuat.ToMatrix(xOrientation);
            return true;
        }
        else
        { // RULE-EXCEPTION: R17, an else without code (no line entries L152..159); its $LN labels make the relocation CRC




        }
    }
    else
    { // RULE-EXCEPTION: R17, an else without code (no line entries L161..168); its $LN labels make the relocation CRC





    }
    return false;
}
// match: 0x01821EF0
void Axon_Behaviour_BTA_TeleportTo::Teleport(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    GetBrain().TeleportTo(xPosition, xOrientation, true);
}

// match: 0x01821F80
void Axon_Behaviour_BTA_TeleportTo::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Vector_3 xTeleportToPosition(Asura_Maths::ZeroVector3);
    Asura_Matrix_3x3 xTeleportToOrientation(Asura_Maths::IdentityMatrix3x3);
    if (GetTeleportToPosition(xTeleportToPosition) && GetTeleportToOrientation(xTeleportToOrientation))
    {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f,
                                 GetDebugTextColour(), 0x1002,
                                 "A: %s: Position(%.2f, %.2f, %.2f), Ori Forward(%.2f, %.2f, %.2f)", GetParams().GetName(),
                                 xTeleportToPosition.x, xTeleportToPosition.y, xTeleportToPosition.z,
                                 xTeleportToOrientation.e13, xTeleportToOrientation.e23, xTeleportToOrientation.e33);
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
    }
}
