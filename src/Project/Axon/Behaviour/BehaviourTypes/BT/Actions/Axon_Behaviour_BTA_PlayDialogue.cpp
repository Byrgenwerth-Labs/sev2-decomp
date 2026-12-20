#include "Axon_Behaviour_BTA_PlayDialogue.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlayDialogue.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

#include "Rendering/Asura_Font_System.h"
#include "Sound/Asura_Dialogue.h"
#include "Sound/Asura_Dialogue_System.h"






























// match: 0x0181E200
Axon_Behaviour_BTA_PlayDialogue::Axon_Behaviour_BTA_PlayDialogue(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE, xBrain)
    , m_uDialogueEventHashID(0)
{
}
// match: 0x0181E340
bool Axon_Behaviour_BTA_PlayDialogue::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_PLAY_DIALOGUE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0181E3C0
bool Axon_Behaviour_BTA_PlayDialogue::Activate()
{
    if (!PARENT::Activate())
    {
        return false;
    }

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_PLAY_DIALOGUE))
    {
        const Axon_BehaviourParams_BTA_PlayDialogue &xPDParams = static_cast<const Axon_BehaviourParams_BTA_PlayDialogue &>(xParams);

        Asura_Hash_ID_Wrapper xDialogueHashID;
        Asura_Any_Type xDialogueAnyType;
        if (xPDParams.m_xDialogueMeta.ResolveToValue(*this, xDialogueAnyType, Asura_Any_Type::s_xEmpty) && xDialogueAnyType.CopyTo(xDialogueHashID))
        {
            m_uDialogueEventHashID = xDialogueHashID;
            GetBrain().PlayDialogueEvent(m_uDialogueEventHashID);

            if (!xPDParams.m_bWaitForDialogueCompletion)
            {
                SetFinished(true);
            }
            return true;
        }
        else
        {
            SetInError(true);
            SetFinished(true);
        }
    }

    return false;
}


// match: 0x0181E5C0
void Axon_Behaviour_BTA_PlayDialogue::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_PlayDialogue::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1)
    { // RULE-EXCEPTION: R17, original has an explicit empty branch for version 1
    }
    else if (uVersion == 0)
    {
        Axon_MetaValue xDialogueMeta;
        xDialogueMeta.ReadFromChunkStream(xStream);

        unsigned int uFlags;
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xReadBitfieldWrapper(uFlags);
        xStream >> xReadBitfieldWrapper;
    }
}
// match: 0x0181E7A0
void Axon_Behaviour_BTA_PlayDialogue::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}


// match: 0x0181E810
void Axon_Behaviour_BTA_PlayDialogue::PerFrameUpdate(const float fTimeslice)
{
    PARENT::PerFrameUpdate(fTimeslice);

    SetFinished(m_uDialogueEventHashID == 0 || !GetBrain().IsPlayingDialogueEvent(m_uDialogueEventHashID));
}

// match: 0x0181E8D0
void Axon_Behaviour_BTA_PlayDialogue::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);

    Asura_String xDialogueString;

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_PLAY_DIALOGUE))
    {
        const Axon_BehaviourParams_BTA_PlayDialogue &xPDParams = static_cast<const Axon_BehaviourParams_BTA_PlayDialogue &>(xParams);

        Asura_Hash_ID_Wrapper xDialogueHashID;
        Asura_Any_Type xDialogueAnyType;
        if (xPDParams.m_xDialogueMeta.ResolveToValue(*this, xDialogueAnyType, Asura_Any_Type::s_xEmpty) && xDialogueAnyType.CopyTo(xDialogueHashID))
        {
            if (xDialogueHashID == 0u)
            {
                xDialogueString = "*unset*";
            }
            else
            {
                const Asura_Dialogue_Event *pxEvent = Asura_Dialogue_System::FindEvent(xDialogueHashID);
                if (pxEvent != NULL)
                {
                    xDialogueString += pxEvent->GetName();
                }
                else
                {
                    xDialogueString += "NOT FOUND";
                }
            }
        }
    }

    if (xDialogueString.IsBlank())
    {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "A: %s", GetParams().GetName());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
    }
    else
    {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "A: %s - %s", GetParams().GetName(), xDialogueString.GetString());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
    }
}
