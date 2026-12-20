#include "ChunkSystem/Asura_Chunk_StreamingSounds.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Logfile.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Sound/Asura_Audio_System.h"

// data: 0x0192E76C
const int Asura_Chunk_StreamingSounds::iCURRENT_VERSION = 2;













































// match: 0x00C63C40
// Asura_Chunk_StreamingSounds::Process
bool Asura_Chunk_StreamingSounds::Process(Asura_Chunk_Stream &xStream)
{
    if (Version > iCURRENT_VERSION) {



        ASURA_ASSERTF(false, "Streaming sounds chunk version (%d) is too new. Must be <= %d. You may need new code.", Version, iCURRENT_VERSION);

        return false;
    }



    const unsigned int uChunkStartPos = xStream.GetPosition() - sizeof(Asura_Chunk_Header);
    unsigned int uFirstSoundLocation = 0;







    unsigned int uNumStreamingSounds;
    xStream >> uNumStreamingSounds;

    bool bJustMetaData = false;
    if (Version >= 2) {
        xStream >> bJustMetaData;
    }

    char szPackage[256];
    Asura_StringUtil::Copy(szPackage, Asura_FileAccess::GetFilename(xStream.GetFileHandle()), sizeof(szPackage));

    if (bJustMetaData) {
        char *pChar = szPackage;
        while (*pChar && *pChar != '.') ++pChar;

        ASURA_ASSERT(*pChar == '.', "Expected .ssm extension");
        if (*pChar == '.') {

            *(++pChar) = 'a';
            *(++pChar) = 's';
            *(++pChar) = 'r';
        }
    }


    unsigned int uFinalSkipSize = 0;

    for (unsigned int u = 0; u < uNumStreamingSounds; ++u) {

        Asura_String xFilename;
        xStream >> xFilename;

        bool bLooping;
        xStream >> bLooping;

        unsigned int uFileSize;
        xStream >> uFileSize;

        unsigned int uLocation;
        if (Version >= 1) {

            xStream >> uLocation;
            uFinalSkipSize += uFileSize;



            if (!bJustMetaData) {
                if (uFileSize != 0) {
                    ASURA_ASSERT((uLocation >= xStream.GetPosition()) && ((uLocation + uFileSize) <= (uChunkStartPos + Size)), "Invalid sound location or file size");
                }
                if (u == 0) {

                    uFirstSoundLocation = uLocation;
                }
            }
        }
        else {

            uLocation = xStream.GetPosition();
        }


        if (uFileSize == 0) {

            ASURA_ASSERTF(uFileSize, "stream %s has zero file size", xFilename.GetString());
            ASURA_OUTPUT_TO_DEBUGGER("stream %s has zero file size\n", xFilename.GetString());
            continue;
        }


        Asura_Audio_System::AddStreamInfo(xFilename.GetString(), szPackage, uLocation, bLooping, 0);

        if (Version < 1) {

            xStream.Skip(uFileSize);
        }
    }

    if (!bJustMetaData && uFinalSkipSize != 0) {
        ASURA_ASSERT(uFirstSoundLocation == xStream.GetPosition(), "Unexpected first sound location");
        xStream.Skip(uFinalSkipSize);
    }


    return true;
}
