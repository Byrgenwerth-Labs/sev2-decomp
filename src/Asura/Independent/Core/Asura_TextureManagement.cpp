#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_Stream.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_Logfile.h"

// data: 0x01B953B8
int Asura_Texture_Management::ConversionListSize = 0;
// data: 0x01B953BC
int *Asura_Texture_Management::ConversionList = NULL;
// data: 0x01B953C0
Asura_Handle_List *Asura_Texture_Management::s_pxTextureHandleList = NULL;
// data: 0x01B953C4
Asura_TemplateHashTree<Asura_TextureTreeData> *Asura_Texture_Management::s_pxTextureTree = NULL;
// data: 0x01B953C8
int Asura_Texture_Management::Loaded[2048];
// data: 0x01B973C8
int Asura_Texture_Management::TextureFlags[2048];
// data: 0x01B993C8
int Asura_Texture_Management::NumberOfTextures = 0;
// data: 0x01B993CC
unsigned int Asura_Texture_Management::s_uCurResetGroup = 0u;
// data: 0x01B993D0
static bool dbg_bReportDestroyedTextures = false;
// data: 0x01B993D1
bool Asura_Texture_Management::s_bTexturesAddedSinceLastLoad = false;
// data: 0x01A2CE78
int Asura_Texture_Management::s_iLastAddedTextureID = -1;
// data: 0x01A2CE7C
static const char *TEXTURE_REPORT_DEFAULT_PATH = "Logfiles\\";
// data: 0x01A2CE80
static const char *TEXTURE_REPORT_DEFAULT_FILE = "TextureReport.txt";
// data: 0x01B993DC
static Asura_TextureTreeData *g_pxTextureTreeData = NULL;
// data: 0x01B993E0
static char *g_szDumpLogfileName = NULL;
// data: 0x01B993E4
Asura_Mutex Asura_Texture_Management::s_xMutex;






// match: 0x00CEBAF0
// Asura_Texture_Management::Initialise
void Asura_Texture_Management::Initialise()
{
    int i;
    Asura_Texture_Streaming_System::Initialise();


    Asura_Texture_Management::NumberOfTextures = 0;

    Asura_Texture_Management::s_pxTextureTree = new Asura_TemplateHashTree<Asura_TextureTreeData>;
    Asura_Texture_Management::s_pxTextureHandleList = new Asura_Handle_List(2048);

    Asura_Texture_Management::ConversionList = NULL;
    Asura_Texture_Management::ConversionListSize = 0;
    Asura_Texture_Management::s_uCurResetGroup = ASURA_TEXTURE_RESETTABLE_GROUP_DEFAULT;

    i = 0;

    for (; i < 2048; i = i + 1) {
        Asura_Texture_Management::Loaded[i] = ASURA_TEXTURE_UNUSED;
        Asura_Texture_Management::TextureFlags[i] = 0;
    }
    Asura_Texture_Management::Platform_Initialise();
    Asura_Texture_Management::PlatformProject_Initialise();
}
// match: 0x00CEBC90
// Asura_Texture_Management::DestroyTexture
void Asura_Texture_Management::DestroyTexture(int iTexID)
{
    Asura_TextureTreeData *pxData;
    Asura_Texture_Management::s_xMutex.Lock();
    if (Asura_Texture_Management::s_pxTextureTree != NULL) {

        pxData = Asura_Texture_Management::GetTextureTreeDataFromID(iTexID);
        if (pxData != NULL) {






            Asura_Texture_Management::Platform_DestroyTexture(iTexID);



            Asura_Texture_Management::Loaded[iTexID] = ASURA_TEXTURE_UNUSED;



            if (dbg_bReportDestroyedTextures) {

                __Asura_OutputToDebugger("DestroyTexture(): %s (%i).\n", pxData->m_xFilename.GetString(), iTexID);
            }
            Asura_Texture_Management::s_pxTextureTree->DeleteNodeByHash(pxData->m_uInternalHash);


            Asura_Texture_Management::s_pxTextureHandleList->ReleaseHandle(iTexID);

            if (Asura_Texture_Management::s_iLastAddedTextureID == iTexID) {

                Asura_Texture_Management::s_iLastAddedTextureID = -1;
            }



            Asura_Texture_Management::NumberOfTextures = Asura_Texture_Management::NumberOfTextures - 1;
        }
    }

    Asura_Texture_Management::s_xMutex.Unlock();
}

