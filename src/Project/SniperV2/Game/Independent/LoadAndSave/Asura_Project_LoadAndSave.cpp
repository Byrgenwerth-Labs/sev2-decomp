#include "LoadAndSave/Asura_LoadAndSave.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Sniper2_Chunk_Loaders.h"
#include "ChunkSystem/Sniper2_Chunk_InputState.h"
#include "ChunkSystem/Sniper2_Chunk_RewardsState.h"
#include "Core/Sniper2_Settings.h"
#include "Core/Profile/Sniper2_PlayerProfile.h"
#include "Core/Profile/Sniper2_PlayerProfile_Game.h"
#include "Core/Sniper2_Game.h"
#include "Core/Sniper2_PlayerStats.h"
#include "FrontEnd/Sniper2_Frontend_LoadingScreen.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "ChunkSystem/Asura_SaveBlock.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"





















// match: 0x01675D00
// Asura_LoadAndSave::Project_AddHeader
bool Asura_LoadAndSave::Project_AddHeader(Asura_SaveBlock_Base &xSaveBlock)
{
    Asura_Chunk_SaveBlock_Stream xStreamWriter(&xSaveBlock);




    xStreamWriter.WriteChunk_Start(SNIPER2_CHUNKID_CHECKPOINTINFO, 3, 0);


    unsigned int uCurrentCampaignMission = Sniper2_Settings::IsSinglePlayer() ? Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetSPCampaignCurrentMission() : Sniper2_Settings::GetPlayerProfile().GetGeneralGameSettings().GetCoopCampaignCurrentMission();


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
bool Asura_LoadAndSave::Project_SaveToBuffer(Asura_SaveBlock_Base &xSaveBlock)
{
    Asura_Chunk_SaveBlock_Stream xStream(&xSaveBlock);
    Sniper2_Chunk_InputState::WriteToChunkStream(xStream);
    Sniper2_Chunk_RewardsState::WriteToChunkStream(xStream);
    return true;
}
// match: 0x01675F50
bool Asura_LoadAndSave::Project_LoadFromBuffer(Asura_Chunk_Header *pxChunkHeader, Asura_Chunk_Stream &xStream)
{








    char *pcChunkData = (char *)pxChunkHeader;


    switch (static_cast<unsigned int>(pxChunkHeader->ID)) {

    case SNIPER2_CHUNKID_INPUT_STATE: { xStream.ReadChunk_GetNextHeader(pcChunkData, sizeof(Sniper2_Chunk_InputState)); Sniper2_Chunk_InputState *pxSpecificChunkHdr = (Sniper2_Chunk_InputState *)pcChunkData; return pxSpecificChunkHdr->ReadFromChunkStream(xStream); }
    case SNIPER2_CHUNKID_REWARDS_STATE: { xStream.ReadChunk_GetNextHeader(pcChunkData, sizeof(Sniper2_Chunk_RewardsState)); Sniper2_Chunk_RewardsState *pxSpecificChunkHdr = (Sniper2_Chunk_RewardsState *)pcChunkData; return pxSpecificChunkHdr->ReadFromChunkStream(xStream); }

    case SNIPER2_CHUNKID_CHECKPOINTINFO: {
        if (!xStream.HasReadChunkHeader()) {

            xStream.ReadChunk_GetNextHeader((char *)pxChunkHeader, sizeof(Asura_Chunk_Header));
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

            if (Sniper2_Game::IsContinuingFromCheckpoint()) { // RULE-EXCEPTION: R17, the target jumps over the else from an empty then-branch (line 132)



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
void Asura_LoadAndSave::Project_ResetBeforeLoad()
{
}
