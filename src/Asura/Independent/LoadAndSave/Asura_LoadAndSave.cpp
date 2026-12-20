#include "LoadAndSave/Asura_LoadAndSave.h"
#include "ChunkSystem/Asura_Chunk_Attractors.h"
#include "ChunkSystem/Asura_Chunk_Dialogue.h"
#include "ChunkSystem/Asura_Chunk_DynamicMusic.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "ChunkSystem/Asura_Chunk_SoundEvent.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_Chunk_StreamingBackgroundSound.h"
#include "ChunkSystem/Asura_SaveBlock.h"
#include "Core/Asura_Classified_List.h"
#include "Core/Asura_MultiThread.h"
#include "Debugging/Asura_LogFile.h"
#include "Decals/Asura_Decal_System.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "FSFX/Asura_FSFX_System.h"
#include "Network/Asura_Network.h"
#include "Shakes/Asura_Shake_System.h"
#include "Sound/Asura_Dialogue.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "SpecialFX/Asura_CollisionFX_System.h"
#include "SpecialFX/Pfx/Asura_PFX_System.h"
#include "Core/Axon_System.h"

// data: 0x01A2F024
static const char *ENTITY_SAVE_LOGFILE = "logfiles\\entity_save.txt";
// data: 0x01A2F028
static const char *SAVE_SUMMARY_LOGFILE = "logfiles\\save_summary.txt";

// data: 0x01BAEC60
static bool dbg_bLogEntitySaveDetails = false;
// data: 0x01BAEC61
static bool dbg_bLogSaveSummary = false;
// data: 0x01BAEC62
bool Asura_LoadAndSave::s_bLoadingFromBuffer = false;

#define PROCESS_CHUNK(CHUNK_TYPE) \
    { \
        ASURA_ASSERT(sizeof(CHUNK_TYPE) <= uASURA_MAX_CHUNKHEADER_SIZE, "chunk header too big"); \
        xStream.ReadChunk_GetNextHeader(pcChunkHeaderBuffer, sizeof(CHUNK_TYPE)); \
        CHUNK_TYPE *chunk2 = static_cast<CHUNK_TYPE *>(pxChunkHeader); \
        bChunkReadCompletely = chunk2->Process(xStream); \
    }





















































