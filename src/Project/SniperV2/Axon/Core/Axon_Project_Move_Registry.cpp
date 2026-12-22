#include "Core/Axon_Project_Move_Registry.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"




































// match: 0x014356A0
Sniper2_PlayerMoveMsgRuntimeData::Sniper2_PlayerMoveMsgRuntimeData()
{
}
// match: 0x01435940
Sniper2_PlayerMoveMsgRuntimeData::~Sniper2_PlayerMoveMsgRuntimeData()
{
}
// match: 0x014359B0
void Sniper2_PlayerMoveMsgRuntimeData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Sniper2_MoveMsgRuntimeData::WriteToChunkStream(xStream);
    m_xDestinationPosition.WriteToChunkStream(xStream);
}


// match: 0x01435A30
void Sniper2_PlayerMoveMsgRuntimeData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uMIN_SUPPORTED_CHUNK_VERSION> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }
    Sniper2_MoveMsgRuntimeData::ReadFromChunkStream(xStream);
    m_xDestinationPosition.ReadFromChunkStream(xStream);
}



// match: 0x01435B00
bool Sniper2_PlayerMoveMsgRuntimeData::UpdateMessageData(Axon_Behaviour &xOwnerBehaviour, Asura_Msg_Move *pxMessageData)
{
    if (!Sniper2_MoveMsgRuntimeData::UpdateMessageData(xOwnerBehaviour, pxMessageData)) {
        return false;
    }
    if (pxMessageData == NULL) {
        return false;
    }

    Asura_Any_Type xValue;
    Asura_Vector_3 xDestinationPosition(Asura_Maths::ZeroVector3);
    if (!m_xDestinationPosition.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<Asura_Vector_3>(xDestinationPosition)) {
        return false;
    }
    Sniper2_Msg_MoveStart *pxSniperMessageData = static_cast<Sniper2_Msg_MoveStart *>(pxMessageData);
    pxSniperMessageData->SetTargetPosition(xDestinationPosition);
    return true;
}































