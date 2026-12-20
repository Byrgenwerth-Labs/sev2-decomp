#include "Core/Sniper2_MapRotation.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Settings.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "FrontEnd/Sniper2_FrontEnd_Lobby.h"
#include "Interface/Asura_CommandConsole.h"
#include "Multiplayer/Sniper2_Multiplayer_GameRules.h"
#include "Network/DLC/Asura_DLC_Asset.h"

// data: 0x01A33F08
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
const char *szTIME_LIMIT_TOKEN = "TL=";
// data: 0x01A33F0C
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
const char *szSCORE_LIMIT_TOKEN = "SL=";

// data: 0x01A33F10
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
const char *Sniper2_MapRotation::s_aszGametypeAbbreviatedNames[4] = {
    "COOP",
    NULL,
    NULL,
    NULL,
};

// data: 0x01A33F20
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::s_abValidGametype[4] = {
    true,
    false,
    false,
    false,
};

// data: 0x01E63058
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int Sniper2_MapRotation::s_uNumMapsInRotation = 0;
// data: 0x01E6305C
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int Sniper2_MapRotation::s_uCurrentMapInRotation = 0;

// data: 0x01E63070
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Sniper2_MapRotationEntry Sniper2_MapRotation::s_axMapRotationSlots[64];









// match: 0x014FF350
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_MapRotation::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"MapRotation.AddMap", Cmd_AddMapToRotation);
    Asura_CommandConsole::AddCmd(L"MapRotation.RemoveMap", Cmd_RemoveMapRotation);
    Asura_CommandConsole::AddCmd(L"MapRotation.RotateMapIndex", Cmd_RotateMapIndex);
    Asura_CommandConsole::AddCmd(L"MapRotation.ClearMapRotation", Cmd_ClearMapRotation);

    Asura_CommandConsole::AddCmd(L"MapRotation.ListMapRotation", Cmd_ListMapRotation);
    Asura_CommandConsole::AddCmd(L"MapRotation.ListMaps", Cmd_ListMaps);
}











// match: 0x014FF420
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::AddMapToRotation(unsigned int uMapHashID, unsigned char ucGametype, unsigned int uTimeLimit, unsigned int uScoreLimit, unsigned char uNumOfTeams)
{
    const Sniper2_Asset_MetaData_Level *pxMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(uMapHashID, (GameType)ucGametype);
    ASURA_ASSERTF(pxMapHeader, "Map %x not allowed for gametype %S.", uMapHashID, GetGametypeAbbreviatedName((GameType)ucGametype));
    if (pxMapHeader != NULL && s_uNumMapsInRotation < 64u) {
        Sniper2_MapRotationEntry &xMapRotationSlot = s_axMapRotationSlots[s_uNumMapsInRotation++];
        xMapRotationSlot.m_uMapHash = uMapHashID;
        xMapRotationSlot.m_ucGametype = ucGametype;
        xMapRotationSlot.m_uTimeLimit = uTimeLimit;
        xMapRotationSlot.m_uScoreLimit = uScoreLimit;
        xMapRotationSlot.m_uNumOfTeams = Sniper2_Settings::IsTeamGameType((GameType)ucGametype) ? uNumOfTeams : 1;
        Asura_CommandConsole::Printf("Map added to rotation (slot %u)", GetNumMapsInRotation() - 1);
        if (GetNumMapsInRotation() == 1u) {
            RotateMap();
        }
        return true;
    }
    return false;
}












// match: 0x014FF630
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_MapRotation::RemoveMapRotationSlot(unsigned int uMapRotationSlot)
{
    ASURA_ASSERT(uMapRotationSlot < GetNumMapsInRotation(), "Invalid map rotation slot.");
    if (uMapRotationSlot < GetNumMapsInRotation()) {
        if (uMapRotationSlot == s_uCurrentMapInRotation) {
            RotateMap();
        }
        --s_uNumMapsInRotation;
        for (unsigned int u = uMapRotationSlot; u < GetNumMapsInRotation(); ++u) {
            s_axMapRotationSlots[u] = s_axMapRotationSlots[u + 1];
        }
        if (uMapRotationSlot < s_uCurrentMapInRotation) {
            --s_uCurrentMapInRotation;
        }
        if (s_uNumMapsInRotation > 0u) {
            if (s_uCurrentMapInRotation >= GetNumMapsInRotation()) {












                ASURA_ASSERT(false, "Invalid map index.");
                s_uCurrentMapInRotation = GetNumMapsInRotation() - 1;
            }
        } else {
            s_uCurrentMapInRotation = 0u;
        }
    }
}


