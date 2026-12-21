#include "Axon_Behaviour_BTC_PlayingMove.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_PlayingMove.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Axon_System.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"


































// match: 0x0183E050
Axon_Behaviour_BTC_PlayingMove::Axon_Behaviour_BTC_PlayingMove(Axon_Brain &xBrain) : Axon_Behaviour_BTC_Base(AXON_BEHAVIOUR_TYPE_BTC_PLAYING_MOVE, xBrain)
{
}
// match: 0x0183E180
bool Axon_Behaviour_BTC_PlayingMove::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_PLAYING_MOVE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0183E200
void Axon_Behaviour_BTC_PlayingMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_PlayingMove::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) { // RULE-EXCEPTION: R17, version 2 reads nothing more; the target compares with 2 and jumps past the older versions' arms

    }
    else if (uVersion == 1) {

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        unsigned int uMoveHashID;
        xStream >> uMoveHashID;
        unsigned char ucFlags;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned char> xReadBitfieldWrapper(ucFlags);
        xStream >> xReadBitfieldWrapper;
    }
    else {

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        unsigned int uMoveHashID;
        xStream >> uMoveHashID;
    }
}
// match: 0x0183E490
void Axon_Behaviour_BTC_PlayingMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x0183E500
void Axon_Behaviour_BTC_PlayingMove::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_PLAYING_MOVE)) {

        return;
    }

    const Axon_BehaviourParams_BTC_PlayingMove &xPMParams = static_cast<const Axon_BehaviourParams_BTC_PlayingMove &>(xParams);

    Axon_Move_DescNode *pxMoveDescNode = Axon_System::GetMoveRegistry()->GetMoveDescNodeByHash(xPMParams.m_uMoveHashID);
    if (pxMoveDescNode != NULL && pxMoveDescNode->GetMoveName()) {


        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s: %s", GetConditionString(), GetParams().GetName(), pxMoveDescNode->GetMoveName());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

        return;
    }

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s: %u", GetConditionString(), GetParams().GetName(), xPMParams.m_uMoveHashID);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

}































// match: 0x0183E780
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTC_PlayingMove::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_PLAYING_MOVE)) {

        return false;
    }

    const Axon_BehaviourParams_BTC_PlayingMove &xPMParams = static_cast<const Axon_BehaviourParams_BTC_PlayingMove &>(xParams);

    // two nested ifs on one line: the line table puts both tests on it, and && numbers the target's $LN labels one short (match.exe CRC)
    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xGuidAndType;
    if (xPMParams.m_xObjectToCheck.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty)) { if (xAnyType.CopyTo<Asura_GuidAndUserData>(xGuidAndType)) {

        Asura_ClientEntity_PhysicalObject *pxClientPhysObjToCheck = Asura_ClientEntity_PhysicalObject::FindEntity(xGuidAndType.m_uGuid);
        if (pxClientPhysObjToCheck == NULL) return false;


        if (pxClientPhysObjToCheck->GetMovementSystem() && pxClientPhysObjToCheck->GetMovementSystem()->GetCurrentMove() && pxClientPhysObjToCheck->GetMovementSystem()->GetCurrentMove()->GetHash() == xPMParams.m_uMoveHashID) {


            return xPMParams.m_bTrueOrFalse;

        } else {


            return !xPMParams.m_bTrueOrFalse;
        }





    }}
    return false;
}
