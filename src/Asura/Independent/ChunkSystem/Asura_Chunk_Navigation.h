#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

// guess: Asura_Chunk_Navigation: out-of-line functions in Asura_Chunk_Navigation.cpp (1)
// pdbx: 0x220B4, 24 bytes
class Asura_Chunk_Navigation : public Asura_Chunk_Header {
public:
    enum ChunkFlags {
        ChunkFlag_IncludeUserDefinedWaypoints = 1,
        ChunkFlag_IncludeToolsInterZoneWaypoints = 2,
        ChunkFlag_IncludeAsuraInterZoneWaypoints = 4,
        ChunkFlag_IncludeWaypointLane = 8,
    };
    bool Process(Asura_Chunk_Stream &xStream) const;
private:
    /* 0x0010 */ int m_iNumWaypoints;
    /* 0x0014 */ int m_iDeprecated;
};