// match: 0x014FF830
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_MapRotation::ResetMapRotations()
{
    s_uNumMapsInRotation = 0u;
}
// match: 0x014FF870
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_MapRotation::RotateMap()
{
    if (GetNumMapsInRotation() > 0) {
        RotateMapIndex((s_uCurrentMapInRotation + 1) % GetNumMapsInRotation());
    }
}

// match: 0x014FF8E0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_MapRotation::RotateMapIndex(unsigned int uIndex)
{
    if (GetNumMapsInRotation() > 0) {
        Cmd_RotateMapIndex(uIndex, false, false);
    }
}


// match: 0x014FF940
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int Sniper2_MapRotation::GetMapRotationMapHashID(unsigned int uMapRotationSlot)
{
    ASURA_ASSERT(uMapRotationSlot < GetNumMapsInRotation(), "Invalid map rotation slot.");
    if (uMapRotationSlot < GetNumMapsInRotation()) {
        return s_axMapRotationSlots[uMapRotationSlot].m_uMapHash;
    }
    return 0u;
}


// match: 0x014FFA00
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
GameType Sniper2_MapRotation::GetMapRotationGametype(unsigned int uMapRotationSlot)
{
    if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_FRONT_END_DEVELOPMENT) {
        return Sniper2_Settings::GetGameType();
    }






    ASURA_ASSERT(uMapRotationSlot < GetNumMapsInRotation(), "Invalid map rotation slot.");
    if (uMapRotationSlot < GetNumMapsInRotation()) {
        return (GameType)s_axMapRotationSlots[uMapRotationSlot].m_ucGametype;
    }
    return SNIPER2_NUM_GAMETYPES;
}


// match: 0x014FFB20
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int Sniper2_MapRotation::GetMapRotationTimeLimit(unsigned int uMapRotationSlot)
{
    ASURA_ASSERT(uMapRotationSlot < GetNumMapsInRotation(), "Invalid map rotation slot.");
    if (uMapRotationSlot < GetNumMapsInRotation()) {
        return s_axMapRotationSlots[uMapRotationSlot].m_uTimeLimit;
    }
    return 0u;
}


// match: 0x014FFBE0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned int Sniper2_MapRotation::GetMapRotationScoreLimit(unsigned int uMapRotationSlot)
{
    ASURA_ASSERT(uMapRotationSlot < GetNumMapsInRotation(), "Invalid map rotation slot.");
    if (uMapRotationSlot < GetNumMapsInRotation()) {
        return s_axMapRotationSlots[uMapRotationSlot].m_uScoreLimit;
    }
    return 0u;
}


// match: 0x014FFCA0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
unsigned char Sniper2_MapRotation::GetMapRotationNumOfTeams(unsigned int uMapRotationSlot)
{
    if (Sniper2_Core::GetGamestate() == SNIPER2_GAMESTATE_FRONT_END_DEVELOPMENT) {
        return 0;
    }





    ASURA_ASSERT(uMapRotationSlot < GetNumMapsInRotation(), "Invalid map rotation slot.");
    if (uMapRotationSlot < GetNumMapsInRotation()) {
        return s_axMapRotationSlots[uMapRotationSlot].m_uNumOfTeams;
    }
    return 0;
}


// match: 0x014FFD80
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
GameType Sniper2_MapRotation::GetGametypeFromAbbreviatedName(const char *szGametype)
{
    for (int i = 0; i < SNIPER2_NUM_GAMETYPES; ++i) {
        const unsigned int uLen = Asura_StringUtil::GetLength(s_aszGametypeAbbreviatedNames[i]);
        if (strnicmp(szGametype, s_aszGametypeAbbreviatedNames[i], uLen) == 0) {
            if (s_abValidGametype[i]) {
                return (GameType)i;
            }
            break;
        }
    }
    return SNIPER2_NUM_GAMETYPES;
}







