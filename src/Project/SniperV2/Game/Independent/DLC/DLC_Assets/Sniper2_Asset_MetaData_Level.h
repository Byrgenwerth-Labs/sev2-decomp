#pragma once

#include "DLC/Sniper2_Asset_MetaData.h"
#include "Collections/Asura_Collection_Map.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_LinkedList;
template <typename T1, typename T2> class Asura_Collection_Map;
class Asura_String;

// guess: Sniper2_Asset_MetaData_Level: out-of-line functions in Sniper2_Asset_MetaData_Level.cpp (22)
// vtable: 0x019D6798
class Sniper2_Asset_MetaData_Level : public Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level> {
public:
    enum {
        CURRENT_CHUNK_VERSION = 0,
    };
    typedef Sniper2_Asset_MetaData<Sniper2_Asset_MetaData_Level> PARENT;
    virtual void ReadFromBuffer(Asura_Chunk_Stream &xStream);
    static void ClassifyLevels();
    static void Shutdown();
    const wchar_t *GetLocalisedName() const;
    void GetMissionString(Asura_String &xMissionName) const;
    void GetEnvironmentString(Asura_String &xMapName) const;
    void GetMapTextureString(Asura_String &xTexName, bool bLoadingScreen) const;
    unsigned int GetMissionHash() const;
    unsigned int GetEnvironmentHash() const;
    unsigned int GetGameModes() const;
    unsigned int GetSuggestedMaxPlayers() const;
    int GetPreviewTexture() const;
    void GetLoadingImageFilename(Asura_String &xFilename, unsigned int *pxLoadingImageHash) const;
    static const Sniper2_Asset_MetaData_Level *GetEnvironmentHeader(const unsigned int uMissionHash, const unsigned char ucGameType);
    static bool GetEnvironmentFilename(unsigned int uMap, unsigned char ucGameType, Asura_String &xFilename, unsigned int *pxBaseMapHash);
    static unsigned int GetNumberOfCampaignMissions(bool bCheckCoopCampaign);
    static int FindCampaignMissionIndex(unsigned int uMissionHashID, bool bCheckCoopCampaign);
    static unsigned int GetCampaignMissionByIndex(unsigned int uMissionIndex, bool bCheckCoopCampaign);
    static unsigned int GetNumberOfCoopMissions(int iClassification);
    static int FindCoopMissionIndex(unsigned int uMissionHashID, int iClassification);
    static unsigned int GetCoopMissionByIndex(unsigned int uMissionIndex, int iClassification);
private:
    static const Asura_Collection_LinkedList<Sniper2_Asset_MetaData_Level *> &GetLevelList();
    static void StripGraphicsPath(Asura_String &xFilename);
    static Asura_Collection_Map<Asura_String,Sniper2_Asset_MetaData_Level *> s_xSPCampaignMissionList;
    static Asura_Collection_Map<Asura_String,Sniper2_Asset_MetaData_Level *> s_xCoopCampaignMissionList;
    static Asura_Collection_Map<Asura_String,Sniper2_Asset_MetaData_Level *> s_xCoopChallengesMissionList;
    static Asura_Collection_Map<Asura_String,Sniper2_Asset_MetaData_Level *> s_xCoopOverWatchMissionList;
    static Asura_Collection_Map<Asura_String,Sniper2_Asset_MetaData_Level *> s_xCoopKillTallyMissionList;
    static Asura_Collection_Map<Asura_String,Sniper2_Asset_MetaData_Level *> s_xCoopBombingRunMissionList;
};
