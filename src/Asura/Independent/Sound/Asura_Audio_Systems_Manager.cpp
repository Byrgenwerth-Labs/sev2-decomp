#include "Sound/Asura_Audio_Systems_Manager.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Phonon.h"
#include "Sound/Asura_StreamingBackgroundSound_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "Sound/Asura_ReverbVolume_System.h"
#include "Sound/Asura_Audio_Debug.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"

// data: 0x01BE6890
bool Asura_Audio_Systems_Manager::s_bIsInitialised = false;
















// match: 0x01185040
void Asura_Audio_Systems_Manager::Initialise()
{
    if (IsInitialised()) {

        ASURA_ASSERT(false, "Asura_Audio_Systems_Manager has already been initialised");
        return;
    }

    Asura_Audio_System::Initialise();

    Asura_Sound_Mixer_System::Initialise();
    Asura_Sound_Event_System::Initialise();

    Asura_Dialogue_System::Initialise();

    Asura_Phonon_System::Initialise();
    Asura_StreamingBackgroundSound_System::Initialise();
    Asura_Dynamic_Music_System::Initialise();

    Asura_ReverbVolume_System::Initialise();


    Asura_Audio_Debug::Initialise();


    s_bIsInitialised = true;
}

// match: 0x01185140
void Asura_Audio_Systems_Manager::Update(const unsigned int uUpdateFlags)
{

    if ((uUpdateFlags & 0x01000000) == 0) {
        static bool bHappenedPreviousUpdate = false;
        static unsigned int uLastFrameNumber = 0xFFFFFFFF;

        unsigned int uNewFrameNumber = Asura_Timers::GetFrameNumber();
        if (uNewFrameNumber == uLastFrameNumber) {



            ASURA_ASSERT(!bHappenedPreviousUpdate, "Audio updated twice in a single frame");
            uLastFrameNumber = uNewFrameNumber;
            bHappenedPreviousUpdate = true;

        } else {

            bHappenedPreviousUpdate = false;
        }
    }


    if (!IsInitialised()) {

        ASURA_ASSERT(false, "Should not be updating Asura_Audio_Systems_Manager without initialising first");
        return;
    }

    ASURA_CPU_PROFILE_START(56, "Sound update");



    Asura_Audio_System::SetShouldUpdateOcclusion((uUpdateFlags & 0x40) != 0);
    Asura_Audio_System::Update();



    if ((uUpdateFlags & 0x80) != 0) {

        Asura_Sound_Mixer_System::Update();
    }

    if ((uUpdateFlags & 0x01) != 0) {

        Asura_Sound_Event_System::Update();
    }


    if ((uUpdateFlags & 0x02) != 0) {

        Asura_Dialogue_System::Update();
    }


    if ((uUpdateFlags & 0x04) != 0) {

        Asura_Phonon_System::Update();
    }

    if ((uUpdateFlags & 0x10) != 0) {

        Asura_StreamingBackgroundSound_System::Update();
    }

    if ((uUpdateFlags & 0x08) != 0) {

        Asura_Dynamic_Music_System::Update();
    }


    if ((uUpdateFlags & 0x20) != 0) {

        Asura_ReverbVolume_System::Update();
    }


    Asura_CPUProfile_Renderer::StopProfile(56);
}

// match: 0x011853A0
void Asura_Audio_Systems_Manager::Reset()
{
    if (IsInitialised()) {

        Asura_Sound_Mixer_System::Reset();

        Asura_Dialogue_System::Reset();

        Asura_Phonon_System::Reset();
        Asura_StreamingBackgroundSound_System::Reset();
        Asura_Dynamic_Music_System::Reset();

        Asura_ReverbVolume_System::Reset();




        Asura_Sound_Event_System::Reset();



        Asura_PC_Steamworks::PreAudioReset();


        Asura_Audio_System::Reset();
    }
}

// match: 0x01185430
void Asura_Audio_Systems_Manager::Shutdown()
{
    if (!IsInitialised()) {

        ASURA_ASSERT(false, "Should not be shutting down Asura_Audio_Systems_Manager without initialising first");
        return;
    }


    Asura_Audio_Debug::Shutdown();


    Asura_ReverbVolume_System::Shutdown();

    Asura_Dynamic_Music_System::Shutdown();
    Asura_StreamingBackgroundSound_System::Shutdown();
    Asura_Phonon_System::Shutdown();

    Asura_Dialogue_System::Shutdown();

    Asura_Sound_Event_System::Shutdown();
    Asura_Sound_Mixer_System::Shutdown();

    Asura_Audio_System::Shutdown();

    s_bIsInitialised = false;
}

// match: 0x01185530
bool Asura_Audio_Systems_Manager::IsInitialised()
{
    return s_bIsInitialised;
}