// match: 0x014FFE50
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
const char *Sniper2_MapRotation::GetGametypeAbbreviatedName(GameType eGametype)
{
    ASURA_ASSERT(eGametype >= 0 && eGametype < SNIPER2_NUM_GAMETYPES, "Invalid gametype");
    if (eGametype >= SNIPER2_GAMETYPE_COOP && eGametype < SNIPER2_NUM_GAMETYPES) {
        return s_aszGametypeAbbreviatedNames[eGametype];
    }
    return "";
}



// match: 0x014FFF20
// stop: relocation CRC 0x9A066DCE vs 0xEB904FD8 ($LN label numbers; data CRC and all instructions/referents identical) and EXTRA .rtc
bool Sniper2_MapRotation::Cmd_AddMapToRotation(const char *szDetails, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Adds map on specified gametype, with optional setting of time limit and score limit");
        Asura_CommandConsole::Printf("Syntax: %S \"<map>\" <gametype> [%s<timelimit>] [%s<scorelimit>]", L"MapRotation.AddMap", szTIME_LIMIT_TOKEN, szSCORE_LIMIT_TOKEN);
    } else {
        char acMapName[256];
        unsigned int uCounter = 0u;
        const char *szTemp = szDetails;
        if (szTemp != NULL && *szTemp == '"') {
            ++szTemp;
            while (*szTemp && *szTemp != '"' && uCounter < 255u) {
                acMapName[uCounter++] = *szTemp++;
            }
            if (*szTemp == '"') {
                ++szTemp;
            }
        } else {
            while (*szTemp && *szTemp != ' ' && uCounter < 255u) {
                acMapName[uCounter++] = *szTemp++;
            }
        }
        acMapName[uCounter] = '\0';

        GameType eGametypeToSet = SNIPER2_NUM_GAMETYPES;
        if (*szTemp) {
            while (*szTemp == ' ') {
                ++szTemp;
            }
            eGametypeToSet = GetGametypeFromAbbreviatedName(szTemp);
        }
        if (eGametypeToSet == SNIPER2_NUM_GAMETYPES) {
            Asura_CommandConsole::Printf("Must specify a valid gametype.");
            return false;
        }

        int iPos = 0;
        unsigned int uTimeLimit = 0xFFFFFFFF;
        if (Asura_StringUtil::Contains(szTemp, szTIME_LIMIT_TOKEN, &iPos)) {
            const char *szTimeLimit = szTemp + (Asura_StringUtil::GetLength(szTIME_LIMIT_TOKEN) + iPos);
            int iValue = 0;
            if (Asura_StringUtil::GetIntValue(szTimeLimit, &iValue, false) && iValue >= 0) {
                uTimeLimit = iValue;
            } else {
                Asura_CommandConsole::Printf("Invalid timelimit.");
            }
        }

        unsigned int uScoreLimit = 0xFFFFFFFF;
        if (Asura_StringUtil::Contains(szTemp, szSCORE_LIMIT_TOKEN, &iPos)) {
            const char *szScoreLimit = szTemp + (Asura_StringUtil::GetLength(szSCORE_LIMIT_TOKEN) + iPos);
            int iValue = 0;
            if (Asura_StringUtil::GetIntValue(szScoreLimit, &iValue, false) && iValue >= 0) {
                uScoreLimit = iValue;
            } else {
                Asura_CommandConsole::Printf("Invalid scorelimit.");
            }
        }

        Asura_StringBuffer<256> xMapNameForHash(acMapName);
        unsigned int uRequestedMap = Asura_GetHashID(xMapNameForHash.GetString());
        const Sniper2_Asset_MetaData_Level *pxRequestedMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(uRequestedMap, static_cast<unsigned char>(eGametypeToSet));

        if (pxRequestedMapHeader == NULL) {
            Asura_StringBuffer<256> xLocalisedName;
            const unsigned int uNumHeaders = Asura_DLC_Asset<Sniper2_Asset_MetaData_Level>::GetNumEntries();
            for (unsigned int u = 0u; u < uNumHeaders; ++u) {
                const Sniper2_Asset_MetaData_Level *pxMapHeader = Asura_DLC_Asset<Sniper2_Asset_MetaData_Level>::GetEntryByIndex(u);
                if (pxMapHeader == NULL) {
                    continue;
                }
                xLocalisedName.Print("%S", pxMapHeader->GetLocalisedName());
                if (uRequestedMap == Asura_GetHashID(xLocalisedName.GetString())) {
                    uRequestedMap = pxMapHeader->GetMissionHash();
                    pxRequestedMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(uRequestedMap, static_cast<unsigned char>(eGametypeToSet));
                    break;
                }
            }
        }

        if (pxRequestedMapHeader != NULL) {
            if (AddMapToRotation(uRequestedMap, (unsigned char)eGametypeToSet, uTimeLimit, uScoreLimit, 2)) {
                return true;
            }
            if (GetNumMapsInRotation() >= 64u) {
                Asura_CommandConsole::Printf("Map rotation queue is full, cannot add %s", acMapName);
            } else {
                Asura_CommandConsole::Printf("Failed to add map %s to rotation", acMapName);
            }
            return false;
        } else {
            bool bMapExists = false;
            for (unsigned int u = 0u; u < Asura_DLC_Asset<Sniper2_Asset_MetaData_Level>::GetNumEntries(); ++u) {
                pxRequestedMapHeader = Asura_DLC_Asset<Sniper2_Asset_MetaData_Level>::GetEntryByIndex(u);
                if (pxRequestedMapHeader != NULL) {
                    if (pxRequestedMapHeader->GetMissionHash() == uRequestedMap) {
                        bMapExists = true;
                        break;
                    }
                }
            }
            if (bMapExists) {
                Asura_CommandConsole::Printf("Map %s cannot be used with gametype %S", acMapName, GetGametypeAbbreviatedName(eGametypeToSet));
            } else {
                Asura_CommandConsole::Printf("Unknown map %s", acMapName);
            }
            return false;
        }
    }
    return true;
}

























































