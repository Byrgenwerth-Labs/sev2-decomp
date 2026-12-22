#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_Map.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Debugging/Asura_LogFile.h"
#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Core/Asura_Graph_Store.h"
#include "Core/Asura_Graph.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"





// data: 0x01E6A618
Sniper2_Asset_MetaData_Level *Asura_DLC_Asset<Sniper2_Asset_MetaData_Level>::s_pxDefaultAsset = NULL;
// data: 0x01E6A6F4
Asura_Collection_LinkedList<Sniper2_Asset_MetaData_Level *> Asura_DLC_Asset<Sniper2_Asset_MetaData_Level>::s_xAssetList;

// data: 0x01E6A620
Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *> Sniper2_Asset_MetaData_Level::s_xSPCampaignMissionList(15);
// data: 0x01E6A63C
Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *> Sniper2_Asset_MetaData_Level::s_xCoopCampaignMissionList(15);
// data: 0x01E6A658
Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *> Sniper2_Asset_MetaData_Level::s_xCoopChallengesMissionList(64);
// data: 0x01E6A674
Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *> Sniper2_Asset_MetaData_Level::s_xCoopOverWatchMissionList(32);
// data: 0x01E6A690
Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *> Sniper2_Asset_MetaData_Level::s_xCoopKillTallyMissionList(32);
// data: 0x01E6A6AC
Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *> Sniper2_Asset_MetaData_Level::s_xCoopBombingRunMissionList(32);
// match: 0x017A54D0
void Sniper2_Asset_MetaData_Level::ReadFromBuffer(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;
    PARENT::ReadFromBuffer(xStream);
}

























// match: 0x017A5580
void Sniper2_Asset_MetaData_Level::ClassifyLevels()
{
    Asura_Collection_LinkedList<Sniper2_Asset_MetaData_Level *>::ConstIterator xListItr = GetList().BeginIteration();
    s_xSPCampaignMissionList.Clear();
    s_xCoopCampaignMissionList.Clear();
    s_xCoopChallengesMissionList.Clear();
    s_xCoopOverWatchMissionList.Clear();
    s_xCoopKillTallyMissionList.Clear();
    s_xCoopBombingRunMissionList.Clear();

    while (!xListItr.IsDone()) {
        Sniper2_Asset_MetaData_Level *pxLevel = xListItr.GetData();
        Asura_String xMissionName;
        pxLevel->GetMissionString(xMissionName);
        if (pxLevel->GetGameModes() == SNIPER2_GAMETYPE_SOLO) {
            s_xSPCampaignMissionList.Insert(xMissionName, pxLevel);
        } else {
            s_xCoopChallengesMissionList.Insert(xMissionName, pxLevel);
            if (pxLevel->GetGameModes() == SNIPER2_GAMETYPE_COOP) {
                s_xCoopCampaignMissionList.Insert(xMissionName, pxLevel);
            }
            if (pxLevel->GetGameModes() == SNIPER2_GAMETYPE_OVERWATCH) {
                s_xCoopOverWatchMissionList.Insert(xMissionName, pxLevel);
            }
            if (pxLevel->GetGameModes() == SNIPER2_GAMETYPE_KILL_TALLY) {
                s_xCoopKillTallyMissionList.Insert(xMissionName, pxLevel);
            }
            if (pxLevel->GetGameModes() == SNIPER2_GAMETYPE_BOMBINGRUN) {
                s_xCoopBombingRunMissionList.Insert(xMissionName, pxLevel);
            }
        }
        xListItr.Next();
    }

    Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *>::ConstIterator xMapItr = s_xSPCampaignMissionList.BeginIteration();
    __Asura_OutputToDebugger("\nCampaign levels (solo):");
    while (!xMapItr.IsDone()) {
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            Asura_String xMissionName;
            pxLevel->GetMissionString(xMissionName);
            __Asura_OutputToDebugger(" %s,", xMissionName.GetString());
        }
        xMapItr.Next();
    }

    xMapItr = s_xCoopCampaignMissionList.BeginIteration();
    __Asura_OutputToDebugger("\nCampaign levels (coop):");
    while (!xMapItr.IsDone()) {
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            Asura_String xMissionName;
            pxLevel->GetMissionString(xMissionName);
            __Asura_OutputToDebugger(" %s,", xMissionName.GetString());
        }
        xMapItr.Next();
    }

    xMapItr = s_xCoopOverWatchMissionList.BeginIteration();
    __Asura_OutputToDebugger("\nOverWatch levels (coop):");
    while (!xMapItr.IsDone()) {
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            Asura_String xMissionName;
            pxLevel->GetMissionString(xMissionName);
            __Asura_OutputToDebugger(" %s,", xMissionName.GetString());
        }
        xMapItr.Next();
    }

    xMapItr = s_xCoopKillTallyMissionList.BeginIteration();
    __Asura_OutputToDebugger("\nKillTally levels (coop):");
    while (!xMapItr.IsDone()) {
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            Asura_String xMissionName;
            pxLevel->GetMissionString(xMissionName);
            __Asura_OutputToDebugger(" %s,", xMissionName.GetString());
        }
        xMapItr.Next();
    }

    xMapItr = s_xCoopBombingRunMissionList.BeginIteration();
    __Asura_OutputToDebugger("\nBombingRun levels (coop):");
    while (!xMapItr.IsDone()) {
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            Asura_String xMissionName;
            pxLevel->GetMissionString(xMissionName);
            __Asura_OutputToDebugger(" %s,", xMissionName.GetString());
        }
        xMapItr.Next();
    }
    __Asura_OutputToDebugger("\n");
}








































