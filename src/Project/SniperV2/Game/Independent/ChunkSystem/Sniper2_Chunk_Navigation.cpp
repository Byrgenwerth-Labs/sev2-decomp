#include "ChunkSystem/Sniper2_Chunk_Navigation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Sniper2_Chunk_Loaders.h"
#include "Core/Asura_Maths.h"
#include "AI/Sniper2_Navigation.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Debugging/Asura_Assert.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "SpecialFX/PFX/Asura_PFX_Enums.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"

// data: 0x01A33A20
static float dbg_fOverLoadTimeout = 3.0f;




































// match: 0x014E4D30
bool Sniper2_Chunk_Navigation::ReadFromChunkStream(Asura_Chunk_Stream &xChunkStream)
{

    const bool bIncludesSettings = (Flags & CHUNK_CONTAINS_SETTINGS) != 0;






















    ASURA_ASSERT(!bIncludesSettings, "Sniper2_Chunk_Navigation::ReadFromChunkStream - shouldn't be saving waypointing settings to exported files");


    if (Version >= 1 && Version < 3) {
        unsigned int uWaypointManagerVersion;
        unsigned int uNumberOfWaypointsWithDirectionalData;
        unsigned int uNumberOfIncomingLinks;
        unsigned int uNumberOfOutgoingLinks; xChunkStream >> uWaypointManagerVersion;


        xChunkStream >> uNumberOfWaypointsWithDirectionalData;

        xChunkStream >> uNumberOfIncomingLinks;

        xChunkStream >> uNumberOfOutgoingLinks;

        for (unsigned int u = 0; u < uNumberOfWaypointsWithDirectionalData; u++) {

            xChunkStream >> uNumberOfIncomingLinks;
            for (unsigned int v = 0; v < uNumberOfIncomingLinks; v++) {

                unsigned int uWaypointArrivingFrom;
                xChunkStream >> uWaypointArrivingFrom;
                xChunkStream >> uNumberOfOutgoingLinks;
                for (unsigned int w = 0; w < uNumberOfOutgoingLinks; w++) {

                    unsigned char ucRotation;
                    xChunkStream >> ucRotation;
                }
            }
        }
    }

    if (Version == 2) {


        unsigned int uAttractorDataVersion = 0;
        xChunkStream >> uAttractorDataVersion;


        int iNumEntries = 0;
        xChunkStream >> iNumEntries;

        for (int i = 0; i < iNumEntries; i++) {

            unsigned short usWaypointID;
            xChunkStream >> usWaypointID;
            unsigned int uBlueprintHash;
            xChunkStream >> uBlueprintHash;
        }
    }
    else if (Version > 3) {

        ASURA_ASSERTF(false, "Sniper2_Chunk_Navigation::ReadFromChunkStream - unhandled chunk version (%d)", Version);
        return false;
    }

    return true;
}
