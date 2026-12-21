#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;
struct Asura_StaticMessage;

// pdbx: 0x23F4D, 4 bytes
class Asura_Message_ActivateCutsceneWithTime : public Asura_StaticMessage_Base {
public:
    enum {
        CURRENT_VERSION = 0,
    };
    typedef Asura_StaticMessage_Base PARENT;
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void SetStartTime(float);
    float GetStartTime() const;
private:
    /* 0x0000 */ float m_fStartTime;
public:
};







































// match: 0x00DAEDB0
// Asura_Message_ActivateCutsceneWithTime::GetStartTime
inline float Asura_Message_ActivateCutsceneWithTime::GetStartTime() const { return m_fStartTime; }
