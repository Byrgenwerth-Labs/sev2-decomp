#pragma once

#include "GUIMenu/Asura_GUIMenu_CommandConsole.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
class Asura_Chunk_Stream;
class Asura_GUIMenu_ButtonSettings;
class Asura_GUIMenu_Widget_Button;

// pdbx: 0xFA3C, 28 bytes
class Asura_GUIMenu_ActionButtonCommand {
public:
    /* 0x0000 */ Asura_GUIMenu_ConsoleCmd m_xCommand;
};

// pdbx: 0xFA30, 8 bytes
class Asura_GUIMenu_CommandManager {
public:
    Asura_GUIMenu_CommandManager();
    ~Asura_GUIMenu_CommandManager();
    void Initialise(unsigned int uMaxCommands);
    void Shutdown();
    void Execute(bool bPlaySoundEffect, Asura_GUIMenu_Widget_Button *pxOwnerButton) const;
    void Execute(int iArgument, bool bPlaySoundEffect) const;
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void SetActionButtonCount(unsigned int uAvailableActionButtons);
    Asura_GUIMenu_ActionButtonCommand *GetActionButtonCommandData(unsigned int uIndex);
    const Asura_GUIMenu_ActionButtonCommand *GetActionButtonCommandData(unsigned int uIndex) const;
    void Copy(const Asura_GUIMenu_CommandManager *pxCmdManager);
    // match: 0x00F7F2F0
    unsigned int GetActionButtonCount() const { return m_uNumActionButtonCommands; }
private:
    void ClearVariables();
    static void DefaultOutputCallback(const wchar_t *);
    /* 0x0000 */ Asura_GUIMenu_ActionButtonCommand *m_pxActionButtonCommand;
    /* 0x0004 */ unsigned int m_uNumActionButtonCommands;
};

// pdbx: 0xFA53, 8 bytes
class Asura_GUIMenu_ButtonSettings_Manager {
public:
    Asura_GUIMenu_ButtonSettings_Manager();
    ~Asura_GUIMenu_ButtonSettings_Manager();
    void Initialise(unsigned int uMaxSettings);
    void Copy(const Asura_GUIMenu_ButtonSettings_Manager *pxSource);
    void Shutdown();
    void Execute(unsigned int uButtonAcceptType, bool bPlaySoundEffect, Asura_GUIMenu_Widget_Button *pxOwnerButton) const;
    void Execute(unsigned int uButtonAcceptType, int iArgument, bool bPlaySoundEffect) const;
    // match: 0x00F9A590
    unsigned int GetButtonSettingsCount() const { return m_uNumButtonSettings; }
    void SetButtonSettingsCount(unsigned int uAvailableButtonsSettings);
    Asura_GUIMenu_ButtonSettings *GetButtonSettingsData(unsigned int uIndex);
    Asura_GUIMenu_ButtonSettings *GetButtonSettingsDataFromKeyPress(unsigned int uButtonAcceptType);
    Asura_GUIMenu_ButtonSettings *AddButtonSettingsData(unsigned int uButtonAcceptType);
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool ReadFromVersion1ChunkStream(Asura_Chunk_Stream &xStream);
    /* 0x0000 */ Asura_GUIMenu_ButtonSettings *m_pxButtonSettings;
    /* 0x0004 */ unsigned int m_uNumButtonSettings;
};
// guess: Asura_GUIMenu_ButtonSettings: out-of-line functions in Asura_GUIMenu_CommandManager.cpp (7)
// pdbx: 0xFA61, 16 bytes
class Asura_GUIMenu_ButtonSettings {
public:
    Asura_GUIMenu_ButtonSettings();
    ~Asura_GUIMenu_ButtonSettings();
    void Copy(const Asura_GUIMenu_ButtonSettings *pxSource);
    void SetHotLink(unsigned int uHashID);
    unsigned int GetHotLink();
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    const char *GetKeyPressName();
    /* 0x0000 */ unsigned int m_uHashLinkToObject;
    /* 0x0004 */ Asura_GUIMenu_CommandManager m_xCommands;
    /* 0x000C */ unsigned int m_uButtonAction;
};
