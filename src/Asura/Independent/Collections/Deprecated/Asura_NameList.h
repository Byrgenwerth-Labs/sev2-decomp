#pragma once

#include "Core/Asura_String.h"

class Asura_Chunk_Stream;

































class Asura_NameList {
public:
    // match: 0x00D27B50
    // Asura_NameList::Asura_NameList
    Asura_NameList(const bool bFilenameList = false)
    {

        m_iNumEntries = 0;
        m_iNumEntriesAllocated = 8;
        m_bFilenameList = bFilenameList;
        m_pxList = new Asura_String[8];
    }
    // match: 0x00D281B0
    ~Asura_NameList()
    {
        delete[] m_pxList;
    }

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
