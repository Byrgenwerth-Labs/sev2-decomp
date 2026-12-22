#pragma once

#include "Core/Asura_String.h"

#include "ChunkSystem/Asura_Chunk_Stream.h"

































class Asura_NameList {
public:


    // match: 0x00D27B50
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











    // match: 0x00C1E410
    int AddName(const Asura_String &xName)
    {
        if (xName.IsNull()) return -1;

        if (m_iNumEntries < m_iNumEntriesAllocated)
        {

            for (int i = 0; i < m_iNumEntriesAllocated; i++)
            {
                if (m_pxList[i].IsNull())
                {
                    m_iNumEntries++;
                    m_pxList[i] = xName;
                    return i;
                }
            }
            ASURA_ASSERT(0, "Failed to find free slot in name list");
            return -1;

        } else {


            m_iNumEntriesAllocated <<= 1;
            Asura_String *NewList = new Asura_String[m_iNumEntriesAllocated];
            for (int i = 0; i < m_iNumEntries; i++)
            {
                NewList[i] = m_pxList[i];
            }
            NewList[m_iNumEntries++] = xName;
            delete[] m_pxList;
            m_pxList = NewList;
            return m_iNumEntries - 1;
        }
    }

    // match: 0x00D2E8E0
    void RemoveName(int index) {
        ASURA_ASSERT(0 <= index && index < m_iNumEntriesAllocated, "invalid index");
        if (index >= 0 && index < m_iNumEntriesAllocated)
        {
            ASURA_ASSERT(!m_pxList[index].IsNull(), "");
            if (!m_pxList[index].IsNull())
            {
                m_pxList[index].MakeNull();
                --m_iNumEntries;
            }
        }
    }

    // match: 0x00D2EDB0
    Asura_String &GetName(int index) {
        ASURA_ASSERT(0 <= index && index < m_iNumEntriesAllocated, "invalid index, using first name found");
        if (index >= 0 && index < m_iNumEntriesAllocated)
        {
            return m_pxList[index];
        }
        else
        {
            return m_pxList[0];
        }
    }
    const Asura_String &GetName(int iIndex) const;











    // match: 0x00C1B420
    int GetNumEntries() const
    {


        return m_iNumEntriesAllocated;
    }
    int GetNumUsedEntries() const;
    int GetIndexOfName(const Asura_String &xName);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;





























































    // match: 0x00C1AFF0
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream)
    {
        int maxEntry;
        int index;
        xStream >> m_iNumEntries;
        xStream >> maxEntry;
        if (maxEntry >= m_iNumEntriesAllocated)
        {
            m_iNumEntriesAllocated = maxEntry + 1;
            delete[] m_pxList;
            m_pxList = new Asura_String[m_iNumEntriesAllocated];
        }

        for (int i = 0; i < m_iNumEntries; i++)
        {
            xStream >> index;
            ASURA_ASSERT(index>=0 && index<m_iNumEntriesAllocated, "");
            xStream >> m_pxList[index];
        }
    }
    // match: 0x00C1B2A0
    void TidyFilenames()
    {

        for (int i = 0; i < GetNumEntries(); i++)
        {
            if (m_pxList[i].IsNull() == true)
            {
                continue;
            }

            Asura_String xName(m_pxList[i]);
            xName.TidyFilename();

            if (xName.StartsWith("./", true))
            {
                m_pxList[i] = xName.GetString() + 2;
            }
            if (xName.StartsWith(".\\", true))
            {
                m_pxList[i] = xName.GetString() + 2;
            }
        }
    }

private:
    Asura_String *m_pxList;
    int m_iNumEntries;
    int m_iNumEntriesAllocated;
    bool m_bFilenameList;
};
