#pragma once

#include "Core/Sniper2_Settings.h"

// pdbx: 0xA465, 20 bytes
class Sniper2_MapRotationEntry {
public:
    Sniper2_MapRotationEntry();
    /* 0x0000 */ unsigned int m_uMapHash;
    /* 0x0004 */ unsigned char m_ucGametype;
    /* 0x0008 */ unsigned int m_uTimeLimit;
    /* 0x000C */ unsigned int m_uScoreLimit;
    /* 0x0010 */ unsigned char m_uNumOfTeams;
};

// pdbx: 0x2354F, 1 bytes
class Sniper2_MapRotation {
public:
    static void AddConsoleCmdsAndVars();
    static bool AddMapToRotation(unsigned int uMapHashID, unsigned char ucGametype, unsigned int uTimeLimit, unsigned int uScoreLimit, unsigned char uNumOfTeams);
    static void RemoveMapRotationSlot(unsigned int uMapRotationSlot);
    static void ResetMapRotations();
    static void RotateMap();
    static void RotateMapIndex(unsigned int uIndex);
    static unsigned int GetNumMapsInRotation();
    static unsigned int GetCurrentMapRotationSlot();
    static unsigned int GetMapRotationMapHashID(unsigned int uMapRotationSlot);
    static GameType GetMapRotationGametype(unsigned int uMapRotationSlot);
    static unsigned int GetMapRotationTimeLimit(unsigned int uMapRotationSlot);
    static unsigned int GetMapRotationScoreLimit(unsigned int uMapRotationSlot);
    static unsigned char GetMapRotationNumOfTeams(unsigned int uMapRotationSlot);
    static GameType GetGametypeFromAbbreviatedName(const char *szGametype);
    static const char *GetGametypeAbbreviatedName(GameType eGametype);
private:
    static bool Cmd_AddMapToRotation(const char *szDetails, bool bInterrogate, bool bHelp);
    static bool Cmd_RemoveMapRotation(unsigned int uSlot, bool bInterrogate, bool bHelp);
    static bool Cmd_RotateMapIndex(unsigned int uIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_ClearMapRotation(bool bHelp);
    static bool Cmd_ListMapRotation(bool bHelp);
    static bool Cmd_ListMaps(bool bHelp);
    static bool Cmd_PopulateMapName(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateMapGametype(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateMapTimeLimit(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static bool Cmd_PopulateMapScoreLimit(unsigned int uElementIndex, bool bInterrogate, bool bHelp);
    static const char *s_aszGametypeAbbreviatedNames[4];
    static bool s_abValidGametype[4];
    static Sniper2_MapRotationEntry s_axMapRotationSlots[64];
    static unsigned int s_uNumMapsInRotation;
    static unsigned int s_uCurrentMapInRotation;
};