// match: 0x00CEBDE0
// Asura_Texture_Management::Reset
void Asura_Texture_Management::Reset()
{
    int i;
    Asura_Texture_Streaming_System::Reset();




    Asura_Texture_Management::s_xMutex.Lock();

    for (i = 0; i < 2048; i++) {
        if (Asura_Texture_Management::Loaded[i] >= ASURA_TEXTURE_RESETTABLE_GROUP_COMMON ||
            Asura_Texture_Management::Loaded[i] == ASURA_TEXTURE_NOT_LOADED ||
            Asura_Texture_Management::Loaded[i] == ASURA_TEXTURE_INVALID) {
            Asura_Texture_Management::DestroyTexture(i);
        }
    }

    if (Asura_Texture_Management::ConversionList != NULL) {
        delete[] Asura_Texture_Management::ConversionList;
    }
    Asura_Texture_Management::ConversionList = NULL;
    Asura_Texture_Management::ConversionListSize = 0;
    Asura_Texture_Management::Platform_Reset();
    Asura_Texture_Management::s_xMutex.Unlock();
}




// match: 0x00CEBEF0
// Asura_Texture_Management::Reset
void Asura_Texture_Management::Reset(int iGroup)
{
    int i;
    Asura_Texture_Management::s_xMutex.Lock();
    for (i = 0; i < 2048; i++) {
        if (Asura_Texture_Management::Loaded[i] == iGroup) {
            Asura_Texture_Management::DestroyTexture(i);
        }
    }
    if (Asura_Texture_Management::ConversionList != NULL) {
        delete[] Asura_Texture_Management::ConversionList;
    }
    Asura_Texture_Management::ConversionList = NULL;
    Asura_Texture_Management::ConversionListSize = 0;
    Asura_Texture_Management::Platform_Reset();
    Asura_Texture_Management::s_xMutex.Unlock();
}


// match: 0x00CEBFE0
// Asura_Texture_Management::Shutdown
void Asura_Texture_Management::Shutdown()
{

    Asura_Texture_Streaming_System::Shutdown();


    Asura_Texture_Management::UnloadTextures();
    Asura_Texture_Management::NumberOfTextures = 0;

    if (Asura_Texture_Management::s_pxTextureTree != NULL) {

        delete Asura_Texture_Management::s_pxTextureTree;
        Asura_Texture_Management::s_pxTextureTree = NULL;
    }
    if (Asura_Texture_Management::s_pxTextureHandleList != NULL) {

        delete Asura_Texture_Management::s_pxTextureHandleList;
        Asura_Texture_Management::s_pxTextureHandleList = NULL;
    }

    if (Asura_Texture_Management::ConversionList != NULL) {

        delete[] Asura_Texture_Management::ConversionList;
        Asura_Texture_Management::ConversionList = NULL;
        Asura_Texture_Management::ConversionListSize = 0;
    }

    Asura_Texture_Management::Platform_Shutdown();
}
// match: 0x00CEC230
// Asura_Texture_Management::NewConversionList
void Asura_Texture_Management::NewConversionList(int length)
{
    Asura_Texture_Management::s_xMutex.Lock();
    if (Asura_Texture_Management::ConversionList != NULL) {
        delete[] Asura_Texture_Management::ConversionList;
    }
    Asura_Texture_Management::ConversionList = new int[length];
    Asura_Texture_Management::ConversionListSize = length;

    Asura_Texture_Management::s_xMutex.Unlock();
}


// match: 0x00CEC310
// Asura_Texture_Management::ConvertIndex
int Asura_Texture_Management::ConvertIndex(int index)
{
    ASURA_ASSERT(ConversionList, "");
    ASURA_ASSERT(0 <= index && index < ConversionListSize, "Invalid texture index passed for conversion.");
    if (index < 0 || index >= Asura_Texture_Management::ConversionListSize) {
        return 0;
    }
    return Asura_Texture_Management::ConversionList[index];
}

