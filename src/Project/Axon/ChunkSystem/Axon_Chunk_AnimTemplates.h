#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_File_Stream;

class Axon_Chunk_AnimTemplates : public Asura_Chunk_Header {
public:
    bool Process(int hFile) const;
private:
    bool ReadTemplatesIn(Asura_Chunk_File_Stream &xStream) const;
    bool ReadPackagesIn(Asura_Chunk_File_Stream &xStream) const;
    static const int iCURRENT_VERSION;
};
