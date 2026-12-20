#include "GUIMenu/Asura_GUIMenu_CommandManager.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Modifier.h"
#include "GUIMenu/Asura_GUIMenu_Widget_Button.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

#define ASURA_GUIMENU_MAX_ALLOWED_MANAGER_COMMANDS 4

struct ActionAcceptButtonLookUp {
    const char *m_szName;
    unsigned int m_uValue;
};

// data: 0x01A2E5F0
static ActionAcceptButtonLookUp g_axActionAcceptButtonLookUp[14] = {
    { "Accept", 0x0010 },
    { "Alt Accept 1", 0x0020 },
    { "Alt Accept 2", 0x0040 },
    { "Alt Accept 3", 0x0080 },
    { "Alt Accept 4", 0x0100 },
    { "Alt Accept 5", 0x0200 },
    { "Alt Accept 6", 0x0400 },
    { "Alt Accept 7", 0x0800 },
    { "Alt Accept 8", 0x1000 },
    { "Alt Accept 9", 0x2000 },
    { "Pad Up", 0x0001 },
    { "Pad Down", 0x0002 },
    { "Pad Left", 0x0004 },
    { "Pad Right", 0x0008 },
};
















































// match: 0x00F7D670
const char *Asura_GUIMenu_ButtonSettings::GetKeyPressName()
{
    return g_axActionAcceptButtonLookUp[0].m_szName;
}

































// match: 0x00F7D6B0
Asura_GUIMenu_CommandManager::Asura_GUIMenu_CommandManager()
{
    ClearVariables();
}







// match: 0x00F7D710
Asura_GUIMenu_CommandManager::~Asura_GUIMenu_CommandManager()
{
    Shutdown();
}
// match: 0x00F7D760
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_GUIMenu_CommandManager::Initialise(unsigned int uMaxCommands)
{
    ASURA_ASSERT(uMaxCommands > 0, "");
    if (m_pxActionButtonCommand) {
        delete[] m_pxActionButtonCommand;
        m_pxActionButtonCommand = NULL;
    }




    if (!m_pxActionButtonCommand) {
        m_pxActionButtonCommand = new Asura_GUIMenu_ActionButtonCommand[uMaxCommands];
    }
}




// match: 0x00F7DAC0
void Asura_GUIMenu_CommandManager::Shutdown()
{
    if (m_pxActionButtonCommand) {
        delete[] m_pxActionButtonCommand;
        m_pxActionButtonCommand = NULL;
    }
    m_uNumActionButtonCommands = 0;
}








// match: 0x00F7DB80
void Asura_GUIMenu_CommandManager::Execute(bool bPlaySoundEffect, Asura_GUIMenu_Widget_Button *pxOwnerButton) const
{
    unsigned int u;
    unsigned int uSuccessfulCommandCount = 0;
    unsigned int uFailedCommandCount = 0;
    for (u = 0; u < m_uNumActionButtonCommands; ++u) {
        Asura_GUIMenu_ConsoleCmd &xCommand = m_pxActionButtonCommand[u].m_xCommand;
        if (xCommand.GetName().GetLength()) {
            if (xCommand.Execute(NULL, NULL)) {
                ++uSuccessfulCommandCount;
            } else {
                ++uFailedCommandCount;
            }
        }
    }

    if (bPlaySoundEffect) {
        const Asura_GUIMenu_Modifier *pxModifier = pxOwnerButton->FindModifier(ASURA_GUIMENU_MODIFY_DISABLE_GLOBAL_AUDIO);
        if (pxModifier && (pxModifier->GetIntData() & 2)) {
            bPlaySoundEffect = false;
        }
        if (bPlaySoundEffect) {
            if (uSuccessfulCommandCount > 0) {
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
            } else if (uFailedCommandCount > 0) {
                Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
            }
        }
    }
}

