#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Input/Asura_ControlMap.h"
#include "Input/Asura_Input.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Core/Sniper2_Settings.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Core/Asura_Callback.h"
#include "Core/Resources/Asura_Resource_System.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_TextureManagement.h"
static const unsigned int uSNIPER2_PLAYER_PROFILE_PADDED_SAVE_DATA_SIZE = 2048;



























// match: 0x015085F0
Sniper2_PlayerProfile::Sniper2_PlayerProfile()
    : m_bAutosave(true), m_bChanged(false), m_pxFPControlMap(NULL), m_uDifficultyBPHash(0), m_bDisableTutorialAlreadyPoppedUp(false), m_bHasCompletedGame(false)
{
}
// match: 0x015088C0
Sniper2_PlayerProfile::~Sniper2_PlayerProfile()
{
}

// match: 0x01508920
void Sniper2_PlayerProfile::AddConsoleCommands()
{
    m_xGeneralGameSettings.AddConsoleCommands();
    m_xSoundSettings.AddConsoleCommands();
    m_xDisplaySettings.AddConsoleCommands();
    m_xControlsSettings.AddConsoleCommands();
    Sniper2_PlayerProfileLoadAndSave::AddConsoleCmdsAndVars();
}
// match: 0x015089D0
void Sniper2_PlayerProfile::AddConsoleVars()
{
    m_xGeneralGameSettings.AddConsoleVars();
}

// match: 0x01508A30
void Sniper2_PlayerProfile::SetLocalToDefaults()
{
    m_xGeneralGameSettings.SetLocalToDefaults();
    m_xSoundSettings.SetLocalToDefaults();
    m_xDisplaySettings.SetLocalToDefaults();
    m_xControlsSettings.SetLocalToDefaults();
}

// match: 0x01508AD0
void Sniper2_PlayerProfile::SetDisplaySettings(const Sniper2_Platform_DisplaySettings &xDisplaySettings)
{
    SetChanged(m_xDisplaySettings != xDisplaySettings);
    m_xDisplaySettings = xDisplaySettings;
    m_xDisplaySettings.ApplySettings();
}

// match: 0x01508C70
void Sniper2_PlayerProfile::SetSoundSettings(const Sniper2_SoundSettings &xSoundSettings)
{
    SetChanged(m_xSoundSettings != xSoundSettings);
    m_xSoundSettings = xSoundSettings;
    m_xSoundSettings.ApplySettings();
}

// match: 0x01508D80
void Sniper2_PlayerProfile::SetControlsSettings(const Sniper2_ControlsSettings &xControlsSettings)
{
    SetChanged(m_xControlsSettings != xControlsSettings);
    m_xControlsSettings = xControlsSettings;
    m_xControlsSettings.ApplySettings();
}

// match: 0x01508EA0
void Sniper2_PlayerProfile::SetGeneralGameSettings(const Sniper2_GeneralGameSettings &xGeneralGameSettings)
{
    SetChanged(m_xGeneralGameSettings != xGeneralGameSettings);
    m_xGeneralGameSettings = xGeneralGameSettings;
    m_xGeneralGameSettings.ApplySettings();
}


// match: 0x01508FA0
unsigned int Sniper2_PlayerProfile::GetSaveSize()
{
    ASURA_ASSERT(uSNIPER2_PLAYER_PROFILE_PADDED_SAVE_DATA_SIZE > sizeof(Sniper2_PlayerProfile), "Size being assigned to save data is smaller than size of data!");
    return uSNIPER2_PLAYER_PROFILE_PADDED_SAVE_DATA_SIZE;
}

// match: 0x01509040
void Sniper2_PlayerProfile::SetFPKeyMappings(Asura_ControlMap &xFPControlMap)
{
    m_pxFPControlMap = &xFPControlMap;
}

// match: 0x01509090
unsigned int Sniper2_PlayerProfile::GetKeyIDFromControlID(unsigned int uControlID, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType)
{
    if (m_pxFPControlMap != NULL) {
        uCurrentControllerIndex = m_pxFPControlMap->GetControllerIndex();
        const Asura_ControlMapping *pxMapping = m_pxFPControlMap->GetMapping(uControlID);
        if (pxMapping != NULL) {
            eControlType = pxMapping->GetType();
            return pxMapping->GetControlID();
        }
    }
    return static_cast<unsigned short>(Asura_Input::GetNumKeys(uCurrentControllerIndex));
}

// match: 0x015091D0
void Sniper2_PlayerProfile::ApplyControllerConfig()
{
    Sniper2_PlayerProfileLoadAndSave::Platform_ControlConfigApply();
}
// match: 0x01509220
void Sniper2_PlayerProfile::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(CURRENT_CHUNK_VERSION);
    xStream << m_bDisableTutorialAlreadyPoppedUp;
    xStream << m_bHasCompletedGame;
    m_xGeneralGameSettings.WriteToChunkStream(xStream);
    m_xSoundSettings.WriteToChunkStream(xStream);
    m_xDisplaySettings.WriteToChunkStream(xStream);
    m_xControlsSettings.WriteToChunkStream(xStream);
    m_xLocalStats.WriteToChunkStream(xStream);
}

// match: 0x01509330
void Sniper2_PlayerProfile::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{











    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion < FIRST_VALID_CHUNK_VERSION) {
        return;
    }

    switch (uVersion) {
    case 100002:
        {
            xStream >> m_bDisableTutorialAlreadyPoppedUp;
            xStream >> m_bHasCompletedGame;
            m_xGeneralGameSettings.ReadFromChunkStream(xStream);
            m_xSoundSettings.ReadFromChunkStream(xStream);
            m_xDisplaySettings.ReadFromChunkStream(xStream);
            m_xControlsSettings.ReadFromChunkStream(xStream);
            m_xLocalStats.ReadFromChunkStream(xStream);
            break;
        }
    case 100001:
        {
            xStream >> m_bDisableTutorialAlreadyPoppedUp;
            m_xGeneralGameSettings.ReadFromChunkStream(xStream);
            m_xSoundSettings.ReadFromChunkStream(xStream);
            m_xDisplaySettings.ReadFromChunkStream(xStream);
            m_xControlsSettings.ReadFromChunkStream(xStream);
            m_xLocalStats.ReadFromChunkStream(xStream);
            break;
        }
    case 100000:
        {
            m_xGeneralGameSettings.ReadFromChunkStream(xStream);
            m_xSoundSettings.ReadFromChunkStream(xStream);
            m_xDisplaySettings.ReadFromChunkStream(xStream);
            m_xControlsSettings.ReadFromChunkStream(xStream);
            m_xLocalStats.ReadFromChunkStream(xStream);
            break;
        }
    default:
        {
            ASURA_ASSERT(false, "Unhandled profile Settings Cloud Version.");
            break;
        }
    }

    m_xGeneralGameSettings.ApplySettings();
    m_xSoundSettings.ApplySettings();
    m_xDisplaySettings.ApplySettings();
    m_xControlsSettings.ApplySettings();
}
