#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

// 0x21F03: 16 bytes, unique name VAsura_Chunk_WaypointingSettings@@, property 0x0202
class Asura_Chunk_WaypointingSettings : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &) const;
private:
    static const int iCURRENT_VERSION;
};
