#include "ChunkSystem/Asura_Chunk_WaypointingSettings.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "AI/Asura_AI_Navigation.h"





























// match: 0x00C65C60
// Asura_Chunk_WaypointingSettings::Process
bool Asura_Chunk_WaypointingSettings::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version == 3) {
        bool bDummy;
        float fDummy;
        xStream >> bDummy;
        xStream >> bDummy;
        xStream >> fDummy;
        xStream >> Asura_AI_Navigation_System::s_fMaxWaypointRadius;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
    } else if (Version == 1 || Version == 2) {
        bool bDummy;
        float fDummy;
        xStream >> bDummy;
        xStream >> fDummy;
        xStream >> Asura_AI_Navigation_System::s_fMaxWaypointRadius;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
    } else if (Version == 0) {
        bool bDummy;
        float fDummy;
        xStream >> bDummy;
        xStream >> bDummy;
        xStream >> fDummy;
        xStream >> Asura_AI_Navigation_System::s_fMaxWaypointRadius;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> fDummy;
    } else {

















































        ASURA_ASSERTF(false, "Asura_Chunk_WaypointingSettings::Process - unknown chunk version (%d)", Version);
        return false;
    }
    return true;
}
