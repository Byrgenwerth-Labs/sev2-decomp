#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;

class Asura_Chunk_FMVSubtitles : public Asura_Chunk_Header {
public:
    static const int iCURRENT_VERSION = 1;
    Asura_Chunk_FMVSubtitles();
private:
    Asura_Chunk_FMVSubtitles(const Asura_Chunk_FMVSubtitles &);
public:
    ~Asura_Chunk_FMVSubtitles();
    bool Process(int iFileHandle) const;
    bool Process(Asura_Chunk_Stream &xStream) const;
private:
    Asura_Chunk_FMVSubtitles &operator=(const Asura_Chunk_FMVSubtitles &);
};
