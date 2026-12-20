#pragma once

#include "Core/Asura_String.h"

class Asura_Chunk_Stream;

class Asura_NameList {
public:
    Asura_NameList(const bool bFilenameList = false);
    ~Asura_NameList();

    void Clear();
    int AddName(const Asura_String &xName);
    void RemoveName(int iIndex);
    const Asura_String &GetName(int iIndex) const;
    Asura_String &GetName(int iIndex);
    int GetNumEntries() const;
    int GetNumUsedEntries() const;
    int GetIndexOfName(const Asura_String &xName);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void TidyFilenames();

private:
    Asura_String *m_pxList;
    int m_iNumEntries;
    int m_iNumEntriesAllocated;
    bool m_bFilenameList;
};
