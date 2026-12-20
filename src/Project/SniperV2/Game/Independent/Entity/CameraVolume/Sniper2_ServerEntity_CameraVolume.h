#pragma once

#include "Entity/Triggers/Asura_ServerEntity_CameraVolume.h"

class Asura_Chunk_Stream;
class Asura_Entity;

// vtable: 0x019EB8E8
// guess: Sniper2_ServerEntity_CameraVolume: out-of-line functions in Sniper2_ServerEntity_CameraVolume.cpp (6)
// pdbx: 0x15C4C, 40 bytes, vtable 0x019EB8E8
class Sniper2_ServerEntity_CameraVolume : public Asura_ServerEntity_CameraVolume {
public:
    typedef Asura_ServerEntity_CameraVolume PARENT;
    Sniper2_ServerEntity_CameraVolume(unsigned short usClassification, bool bActive);
    Sniper2_ServerEntity_CameraVolume(unsigned short usClassification, unsigned int uGuid);
    virtual ~Sniper2_ServerEntity_CameraVolume();
    static Asura_Entity *Create(unsigned int uGUID);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
private:
    static const unsigned int uCHUNK_VERSION = 1000;
};