// match: 0x00F7DCD0
void Asura_GUIMenu_CommandManager::Execute(int iArgument, bool bPlaySoundEffect) const
{
    unsigned int u;
    unsigned int uSuccessfulCommandCount = 0;
    unsigned int uFailedCommandCount = 0;
    char acBuffer[12];
    for (u = 0; u < m_uNumActionButtonCommands; ++u) {
        Asura_GUIMenu_ConsoleCmd &xCommand = m_pxActionButtonCommand[u].m_xCommand;
        if (xCommand.GetName().GetLength()) {
            Asura_PrintfToBfr(acBuffer, "%d", sizeof(acBuffer), true, iArgument);
            if (xCommand.Execute(acBuffer, NULL)) {
                ++uSuccessfulCommandCount;
            } else {
                ++uFailedCommandCount;
            }
        }
    }

    if (bPlaySoundEffect) {
        if (uSuccessfulCommandCount > 0) {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT);
        } else if (uFailedCommandCount > 0) {
            Asura_GUIMenu_Audio::Play(ASURA_GUIMENU_AUDIO_TYPE_FAILURE);
        }
    }
}











































// match: 0x00F7DE60
bool Asura_GUIMenu_CommandManager::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    unsigned int u;
    xStream >> uVersion;
    if (uVersion > 2) {

        ASURA_ASSERTF(false, "GUIMenu Command Manager version unknown (%u > %u)", uVersion, 2);
        return false;
    }
    xStream >> m_uNumActionButtonCommands;
    if (m_uNumActionButtonCommands > 0) {
        Initialise(m_uNumActionButtonCommands);
    }
    for (u = 0; u < m_uNumActionButtonCommands; ++u) {
        m_pxActionButtonCommand[u].m_xCommand.ReadFromChunkStream(xStream);
    }

    return true;
}





































































































// match: 0x00F7E000
void Asura_GUIMenu_CommandManager::Copy(const Asura_GUIMenu_CommandManager *pxCmdManager)
{
    delete[] m_pxActionButtonCommand;
    m_uNumActionButtonCommands = pxCmdManager->m_uNumActionButtonCommands;





    m_pxActionButtonCommand = new Asura_GUIMenu_ActionButtonCommand[m_uNumActionButtonCommands];
    for (unsigned int u = 0; u < m_uNumActionButtonCommands; ++u) {
        m_pxActionButtonCommand[u].m_xCommand.Copy(&pxCmdManager->m_pxActionButtonCommand[u].m_xCommand);
    }
}





// match: 0x00F7E1E0
void Asura_GUIMenu_CommandManager::SetActionButtonCount(unsigned int uAvailableActionButtons)
{
    ASURA_ASSERT(uAvailableActionButtons < ASURA_GUIMENU_MAX_ALLOWED_MANAGER_COMMANDS, "Asura_GUIMenu_CommandManager::SetActionButtonCount - Max allowed action buttons is 4.");
    if (uAvailableActionButtons < ASURA_GUIMENU_MAX_ALLOWED_MANAGER_COMMANDS) {
        m_uNumActionButtonCommands = uAvailableActionButtons;
    }
}



// match: 0x00F7E2A0
Asura_GUIMenu_ActionButtonCommand *Asura_GUIMenu_CommandManager::GetActionButtonCommandData(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < m_uNumActionButtonCommands, "Asura_GUIMenu_CommandManager::GetActionButtonCommandData - passed index is invalid.  Returning NULL pointer.");
    if (uIndex < m_uNumActionButtonCommands) {
        return &m_pxActionButtonCommand[uIndex];
    }
    return NULL;
}


// match: 0x00F7E370
const Asura_GUIMenu_ActionButtonCommand *Asura_GUIMenu_CommandManager::GetActionButtonCommandData(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < m_uNumActionButtonCommands, "Asura_GUIMenu_CommandManager::GetActionButtonCommandData - passed index is invalid.  Returning NULL pointer.");
    if (uIndex < m_uNumActionButtonCommands) {
        return &m_pxActionButtonCommand[uIndex];
    }
    return NULL;
}

// match: 0x00F7E440
void Asura_GUIMenu_CommandManager::ClearVariables()
{
    m_uNumActionButtonCommands = 0;
    m_pxActionButtonCommand = NULL;
}

// match: 0x00F7E490
Asura_GUIMenu_ButtonSettings::Asura_GUIMenu_ButtonSettings()
{
    m_uHashLinkToObject = 0;
    m_uButtonAction = 0;
}

// match: 0x00F7E500
Asura_GUIMenu_ButtonSettings::~Asura_GUIMenu_ButtonSettings()
{
}