// match: 0x01500710
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_RemoveMapRotation(unsigned int uSlot, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Removes map rotation entry at specified index.");
    } else {
        if (uSlot < GetNumMapsInRotation()) {
            if (GetNumMapsInRotation() == 1u) {
                Asura_CommandConsole::Printf("Cannot remove the last map from rotation");
                return false;
            }
            RemoveMapRotationSlot(uSlot);
        } else {
            Asura_CommandConsole::Printf("Map rotation index out of range.");
            return false;
        }
    }
    return true;
}









// match: 0x015007D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_RotateMapIndex(unsigned int uIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Sets the index in the map rotation of the next map to be played.");
    } else if (bInterrogate) {
        Asura_CommandConsole::Printf("Current rotation index = %u.", GetCurrentMapRotationSlot());
    } else {
        if (!GetNumMapsInRotation()) {
            Asura_CommandConsole::Printf("The map rotation list is empty.");
            return false;
        }
        if (uIndex >= GetNumMapsInRotation()) {
            Asura_CommandConsole::Printf("Invalid value, max is %u.", GetNumMapsInRotation() - 1);
            return false;
        }
        s_uCurrentMapInRotation = uIndex;
        const Sniper2_Asset_MetaData_Level *pxMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(GetMapRotationMapHashID(uIndex), static_cast<unsigned char>(GetMapRotationGametype(uIndex)));
        if (pxMapHeader != NULL) {
            const wchar_t *wszLocalisedName = pxMapHeader->GetLocalisedName();
            Asura_CommandConsole::Printf("Next map will be %S (%S)", wszLocalisedName, GetGametypeAbbreviatedName(GetMapRotationGametype(uIndex)));

            Sniper2_FrontEnd_Lobby::RequestMap(GetMapRotationMapHashID(uIndex));
            Sniper2_FrontEnd_Lobby::RequestGametype(static_cast<unsigned char>(GetMapRotationGametype(uIndex)));
            Sniper2_FrontEnd_Lobby::RequestNumOfTeams(GetMapRotationNumOfTeams(uIndex));

            const unsigned int uTimeLimit = GetMapRotationTimeLimit(uIndex);
            const unsigned int uScoreLimit = GetMapRotationScoreLimit(uIndex);

            if (uTimeLimit != (unsigned int)-1) {
                Sniper2_FrontEnd_Lobby::RequestTimeLimit(uTimeLimit);
            }
            if (uScoreLimit != (unsigned int)-1) {
                Sniper2_FrontEnd_Lobby::RequestScoreLimit(uScoreLimit);
            }

            Sniper2_FrontEnd_Lobby::ValidateCurrentSetup();
        } else {
            Asura_CommandConsole::Printf("There is an error with the next map");
        }
    }
    return true;
}



















