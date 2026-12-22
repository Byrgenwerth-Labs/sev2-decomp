#include "ChunkSystem/Asura_Chunk_ResourceFile.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_LocalisedText.h"
#include "Core/Asura_TextureManagement.h"
#include "Debugging/Asura_Logfile.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Sound/Asura_Audio_System.h"

#include <string.h>

// data: 0x01A44EB0
static bool dbg_bLogResourcefileContents = false;













// match: 0x00C55880
// stop: CRC: every ucIgnore scope is one short (one unexplained scope before the first assert); lines exact, case braces and breaks per the line table and PDB blocks
// Asura_Chunk_ResourceFile::Process
bool Asura_Chunk_ResourceFile::Process(int iFileHandle)
{
    const char *const szFilename = Asura_FileAccess::ReadString(iFileHandle, NULL, 0);

    if (dbg_bLogResourcefileContents) {


        __Asura_LogfileOutput("logfiles\\loads.txt", "resourcefile loaded: '%s' (Type %u, Subtype %u)\n", szFilename, Type, SubType);
    }

    bool bProcessedEntireChunk;

    switch (Type) {

    case 0:
        {
            bProcessedEntireChunk = Platform_Process(iFileHandle, szFilename);
            break;
        }


    case 1:
        {
            bProcessedEntireChunk = false;
            break;
        }



    case 2:
        {
            ASURA_ASSERTF(FileSize, "Resource file texture %s is of 0 size.", szFilename);
            if (FileSize != 0) {


            Asura_Texture_Management::LoadTextureFromResourceFile(iFileHandle, FileSize, szFilename, SubType, Flags);
        }
        bProcessedEntireChunk = true;
        break;
        }


    case 3:
        {
            Asura_Chunk_File_Stream xStream(iFileHandle);
            bProcessedEntireChunk = Asura_Audio_System::LoadWave(xStream, FileSize, SubType, Flags, szFilename);
            break;
        }

    case 4:
        {
            bProcessedEntireChunk = false;
            ASURA_ASSERT(false, "Sound properties chunks are obsolete");
            break;
        }

    case 5:
        {
            bProcessedEntireChunk = false;
            ASURA_ASSERT(false, "Sound mapping chunks are obsolete");
            break;
        }
    case 6:
        {

            bProcessedEntireChunk = true;


            char szFilenameCopy[200];
            Asura_PrintfToBfr(szFilenameCopy, "%s", sizeof(szFilenameCopy) - 1, true, szFilename);

            Asura_ChunkLoading_System::FixUpDirectoryPathInReferencedFile(iFileHandle, szFilenameCopy);

            if (Flags & FRF_LOCALISE_FILENAME) {


                char *pcExtension = strrchr(szFilenameCopy, '.');
                if (pcExtension == NULL) {

                    pcExtension = &szFilenameCopy[strlen(szFilenameCopy)];
                    *pcExtension = '.';
                }


                ++pcExtension;
                strcpy(pcExtension, Asura_LocalisedText::GetTwoCharCodeForCurLang());
            }







            LoadAsuraFile(szFilenameCopy);
            break;
        }

    default:
        {
            ASURA_ASSERT(0, "Unknown Resource Type");
            bProcessedEntireChunk = false;

            break;
        }
    }
    return bProcessedEntireChunk;
}

























// match: 0x00C55D50
// Asura_Texture_Management::LoadTextureFromResourceFile
void Asura_Texture_Management::LoadTextureFromResourceFile(int fileHandle, int fileSize, const char *szFileName, int iTextureFlagsToAdd, unsigned int uChunkFlags)
{
    bool bSkipFileLoad = false;
    while (*szFileName == ' ') {
        ++szFileName;
    }





    int index = AddTexture(szFileName + 9, NULL);

    if (index < 0) {







        ASURA_ASSERTF(false, "Failed to add texture \"%s\" from resource-file.", szFileName);
        bSkipFileLoad = true;
    }
    else {
        if (iTextureFlagsToAdd != 0) {
            int iTextureFlags = GetTextureFlags(index);
            SetTextureFlags(index, iTextureFlags | iTextureFlagsToAdd);
        }

        if (IsTextureLoaded(index)) {


            bSkipFileLoad = true;
        }
        else {

            Loaded[index] = s_uCurResetGroup;
            Platform_LoadTextureFromResource(fileHandle, fileSize, index, uChunkFlags);

            SetTextureFileSize(index, fileSize);
        }
    }

    if (bSkipFileLoad == true) {

        Asura_FileAccess::SkipData(fileHandle, fileSize, false);
    }
}
