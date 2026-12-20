#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F37, 4 bytes
class Asura_Message_Lift_SetFlags : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    // match: 0x00F54990
    void Reset() { m_uFlags = 0u; }
    void SetAutoReverseOn(bool);
    bool GetAutoReverseOn() const;
    void SetPauseOnCollideOn(bool);
    bool GetPauseOnCollideOn() const;
    void SetCollideEnvOn(bool);
    bool GetCollideEnvOn() const;
    void SetCollideStaticOn(bool);
    bool GetCollideStaticOn() const;
    void SetCollideDynamicOn(bool);
    bool GetCollideDynamicOn() const;
    void SetAutoReverseOff(bool);
    bool GetAutoReverseOff() const;
    void SetPauseOnCollideOff(bool);
    bool GetPauseOnCollideOff() const;
    void SetCollideEnvOff(bool);
    bool GetCollideEnvOff() const;
    void SetCollideStaticOff(bool);
    bool GetCollideStaticOff() const;
    void SetCollideDynamicOff(bool);
    bool GetCollideDynamicOff() const;
private:
    union {
        /* 0x0000 */ unsigned int m_uFlags;
        struct {
            /* 0x0000:0 */ unsigned int m_bAutoReverseOn : 1;
            /* 0x0000:1 */ unsigned int m_bAutoReverseOff : 1;
            /* 0x0000:2 */ unsigned int m_bPauseOnCollideOn : 1;
            /* 0x0000:3 */ unsigned int m_bPauseOnCollideOff : 1;
            /* 0x0000:4 */ unsigned int m_bCollideEnvOn : 1;
            /* 0x0000:5 */ unsigned int m_bCollideEnvOff : 1;
            /* 0x0000:6 */ unsigned int m_bCollideStaticOn : 1;
            /* 0x0000:7 */ unsigned int m_bCollideStaticOff : 1;
            /* 0x0000:8 */ unsigned int m_bCollideDynamicOn : 1;
            /* 0x0000:9 */ unsigned int m_bCollideDynamicOff : 1;
            /* 0x0000:10 */ unsigned int m_uSpareFlags : 22;
        };
    };
public:
};