// match: 0x00CEC450
// Asura_Texture_Management::GetLastAddedTexID
int Asura_Texture_Management::GetLastAddedTexID()
{
    return Asura_Texture_Management::s_iLastAddedTextureID;
}
// match: 0x00CEC490
// stop: CRC ucIgnore scope id differs by 1 (0 bytes differ; likely disabled debug-timer macro before assert)
// Asura_Texture_Management::AddTexture
int Asura_Texture_Management::AddTexture(const char *szName, int originalIndex, unsigned int uResetGroup) {
    int iNewIndex;
    Asura_Texture_Management::s_xMutex.Lock();
    iNewIndex = Asura_Texture_Management::AddTextureWithResetGroup(szName, uResetGroup, NULL);


    ASURA_ASSERT(0 <= originalIndex && originalIndex < ConversionListSize, "Invalid original index.");
    Asura_Texture_Management::ConversionList[originalIndex] = iNewIndex;
    Asura_Texture_Management::s_xMutex.Unlock();
    return iNewIndex;
}
// match: 0x00CEC590
// stop: CRC: $LN base +1 (one label short); statics and the PDB blocks match
// Asura_Texture_Management::AddTextureWithResetGroup
int Asura_Texture_Management::AddTextureWithResetGroup(const char *szName, unsigned int uGroup, bool *pbWasNew) {

    int iID;
    if (szName == NULL || *szName == '\0') { return ASURA_TEXTURE_NONE; }

    Asura_Texture_Management::s_xMutex.Lock();
    {

        ASURA_ASSERTF(( Asura_StringUtil::Contains( szName, "/" ) == false ), "Textures must not contain '/' in them %s", szName);






        const unsigned int uBackup = Asura_Texture_Management::GetTextureResetGroup();
        Asura_Texture_Management::SetTextureResetGroup(uGroup);






        iID = Asura_Texture_Management::GetTextureIndex(szName);

        if (pbWasNew != NULL) *pbWasNew = (iID == ASURA_TEXTURE_NONE);


        if (iID == ASURA_TEXTURE_NONE) {

            if (Asura_Texture_Management::NumberOfTextures < 2048) {


                unsigned int uHash = Asura_Texture_Management::GetInternalHash(szName, uGroup);
                Asura_TextureTreeData *pxData = Asura_Texture_Management::s_pxTextureTree->AddNode(uHash);

                if (pxData != NULL) {


                    Asura_Texture_Management::s_pxTextureHandleList->GetNewHandle(iID);
                    ASURA_ASSERT(iID != ASURA_TEXTURE_NONE, "Failed to get new texture DI");


                    pxData->m_iTextureID = iID;
                    pxData->m_uInternalHash = uHash;
                    pxData->m_xFilename = szName;
                    pxData->m_iFileSize = 0;

                    ASURA_ASSERT(Loaded[iID] == ASURA_TEXTURE_UNUSED, "Index already in use in Loaded array");
                    Asura_Texture_Management::NumberOfTextures++;
                    Asura_Texture_Management::Loaded[iID] = ASURA_TEXTURE_NOT_LOADED;
                    Asura_Texture_Management::TextureFlags[iID] = 0;


                    Asura_Texture_Management::s_bTexturesAddedSinceLastLoad = true;
                    Asura_Texture_Management::s_iLastAddedTextureID = iID;


                } else {

                    ASURA_ASSERT(0, "Texture has some hash ID as an earlier texture");
                }

            } else {

                ASURA_ASSERTF(false, "Too many textures loaded. %d maximum.", 2048);
            }
        }

































        Asura_Texture_Management::SetTextureResetGroup(uBackup);
    }
    Asura_Texture_Management::s_xMutex.Unlock();
    return iID;
}
// match: 0x00CECA60
const Asura_String *Asura_Texture_Management::GetTextureName(int iIndex)
{
    Asura_TextureTreeData *pxData = Asura_Texture_Management::GetTextureTreeDataFromID(iIndex);
    return (pxData != NULL) ? &pxData->m_xFilename : NULL;
}
// match: 0x00CECAE0
// Asura_Texture_Management::GetTextureFileSize
int Asura_Texture_Management::GetTextureFileSize(int iIndex)
{
    Asura_TextureTreeData *pxData = Asura_Texture_Management::GetTextureTreeDataFromID(iIndex);
    return (pxData != NULL) ? pxData->m_iFileSize : 0;
}
// match: 0x00CECB60
// Asura_Texture_Management::SetTextureFileSize
void Asura_Texture_Management::SetTextureFileSize(int iIndex, int iFileSize)
{
    Asura_TextureTreeData *pxData = Asura_Texture_Management::GetTextureTreeDataFromID(iIndex);
    if (pxData != NULL) {
        pxData->m_iFileSize = iFileSize;
    }
}
// match: 0x00CECBD0
// Asura_Texture_Management::MakeNameList
void Asura_Texture_Management::MakeNameList(const Asura_String **ppxNameList)
{
    Asura_Texture_Management::s_xMutex.Lock();
    Asura_Texture_Management::s_pxTextureTree->Traverse(Asura_Texture_Management::MakeNameListCallback, ppxNameList);
    Asura_Texture_Management::s_xMutex.Unlock();
}
// match: 0x00CECC40
// Asura_Texture_Management::MakeNameListCallback
bool Asura_Texture_Management::MakeNameListCallback(unsigned int /*uHash*/, Asura_TextureTreeData *pxData, void *pUserData)
{
    const Asura_String **ppxNameList = static_cast<const Asura_String **>(pUserData);
    ppxNameList[pxData->m_iTextureID] = &pxData->m_xFilename;
    return true;
}
// match: 0x00CECC90
// Asura_Texture_Management::LoadTextures
void Asura_Texture_Management::LoadTextures()
{
    Asura_Texture_Management::s_xMutex.Lock();
    if (Asura_Texture_Management::s_bTexturesAddedSinceLastLoad) {
        Asura_Texture_Management::s_bTexturesAddedSinceLastLoad = false;
        if (Asura_Texture_Management::s_pxTextureTree != NULL) {
            Asura_Texture_Management::s_pxTextureTree->Traverse(Asura_Texture_Management::LoadTexturesCallback);
        }
    }
    Asura_Texture_Management::s_xMutex.Unlock();
}











