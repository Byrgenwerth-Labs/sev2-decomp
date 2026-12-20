#include "ChunkSystem/Sniper2_Chunk_AnimStateData.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"

static const unsigned int g_uChunkVersion = 2;
























































// match: 0x014E1740
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Chunk_AnimStateData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = Version;
    ASURA_ASSERTF(uVersion <= g_uChunkVersion, "Invalid chunk version (%d)!", uVersion);



    ASURA_ASSERT(uVersion >= g_uChunkVersion, "Old anim state data chunk detected, no longer supported.");

    if (uVersion == g_uChunkVersion) {
        bool bHasWeaponData;
        xStream >> bHasWeaponData;
        if (bHasWeaponData) {
            unsigned int uWeaponHash;
            xStream >> uWeaponHash;

            Sniper2_Actor_AnimWeaponStateData *pxWeaponData = Sniper2_Actor_AnimWeaponStateData::AddNewWeaponData(uWeaponHash);


            ASURA_ASSERTF(pxWeaponData != NULL, "Unable to add new weapon data for hash ID 0x%08x", uWeaponHash);

            unsigned int uNumAimingStates;
            xStream >> uNumAimingStates;
            ASURA_ASSERT(uNumAimingStates == SNIPER2_AIMINGSTATE_END, "Chunk data inconsistent with code, does the common or character data need re-exporting?");
            uNumAimingStates = Asura_Maths::Min<unsigned int>(uNumAimingStates, SNIPER2_AIMINGSTATE_END);

            unsigned int uNumMoveStates;
            xStream >> uNumMoveStates;
            ASURA_ASSERT(uNumMoveStates == SNIPER2_MOVESTATE_END, "Chunk data inconsistent with code, does the common or character data need re-exporting?");
            uNumMoveStates = Asura_Maths::Min<unsigned int>(uNumMoveStates, SNIPER2_MOVESTATE_END);

            unsigned int uNumMoveSpeeds;
            xStream >> uNumMoveSpeeds;
            ASURA_ASSERT(uNumMoveSpeeds == SNIPER2_MOVESPEED_END, "Chunk data inconsistent with code, does the common or character data need re-exporting?");
            uNumMoveSpeeds = Asura_Maths::Min<unsigned int>(uNumMoveSpeeds, SNIPER2_MOVESPEED_END);

            for (unsigned int uAimingItr = 0; uAimingItr < uNumAimingStates; ++uAimingItr) {
                for (unsigned int uStateItr = 0; uStateItr < uNumMoveStates; ++uStateItr) {
                    for (unsigned int uSpeedItr = 0; uSpeedItr < uNumMoveSpeeds; ++uSpeedItr) {
                        bool bHasStateData;
                        xStream >> bHasStateData;

                        Sniper2_Actor_AnimStateData *pxStateData = NULL;
                        if (bHasStateData) {
                            pxStateData = Sniper2_Actor_AnimStateData::CreateFromChunkStream(xStream);
                        }

                        if (pxWeaponData) {
                            pxWeaponData->m_aaapxAnimStateData[uAimingItr][uStateItr][uSpeedItr] = pxStateData;
                        } else {
                            delete pxStateData;
                        }
                    }
                }
            }
        }
    }
}
