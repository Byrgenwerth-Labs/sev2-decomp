#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

class Asura_Chunk_Stream;
class Asura_Phonon;
class Asura_SaveBlock_Base;

class Asura_Chunk_SoundEvent_Sample : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_SoundEvent_Event : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_SoundEvent_Mapping : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_SoundEvent_Mixer : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_Sound_Mixer_InGame : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
    static void Create(Asura_Chunk_Stream &xStream);
    static void Create(Asura_SaveBlock_Base *pxSaveBlock);

private:
    static const int iCHUNK_VERSION;
};

class Asura_Chunk_SoundEvent_Phonon : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;

    enum ChunkFlags {
        ChunkFlag_HasToolsData = 1
    };

private:
    void ProcessSinglePhonon(Asura_Phonon *pxPhonon, Asura_Chunk_Stream &xStream) const;
};

class Asura_Chunk_SoundEvent_GlobalSettings : public Asura_Chunk_Header {
public:
    bool Process(Asura_Chunk_Stream &xStream) const;
};