// match: 0x00CECD20
// Asura_Texture_Management::LoadTexturesCallback
void Asura_Texture_Management::LoadTexturesCallback(unsigned int /*uHash*/, Asura_TextureTreeData *pxData)
{
    Asura_Texture_Management::Platform_LoadTexture(pxData->m_xFilename, pxData->m_iTextureID);
}






































// match: 0x00CECD80
// Asura_Texture_Management::UnloadTextures
void Asura_Texture_Management::UnloadTextures()
{
    int i;
    Asura_Texture_Management::s_xMutex.Lock();

    for (i = 0; i < 2048; i++) {
        Asura_Texture_Management::DestroyTexture(i);
    }

    Asura_Texture_Management::s_xMutex.Unlock();
}


// match: 0x00CECE10
// Asura_Texture_Management::SetTextureResetGroup
void Asura_Texture_Management::SetTextureResetGroup(unsigned int uGroup)
{
    if (uGroup != Asura_Texture_Management::s_uCurResetGroup) {
        Asura_Texture_Management::LoadTextures();
        Asura_Texture_Management::s_uCurResetGroup = uGroup;
    }
}


// match: 0x00CECE70
// Asura_Texture_Management::LoadAsuraFileUsingResetGroup
bool Asura_Texture_Management::LoadAsuraFileUsingResetGroup(const char *szFilename, unsigned int uGroup)
{
    const unsigned int uBackup = Asura_Texture_Management::GetTextureResetGroup();
    Asura_Texture_Management::SetTextureResetGroup(uGroup);
    bool bOK = Asura_ChunkLoading_System::LoadAsuraFile(szFilename, NULL);
    Asura_Texture_Management::SetTextureResetGroup(uBackup);
    return bOK;
}
// match: 0x00CECEF0
// Asura_Texture_Management::GetHashIDFromIndex
unsigned int Asura_Texture_Management::GetHashIDFromIndex(int iIndex)
{
    ASURA_ASSERT(s_pxTextureTree, "");
    if (iIndex == ASURA_TEXTURE_NONE) {
        return 0u;
    }
    Asura_TextureTreeData *pxData = Asura_Texture_Management::GetTextureTreeDataFromID(iIndex);
    if (pxData != NULL) {
        return Asura_GetHashID_IgnoreExtension(pxData->m_xFilename.GetString());
    } else {
        return 0u;
    }
}



// match: 0x00CECFE0
// Asura_Texture_Management::GetIndexFromHashID
int Asura_Texture_Management::GetIndexFromHashID(unsigned int uBaseHash)
{
    ASURA_ASSERT(s_pxTextureTree, "");
    if (uBaseHash == 0u) {
        return ASURA_TEXTURE_NONE;
    }
    unsigned int uHash = Asura_Texture_Management::GetInternalHash(uBaseHash, Asura_Texture_Management::s_uCurResetGroup);
    Asura_TextureTreeData *pxData = Asura_Texture_Management::s_pxTextureTree->GetDataByHash(uHash, true);
    if (pxData != NULL) {
        return pxData->m_iTextureID;
    }
    return ASURA_TEXTURE_NONE;
}




// match: 0x00CED0E0
// Asura_Texture_Management::GetTextureTreeDataFromID
Asura_TextureTreeData *Asura_Texture_Management::GetTextureTreeDataFromID(int iTexID)
{
    Asura_Texture_Management::s_xMutex.Lock();

    g_pxTextureTreeData = NULL;
    Asura_Texture_Management::s_pxTextureTree->Traverse(Asura_Texture_Management::GetTextureTreeDataCallback, &iTexID);

    Asura_Texture_Management::s_xMutex.Unlock();
    return g_pxTextureTreeData;
}

