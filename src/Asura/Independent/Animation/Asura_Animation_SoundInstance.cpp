#include "Animation/Asura_Animation_SoundInstance.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Sound_Event_System.h"

























// match: 0x00B8AE00
// Asura_Animation_SoundInstance::StopSound
void Asura_Animation_SoundInstance::StopSound()
{
    if (m_bDialogue) {
        Asura_Dialogue_System::Stop(m_iHandle);
    }
    else {
        Asura_Sound_Event_System::Stop(m_iHandle, -1.0f, true);
    }
}
