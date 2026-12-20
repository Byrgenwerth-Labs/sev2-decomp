#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23E81, 8 bytes
class Asura_Message_SoundMixerPreset : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetHashID(unsigned int);
    unsigned int GetHashID() const;
    void SetFadeTime(float);
    float GetFadeTime() const;
private:
    /* 0x0000 */ unsigned int m_uHashID;
    /* 0x0004 */ float m_fFadeTime;
public:
};