// match: 0x01500A30
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_ClearMapRotation(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Removes all entries from map rotation list.");
    } else {
        ResetMapRotations();
        Asura_CommandConsole::Printf("Map rotation list is now empty.");
    }
    return true;
}




// match: 0x01500AB0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_ListMapRotation(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Displays all entries in map rotation list.");
    } else {
        unsigned int uNumMaps = GetNumMapsInRotation();
        if (uNumMaps > 0u) {
            bool bAnyInherited = false;
            unsigned int uInheritedTimeLimit = Sniper2_Multiplayer_GameRules::GetTimeLimitSecs();
            unsigned int uInheritedScoreLimit = Sniper2_Multiplayer_GameRules::GetScoreLimit();
            Asura_CommandConsole::Printf("%u maps in rotation:", uNumMaps);
            for (unsigned int u = 0u; u < uNumMaps; ++u) {
                const unsigned int uMapHashID = GetMapRotationMapHashID(u);
                GameType eGametype = GetMapRotationGametype(u);
                const Sniper2_Asset_MetaData_Level *const pxMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(uMapHashID, static_cast<unsigned char>(eGametype));
                if (pxMapHeader != NULL) {
                    bool bHasTimeLimit = false;
                    const unsigned int uTimeLimit = GetMapRotationTimeLimit(u);
                    if (uTimeLimit != (unsigned int)-1) {
                        uInheritedTimeLimit = uTimeLimit;
                        bHasTimeLimit = true;
                    } else {
                        bAnyInherited = true;
                    }
                    bool bHasScoreLimit = false;
                    const unsigned int uScoreLimit = GetMapRotationScoreLimit(u);
                    if (uScoreLimit != (unsigned int)-1) {
                        uInheritedScoreLimit = uScoreLimit;
                        bHasScoreLimit = true;
                    } else {
                        bAnyInherited = true;
                    }
                    bool bIsTeamGame = Sniper2_Settings::IsTeamGameType(static_cast<unsigned char>(eGametype));
                    const wchar_t *wszLocalisedName = pxMapHeader->GetLocalisedName();
                    if (bIsTeamGame) {
                        const unsigned char uNumOfTeams = GetMapRotationNumOfTeams(u);
                        Asura_CommandConsole::Printf("%2u: %-19S %d%-6S %sTL=%3u%s %sSL=%3u%s", u, wszLocalisedName, uNumOfTeams, GetGametypeAbbreviatedName(eGametype), bHasTimeLimit ? " " : "(", uInheritedTimeLimit, bHasTimeLimit ? " " : ")", bHasScoreLimit ? " " : "(", uInheritedScoreLimit, bHasScoreLimit ? " " : ")");
                    } else {
                        Asura_CommandConsole::Printf("%2u: %-20S %-6S %sTL=%3u%s %sSL=%3u%s", u, wszLocalisedName, GetGametypeAbbreviatedName(eGametype), bHasTimeLimit ? " " : "(", uInheritedTimeLimit, bHasTimeLimit ? " " : ")", bHasScoreLimit ? " " : "(", uInheritedScoreLimit, bHasScoreLimit ? " " : ")");
                    }
                } else {
                    Asura_CommandConsole::Printf("%2u: Error", u);
                }
            }
            if (bAnyInherited) {
                Asura_CommandConsole::Printf("(Limits in brackets are using the settings from the previous map)");
            }
            Asura_CommandConsole::Printf("Current rotation index = %u.", GetCurrentMapRotationSlot());
        } else {
            Asura_CommandConsole::Printf("Map rotation list is empty.");
        }
    }
    return true;
}






































