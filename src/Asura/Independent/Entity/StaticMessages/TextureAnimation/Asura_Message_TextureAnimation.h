#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F09, 12 bytes
class Asura_Message_TextureAnimation : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetChangeSequence(bool);
    bool GetChangeSequence() const;
    void SetChangeSpeed(bool);
    bool GetChangeSpeed() const;
    void SetSequence(unsigned int);
    unsigned int GetSequence() const;
    void SetSpeed(float);
    float GetSpeed() const;
private:
    union {
        /* 0x0000 */ unsigned int m_uFlags;
        struct {
            /* 0x0000:0 */ unsigned int m_bChangeSequence : 1;
            /* 0x0000:1 */ unsigned int m_bChangeSpeed : 1;
        };
    };
    /* 0x0004 */ unsigned int m_uSequence;
    /* 0x0008 */ float m_fSpeed;
    static Asura_Message_TextureAnimation *s_pxEditedMessage;
public:
};
