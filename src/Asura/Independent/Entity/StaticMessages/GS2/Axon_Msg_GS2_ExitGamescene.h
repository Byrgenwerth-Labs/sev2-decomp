#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;

class Axon_Msg_GS2_ExitGamescene : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;

    // match: 0x01806450
    bool ShouldPreserveMomentum() const { return m_bPreserveMomentum; }
    // match: 0x01816AD0
    void SetShouldPreserveMomentum(const bool bPreserve) { m_bPreserveMomentum = bPreserve; }
    static unsigned int GetCurrentVersion() { return uCURRENT_CHUNK_VERSION; }

private:
    bool m_bPreserveMomentum;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1001;
};
