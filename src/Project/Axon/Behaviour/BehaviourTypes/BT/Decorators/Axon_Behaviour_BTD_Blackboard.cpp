#include "Axon_Behaviour_BTD_Blackboard.h"
#include "Blackboard/Asura_Blackboard.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Blackboard.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Rendering/Asura_Font_System.h"































// match: 0x01842D50
Axon_Behaviour_BTD_Blackboard::Axon_Behaviour_BTD_Blackboard(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_BLACKBOARD, xBrain), m_pxBlackboard(NULL)
{
}
// match: 0x01842E40
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_Behaviour_BTD_Blackboard::~Axon_Behaviour_BTD_Blackboard() {
    delete m_pxBlackboard;
}
// match: 0x01842EF0
bool Axon_Behaviour_BTD_Blackboard::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_BLACKBOARD) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01842F70
void Axon_Behaviour_BTD_Blackboard::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Blackboard::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0)
    {
        bool bSavedBlackboard;
        xStream >> bSavedBlackboard;
        if (bSavedBlackboard)
        {
            m_pxBlackboard = new Asura_Blackboard;
            if (m_pxBlackboard != NULL)
            {
                m_pxBlackboard->ReadFromChunkStream(xStream);
            }
        }
    }
}
// match: 0x01843170
void Axon_Behaviour_BTD_Blackboard::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    if (m_pxBlackboard != NULL)
    {
        xStream << true;
        m_pxBlackboard->WriteToChunkStream(xStream);
    }
    else
    {
        xStream << false;
    }
}
// match: 0x01843210
void Axon_Behaviour_BTD_Blackboard::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_BLACKBOARD))
    {
        const Axon_BehaviourParams_BTD_Blackboard *pxBParams = static_cast<const Axon_BehaviourParams_BTD_Blackboard *>(pxParams);



        if (pxBParams->m_pxBlackboard != NULL)
        {
            m_pxBlackboard = new Asura_Blackboard;
            if (m_pxBlackboard != NULL)
            {
                *m_pxBlackboard = *pxBParams->m_pxBlackboard;
            }
        }
    }
}
// match: 0x01843330
bool Axon_Behaviour_BTD_Blackboard::Activate()
{
    if (!PARENT::Activate())
    {
        return false;
    }

    if (!GetChild())
    {
        SetFinished(true);
        return true;
    }
    else if (GetChild()->Activate())
    {
        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
        return true;
    }
    else
    {
        SetFinished(true);
        SetInError(true);
        return false;
    }
}
// match: 0x01843460
void Axon_Behaviour_BTD_Blackboard::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (GetChild())
    {
        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
    }
    else
    {
        SetFinished(true);
    }
}
// match: 0x01843520
Asura_Blackboard *Axon_Behaviour_BTD_Blackboard::GetBlackboard(const unsigned int uBlackboardTemplateHashID) const
{
    if (m_pxBlackboard != NULL && m_pxBlackboard->GetTemplateHashID() == uBlackboardTemplateHashID)
    {
        return m_pxBlackboard;
    }
    else
    {
        return NULL;
    }
}
// match: 0x018435A0
bool Axon_Behaviour_BTD_Blackboard::GetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_Any_Type &xAnyType) const
{
    if (m_pxBlackboard != NULL && m_pxBlackboard->GetTemplateHashID() == xBlackboardVarRef.m_uBlackboardTemplateHashID)
    {
        return m_pxBlackboard->GetVariable(xBlackboardVarRef.m_uBlackboardVarHashID, xAnyType);
    }
    else
    {
        return false;
    }
}
// match: 0x01843630
bool Axon_Behaviour_BTD_Blackboard::SetBlackboardVar(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, const Asura_Any_Type &xAnyType)
{
    if (m_pxBlackboard != NULL && m_pxBlackboard->GetTemplateHashID() == xBlackboardVarRef.m_uBlackboardTemplateHashID)
    {
        return m_pxBlackboard->SetVariable(xBlackboardVarRef.m_uBlackboardVarHashID, xAnyType);
    }
    else
    {
        return false;
    }
}

// match: 0x018436C0
bool Axon_Behaviour_BTD_Blackboard::GetBlackboardVarName(const Asura_Blackboard_Var_Ref &xBlackboardVarRef, Asura_String &xName) const
{
    if (m_pxBlackboard != NULL && m_pxBlackboard->GetTemplateHashID() == xBlackboardVarRef.m_uBlackboardTemplateHashID)
    {
        const Asura_String *pxName = m_pxBlackboard->GetVariableName(xBlackboardVarRef.m_uBlackboardVarHashID);
        if (pxName != NULL)
        {
            xName = *pxName;
            return true;
        }
    }

    return false;
}














// match: 0x01843770
void Axon_Behaviour_BTD_Blackboard::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