// match: 0x017A5C90
void Sniper2_Asset_MetaData_Level::Shutdown()
{
    s_xSPCampaignMissionList.Clear();
    s_xCoopCampaignMissionList.Clear();
    s_xCoopChallengesMissionList.Clear();
    s_xCoopOverWatchMissionList.Clear();
}

// match: 0x017A5D00
const wchar_t *Sniper2_Asset_MetaData_Level::GetLocalisedName() const
{
    return GetUserFriendlyName();
}
// match: 0x017A5D50
void Sniper2_Asset_MetaData_Level::GetMissionString(Asura_String &xMissionName) const
{
    if (GetBlueprint()) {
        Asura_Value xVal;
        GetBlueprint()->GetParameterValueByHashID(0x3FBE818C, xVal);
        xMissionName = xVal.GetStringValue();
    }
}


// match: 0x017A5E30
void Sniper2_Asset_MetaData_Level::GetEnvironmentString(Asura_String &xMapName) const
{
    if (GetBlueprint()) {
        Asura_Value xVal;
        GetBlueprint()->GetParameterValueByHashID(0xFAE13213, xVal);
        xMapName = xVal.GetStringValue();
    }
}


// match: 0x017A5F10
void Sniper2_Asset_MetaData_Level::GetMapTextureString(Asura_String &xTexName, bool bLoadingScreen) const
{
    if (GetBlueprint()) {
        unsigned int uHash = bLoadingScreen ? 0x54B12D9F : 0xAF50E293;
        Asura_Value xVal;
        if (GetBlueprint()->GetParameterValueByHashID(uHash, xVal)) {
            Asura_String xTemp(xVal.GetStringValue());
            StripGraphicsPath(xTemp);
            xTexName = xTemp;
        }
    }
}





// match: 0x017A6050
unsigned int Sniper2_Asset_MetaData_Level::GetMissionHash() const
{
    Asura_String xMission;
    GetMissionString(xMission);
    return Asura_GetHashID(xMission.GetString());
}

// match: 0x017A6120
unsigned int Sniper2_Asset_MetaData_Level::GetEnvironmentHash() const
{
    Asura_String xMap;
    GetEnvironmentString(xMap);
    return Asura_GetHashID(xMap.GetString());
}

// match: 0x017A61F0
unsigned int Sniper2_Asset_MetaData_Level::GetGameModes() const
{
    if (GetBlueprint()) {
        Asura_Value xVal;
        GetBlueprint()->GetParameterValueByHashID(0x96983C95, xVal);
        return xVal.GetIntValue();
    }
    return 0;
}


// match: 0x017A62D0
unsigned int Sniper2_Asset_MetaData_Level::GetSuggestedMaxPlayers() const
{
    if (GetBlueprint()) {
        Asura_Value xVal;
        GetBlueprint()->GetParameterValueByHashID(0x65915F31, xVal);
        return xVal.GetIntValue();
    }
    return 0;
}

// match: 0x017A63B0
int Sniper2_Asset_MetaData_Level::GetPreviewTexture() const
{
    if (GetBlueprint()) {
        Asura_Value xVal;
        if (GetBlueprint()->GetParameterValueByHashID(0xAF50E293, xVal)) {
            Asura_String xTexName;
            Asura_String xTemp(xVal.GetStringValue());
            StripGraphicsPath(xTemp);
            xTexName = xTemp;
            unsigned int uImageHash = Asura_GetHashID_IgnoreExtension(xTexName.GetString());
            return Asura_Texture_Management::GetIndexFromHashID(uImageHash);
        }
    }
    return 0;
}