// match: 0x01435CF0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_AIMoveWithPosAndOriMsgRuntimeData::Sniper2_AIMoveWithPosAndOriMsgRuntimeData()
    : m_xDestinationPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xDestinationOrientation(Asura_Maths::IdentityQuat, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_xLeaveAnimAtEnd(false, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xPosMovementMode(Asura_Enum_Wrapper(3, 0x7F4F7204u), Axon_MetaValue::METATYPE_CONSTANT)
    , m_xOriMovementMode(Asura_Enum_Wrapper(3, 0xEB47FC16u), Axon_MetaValue::METATYPE_CONSTANT)
    , m_xTweenInTime(0.1f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xTweenOutTime(0.1f, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xIsAnimatedTween(false, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xAnimationHashID(Asura_Hash_ID_Wrapper(0u, ASURA_HASH_RT_ANIM), Axon_MetaValue::METATYPE_BLUEPRINT_PARAM_REF)
    , m_xIsLooped(false, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xMovementState(Asura_Enum_Wrapper(0, 0x5A30839Du), Axon_MetaValue::METATYPE_CONSTANT)
    , m_xPlayInMoveGroup(false, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xMovementSpeed(Asura_Enum_Wrapper(0, 0x5A2EBF53u), Axon_MetaValue::METATYPE_CONSTANT)
    , m_xUseAnimDuration(true, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xInterpolationDuration(0.5f, Axon_MetaValue::METATYPE_CONSTANT)
{
}



// match: 0x01436230
Sniper2_AIMoveWithPosAndOriMsgRuntimeData::~Sniper2_AIMoveWithPosAndOriMsgRuntimeData()
{
}




// match: 0x01436390
void Sniper2_AIMoveWithPosAndOriMsgRuntimeData::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Sniper2_MoveMsgRuntimeData::WriteToChunkStream(xStream);
    m_xDestinationPosition.WriteToChunkStream(xStream);
    m_xDestinationOrientation.WriteToChunkStream(xStream);
    m_xLeaveAnimAtEnd.WriteToChunkStream(xStream);
    m_xPosMovementMode.WriteToChunkStream(xStream);
    m_xOriMovementMode.WriteToChunkStream(xStream);
    m_xTweenInTime.WriteToChunkStream(xStream);
    m_xTweenOutTime.WriteToChunkStream(xStream);
    m_xIsAnimatedTween.WriteToChunkStream(xStream);
    m_xAnimationHashID.WriteToChunkStream(xStream);
    m_xIsLooped.WriteToChunkStream(xStream);
    m_xMovementState.WriteToChunkStream(xStream);
    m_xPlayInMoveGroup.WriteToChunkStream(xStream);
    m_xMovementSpeed.WriteToChunkStream(xStream);
    m_xUseAnimDuration.WriteToChunkStream(xStream);
    m_xInterpolationDuration.WriteToChunkStream(xStream);
}


















// match: 0x01436540
void Sniper2_AIMoveWithPosAndOriMsgRuntimeData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uMIN_SUPPORTED_CHUNK_VERSION> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }
    Sniper2_MoveMsgRuntimeData::ReadFromChunkStream(xStream);
    m_xDestinationPosition.ReadFromChunkStream(xStream);
    m_xDestinationOrientation.ReadFromChunkStream(xStream);
    m_xLeaveAnimAtEnd.ReadFromChunkStream(xStream);
    m_xPosMovementMode.ReadFromChunkStream(xStream);
    m_xOriMovementMode.ReadFromChunkStream(xStream);
    m_xTweenInTime.ReadFromChunkStream(xStream);
    m_xTweenOutTime.ReadFromChunkStream(xStream);
    m_xIsAnimatedTween.ReadFromChunkStream(xStream);
    m_xAnimationHashID.ReadFromChunkStream(xStream);
    m_xIsLooped.ReadFromChunkStream(xStream);
    if (xHelper.GetVersion() > 0) {
        m_xMovementState.ReadFromChunkStream(xStream);
    }
    if (xHelper.GetVersion() > 1u) {
        m_xPlayInMoveGroup.ReadFromChunkStream(xStream);
    }
    if (xHelper.GetVersion() > 2u) {
        m_xMovementSpeed.ReadFromChunkStream(xStream);
    }
    if (xHelper.GetVersion() > 3u) {
        m_xUseAnimDuration.ReadFromChunkStream(xStream);
        m_xInterpolationDuration.ReadFromChunkStream(xStream);
    }
}






















// match: 0x01436780
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_AIMoveWithPosAndOriMsgRuntimeData::UpdateMessageData(Axon_Behaviour &xOwnerBehaviour, Asura_Msg_Move *pxMessageData)
{
    if (!Sniper2_MoveMsgRuntimeData::UpdateMessageData(xOwnerBehaviour, pxMessageData)) {
        return false;
    }
    if (pxMessageData == NULL) {
        return false;
    }

    Asura_Any_Type xValue;
    Asura_Vector_3 xDestinationPosition(Asura_Maths::ZeroVector3);
    if (!m_xDestinationPosition.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<Asura_Vector_3>(xDestinationPosition)) {
        return false;
    }
    Asura_Quat xDestinationOrientation;
    if (!m_xDestinationOrientation.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<Asura_Quat>(xDestinationOrientation)) {
        return false;
    }
    bool bLeaveAnimAtEnd;
    if (!m_xLeaveAnimAtEnd.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<bool>(bLeaveAnimAtEnd)) {
        return false;
    }
    Asura_Enum_Wrapper ePosMoveMode(3, 0x7F4F7204u);
    if (!m_xPosMovementMode.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<Asura_Enum_Wrapper>(ePosMoveMode)) {
        return false;
    }
    Asura_Enum_Wrapper eOriMoveMode(2, 0xEB47FC16u);
    if (!m_xOriMovementMode.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<Asura_Enum_Wrapper>(eOriMoveMode)) {
        return false;
    }
    float fTweenInTime = 0.1f;
    if (!m_xTweenInTime.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<float>(fTweenInTime)) {
        return false;
    }
    float fTweenOutTime = 0.1f;
    if (!m_xTweenOutTime.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<float>(fTweenOutTime)) {
        return false;
    }
    bool bIsAnimatedTween = false;
    if (!m_xIsAnimatedTween.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<bool>(bIsAnimatedTween)) {
        return false;
    }
    Asura_Hash_ID_Wrapper uAnimHashID(0u, ASURA_HASH_RT_ANIM);
    if (!m_xAnimationHashID.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<Asura_Hash_ID_Wrapper>(uAnimHashID)) {
        return false;
    }
    bool bIsLooped = false;
    if (!m_xIsLooped.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<bool>(bIsLooped)) {
        return false;
    }
    Asura_Enum_Wrapper eMoveState(0, 0x5A30839Du);
    if (!m_xMovementState.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<Asura_Enum_Wrapper>(eMoveState)) {
        return false;
    }
    bool bPlayInMoveGroup = false;
    if (!m_xPlayInMoveGroup.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<bool>(bPlayInMoveGroup)) {
        return false;
    }
    Asura_Enum_Wrapper eMoveSpeed(0, 0x5A2EBF53u);
    if (!m_xMovementSpeed.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<Asura_Enum_Wrapper>(eMoveSpeed)) {
        return false;
    }
    bool bUseAnimDuration = false;
    if (!m_xUseAnimDuration.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<bool>(bUseAnimDuration)) {
        return false;
    }
    float fInterpolationDuration = 0.1f;
    if (!m_xInterpolationDuration.ResolveToValue(xOwnerBehaviour, xValue, Asura_Any_Type::s_xEmpty) || !xValue.CopyTo<float>(fInterpolationDuration)) {
        return false;
    }

    Sniper2_Msg_AIMoveStart_WithTargetPosAndOri *pxSniperMessageData = static_cast<Sniper2_Msg_AIMoveStart_WithTargetPosAndOri *>(pxMessageData);
    Asura_Matrix_3x3 xTargetOriMat;
    xDestinationOrientation.ToMatrix(xTargetOriMat);

    Asura_MoveData_PositionInterpolation::MovementOffsetOperation ePosMovementMode = static_cast<Asura_MoveData_PositionInterpolation::MovementOffsetOperation>(ePosMoveMode.GetValue());
    Asura_MoveData_OrientationInterpolation::MovementOffsetOperation eOriMovementMode = static_cast<Asura_MoveData_OrientationInterpolation::MovementOffsetOperation>(eOriMoveMode.GetValue());
    Sniper2_MovementState eMovementState = static_cast<Sniper2_MovementState>(eMoveState.GetValue());
    Sniper2_MovementSpeed eMovementSpeed = static_cast<Sniper2_MovementSpeed>(eMoveSpeed.GetValue());

    pxSniperMessageData->SetTargetPosition(xDestinationPosition);
    pxSniperMessageData->SetTargetOrientation(xTargetOriMat);
    pxSniperMessageData->SetPosMovementType(ePosMovementMode);
    pxSniperMessageData->SetOriMovementType(eOriMovementMode);
    pxSniperMessageData->SetLeaveAnimAtEnd(bLeaveAnimAtEnd);
    pxSniperMessageData->SetTweenInTime(fTweenInTime);
    pxSniperMessageData->SetTweenOutTime(fTweenOutTime);
    pxSniperMessageData->SetIsAnimatedTween(bIsAnimatedTween);
    pxSniperMessageData->SetAnimHashID(uAnimHashID.m_uHashID);
    pxSniperMessageData->SetIsLooped(bIsLooped);
    pxSniperMessageData->SetMovementState(eMovementState);
    pxSniperMessageData->SetShouldPlayInMoveGroup(bPlayInMoveGroup);
    pxSniperMessageData->SetMovementSpeed(eMovementSpeed);
    pxSniperMessageData->SetUseAnimDuration(bUseAnimDuration);
    pxSniperMessageData->SetInterpolationDuration(fInterpolationDuration);
    return true;
}





































































































































































































































// match: 0x014377F0
Axon_Project_Move_Registry::~Axon_Project_Move_Registry()
{
}
// match: 0x014378C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_Project_Move_Registry::AddMoves()
{
    Axon_Move_Registry::AddMoves();


    m_xMoveDescTree.AddNode(Sniper2_Move_MoveWithTargetPosAndOri::GetStaticHash(), new Sniper2_Move_Desc<Sniper2_Msg_AIMoveStart_WithTargetPosAndOri, Sniper2_AIMoveWithPosAndOriMsgRuntimeData>("Move With Target Pos and Ori"));
    m_xMoveDescTree.AddNode(Sniper2_Move_ShotReaction::GetStaticHash(), new Sniper2_Move_Desc<Asura_Msg_Move, Sniper2_MoveMsgRuntimeData>("Shot Reaction"));
    m_xMoveDescTree.AddNode(Sniper2_Move_LookAround::GetStaticHash(), new Sniper2_Move_Desc<Asura_Msg_Move, Sniper2_MoveMsgRuntimeData>("Look Around"));
    m_xMoveDescTree.AddNode(Sniper2_Move_ReturnToPassive::GetStaticHash(), new Sniper2_Move_Desc<Asura_Msg_Move, Sniper2_MoveMsgRuntimeData>("Return To Passive"));
    m_xMoveDescTree.AddNode(Sniper2_Move_PointForward::GetStaticHash(), new Sniper2_Move_Desc<Asura_Msg_Move, Sniper2_MoveMsgRuntimeData>("Point Forward"));
    m_xMoveDescTree.AddNode(Sniper2_Move_AICover_Enter::GetStaticHash(), new Sniper2_Move_Desc<Sniper2_Msg_AIMoveStart_WithTargetPosAndOri, Sniper2_AIMoveWithPosAndOriMsgRuntimeData>("Enter Low Cover"));
    m_xMoveDescTree.AddNode(Sniper2_Move_AICover_In::GetStaticHash(), new Sniper2_Move_Desc<Asura_Msg_Move, Sniper2_MoveMsgRuntimeData>("In Low Cover"));
    m_xMoveDescTree.AddNode(Sniper2_Move_AICover_Return::GetStaticHash(), new Sniper2_Move_Desc<Sniper2_Msg_AIMoveStart_WithTargetPosAndOri, Sniper2_AIMoveWithPosAndOriMsgRuntimeData>("Return To Low Cover"));
    m_xMoveDescTree.AddNode(Sniper2_Move_AICover_EnterHigh::GetStaticHash(), new Sniper2_Move_Desc<Sniper2_Msg_AIMoveStart_WithTargetPosAndOri, Sniper2_AIMoveWithPosAndOriMsgRuntimeData>("Enter High Cover"));
    m_xMoveDescTree.AddNode(Sniper2_Move_AICover_InHigh::GetStaticHash(), new Sniper2_Move_Desc<Asura_Msg_Move, Sniper2_MoveMsgRuntimeData>("In High Cover"));
    m_xMoveDescTree.AddNode(Sniper2_Move_AICover_ReturnHigh::GetStaticHash(), new Sniper2_Move_Desc<Sniper2_Msg_AIMoveStart_WithTargetPosAndOri, Sniper2_AIMoveWithPosAndOriMsgRuntimeData>("Return To High Cover"));
}
