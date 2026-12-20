#include "Core/Asura_HashedLocalisedText.h"

// data: 0x01A45430
Asura_HashedLocalisedText::PageContainer Asura_HashedLocalisedText::s_xPageContainer("Hashed-Localised Text");




















// match: 0x00CA2980
void Asura_HashedLocalisedText::Initialise()
{
}
// match: 0x00CA29B0
void Asura_HashedLocalisedText::Shutdown()
{
    s_xPageContainer.Reset();
}

// match: 0x00CA2A00
Asura_HashedLocalisedText_Page *Asura_HashedLocalisedText::AllocateStorage(unsigned int uPageID, int iNumEntries, unsigned int uNumBytes)
{
    if (iNumEntries == 0) return NULL;


    Asura_HashedLocalisedText_Page *pxPage = new Asura_HashedLocalisedText_Page(iNumEntries, uNumBytes);
    if (s_xPageContainer.AddResource(uPageID, *pxPage))
    {
        return pxPage;
    }
    else
    {
        ASURA_ASSERT(0, "Error adding page to hashed localised text tree");
        return NULL;
    }
}
// match: 0x00CA2B50
const wchar_t *Asura_HashedLocalisedText::GetString(unsigned int uPageID, unsigned int uStringID)
{
    if (uStringID != 0 && uPageID != 0)
    {
        const Asura_HashedLocalisedText_Page *pxPage = s_xPageContainer.GetResource(uPageID);
        if (pxPage != NULL)
        {
            return pxPage->GetString(uStringID);
        }

        ASURA_ASSERTF(0, "No hashed localised text with page ID 0x%08x has been loaded", uPageID);
    }
    return NULL;
}

// match: 0x00CA2C60
const wchar_t *Asura_HashedLocalisedText::GetStringByIndex(unsigned int uPageID, unsigned int uIndex)
{
    const Asura_HashedLocalisedText_Page *pxPage = s_xPageContainer.GetResource(uPageID);
    if (pxPage == NULL)
    {
        ASURA_ASSERT(0, "No hashed localised text with that page ID has been loaded");
        return NULL;
    }
    else
    {
        return pxPage->GetStringByIndex(uIndex);
    }
}
































































































// match: 0x00CA2D40
unsigned int Asura_HashedLocalisedText::GetNumberOfStrings(unsigned int uPageID)
{
    const Asura_HashedLocalisedText_Page *pxPage = s_xPageContainer.GetResource(uPageID);
    if (pxPage == NULL)
    {
        ASURA_ASSERTF(0, "No hashed localised text with page ID 0x%08X has been loaded", uPageID);
        return 0;
    }
    else
    {
        return pxPage->GetNumberOfStrings();
    }
}
// match: 0x00CA2E70
bool Asura_HashedLocalisedText::IsValidString(unsigned int uPageID, unsigned int uStringID)
{
    const Asura_HashedLocalisedText_Page *pxPage = s_xPageContainer.GetResource(uPageID);
    if (pxPage == NULL)
    {
        return false;
    }
    else
    {
        return pxPage->IsValidString(uStringID);
    }
}

// match: 0x00CA2EF0
const Asura_HashedLocalisedText_Page *Asura_HashedLocalisedText::GetPage(unsigned int uPageID)
{
    return s_xPageContainer.GetResource(uPageID);
}








// match: 0x00CA2F40
unsigned int Asura_HashedLocalisedText::GetNumberOfPages()
{
    return s_xPageContainer.GetNumResources();
}







// match: 0x00CA2F90
Asura_HashedLocalisedText_Page::Asura_HashedLocalisedText_Page(int iNumEntries, unsigned int uNumBytes)
{
    m_iArraySize = iNumEntries;
    m_iNumStrings = 0;


    m_pxNodes = new Asura_HashedLocalisedText_Node[m_iArraySize];
    Asura_Mem::Set(m_pxNodes, 0, m_iArraySize * sizeof(Asura_HashedLocalisedText_Node));
    m_uTableSize = 1;
    while (m_uTableSize < (unsigned int)iNumEntries)
    {
        m_uTableSize <<= 1;
    }
    m_uTableMask = m_uTableSize - 1;

    m_ppxHashTable = new Asura_HashedLocalisedText_Node *[m_uTableSize];
    Asura_Mem::Set(m_ppxHashTable, 0, m_uTableSize * sizeof(Asura_HashedLocalisedText_Node *));


    m_pcStringBuffer = new char[uNumBytes];

}




// match: 0x00CA3150
Asura_HashedLocalisedText_Page::~Asura_HashedLocalisedText_Page()
{
    delete[] m_pxNodes;
    delete[] m_ppxHashTable;
    delete[] m_pcStringBuffer;
}




// match: 0x00CA3200
void Asura_HashedLocalisedText_Page::AddString(unsigned int uHash, wchar_t *wszString)
{
    ASURA_ASSERT(wszString, "");
    if (m_pxNodes == NULL)
    {
        ASURA_ASSERT(0, "No storage space for strings");
        return;
    }
    if (m_iNumStrings >= m_iArraySize)
    {
        ASURA_ASSERT(0, "Not enough space was allocated for strings");
        return;
    }
    Asura_HashedLocalisedText_Node *pxNode = &m_pxNodes[m_iNumStrings++];
    pxNode->m_uHash = uHash;
    pxNode->m_wszString = wszString;
    unsigned int uTableIndex = GetTableIndex(uHash);
    pxNode->m_pxNext = m_ppxHashTable[uTableIndex];
    m_ppxHashTable[uTableIndex] = pxNode;
}




// match: 0x00CA3460
const Asura_HashedLocalisedText_Node *Asura_HashedLocalisedText_Page::GetNodeByHash(unsigned int uHash) const
{
    if (m_ppxHashTable == NULL)
    {
        ASURA_ASSERT(0, "Hash table for hashed localised text page not allocated");
        return NULL;
    }
    const Asura_HashedLocalisedText_Node *pxNode = m_ppxHashTable[GetTableIndex(uHash)];
    while (pxNode != NULL && pxNode->m_uHash != uHash)
    {
        pxNode = pxNode->m_pxNext;
    }
    return pxNode;
}




// match: 0x00CA3560
const wchar_t *Asura_HashedLocalisedText_Page::GetString(unsigned int uStringID) const
{
    if (uStringID == 0) { return NULL; }
    const Asura_HashedLocalisedText_Node *pxNode = GetNodeByHash(uStringID);
    if (pxNode != NULL)
    {
        return pxNode->m_wszString;
    }
    else
    {





        ASURA_ASSERTF(false, "Failed to find string for hash ID 0x%x", uStringID);
        return NULL;
    }
}
// match: 0x00CA3660
const wchar_t *Asura_HashedLocalisedText_Page::GetStringByIndex(unsigned int uIndex) const
{
    if (m_pxNodes == NULL)
    {
        ASURA_ASSERT(0, "No strings loaded");
        return NULL;
    }

    ASURA_ASSERT(uIndex < static_cast<u_int>(m_iNumStrings), "GetStringByIndex: out of range index");
    if (uIndex < static_cast<u_int>(m_iNumStrings))
    {
        return m_pxNodes[uIndex].m_wszString;
    }
    return NULL;
}
// match: 0x00CA37B0
bool Asura_HashedLocalisedText_Page::IsValidString(unsigned int uStringID) const
{
    return GetNodeByHash(uStringID) != NULL;
}
