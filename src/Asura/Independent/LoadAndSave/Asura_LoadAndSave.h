#pragma once

class Asura_SaveBlock_Base;
class Asura_CompressedSaveBlock;
class Asura_Chunk_Stream;
class Asura_Chunk_Header;

class Asura_LoadAndSave {
public:
    static bool SaveToBuffer(Asura_SaveBlock_Base &);
    static bool LoadFromBuffer(const Asura_SaveBlock_Base &, bool);
    // match: 0x00D72670
    static bool IsLoadingFromBuffer() { return s_bLoadingFromBuffer; }
    static bool LoadFromDisk(const char *);
    static void RunCompressedSaveBlockTests(Asura_CompressedSaveBlock &);
    static bool ProcessAsuraFileHeader(Asura_Chunk_Stream &);
    static bool ProcessChunk(Asura_Chunk_Stream &);
    static void ResetBeforeLoad();

private:
    static bool Project_AddHeader(Asura_SaveBlock_Base &);
    static bool Project_SaveToBuffer(Asura_SaveBlock_Base &);
    static bool Project_LoadFromBuffer(Asura_Chunk_Header *, Asura_Chunk_Stream &);
    static void Project_ResetBeforeLoad();
    static bool s_bLoadingFromBuffer;
};