// match: 0x017A6540
const Sniper2_Asset_MetaData_Level *Sniper2_Asset_MetaData_Level::GetEnvironmentHeader(const unsigned int uMissionHash, const unsigned char ucGameType)
{
    Asura_Collection_LinkedList<Sniper2_Asset_MetaData_Level *>::ConstIterator xItr = GetList().BeginIteration();
    while (!xItr.IsDone()) {
        Sniper2_Asset_MetaData_Level *pxLevel = xItr.GetData();
        if (pxLevel != NULL) {
            if (uMissionHash == pxLevel->GetMissionHash()) {
                return pxLevel;
            }
        }
        xItr.Next();
    }
    return NULL;
}






// match: 0x017A6620
void Sniper2_Asset_MetaData_Level::GetLoadingImageFilename(Asura_String &xFilename, unsigned int *pxLoadingImageHash) const
{
    Asura_String xMapName;
    GetEnvironmentString(xMapName);
    Asura_String xMissionName;
    GetMissionString(xMissionName);
    char szFilename[256];

    Asura_PrintfToBfr(szFilename, "envs\\%s\\%s%s", sizeof(szFilename), true, xMapName.GetString(), xMissionName.GetString(), ".lsi");
    xFilename = szFilename;

    if (pxLoadingImageHash != NULL) {
        Asura_String xTexName;
        GetMapTextureString(xTexName, true);
        *pxLoadingImageHash = Asura_GetHashID_IgnoreExtension(xTexName.GetString());
    }
}









// match: 0x017A6810
bool Sniper2_Asset_MetaData_Level::GetEnvironmentFilename(unsigned int uMap, unsigned char ucGameType, Asura_String &xFilename, unsigned int *pxBaseMapHash)
{
    const Sniper2_Asset_MetaData_Level *pxLevel = GetEnvironmentHeader(uMap, ucGameType);
    if (pxLevel != NULL) {
        Asura_String xTempString;
        xFilename = "envs\\";
        pxLevel->GetEnvironmentString(xTempString);
        xFilename += xTempString;
        xFilename += "\\";

        if (pxBaseMapHash != NULL) {
            *pxBaseMapHash = pxLevel->GetEnvironmentHash();
        }

        pxLevel->GetMissionString(xTempString);
        xFilename += xTempString;
        xFilename += Sniper2_Core::GetLevelExt();
        return true;
    }
    return false;
}












// match: 0x017A6970
unsigned int Sniper2_Asset_MetaData_Level::GetNumberOfCampaignMissions(bool bCheckCoopCampaign)
{
    int iNumberOfCampaignMissions = s_xSPCampaignMissionList.GetSize();
    if (bCheckCoopCampaign) {
        iNumberOfCampaignMissions = s_xCoopCampaignMissionList.GetSize();
    }
    return iNumberOfCampaignMissions;
}


// match: 0x017A69E0
int Sniper2_Asset_MetaData_Level::FindCampaignMissionIndex(unsigned int uMissionHashID, bool bCheckCoopCampaign)
{
    int iFoundIndex = -1;
    int iCurrentIndex = 0;
    Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *>::ConstIterator xMapItr = bCheckCoopCampaign ? s_xCoopCampaignMissionList.BeginIteration() : s_xSPCampaignMissionList.BeginIteration();
    while (!xMapItr.IsDone() && iFoundIndex < 0) {
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            if (pxLevel->GetMissionHash() == uMissionHashID) {
                iFoundIndex = iCurrentIndex;
            }
        }
        xMapItr.Next();
        ++iCurrentIndex;
    }
    return iFoundIndex;
}










// match: 0x017A6B50
unsigned int Sniper2_Asset_MetaData_Level::GetCampaignMissionByIndex(unsigned int uMissionIndex, bool bCheckCoopCampaign)
{
    unsigned int uFoundHash = 0;
    Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *> &xCampaignMissionList = bCheckCoopCampaign ? s_xCoopCampaignMissionList : s_xSPCampaignMissionList;
    if (uMissionIndex < xCampaignMissionList.GetSize()) {
        Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *>::ConstIterator xMapItr = xCampaignMissionList.BeginIteration();
        for (unsigned int uCounter = 0; uCounter < uMissionIndex; ++uCounter) {
            xMapItr.Next();
        }
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            uFoundHash = pxLevel->GetMissionHash();
        }
    }
    return uFoundHash;
}