// match: 0x00CED170
// Asura_Texture_Management::GetTextureTreeDataCallback
bool Asura_Texture_Management::GetTextureTreeDataCallback(unsigned int /*uHash*/, Asura_TextureTreeData *pxData, void *pIndex)
{
    if (pxData->m_iTextureID == *static_cast<int *>(pIndex)) {

        g_pxTextureTreeData = pxData;
        return false;
    }
    return true;
}
// match: 0x00CED1C0
// Asura_Texture_Management::DumpSingleTexture
void Asura_Texture_Management::DumpSingleTexture(unsigned int /*uHash*/, Asura_TextureTreeData *pxData)
{
    const char *szTextureStatus = NULL;
    switch (Asura_Texture_Management::Loaded[pxData->m_iTextureID]) {
    case ASURA_TEXTURE_UNUSED:
        szTextureStatus = "ASURA_TEXTURE_UNUSED";
        break;
    case ASURA_TEXTURE_NOT_LOADED:
        szTextureStatus = "ASURA_TEXTURE_NOT_LOADED";
        break;
    case ASURA_TEXTURE_LOADED_PERMANENT:
        szTextureStatus = "ASURA_TEXTURE_LOADED_PERMANENT";
        break;
    case ASURA_TEXTURE_RESETTABLE_GROUP_COMMON:
        szTextureStatus = "ASURA_TEXTURE_RESETTABLE_GROUP_COMMON";
        break;
    case ASURA_TEXTURE_RESETTABLE_GROUP_DEFAULT:
        szTextureStatus = "ASURA_TEXTURE_RESETTABLE_GROUP_DEFAULT";
        break;
    case ASURA_TEXTURE_RESETTABLE_GROUP_CUTSCENE_DATA:
        szTextureStatus = "ASURA_TEXTURE_RESETTABLE_GROUP_CUTSCENE_DATA";
        break;
    case ASURA_TEXTURE_RESETTABLE_GROUP01:
        szTextureStatus = "ASURA_TEXTURE_RESETTABLE_GROUP01";
        break;
    case ASURA_TEXTURE_RESETTABLE_GROUP02:
        szTextureStatus = "ASURA_TEXTURE_RESETTABLE_GROUP02";
        break;
    case ASURA_TEXTURE_RESETTABLE_GROUP03:
        szTextureStatus = "ASURA_TEXTURE_RESETTABLE_GROUP03";
        break;
    default:
        szTextureStatus = "<<Unknown>>";
        break;
    }
    __Asura_LogfileOutput(g_szDumpLogfileName, "%i: [%s] %s\n", pxData->m_iTextureID, szTextureStatus, pxData->m_xFilename.GetString());
}
// match: 0x00CED320
// Asura_Texture_Management::DumpRegisteredTextures
void Asura_Texture_Management::DumpRegisteredTextures(const char *szFilenameNoPath, const char *szPath)
{
    char szFileName[256];


    Asura_PrintfToBfr(szFileName, "%s%s", sizeof(szFileName), true,
        (szPath != NULL) ? szPath : TEXTURE_REPORT_DEFAULT_PATH,
        (szFilenameNoPath != NULL) ? szFilenameNoPath : TEXTURE_REPORT_DEFAULT_FILE);
    __Asura_OutputToDebugger("Dumping texture report to \"%s\".\n", szFileName);
    g_szDumpLogfileName = szFileName;
    __Asura_Logfile_Retail_PreFormatted(szFileName, "\n\n", 2u);

    Asura_Texture_Management::s_pxTextureTree->Traverse(Asura_Texture_Management::DumpSingleTexture);
}
























































// match: 0x00CED490
// Asura_Texture_Management::WriteResetGroupReport
void Asura_Texture_Management::WriteResetGroupReport(unsigned int uGroup, Asura_Stream &xLog)
{
    const unsigned int uLOGBUFFERSIZE = 96u;
    char szLogBuffer[uLOGBUFFERSIZE];
    bool bFirst = true;
    Asura_TemplateHashTree_Iterator<Asura_TextureTreeData> xIt(*Asura_Texture_Management::s_pxTextureTree);
    for (; !xIt.Done(); xIt.Next()) {
        Asura_TextureTreeData *pxData = xIt.GetCurrent();
        if (pxData != NULL && Asura_Texture_Management::Loaded[pxData->m_iTextureID] == static_cast<int>(uGroup)) {
            Asura_PrintfToBfr(szLogBuffer, "Texture:\t\t\t%s\n", uLOGBUFFERSIZE, true, pxData->m_xFilename.GetString());
            xLog << szLogBuffer;
            if (bFirst) {
                bFirst = false;
            }
        }
    }
    if (bFirst) {
        xLog << "Texture:\t\t\tNone\n";
    }
}
