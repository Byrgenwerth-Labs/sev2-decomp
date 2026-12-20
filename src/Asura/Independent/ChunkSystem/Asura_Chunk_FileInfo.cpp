#include "ChunkSystem/Asura_Chunk_FileInfo.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Core/Asura_LocalisedText.h"
#include <string.h>


























































// match: 0x00C28230
bool Asura_Chunk_FileInfo::Process(int iFileHandle) const
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_FILEINFO_VERSION, "Unknown chunk version");


    if (Flags & ChunkFlag_HasLocalisedFile) {



        const char *szFilename = Asura_FileAccess::GetFilename(iFileHandle);
        char acLocalisedFilename[256];

        ASURA_ASSERT(strlen(szFilename) < sizeof(acLocalisedFilename), "");
        strcpy(acLocalisedFilename, szFilename);


        char *pcExtension = strrchr(acLocalisedFilename, '.');
        if (pcExtension != NULL) {

            pcExtension++;
            strcpy(pcExtension, Asura_LocalisedText::GetTwoCharCodeForCurLang());







            if (strcmp(acLocalisedFilename, szFilename) != 0) {

                LoadAsuraFile(acLocalisedFilename);
            }
        }
    }



    unsigned int uFileSize;
    Asura_FileAccess::ReadData(iFileHandle, &uFileSize, sizeof(uFileSize), false);



    if (Asura_ChunkLoading_System::GetRecursionLevel() == 0 && uFileSize != 0) {

        Asura_ChunkLoading_System::SetFileSize(uFileSize);
    }


    if (Version == 1) {








        Asura_FileAccess::SkipData(iFileHandle, 4, false);
    }


    return true;
}






























// match: 0x00C28590
int Asura_Chunk_FileInfo::GetChunkSize()
{
    int iChunkSize = sizeof(Asura_Chunk_Header);
    return iChunkSize + 8;
}
