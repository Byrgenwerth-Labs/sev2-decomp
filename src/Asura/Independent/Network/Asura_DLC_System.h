#pragma once

#include "Collections/Deprecated/Asura_HashTree.h"

static const char *szASURA_DLC_BLUEPRINT_PREFIX = "DLC_";
static const char *szASURA_DLC_RESOURCE_BANK_NAME = "DLC";
static const char *szASURA_DLC_ASSET_FOLDER = "DLCData\\";

class Asura_DLC_DownloadedFileData;

class Asura_DLC_System {
public:
    static void Initialise();
    static void Shutdown();
    static void LoadDLCMetaData();
    static void LoadDLCResources();
    static void ResetAssetData();
    static void UpdateDownloadedFiles();
    static bool IsNewContentAvailable();
    static void OpenStore();
    static bool IsDownloadedFile(unsigned int);
    static bool IsDownloadedFile(const char *);
    static unsigned int GetUsageRestrictions(const char *);
    static const Asura_DLC_DownloadedFileData *GetDownloadedFileData(const char *);
    static void ClearDownloadedFileData();
    static void Project_InitialiseAssetTypes();

private:
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static void Platform_UpdateDownloadedFiles();
    static bool Platform_IsNewContentAvailable();
    static void Platform_OpenStore();
    static void ClearDownloadedFileData_Callback(unsigned int, Asura_DLC_DownloadedFileData **);
    static void Platform_ClearDownloadedFileData();
    static void DestroyDLCMetaData();
    static void DestroyDLCResources();
    static void LoadDLCAssets_Callback(const char *);
    static bool ConsoleCmd_OpenStore(bool);
    static bool ConsoleCmd_NewContentExists(bool);

    static Asura_TemplateHashTree<Asura_DLC_DownloadedFileData *> s_xDLCFiles;
};



















































class Asura_DLC_DownloadedFileData {
public:
    // match: 0x0140D7F0
    Asura_DLC_DownloadedFileData(const unsigned int uUsageRestrictions) : m_uUsageRestrictions(uUsageRestrictions) { }

    // match: 0x010335E0
    unsigned int GetUsageRestrictions() const { return m_uUsageRestrictions; }

private:
    unsigned int m_uUsageRestrictions;
};
