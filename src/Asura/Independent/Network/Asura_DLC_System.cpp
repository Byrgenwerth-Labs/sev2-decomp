#include "Network/Asura_DLC_System.h"
#include "Network/DLC/Asura_DLC_Asset_TypeInfo.h"
#include "Network/DLC/Asura_DLC_RetailUnit.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Core/Resources/Asura_Resource_System.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Assert.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"


















// data: 0x01BAECE0
Asura_TemplateHashTree<Asura_DLC_DownloadedFileData *> Asura_DLC_System::s_xDLCFiles;






// match: 0x01033230
void Asura_DLC_System::Initialise()
{
    Platform_Initialise();

    Project_InitialiseAssetTypes();

    Asura_CommandConsole::AddCmd(L"Network.DLC.OpenStore", ConsoleCmd_OpenStore);
    Asura_CommandConsole::AddCmd(L"Network.DLC.NewContentExists", ConsoleCmd_NewContentExists);
}





// match: 0x010332B0
void Asura_DLC_System::Shutdown()
{
    ClearDownloadedFileData();
    DestroyDLCMetaData();
    DestroyDLCResources();
    Platform_Shutdown();
}






// match: 0x01033310
void Asura_DLC_System::ResetAssetData()
{
    DestroyDLCResources();
}


// match: 0x01033360
void Asura_DLC_System::UpdateDownloadedFiles()
{
    ClearDownloadedFileData();
    Platform_UpdateDownloadedFiles();
}


// match: 0x010333B0
bool Asura_DLC_System::IsNewContentAvailable()
{
    return Platform_IsNewContentAvailable();
}

// match: 0x01033400
void Asura_DLC_System::OpenStore()
{
    Platform_OpenStore();
}

// match: 0x01033450
bool Asura_DLC_System::IsDownloadedFile(const char *szFile)
{
    if (!szFile) { return false; }
    const char *szTestName = (*szFile == '/' || *szFile == '\\') ? szFile + 1 : szFile;
    return s_xDLCFiles.GetDataByName(szTestName) != NULL;
}

// match: 0x01033500
bool Asura_DLC_System::IsDownloadedFile(unsigned int uFileNameHash)
{
    return s_xDLCFiles.GetDataByHash(uFileNameHash, true) != NULL;
}

// match: 0x01033560
unsigned int Asura_DLC_System::GetUsageRestrictions(const char *szFile)
{
    Asura_DLC_DownloadedFileData *const *ppxData = s_xDLCFiles.GetDataByName(szFile);
    if (ppxData && *ppxData) {
        return (*ppxData)->GetUsageRestrictions();
    } else {
        return 0;
    }
}

// match: 0x01033620
const Asura_DLC_DownloadedFileData *Asura_DLC_System::GetDownloadedFileData(const char *szFile)
{
    Asura_DLC_DownloadedFileData *const *ppxData = s_xDLCFiles.GetDataByName(szFile);
    if (ppxData) {
        return *ppxData;
    } else {
        return NULL;
    }
}

// match: 0x01033690
void Asura_DLC_System::ClearDownloadedFileData()
{
    Platform_ClearDownloadedFileData();
    s_xDLCFiles.Traverse(ClearDownloadedFileData_Callback);
    s_xDLCFiles.Reset();
}

// match: 0x01033700
void Asura_DLC_System::ClearDownloadedFileData_Callback(unsigned int uHash, Asura_DLC_DownloadedFileData **ppxData)
{
    if (ppxData) {
        delete *ppxData;
        *ppxData = NULL;
    }
}

// match: 0x01033780
void Asura_DLC_System::DestroyDLCMetaData()
{
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Asura_DLC_Asset_TypeInfo>, Asura_DLC_Asset_TypeInfo, Asura_CollectionNode_DoublyLinkedList_Base<Asura_DLC_Asset_TypeInfo> > xItr = Asura_DLC_Asset_TypeInfo::GetAssetTypeList().BeginIteration();
    while (!xItr.IsDone()) {
        const Asura_Callback_Wrapper<void> &xCleanupFunc = xItr.GetData().GetCleanupFunc();
        xCleanupFunc.Execute();
        xItr.Next();
    }
    Asura_DLC_RetailUnit::DestroyDLCRetailUnits();
}

// match: 0x010338D0
void Asura_DLC_System::DestroyDLCResources()
{
    Asura_Resource_System::DestroyResourceBank(0x184DB);
}












// match: 0x01033920
void Asura_DLC_System::LoadDLCAssets_Callback(const char *szFilename)
{
    if (!LoadAsuraFile(szFilename))
    {
        ASURA_ASSERTF(false, "Asura_DLC_System: Failed to load %s when loading DLC Assets.", szFilename);
    }
}

// match: 0x01033A00
void Asura_DLC_System::LoadDLCResources()
{
    Asura_Resource_System::CreateResourceBank(0x184DB, szASURA_DLC_RESOURCE_BANK_NAME, 3u);
    Asura_FileAccess::FindFiles(szASURA_DLC_ASSET_FOLDER, ".rsrc", LoadDLCAssets_Callback, true, false);
    Asura_FileAccess::FindFiles(szASURA_DLC_ASSET_FOLDER, ".rsrc", LoadDLCAssets_Callback, true, true);
}

// match: 0x01033B10
void Asura_DLC_System::LoadDLCMetaData()
{
    Asura_FileAccess::FindFiles(szASURA_DLC_ASSET_FOLDER, ".mdat", LoadDLCAssets_Callback, true, false);
    Asura_FileAccess::FindFiles(szASURA_DLC_ASSET_FOLDER, ".mdat", LoadDLCAssets_Callback, true, true);
    Asura_DLC_RetailUnit::LoadStringTables();
    Asura_FileAccess::FindFiles(szASURA_DLC_ASSET_FOLDER, ".strm", LoadDLCAssets_Callback, true, false);
    Asura_FileAccess::FindFiles(szASURA_DLC_ASSET_FOLDER, ".strm", LoadDLCAssets_Callback, true, true);

    Asura_DLC_RetailUnit::PostLoadInitialise();
}

// match: 0x01033BF0
bool Asura_DLC_System::ConsoleCmd_OpenStore(bool bHelp)
{
    if (!bHelp) {
        OpenStore();
    }
    return true;
}

// match: 0x01033C50
bool Asura_DLC_System::ConsoleCmd_NewContentExists(bool bHelp)
{
    if (!bHelp) {
        if (IsNewContentAvailable()) {
            Asura_CommandConsole::Printf("1");
        } else {
            Asura_CommandConsole::Printf("0");
        }
    }
    return true;
}