// match: 0x01500F60
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_ListMaps(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf("Displays available maps and their applicable gametypes.");
    } else {
        Asura_CommandConsole::Printf("Available maps:");
        const unsigned int uNumHeaders = Asura_DLC_Asset<Sniper2_Asset_MetaData_Level>::GetNumEntries();
        for (unsigned int u = 0u; u < uNumHeaders; ++u) {
            const Sniper2_Asset_MetaData_Level *pxMapHeader = Asura_DLC_Asset<Sniper2_Asset_MetaData_Level>::GetEntryByIndex(u);
            if (pxMapHeader == NULL) {
                continue;
            }
            bool bShouldPrint = false;
            for (unsigned int uGametype = 0u; uGametype < 4u; ++uGametype) {
                if (s_abValidGametype[uGametype] && ((1 << uGametype) & pxMapHeader->GetGameModes())) {
                    bShouldPrint = true;
                    break;
                }
            }
            if (!bShouldPrint) {
                continue;
            }
            Asura_StringBuffer<256> xOutput;
            Asura_PrintfToBfr(xOutput.GetString(), " %-20S (%-2u players) ", 256u, true, pxMapHeader->GetLocalisedName(), pxMapHeader->GetSuggestedMaxPlayers());

            bool bFoundAny = false;
            for (unsigned int uGametype = 0u; uGametype < 4u; ++uGametype) {
                if (s_abValidGametype[uGametype] && ((1 << uGametype) & pxMapHeader->GetGameModes())) {
                    if (bFoundAny) {
                        xOutput += "/";
                    }
                    bFoundAny = true;
                    char acGameTypeBuffer[16];
                    Asura_PrintfToBfr(acGameTypeBuffer, "%S", 16u, true, GetGametypeAbbreviatedName((GameType)uGametype));
                    xOutput += acGameTypeBuffer;
                }
            }
            Asura_CommandConsole::Printf("%s", xOutput.GetString());
        }
    }
    return true;
}


























// match: 0x01501260
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_PopulateMapName(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Populate listbox with rotation map name.");
    } else {
        if (uElementIndex < GetNumMapsInRotation()) {
            const unsigned int uMapHashID = GetMapRotationMapHashID(uElementIndex);
            GameType eGametype = GetMapRotationGametype(uElementIndex);
            const Sniper2_Asset_MetaData_Level *const pxMapHeader = Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(uMapHashID, static_cast<unsigned char>(eGametype));
            if (pxMapHeader != NULL) {
                Asura_CommandConsole::Printf(L"%s", pxMapHeader->GetLocalisedName());
            } else {
                Asura_CommandConsole::Printf(L"%s", L"NAME MISSING");
            }
        } else {
            return false;
        }
    }
    return true;
}















// match: 0x01501360
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_PopulateMapGametype(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Populate listbox with rotation map gametype.");
    } else {
        if (uElementIndex < GetNumMapsInRotation()) {
            if (Sniper2_Settings::IsTeamGameType(static_cast<unsigned char>(GetMapRotationGametype(uElementIndex)))) {
                Asura_CommandConsole::Printf(L"%d %s", GetMapRotationNumOfTeams(uElementIndex), GetGametypeAbbreviatedName(GetMapRotationGametype(uElementIndex)));
            } else {
                Asura_CommandConsole::Printf(L"%s", GetGametypeAbbreviatedName(GetMapRotationGametype(uElementIndex)));
            }
        } else {
            return false;
        }
    }
    return true;
}











// match: 0x01501470
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_PopulateMapTimeLimit(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Populate listbox with rotation map time limit.");
    } else {
        if (uElementIndex < GetNumMapsInRotation()) {
            Asura_CommandConsole::Printf(L"%d", GetMapRotationTimeLimit(uElementIndex));
        } else {
            return false;
        }
    }
    return true;
}







// match: 0x01501510
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_MapRotation::Cmd_PopulateMapScoreLimit(unsigned int uElementIndex, bool bInterrogate, bool bHelp)
{
    if (bHelp || bInterrogate) {
        Asura_CommandConsole::Printf("Populate listbox with rotation map score limit.");
    } else {
        if (uElementIndex < GetNumMapsInRotation()) {
            Asura_CommandConsole::Printf(L"%d", GetMapRotationScoreLimit(uElementIndex));
        } else {
            return false;
        }
    }
    return true;
}
