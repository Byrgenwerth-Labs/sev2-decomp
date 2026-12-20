#include "Network/Steamworks/Asura_PC_SteamworksDLC.h"
#include "Network/Steamworks/Asura_Project_PC_SteamworksDLC.h"
#include "Core/Asura_Checksum.h"
#include "Core/Asura_Encrypt.h"
#include "Debugging/Asura_Logfile.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>











// data: 0x01A31224
unsigned int Asura_PC_SteamworksDLC::s_uProject_NumDLCAppIDs = 1;
// data: 0x01A31228
unsigned int Asura_PC_SteamworksDLC::s_axProject_DLCAppIDs[] = { ASURA_PROJECT_DLC_APP_ID };


// data: 0x01E61850
Asura_PC_Steam_Callback<DlcInstalled_t> Asura_PC_SteamworksDLC::s_xCallback_DLCInstalled(Callback_DLCInstalled);











// match: 0x0140D890
const unsigned char *DLCList_File_Header::ChecksumStartPoint()
{
    // RULE-EXCEPTION: R4, the checksum starts at the bytes of iAppID.
    return reinterpret_cast<const unsigned char *>(&iAppID);
}
// match: 0x0140D8D0
int DLCList_File_Header::BytesToChecksum()
{

    return sizeof(DLCList_File_Header) - offsetof(DLCList_File_Header, iAppID);
}
// match: 0x0140D910
void *DLCList_File_Header::EncryptionStartPoint()
{

    return aucChecksum;
}
// match: 0x0140D950
int DLCList_File_Header::BytesToEncrypt()
{

    return sizeof(DLCList_File_Header) - offsetof(DLCList_File_Header, aucChecksum);
}



// match: 0x0140CD90
void Asura_PC_SteamworksDLC::Initialise()
{
    s_xCallback_DLCInstalled.Register(false);
}

// match: 0x0140CDE0
void Asura_PC_SteamworksDLC::Shutdown()
{
    s_xCallback_DLCInstalled.Unregister();
}

// match: 0x0140CE30
void Asura_PC_SteamworksDLC::Callback_DLCInstalled(const DlcInstalled_t *const pxParam)
{
    Asura_DLC_System::UpdateDownloadedFiles();
}

// match: 0x0140CE80
bool Asura_PC_SteamworksDLC::UserHasAllContent()
{



    return true;






















}
// match: 0x0140CEB0
bool Asura_PC_SteamworksDLC::UserOwnsContent(const unsigned int xAppID)
{



    return true;












}

// match: 0x0140CEE0
void Asura_PC_SteamworksDLC::UpdateDownloadedFiles(Asura_TemplateHashTree<Asura_DLC_DownloadedFileData *> &xDLCFiles)
{



    xDLCFiles.Reset();

    for (unsigned int uContent = 0; uContent < s_uProject_NumDLCAppIDs; ++uContent) {


        if (UserOwnsContent(s_axProject_DLCAppIDs[uContent])) {

            char szFilelist[128];

            Asura_PrintfToBfr(szFilelist, "DLC/%d/FileList.dat", sizeof(szFilelist), true, s_axProject_DLCAppIDs[uContent]);

            ReadFileList(szFilelist, xDLCFiles);
        }
    }
}