// match: 0x017A6CB0
unsigned int Sniper2_Asset_MetaData_Level::GetNumberOfCoopMissions(int iClassification)
{
    if (iClassification < 0) {
        return s_xCoopChallengesMissionList.GetSize();
    } else {
        unsigned int uNumberOfMissions = 0;
        switch (iClassification) {
        case SNIPER2_GAMETYPE_COOP:
            {
                const bool bIsCoop = true;
                uNumberOfMissions = GetNumberOfCampaignMissions(bIsCoop);
                break;
            }
        case SNIPER2_GAMETYPE_KILL_TALLY:
            {
                uNumberOfMissions = s_xCoopKillTallyMissionList.GetSize();
                break;
            }
        case SNIPER2_GAMETYPE_OVERWATCH:
            {
                uNumberOfMissions = s_xCoopOverWatchMissionList.GetSize();
                break;
            }
        case SNIPER2_GAMETYPE_BOMBINGRUN:
            {
                uNumberOfMissions = s_xCoopBombingRunMissionList.GetSize();
                break;
            }
        default:
            {




                ASURA_ASSERT(false, "Invalid game type selected in the filter");
                break;
            }
        }
        return uNumberOfMissions;
    }
}
// match: 0x017A6E10
int Sniper2_Asset_MetaData_Level::FindCoopMissionIndex(unsigned int uMissionHashID, int iClassification)
{
    int iFoundIndex = -1;
    int iCurrentIndex = 0;
    Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *>::ConstIterator xMapItr = s_xCoopChallengesMissionList.BeginIteration();
    if (iClassification >= 0) {
        switch (iClassification) {
        case SNIPER2_GAMETYPE_COOP:
            {
                xMapItr = s_xCoopCampaignMissionList.BeginIteration();
                break;
            }
        case SNIPER2_GAMETYPE_KILL_TALLY:
            {
                xMapItr = s_xCoopKillTallyMissionList.BeginIteration();
                break;
            }
        case SNIPER2_GAMETYPE_OVERWATCH:
            {
                xMapItr = s_xCoopOverWatchMissionList.BeginIteration();
                break;
            }
        case SNIPER2_GAMETYPE_BOMBINGRUN:
            {
                xMapItr = s_xCoopBombingRunMissionList.BeginIteration();
                break;
            }
        default:
            {





                ASURA_ASSERT(false, "Invalid game type selected in the filter");
                break;
            }
        }
    }
    while (!xMapItr.IsDone() && iFoundIndex < 0) {
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            if (pxLevel->GetMissionHash() == uMissionHashID) {
                iFoundIndex = iCurrentIndex;
            }
        }
        xMapItr.Next();
        ++iCurrentIndex;
    }
    return iFoundIndex;
}






// match: 0x017A70E0
unsigned int Sniper2_Asset_MetaData_Level::GetCoopMissionByIndex(unsigned int uMissionIndex, int iClassification)
{
    unsigned int uFoundHash = 0;
    Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *> &xMissionList = s_xCoopChallengesMissionList;
    if (iClassification >= 0) {
        switch (iClassification) {
        case SNIPER2_GAMETYPE_COOP:
            {
                xMissionList = s_xCoopCampaignMissionList;
                break;
            }
        case SNIPER2_GAMETYPE_KILL_TALLY:
            {
                xMissionList = s_xCoopKillTallyMissionList;
                break;
            }
        case SNIPER2_GAMETYPE_OVERWATCH:
            {
                xMissionList = s_xCoopOverWatchMissionList;
                break;
            }
        case SNIPER2_GAMETYPE_BOMBINGRUN:
            {
                xMissionList = s_xCoopBombingRunMissionList;
                break;
            }
        default:
            {


                ASURA_ASSERT(false, "Invalid game type selected in the filter");
                break;
            }
        }
    }
    if (uMissionIndex < xMissionList.GetSize()) {
        Asura_Collection_Map<Asura_String, Sniper2_Asset_MetaData_Level *>::ConstIterator xMapItr = xMissionList.BeginIteration();
        for (unsigned int uCounter = 0; uCounter < uMissionIndex; ++uCounter) {
            xMapItr.Next();
        }
        Sniper2_Asset_MetaData_Level *pxLevel = xMapItr.GetData();
        if (pxLevel != NULL) {
            uFoundHash = pxLevel->GetMissionHash();
        }
    }
    return uFoundHash;
}






// match: 0x017A7300
void Sniper2_Asset_MetaData_Level::StripGraphicsPath(Asura_String &xFilename)
{
    int iOffset = 0;
    if (xFilename.Contains("Graphics", &iOffset)) {
        Asura_String xTemp(xFilename.GetString() + iOffset + 8);
        xFilename = xTemp;
    }
}
