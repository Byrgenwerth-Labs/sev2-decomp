#include "Axon_Behaviour_BTA_PlaySoundEvent.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlaySoundEvent.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Rendering/Asura_Font_System.h"
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"































// match: 0x0181FBB0
Axon_Behaviour_BTA_PlaySoundEvent::Axon_Behaviour_BTA_PlaySoundEvent(Axon_Brain &xBrain)
    : Axon_Behaviour_BTA_Base(AXON_BEHAVIOUR_TYPE_BTA_PLAY_SOUND_EVENT, xBrain), m_uSoundEventHashID(0)
{
}
// match: 0x0181FCF0
bool Axon_Behaviour_BTA_PlaySoundEvent::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_PLAY_SOUND_EVENT) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0181FD70
void Axon_Behaviour_BTA_PlaySoundEvent::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_PlaySoundEvent::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x0181FEA0
void Axon_Behaviour_BTA_PlaySoundEvent::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);



}

// match: 0x0181FF10
void Axon_Behaviour_BTA_PlaySoundEvent::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_String xSoundEventString;

    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_PLAY_SOUND_EVENT))
    {

        const Axon_BehaviourParams_BTA_PlaySoundEvent &xPSEParams = static_cast<const Axon_BehaviourParams_BTA_PlaySoundEvent &>(xParams);

        Asura_Any_Type xSoundEventAnyType;
        Asura_Hash_ID_Wrapper xSoundEventHashID;

        if (xPSEParams.m_xSoundEventHashID.ResolveToValue(*this, xSoundEventAnyType, Asura_Any_Type::s_xEmpty) && xSoundEventAnyType.CopyTo<Asura_Hash_ID_Wrapper>(xSoundEventHashID))
        {
            if (xSoundEventHashID == 0u)
            {
                xSoundEventString = "*unset*";
            }
            else
            {
                const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(xSoundEventHashID);
                if (pxEvent != NULL)
                {

                    xSoundEventString += pxEvent->GetName();



                }
                else
                {
                    xSoundEventString += "NOT FOUND";
                }
            }
        }
    }

    if (xSoundEventString.IsBlank())
    {


        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());
        xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;
    }
    else
    {


        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s - %s", GetParams().GetName(), xSoundEventString.GetString());
        xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;
    }
}































// match: 0x01820290
bool Axon_Behaviour_BTA_PlaySoundEvent::Activate()
{
    if (!Axon_Behaviour::Activate())
    {
        return false;
    }

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_PLAY_SOUND_EVENT))
    {
        return false;
    }


    const Axon_BehaviourParams_BTA_PlaySoundEvent &xPSEParams = static_cast<const Axon_BehaviourParams_BTA_PlaySoundEvent &>(xParams);

    Asura_Any_Type xSoundEventAnyType;
    Asura_Hash_ID_Wrapper xSoundEventHashID;

    if (xPSEParams.m_xSoundEventHashID.ResolveToValue(*this, xSoundEventAnyType, Asura_Any_Type::s_xEmpty) && xSoundEventAnyType.CopyTo<Asura_Hash_ID_Wrapper>(xSoundEventHashID))
    {
        m_uSoundEventHashID = xSoundEventHashID;
        GetBrain().PlaySoundEvent(m_uSoundEventHashID);
        SetFinished(!xPSEParams.m_bWaitForCompletion);
        return true;
    }
    else
    {




        return false;
    }
}
// match: 0x018204A0
void Axon_Behaviour_BTA_PlaySoundEvent::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    SetFinished(m_uSoundEventHashID == 0 || !GetBrain().IsPlayingSoundEvent(m_uSoundEventHashID));
}
