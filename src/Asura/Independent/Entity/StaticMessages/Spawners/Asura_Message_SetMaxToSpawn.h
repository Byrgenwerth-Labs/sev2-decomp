#pragma once

#include "Entity/StaticMessages/Asura_StaticMessage_ClassesBase.h"

class Asura_Chunk_Stream;

class Asura_Message_SetMaxToSpawn : public Asura_StaticMessage_Base {
    typedef Asura_StaticMessage_Base PARENT;

public:
    enum Mode {
        SET_VALUE = 0,
        INCREMENT_VALUE = 1,
        NUM_MODES = 2
    };

    void Initialise(Asura_StaticMessage *pxMessage);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const;





























    // match: 0x00DEC450
    int GetMode() const { return m_iMode; }
    void SetMode(const int iMode) { m_iMode = iMode; }
    // match: 0x00DEC490
    int GetMaxSpawnCount() const { return m_iMaxSpawnCount; }
    void SetMaxSpawnCount(const int iCount) { m_iMaxSpawnCount = iCount; }

    static const int iMAX_TO_SPAWN_MIN;
    static const int iMAX_TO_SPAWN_MAX;

private:
    int m_iMode;
    int m_iMaxSpawnCount;

    enum {
        CURRENT_VERSION = 1
    };
};