// match: 0x00F7E560
void Asura_GUIMenu_ButtonSettings::Copy(const Asura_GUIMenu_ButtonSettings *pxSource)
{
    m_uButtonAction = pxSource->m_uButtonAction;
    m_uHashLinkToObject = pxSource->m_uHashLinkToObject;
    m_xCommands.Copy(&pxSource->m_xCommands);
}

// match: 0x00F7E5E0
void Asura_GUIMenu_ButtonSettings::SetHotLink(unsigned int uHashID)
{
    m_uHashLinkToObject = uHashID;
}

// match: 0x00F7E630
unsigned int Asura_GUIMenu_ButtonSettings::GetHotLink()
{
    return m_uHashLinkToObject;
}

// match: 0x00F7E670
bool Asura_GUIMenu_ButtonSettings::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream >> m_uHashLinkToObject;
    xStream >> m_uButtonAction;
    m_xCommands.ReadFromChunkStream(xStream);
    return true;
}























































































































































































































































































































// match: 0x00F7E6F0
Asura_GUIMenu_ButtonSettings_Manager::Asura_GUIMenu_ButtonSettings_Manager()
{
    m_pxButtonSettings = NULL;
    m_uNumButtonSettings = 0;
}








// match: 0x00F7E740
Asura_GUIMenu_ButtonSettings_Manager::~Asura_GUIMenu_ButtonSettings_Manager()
{
    Shutdown();
}

// match: 0x00F7E790
void Asura_GUIMenu_ButtonSettings_Manager::Initialise(unsigned int uMaxSettings)
{
    if (uMaxSettings > 0 && !m_pxButtonSettings) {


        m_pxButtonSettings = new Asura_GUIMenu_ButtonSettings[uMaxSettings];
        for (unsigned int u = 0; u < uMaxSettings; ++u) {
            m_pxButtonSettings[u].m_uButtonAction = 0x10;
        }
    }
}






// match: 0x00F7E9C0
void Asura_GUIMenu_ButtonSettings_Manager::Shutdown()
{
    if (m_pxButtonSettings) {
        delete[] m_pxButtonSettings;
        m_pxButtonSettings = NULL;
    }
    m_uNumButtonSettings = 0;
}




// match: 0x00F7EA80
void Asura_GUIMenu_ButtonSettings_Manager::Copy(const Asura_GUIMenu_ButtonSettings_Manager *pxSource)
{
    delete[] m_pxButtonSettings;
    m_uNumButtonSettings = pxSource->m_uNumButtonSettings;





    m_pxButtonSettings = new Asura_GUIMenu_ButtonSettings[m_uNumButtonSettings];
    for (unsigned int u = 0; u < m_uNumButtonSettings; ++u) {
        m_pxButtonSettings[u].Copy(&pxSource->m_pxButtonSettings[u]);
    }
}



// match: 0x00F7EC40
void Asura_GUIMenu_ButtonSettings_Manager::SetButtonSettingsCount(unsigned int uAvailableButtonsSettings)
{
    ASURA_ASSERT(uAvailableButtonsSettings < ASURA_GUIMENU_MAX_ALLOWED_MANAGER_COMMANDS, "Asura_GUIMenu_CommandManager::SetActionButtonCount - Max allowed action buttons is 4.");
    if (uAvailableButtonsSettings < ASURA_GUIMENU_MAX_ALLOWED_MANAGER_COMMANDS) {
        m_uNumButtonSettings = uAvailableButtonsSettings;
    }
}

// match: 0x00F7ED00
Asura_GUIMenu_ButtonSettings *Asura_GUIMenu_ButtonSettings_Manager::GetButtonSettingsData(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < m_uNumButtonSettings, "Asura_GUIMenu_ButtonSettings_Manager::GetButtonSettingsData - passed index is invalid.  Returning NULL pointer.");
    if (uIndex < m_uNumButtonSettings) {
        return &m_pxButtonSettings[uIndex];
    }
    return NULL;
}

