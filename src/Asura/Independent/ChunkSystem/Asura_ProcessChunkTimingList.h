#pragma once

#include "ChunkSystem/Asura_Chunk_Loaders.h"

template <typename T> class Asura_TemplateHashTree;

// guess: Asura_ProcessChunkTimingList: named after this header
// pdbx: 0x2451B, 1 bytes
class Asura_ProcessChunkTimingList {
public:
    static void Reset();
    static void BeginTiming();
    static void EndTiming(const ASURA_CHUNKID);
    static void OutputToDebugger(const char *);
private:
    static __int64 s_xStartTickCount;
    static Asura_TemplateHashTree<float> s_xDurationTree;
    Asura_ProcessChunkTimingList();
    Asura_ProcessChunkTimingList(const Asura_ProcessChunkTimingList &);
    ~Asura_ProcessChunkTimingList();
    Asura_ProcessChunkTimingList &operator=(const Asura_ProcessChunkTimingList &);
};