// match: 0x01029710
bool Asura_LoadAndSave::SaveToBuffer(Asura_SaveBlock_Base &xSaveBlock)
{
    static unsigned short usCurrentClassification = 0;
    static unsigned int uClassificationCount = 0;
    static unsigned int uCumulativeSize = 0;
    static unsigned int uTotalEntitySize = 0;
    static unsigned int uSpaceUsed = 0;

    if (dbg_bLogEntitySaveDetails) {
        __Asura_Logfile_Retail_Clear(ENTITY_SAVE_LOGFILE);
    }

    if (dbg_bLogSaveSummary) {
        __Asura_Logfile_Retail_Clear(SAVE_SUMMARY_LOGFILE);
        __Asura_LogfileOutput(SAVE_SUMMARY_LOGFILE, "Class * Instances :  Bytes (name)\n");
        usCurrentClassification = 0;
        uClassificationCount = 0;
        uCumulativeSize = 0;
        uTotalEntitySize = 0;
    }

    Project_AddHeader(xSaveBlock);

    Asura_Chunk_StaticMessages_InGame::Create(xSaveBlock);

    for (Asura_Classified_List_It<Asura_Entity_Server> xIterator(Asura_Entity_Server::GetList(), true); !xIterator.Done(); xIterator.Next()) {
        Asura_Entity_Server *pxEntity = xIterator.GetCurrent();
        int iSize = Asura_Chunk_Entity::Create(pxEntity, xSaveBlock);
        Asura_Thread_System::CheckForMainThreadForcedShutDown();

        const unsigned short usClassification = static_cast<unsigned short>(pxEntity->GetClassification());
        if (dbg_bLogSaveSummary) {
            if (usCurrentClassification != usClassification) {
                const char *szBuffer = "";
                Asura_Network::GetEntityClassificationDesc(usCurrentClassification, &szBuffer);
                __Asura_LogfileOutput(SAVE_SUMMARY_LOGFILE, "%5u * %4u      : %6u (%s) \n", usCurrentClassification, uClassificationCount, uCumulativeSize, szBuffer);
                usCurrentClassification = usClassification;
                uTotalEntitySize += uCumulativeSize;
                uCumulativeSize = 0;
                uClassificationCount = 0;
            }
            ++uClassificationCount;
            uCumulativeSize += iSize;
        }
        if (dbg_bLogEntitySaveDetails) {
            const char *szBuffer = "";
            Asura_Network::GetEntityClassificationDesc(usClassification, &szBuffer);
            __Asura_LogfileOutput(ENTITY_SAVE_LOGFILE, "Classification %s (%5hu) - size %d bytes\n", szBuffer, usClassification, iSize);
        }
    }

    if (dbg_bLogSaveSummary) {
        const char *szBuffer = "";
        Asura_Network::GetEntityClassificationDesc(usCurrentClassification, &szBuffer);
        __Asura_LogfileOutput(SAVE_SUMMARY_LOGFILE, "%5u * %4u      : %6u (%s) \n", usCurrentClassification, uClassificationCount, uCumulativeSize, szBuffer);
        __Asura_LogfileOutput(SAVE_SUMMARY_LOGFILE, "Total size for all entities %d bytes\n", uTotalEntitySize);
        uSpaceUsed = xSaveBlock.GetSpaceUsed();
    }

    Asura_Chunk_DynamicMusic_Ingame_State::Create(xSaveBlock);
    Asura_Chunk_StreamingBackgroundSound_InGame::Create(&xSaveBlock);
    Asura_Chunk_Dialogue_InGame::Create(&xSaveBlock);
    Asura_Chunk_Sound_Mixer_InGame::Create(&xSaveBlock);
    Asura_Chunk_Attractors_InGame::Create(&xSaveBlock);

    if (dbg_bLogSaveSummary) {
        const unsigned int uDiff = xSaveBlock.GetSpaceUsed() - uSpaceUsed;
        __Asura_LogfileOutput(SAVE_SUMMARY_LOGFILE, "Total size for all misc chunks: %d bytes\n", uDiff);
        uSpaceUsed = xSaveBlock.GetSpaceUsed();
    }

    if (!Project_SaveToBuffer(xSaveBlock)) {
        return false;
    }

    if (dbg_bLogSaveSummary) {
        const unsigned int uDiff = xSaveBlock.GetSpaceUsed() - uSpaceUsed;
        __Asura_LogfileOutput(SAVE_SUMMARY_LOGFILE, "Total size for all project chunks: %d bytes\n", uDiff);
    }

    xSaveBlock.AddAsuraTerminator();
    return true;
}





























































// match: 0x01029C30
bool Asura_LoadAndSave::LoadFromBuffer(const Asura_SaveBlock_Base &xSaveBlock, bool bResetBeforeLoad)
{
    s_bLoadingFromBuffer = true;
    Asura_Chunk_SaveBlockReader_Stream xStream(&xSaveBlock);

    if (!ProcessAsuraFileHeader(xStream)) {
        return false;
    }

    if (bResetBeforeLoad) {
        ResetBeforeLoad();
    }

    while (ProcessChunk(xStream)) {
        Asura_Thread_System::CheckForMainThreadForcedShutDown();
    }

    s_bLoadingFromBuffer = false;
    return true;
}






// match: 0x01029D70
bool Asura_LoadAndSave::ProcessAsuraFileHeader(Asura_Chunk_Stream &xStream)
{
    char acFileID[8];
    if (xStream.Read(8, acFileID) != 8 || strnicmp(acFileID, "Asura   ", 5) != 0) {



        ASURA_ASSERT(false, "Not a valid Asura file.");
        s_bLoadingFromBuffer = false;
        return false;
    }
    return true;
}
// match: 0x01029ED0
bool Asura_LoadAndSave::ProcessChunk(Asura_Chunk_Stream &xStream)
{
    Asura_ChunkBuffer xChunkBuffer;
    char *pcChunkHeaderBuffer = reinterpret_cast<char *>(&xChunkBuffer); // RULE-EXCEPTION: R4, Asura_ChunkBuffer is a raw byte buffer for ReadChunk_GetNextID(char*)











    if (xStream.ReadChunk_GetNextID(pcChunkHeaderBuffer)) {


        Asura_Chunk_Header *pxChunkHeader = reinterpret_cast<Asura_Chunk_Header *>(pcChunkHeaderBuffer); // RULE-EXCEPTION: R4, chunk header overlay on pcChunkHeaderBuffer

        bool bChunkReadCompletely = false;
        switch (pxChunkHeader->ID) {
        case ASURA_CHUNK_ENTITY:
            PROCESS_CHUNK(Asura_Chunk_Entity); break;





        case ASURA_CHUNK_DYNAMICMUSIC_INGAME: PROCESS_CHUNK(Asura_Chunk_DynamicMusic_Ingame_State); break;
        case ASURA_CHUNK_STREAMINGBACKGROUNDSOUND_INGAME: PROCESS_CHUNK(Asura_Chunk_StreamingBackgroundSound_InGame); break;
        case ASURA_CHUNK_SOUNDEVENT_MIXER_INGAME: PROCESS_CHUNK(Asura_Chunk_Sound_Mixer_InGame); break;

        case ASURA_CHUNK_DIALOGUE_INGAME: PROCESS_CHUNK(Asura_Chunk_Dialogue_InGame); break;


        case ASURA_CHUNK_STATICMESSAGES_INGAME: PROCESS_CHUNK(Asura_Chunk_StaticMessages_InGame); break;








        case ASURA_CHUNK_ATTRACTORS_INGAME: PROCESS_CHUNK(Asura_Chunk_Attractors_InGame); break;





        default:
            if (Project_LoadFromBuffer(pxChunkHeader, xStream)) {
                bChunkReadCompletely = true;
            } else {
                s_bLoadingFromBuffer = false;
                return false;
            }
            break;
        }

        if (!xStream.HasReadChunkHeader()) {
            xStream.ReadChunk_GetNextHeader(pcChunkHeaderBuffer, sizeof(Asura_Chunk_Header));
        }

        xStream.ReadChunk_End(bChunkReadCompletely);
    } else {
        return false;
    }

    return true;
}











