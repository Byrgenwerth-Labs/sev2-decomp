#pragma once

#include "Core/Sniper2_Settings.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_Vector;
class Asura_Vector_3;
struct Sniper2_LoadingScreen_ObjectiveInfo;
struct Sniper2_LoadingScreen_StartPoint;

// pdbx: 0x24BAF, 1 bytes
class Sniper2_FrontEnd_LoadingScreen {
public:
    struct Sniper2_LoadingScreen_ObjectiveInfo {
        /* 0x0000 */ unsigned int m_uObjectiveNumber;
        /* 0x0004 */ unsigned int m_uTextPage;
        /* 0x0008 */ unsigned int m_uTextID;
        /* 0x000C */ unsigned int m_uTargetValue;
    };
    static void AddConsoleCmds();
    static void AddConsoleVars();
    static bool Cmd_OnInit(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_OnUpdate(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_OnDeInit(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_ConfirmLoadout(bool bHelp);
    static bool Cmd_Loadout_ConfirmedLoadout(bool bHelp);
    static bool Cmd_Loadout_AllConfirmedLoadout(bool bHelp);
    static bool Cmd_Loadout_DummyCommand(bool bHelp);
    static bool Cmd_Map_Render(bool bHelp);
    static bool Cmd_Loadout_PopulateCurrentRifle(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateCurrentRifleNew(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateCurrentPistol(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateCurrentPistolNew(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateCurrentSecondary(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateCurrentSecondaryNew(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateRemainingItems(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateItemCount(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateItemName(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateItemNew(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_PopulateImageBox(bool bHelp);
    static bool Cmd_Loadout_PopulateDescription(bool bHelp);
    static bool Cmd_Loadout_DisplayNumeric(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_DisplayRifleBox(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_DisplayPistolBox(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Loadout_DisplaySecondaryWeaponBox(int iValue, bool bInterrogate, bool bHelp);
    static bool Cmd_Map_DisplayObjectiveNumber(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_Map_DisplayObjectiveText(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_Map_IsObjectiveReady(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_Map_IsObjectiveComplete(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_Loading_PopulateHintText(bool bHelp);
    static void ReadObjectiveInfoFromStream(Asura_Chunk_Stream &xStream, unsigned int uVersion);
    static void ReleaseObjectiveInfo();
    static void ReleaseStartPointInfo();
    static void ReleaseHintText();
    // match: 0x01676250
    // stop: EXTRA .rtc$IMZ/.rtc$TMZ in Asura_Project_LoadAndSave.obj (target .obj has no .rtc contributions; byte-exact)
    static void SetRecievedCheckpointData(bool bRecievedData) { s_bRecievedChecpointData = bRecievedData; }
    static bool GetRecievedCheckpointData();
private:
    static const unsigned int uCURRENT_OBJECTIVEINFO_CHUNK_VERSION;
    static const unsigned int uCURRENT_DIALOGUEEVENT_CHUNK_VERSION;
    static Asura_Collection_Vector<unsigned int> s_xHintList;
    static Asura_Collection_Vector<unsigned int> s_xHintCache;
    static Asura_Collection_Vector<Sniper2_LoadingScreen_ObjectiveInfo> s_xObjectives;
    static Asura_Collection_Vector<Sniper2_LoadingScreen_StartPoint> s_xStartPoints;
    static unsigned int s_uNumObjectiveToDisplay;
    static unsigned int s_uNumCompletedObjectives;
    static unsigned int s_uImagePopulationIndex;
    static unsigned int s_uRandomHintIndex;
    static int s_iDialogueEventHandle;
    static bool s_bRecievedChecpointData;
    static void AddObjective(const Sniper2_LoadingScreen_ObjectiveInfo &xNewObjective);
    static void AddStartPoint(const Sniper2_LoadingScreen_StartPoint &xNewStartPosition, const unsigned int uIndex);
    static void InitialiseNumericMinAndMaxValues();
    static void UpdateItemNumericMinAndMaxValues();
    static void UpdateNumericMinAndMaxValues();
    static void RenderMarker(const Asura_Vector_3 &);
};

// guess: Sniper2_LoadingScreen_StartPoint: read by 3 modules; narrowest common header (6 readers)
// pdbx: 0x24BE2, 28 bytes
struct Sniper2_LoadingScreen_StartPoint {
    /* 0x0000 */ Asura_Vector_3 m_xPosition;
    /* 0x000C */ Asura_Vector_3 m_xAimDirection;
    /* 0x0018 */ PlayerSlot m_ePlayerSlot;
};
