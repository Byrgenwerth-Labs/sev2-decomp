#include "Axon_Behaviour_BTD_Dbg_Breakpoint.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Dbg_Breakpoint.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Core/Axon_Messages.h"
#include "Network/Asura_Network.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Font_System.h"





























// match: 0x01843940
// Axon_Behaviour_BTD_Dbg_Breakpoint::Axon_Behaviour_BTD_Dbg_Breakpoint
Axon_Behaviour_BTD_Dbg_Breakpoint::Axon_Behaviour_BTD_Dbg_Breakpoint(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_DBG_BREAKPOINT, xBrain), m_bCachedIsFinished(false), m_bCachedIsInError(false), m_bBreakOnExitDueToSuccess(false), m_bBreakOnExitDueToFailure(false)
{
}
// match: 0x01843A90
bool Axon_Behaviour_BTD_Dbg_Breakpoint::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_DBG_BREAKPOINT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01843B10
void Axon_Behaviour_BTD_Dbg_Breakpoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Dbg_Breakpoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xStream >> m_bBreakOnExitDueToSuccess;
    xStream >> m_bBreakOnExitDueToFailure;
}
// match: 0x01843C60
void Axon_Behaviour_BTD_Dbg_Breakpoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_bBreakOnExitDueToSuccess;
    xStream << m_bBreakOnExitDueToFailure;
}
// match: 0x01843CF0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTD_Dbg_Breakpoint::Activate() {
    if (!Axon_Behaviour::Activate())
    {
        return false;
    }

    bool bHaveBroken = false;


    const Axon_BehaviourParams_BTD_Dbg_Breakpoint *pxBParams = NULL;

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_DBG_BREAKPOINT)) {

        pxBParams = static_cast<const Axon_BehaviourParams_BTD_Dbg_Breakpoint *>(&xParams);

        if (pxBParams->m_abShouldBreak[PARAMS_TYPE::EVENT_ONENTRY] && !GetBrain().GetBreakpointsDisabled()) {

            PauseBrain();

            GetBrain().AddHeadDebugText("Hit breakpoint", 0.5f, 999.0f, 0xFFFFFFFFu, 0u);






            bHaveBroken = true;
        }
    }



    if (bHaveBroken) {

        if (!GetChild()) {

            m_bCachedIsFinished = true;
            return true;
        }
        else if (!GetChild()->Activate()) {

            m_bCachedIsFinished = true;
            m_bCachedIsInError = true;
            return false;
        }
        else if (GetChild()->IsFinished()) {

            m_bCachedIsFinished = true;
            if (GetChild()->IsInError()) {

                m_bCachedIsInError = true;
            }
        }
    }
    else {

        if (!GetChild()) {

            SetFinished(true);
            return true;
        }
        else if (!GetChild()->Activate()) {

            SetFinished(true);
            SetInError(true);
            return false;
        }
        else if (GetChild()->IsFinished()) {





            const bool bShouldBreakOnFailure = pxBParams != NULL && pxBParams->m_abShouldBreak[PARAMS_TYPE::EVENT_ONFAILURE] && !GetBrain().GetBreakpointsDisabled();







            const bool bShouldBreakOnSuccess = pxBParams != NULL && pxBParams->m_abShouldBreak[PARAMS_TYPE::EVENT_ONSUCCESS] && !GetBrain().GetBreakpointsDisabled();




            if (GetChild()->IsInError()) {

                if (bShouldBreakOnFailure) {

                    m_bCachedIsInError = true;


                    PauseBrain();

                    GetBrain().AddHeadDebugText("Hit breakpoint", 0.5f, 999.0f, 0xFFFFFFFFu, 0u);







                } else {

                    SetInError(true);
                }
            }
            else if (bShouldBreakOnSuccess) {


                PauseBrain();

                GetBrain().AddHeadDebugText("Hit breakpoint", 0.5f, 999.0f, 0xFFFFFFFFu, 0u);







            }
            if (bShouldBreakOnFailure || bShouldBreakOnSuccess) {

                m_bCachedIsFinished = true;
            }
            else {

                SetFinished(true);
            }
        }
    }

    return true;
}
// match: 0x018441C0
void Axon_Behaviour_BTD_Dbg_Breakpoint::Deactivate()
{

    if (m_bBreakOnExitDueToSuccess) {

        PauseBrain();

        GetBrain().AddHeadDebugText("Hit breakpoint", 0.5f, 999.0f, 0xFFFFFFFFu, 0u);






    } else if (m_bBreakOnExitDueToFailure) {

        PauseBrain();

        GetBrain().AddHeadDebugText("Hit breakpoint", 0.5f, 999.0f, 0xFFFFFFFFu, 0u);






    } else {

        const Axon_BehaviourParams &xParams = GetParams();
        if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_DBG_BREAKPOINT)) {


            const Axon_BehaviourParams_BTD_Dbg_Breakpoint &xBParams = static_cast<const Axon_BehaviourParams_BTD_Dbg_Breakpoint &>(xParams);


            if (xBParams.m_abShouldBreak[PARAMS_TYPE::EVENT_ONEXIT] && !GetBrain().GetBreakpointsDisabled()) {

                PauseBrain();

                GetBrain().AddHeadDebugText("Hit breakpoint", 0.5f, 999.0f, 0xFFFFFFFFu, 0u);







            }
        }
    }
    Axon_Behaviour::Deactivate();
}
// match: 0x018443F0
void Axon_Behaviour_BTD_Dbg_Breakpoint::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);


    if (m_bCachedIsFinished || m_bCachedIsInError) {

        SetFinished(m_bCachedIsFinished);
        SetInError(m_bCachedIsInError);
        return;
    }

    if (IsFinished()) {

        return;
    }

    if (!GetChild()) {

        SetInError(true);
        SetFinished(true);
        return;
    }


    const Axon_BehaviourParams_BTD_Dbg_Breakpoint *pxBParams = NULL;

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_DBG_BREAKPOINT)) {

        pxBParams = static_cast<const Axon_BehaviourParams_BTD_Dbg_Breakpoint *>(&xParams);
    }




    if (GetChild()->IsFinished()) {

        if (GetChild()->IsInError()) {





            m_bBreakOnExitDueToFailure = pxBParams != NULL && pxBParams->m_abShouldBreak[PARAMS_TYPE::EVENT_ONFAILURE] && !GetBrain().GetBreakpointsDisabled();

            SetInError(true);


        } else {




            m_bBreakOnExitDueToSuccess = pxBParams != NULL && pxBParams->m_abShouldBreak[PARAMS_TYPE::EVENT_ONSUCCESS] && !GetBrain().GetBreakpointsDisabled();

        }

        SetFinished(true);
    }
}

// match: 0x01844650
void Axon_Behaviour_BTD_Dbg_Breakpoint::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x01844740
void Axon_Behaviour_BTD_Dbg_Breakpoint::PauseBrain()
{
    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_AXON_SET_PAUSED, sizeof(Axon_Msg_Set_Paused), 0, NULL);
    if (pxMessage != NULL)
    {
        Axon_Msg_Set_Paused *pxSPMessage = static_cast<Axon_Msg_Set_Paused *>(pxMessage->GetData());
        pxSPMessage->m_bPause = true;
        GetBrain().DoHandleMessage(pxMessage);
        Asura_Network::DestroyMessage(pxMessage);
    }
}
