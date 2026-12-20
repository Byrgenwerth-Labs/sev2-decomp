#pragma once

#include "Network/Asura_DLC_System.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"

struct DlcInstalled_t;

class Asura_PC_SteamworksDLC {
public:
    static void Initialise();
    static void Shutdown();
    static bool UserHasAllContent();
    static bool UserOwnsContent(const unsigned int);
    static unsigned int GetContentAppID(const unsigned int);
    static unsigned int GetNumContentAppIDs();
    static void UpdateDownloadedFiles(Asura_TemplateHashTree<Asura_DLC_DownloadedFileData *> &);
    static void GetPathToFile(const char *, char *, const int);
    static bool GetContentDirectory(const unsigned int, char *, int);

private:
    static void ReadFileList(const char *, Asura_TemplateHashTree<Asura_DLC_DownloadedFileData *> &);
    static void Callback_DLCInstalled(const DlcInstalled_t *const);

    static Asura_PC_Steam_Callback<DlcInstalled_t> s_xCallback_DLCInstalled;
    static unsigned int s_uProject_NumDLCAppIDs;
    static unsigned int s_axProject_DLCAppIDs[];
};










class Asura_PC_DLC_DownloadedFileData : public Asura_DLC_DownloadedFileData {
public:
    // match: 0x0140D780
    Asura_PC_DLC_DownloadedFileData(const unsigned int uUsageRestrictions)
        : Asura_DLC_DownloadedFileData(uUsageRestrictions), m_xAppID(0) { }
    // match: 0x0140D840
    void SetAppID(const unsigned int xNewAppID) { m_xAppID = xNewAppID; }
    // match: 0x0140DAF0
    unsigned int GetAppID() const { return m_xAppID; }

private:
    unsigned int m_xAppID;
};

struct DLCList_File_Header {
    enum { CURRENT_VERSION = 1 };

    unsigned int uVersion;
    unsigned char aucChecksum[16];
    int iAppID;
    unsigned int uNumFileRecords;

    const unsigned char *ChecksumStartPoint();
    static int BytesToChecksum();
    void *EncryptionStartPoint();
    static int BytesToEncrypt();
};