// match: 0x0140D010
void Asura_PC_SteamworksDLC::ReadFileList(const char *szFilelist, Asura_TemplateHashTree<Asura_DLC_DownloadedFileData *> &xDLCFiles)
{



















    _fmode = _O_BINARY;

    FILE *pxFileHandle = fopen(szFilelist, "r");

    if (!pxFileHandle) {


        ASURA_OUTPUT_TO_DEBUGGER("[Steam] Failed to load steamworks DLC filelist %s\n", szFilelist);
        return;
    }

    fseek(pxFileHandle, 0, SEEK_END);
    const int iFileSize = ftell(pxFileHandle);
    fseek(pxFileHandle, 0, SEEK_SET);

    if (static_cast<unsigned int>(iFileSize) > 32 * 1024) {

        fclose(pxFileHandle);
        ASURA_ASSERTF(false, "File %s is suspiciously large (%d bytes), skipping", szFilelist, iFileSize);
        return;
    }

    char *pBuffer = static_cast<char *>(Asura_Allocate(iFileSize, __FILE__, __LINE__, 0));

    if (!pBuffer) {
        // BUG: the original leaves pxFileHandle open on allocation failure.
        return;
    }

    if (fread(pBuffer, iFileSize, 1, pxFileHandle) != 1) {
        // BUG: the original leaves pBuffer allocated on read failure.
        fclose(pxFileHandle);
        ASURA_ASSERTF(false, "Failed to read from file %s", szFilelist);
        return;
    }

    fclose(pxFileHandle);
    // RULE-EXCEPTION: R4, the file buffer begins with a DLCList_File_Header.
    DLCList_File_Header *pxHeader = reinterpret_cast<DLCList_File_Header *>(pBuffer);

    if (pxHeader->uVersion != DLCList_File_Header::CURRENT_VERSION) {

        Asura_Deallocate(pBuffer, __FILE__, __LINE__);
        ASURA_ASSERTF(false, "Wrong file list version in %s", szFilelist);
        return;
    }



    Asura_Encrypt::TEA_ResetKey();
    Asura_Encrypt::TEA_Decrypt(pxHeader->EncryptionStartPoint(), iFileSize - (sizeof(DLCList_File_Header) - DLCList_File_Header::BytesToEncrypt()));



    Asura_Checksum xChecksum;
    unsigned char aucChecksum[Asura_Checksum::CHECKSUM_LENGTH];

    xChecksum.EncodeFromBuffer(pxHeader->ChecksumStartPoint(), iFileSize - (sizeof(DLCList_File_Header) - DLCList_File_Header::BytesToChecksum()), aucChecksum);
    if (!xChecksum.Compare(aucChecksum, pxHeader->aucChecksum)) {

        Asura_Deallocate(pBuffer, __FILE__, __LINE__);
        ASURA_ASSERTF(false, "Checksum failed on file list %s", szFilelist);
        return;
    }



    if (!UserOwnsContent(pxHeader->iAppID)) {

        Asura_Deallocate(pBuffer, __FILE__, __LINE__);
        ASURA_ASSERTF(false, "Tried to read filelist %s but we down own the AppID it is for (%d)", szFilelist, pxHeader->iAppID);
        return;
    }



    char *pFilePos = pBuffer + sizeof(DLCList_File_Header);

    for (unsigned int uFile = 0; uFile < pxHeader->uNumFileRecords; ++uFile) {

        Asura_PC_DLC_DownloadedFileData *pxNewFileRecord = new Asura_PC_DLC_DownloadedFileData(0);
        pxNewFileRecord->SetAppID(pxHeader->iAppID);
        // RULE-EXCEPTION: R4, each variable-length record begins with an unsigned character count.
        const unsigned int *puNumChars = reinterpret_cast<const unsigned int *>(pFilePos);
        pFilePos += sizeof(*puNumChars);

        xDLCFiles.AddNode(Asura_GetHashID(pFilePos), pxNewFileRecord);

        pFilePos += *puNumChars;
    }

    Asura_Deallocate(pBuffer, __FILE__, __LINE__);
}

// match: 0x0140D990
void Asura_PC_SteamworksDLC::GetPathToFile(const char *szFilename, char *szAdjustedFilename, const int iBufferSize)
{



    char szFilenameCopy[MAX_PATH];
    Asura_PrintfToBfr(szFilenameCopy, "%s", sizeof(szFilenameCopy), true, szFilename);
    Asura_StringUtil::ReplaceAllChars(szFilenameCopy, '\\', '/');

    const Asura_PC_DLC_DownloadedFileData *pxData = static_cast<const Asura_PC_DLC_DownloadedFileData *>(Asura_DLC_System::GetDownloadedFileData(szFilenameCopy));

    if (!pxData) {


        Asura_PrintfToBfr(szAdjustedFilename, "%s", iBufferSize, true, szFilenameCopy);
        return;
    }

    Asura_PrintfToBfr(szAdjustedFilename, "DLC/%d/%s", iBufferSize, true, pxData->GetAppID(), szFilenameCopy);
}

// match: 0x0140DB30
unsigned int Asura_PC_SteamworksDLC::GetContentAppID(const unsigned int uIndex)
{
    if (uIndex < s_uProject_NumDLCAppIDs) {

        return s_axProject_DLCAppIDs[uIndex];
    }
    return 0;
}

// match: 0x0140DB80
unsigned int Asura_PC_SteamworksDLC::GetNumContentAppIDs()
{
    return s_uProject_NumDLCAppIDs;
}
// match: 0x0140DBC0
bool Asura_PC_SteamworksDLC::GetContentDirectory(const unsigned int xAppID, char *szContentDir, int iBufferSize)
{
    if (UserOwnsContent(xAppID)) {

        Asura_PrintfToBfr(szContentDir, "DLC/%d/", iBufferSize, true, xAppID);
        return true;
    }
    return false;
}