// match: 0x0102A550
bool Asura_LoadAndSave::LoadFromDisk(const char *szFilename)
{
    ResetBeforeLoad();
    return LoadAsuraFile(szFilename);
}







































































































































































// match: 0x0102A5B0
void Asura_LoadAndSave::ResetBeforeLoad()
{
    Asura_Entity_System::Reset();
    Asura_StaticMessage_System::ResetDelayedMessages();
    Asura_Decal_System::ResetBeforeLoad();
    Asura_PFX_System::ClearAllEffects();
    Asura_Dialogue_Storage::ResetInGameState();
    Asura_Dialogue_System::StopAll(true);
    Asura_Dynamic_Music_System::Stop();
    Asura_Sound_Mixer_System::Reset();
    Asura_FSFX_System::ClearAllHandlerTemplates();
    Asura_CollisionFX_System::Reset();
    Axon_System::Reset();
    Asura_Shake_System::Reset();
    Project_ResetBeforeLoad();
}






























// match: 0x0102A650
void Asura_LoadAndSave::RunCompressedSaveBlockTests(Asura_CompressedSaveBlock &xSaveBlock)
{
    unsigned int uMinTotalMemUsed = 0xFFFFFFFF;
    unsigned int uBestWindowBits = 0;
    unsigned int uBestMemLevel = 0;

    __Asura_OutputToDebugger("Mem\tWindow\tCompressed size\tTotal mem usage\n");

    for (unsigned int uWindowBits = 8; uWindowBits <= 15; ++uWindowBits) {
        const unsigned int uWindowBufferSize = 1 << (uWindowBits + 2);
        for (unsigned int uMemLevel = 1; uMemLevel <= 9; ++uMemLevel) {
            const unsigned int uMemBufferSize = 1 << (uMemLevel + 9);
            Asura_CompressedSaveBlock::SetWindowBits(uWindowBits);
            Asura_CompressedSaveBlock::SetMemLevel(uMemLevel);
            xSaveBlock.Clear(true);
            SaveToBuffer(xSaveBlock);
            const unsigned int uCompressedSize = xSaveBlock.GetDeflatedSize();
            const unsigned int uTotalMemUsed = uCompressedSize + uWindowBufferSize + uMemBufferSize;
            if (uTotalMemUsed < uMinTotalMemUsed) {
                uMinTotalMemUsed = uTotalMemUsed;
                uBestWindowBits = uWindowBits;
                uBestMemLevel = uMemLevel;
            }
            __Asura_OutputToDebugger("%2u\t%2u\t%3uKb\t%3uKb\n", uMemLevel, uWindowBits, uCompressedSize >> 10, uTotalMemUsed >> 10);
        }
    }

    __Asura_OutputToDebugger("Best result - mem level %u, window bits %u, total mem used %uKb\n", uBestMemLevel, uBestWindowBits, uMinTotalMemUsed >> 10);
    Asura_CompressedSaveBlock::SetWindowBits(uBestWindowBits);
    Asura_CompressedSaveBlock::SetMemLevel(uBestMemLevel);
}
