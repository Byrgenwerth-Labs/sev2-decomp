#include "LoadAndSave/Asura_LoadAndSave.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Sniper2_Chunk_InputState.h"
#include "ChunkSystem/Sniper2_Chunk_RewardsState.h"
#include "Core/Asura_Maths.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_PlayerStats.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "FrontEnd/Sniper2_FrontEnd_LoadingScreen.h"



























// match: 0x01675D00
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Asura_LoadAndSave::Project_AddHeader
bool Asura_LoadAndSave::Project_AddHeader(Asura_SaveBlock_Base &xSaveBlock)
{
    Asura_Chunk_SaveBlock_Stream xStreamWriter(&xSaveBlock);
    xStreamWriter.WriteChunk_Start(0x666E7063, 3, 0);

    unsigned int uCurrentCampaignMission = Sniper2_Settings::IsSinglePlayer()
        ? Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetSPCampaignCurrentMission()
        : Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetCoopCampaignCurrentMission();
    xStreamWriter << uCurrentCampaignMission;

    const unsigned int uNumObjectiveToDisplay = Sniper2_Game::GetNumberOfObjectivesToDisplayInLoadingScreen();
    const unsigned int uNumCompletedObjectives = Sniper2_Game::GetNumberOfCompletedObjectivesInLoadingScreen();
    xStreamWriter << uNumObjectiveToDisplay;
    xStreamWriter << uNumCompletedObjectives;

    Sniper2_PlayerStats_System::GetSessionStats().WriteToChunkStream(xStreamWriter);
    Sniper2_Game::WritePlayerCheckpointInfoToStream(xStreamWriter);
    xStreamWriter.WriteChunk_End();

    return false;
}






// match: 0x01675E90
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Asura_LoadAndSave::Project_SaveToBuffer
bool Asura_LoadAndSave::Project_SaveToBuffer(Asura_SaveBlock_Base &xSaveBlock)
{
    Asura_Chunk_SaveBlock_Stream xStream(&xSaveBlock);
    Sniper2_Chunk_InputState::WriteToChunkStream(xStream);
    Sniper2_Chunk_RewardsState::WriteToChunkStream(xStream);
    return true;
}
// match: 0x01675F50
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Asura_LoadAndSave::Project_LoadFromBuffer
bool Asura_LoadAndSave::Project_LoadFromBuffer(Asura_Chunk_Header *pxChunkHeader, Asura_Chunk_Stream &xStream)
{
    char *pcChunkData = reinterpret_cast<char *>(pxChunkHeader); // RULE-EXCEPTION: R4, ReadChunk_GetNextHeader takes char* and PDB types pcChunkData as char*

    switch (static_cast<unsigned int>(pxChunkHeader->ID))
    {
    case 0x74706E69:
        {
            xStream.ReadChunk_GetNextHeader(pcChunkData, sizeof(Sniper2_Chunk_InputState));
            Sniper2_Chunk_InputState *pxSpecificChunkHdr = reinterpret_cast<Sniper2_Chunk_InputState *>(pcChunkData); // RULE-EXCEPTION: R4, chunk header buffer cast from char*
            return pxSpecificChunkHdr->ReadFromChunkStream(xStream);
        }
    case 0x64727772:
        {
            xStream.ReadChunk_GetNextHeader(pcChunkData, sizeof(Sniper2_Chunk_RewardsState));
            Sniper2_Chunk_RewardsState *pxSpecificChunkHdr = reinterpret_cast<Sniper2_Chunk_RewardsState *>(pcChunkData); // RULE-EXCEPTION: R4, chunk header buffer cast from char*
            return pxSpecificChunkHdr->ReadFromChunkStream(xStream);
        }
    case 0x666E7063:
        {
            if (!xStream.HasReadChunkHeader()) {
                xStream.ReadChunk_GetNextHeader(reinterpret_cast<char *>(pxChunkHeader), sizeof(Asura_Chunk_Header)); // RULE-EXCEPTION: R4, ReadChunk_GetNextHeader takes char*
            }
            unsigned int uCurrentCampaignMission;
            xStream >> uCurrentCampaignMission;

            if (pxChunkHeader->Version >= 1) {
                unsigned int uNumObjectiveToDisplay = 0;
                xStream >> uNumObjectiveToDisplay;
                Sniper2_Game::SetNumberOfObjectivesToDisplayInLoadingScreen(uNumObjectiveToDisplay);

                unsigned int uNumCompletedObjectives = 0;
                xStream >> uNumCompletedObjectives;
                Sniper2_Game::SetNumberOfCompletedObjectivesInLoadingScreen(uNumCompletedObjectives);
            }

            if (pxChunkHeader->Version >= 2) {
                Sniper2_PlayerStats &xCurrentSessionStats = Sniper2_PlayerStats_System::GetSessionStats();
                unsigned int uPrevBestShotScore = xCurrentSessionStats.GetStat(SNIPER2_SD_SNIPEBESTPOINTS);
                unsigned int uPrevBestMissionScore = xCurrentSessionStats.GetStat(SNIPER2_SD_BESTPOINTS);
                float fPrevBestRange = xCurrentSessionStats.GetStat(SNIPER2_SC_SNIPEBESTRANGE);

                xCurrentSessionStats.ReadFromChunkStream(xStream);

                if (Sniper2_Game::IsContinuingFromCheckpoint()) { // RULE-EXCEPTION: R17, target emits je +2; jmp else_end from empty if-branch
                } else {
                    xCurrentSessionStats.SetStat(SNIPER2_SD_SNIPEBESTPOINTS, uPrevBestShotScore);
                    xCurrentSessionStats.SetStat(SNIPER2_SD_BESTPOINTS, uPrevBestMissionScore);
                    xCurrentSessionStats.SetStat(SNIPER2_SC_SNIPEBESTRANGE, fPrevBestRange);
                }
            }

            if (pxChunkHeader->Version >= 3) {
                Sniper2_Game::ReadPlayerCheckpointInfoFromStream(xStream);
            }

            Sniper2_PlayerProfileLoadAndSave::SetCheckpointLoadedMissionHashID(uCurrentCampaignMission);
            Sniper2_FrontEnd_LoadingScreen::SetRecievedCheckpointData(true);
            return true;
        }
    default:
        break;
    }

    return false;
}













// match: 0x016762D0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Asura_LoadAndSave::Project_ResetBeforeLoad
void Asura_LoadAndSave::Project_ResetBeforeLoad()
{
}