// match: 0x00F7EDD0
Asura_GUIMenu_ButtonSettings *Asura_GUIMenu_ButtonSettings_Manager::GetButtonSettingsDataFromKeyPress(unsigned int uButtonAcceptType)
{
    for (unsigned int u = 0; u < m_uNumButtonSettings; ++u) {
        if (m_pxButtonSettings[u].m_uButtonAction == uButtonAcceptType) {
            return &m_pxButtonSettings[u];
        }
    }
    return NULL;
}

// match: 0x00F7EE60
Asura_GUIMenu_ButtonSettings *Asura_GUIMenu_ButtonSettings_Manager::AddButtonSettingsData(unsigned int uButtonAcceptType)
{
    Asura_GUIMenu_ButtonSettings *pxSettings = &m_pxButtonSettings[m_uNumButtonSettings];
    pxSettings->m_uButtonAction = uButtonAcceptType;
    ++m_uNumButtonSettings;
    return pxSettings;
}

// match: 0x00F7EED0
void Asura_GUIMenu_ButtonSettings_Manager::Execute(unsigned int uButtonAcceptType, bool bPlaySoundEffect, Asura_GUIMenu_Widget_Button *pxOwnerButton) const
{
    for (unsigned int u = 0; u < m_uNumButtonSettings; ++u) {
        if (m_pxButtonSettings[u].m_uButtonAction & uButtonAcceptType) {
            m_pxButtonSettings[u].m_xCommands.Execute(bPlaySoundEffect, pxOwnerButton);
        }
    }
}

// match: 0x00F7EF80
void Asura_GUIMenu_ButtonSettings_Manager::Execute(unsigned int uButtonAcceptType, int iArgument, bool bPlaySoundEffect) const
{
    for (unsigned int u = 0; u < m_uNumButtonSettings; ++u) {
        if (m_pxButtonSettings[u].m_uButtonAction & uButtonAcceptType) {
            m_pxButtonSettings[u].m_xCommands.Execute(iArgument, bPlaySoundEffect);
        }
    }
}

















































// match: 0x00F7F030
bool Asura_GUIMenu_ButtonSettings_Manager::ReadFromVersion1ChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int u;
    unsigned int uNumActionButtonCommands;
    xStream >> uNumActionButtonCommands;
    Initialise(4);
    m_uNumButtonSettings = 0;
    for (u = 0; u < uNumActionButtonCommands; ++u) {
        Asura_GUIMenu_ButtonSettings *pxSettings;
        unsigned int uButtonAction;
        xStream >> uButtonAction;
        unsigned int uButtonActionFlags;
        xStream >> uButtonActionFlags;

        pxSettings = NULL;
        for (unsigned int i = 0; i < m_uNumButtonSettings; ++i) {
            if (m_pxButtonSettings[u].m_uButtonAction == uButtonAction) {
                pxSettings = &m_pxButtonSettings[u];
            }
        }
        if (!pxSettings) {
            pxSettings = &m_pxButtonSettings[m_uNumButtonSettings];
            pxSettings->m_uButtonAction = uButtonAction;
            ++m_uNumButtonSettings;
        }






















        ASURA_ASSERT(pxSettings != NULL, "");
        if (pxSettings) {
            unsigned int uNumCommands = pxSettings->m_xCommands.GetActionButtonCount();
            if (uNumCommands == 0) {
                pxSettings->m_xCommands.Initialise(4);
            }
            pxSettings->m_xCommands.SetActionButtonCount(uNumCommands + 1);
            pxSettings->m_xCommands.GetActionButtonCommandData(uNumCommands)->m_xCommand.ReadFromChunkStream(xStream);
        } else {
            pxSettings = NULL;
        }
    }
    return true;
}











// match: 0x00F7F330
bool Asura_GUIMenu_ButtonSettings_Manager::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > 2) {


        ASURA_ASSERTF(false, "GUIMenu Command Manager version unknown (%u > %u)", uVersion, 2);
        return false;
    }
    if (uVersion == 1) {
        return ReadFromVersion1ChunkStream(xStream);
    } else {
        xStream >> m_uNumButtonSettings;
        Initialise(m_uNumButtonSettings);
        for (unsigned int i = 0; i < m_uNumButtonSettings; ++i) {
            m_pxButtonSettings[i].ReadFromChunkStream(xStream);
        }
    }
    return true;
}
