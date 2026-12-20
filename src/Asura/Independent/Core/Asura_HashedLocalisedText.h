#pragma once

#include "Core/Resources/Asura_ResourceSet.h"

typedef wchar_t Asura_UnicodeChar;

struct Asura_HashedLocalisedText_Node;
class Asura_HashedLocalisedText_Page;
template <typename T1, typename T2, int N1> class Asura_ResourceSet;
template <typename T1, typename T2, int N1> class Asura_ResourceSet_ConstIterator;
template <typename T1, typename T2, int N1> class Asura_ResourceSet_Iterator;

// pdbx: 0xEBB1, 1 bytes
class Asura_HashedLocalisedText {
public:
    typedef Asura_ResourceSet<Asura_HashedLocalisedText_Page,unsigned int,4> PageContainer;
    typedef Asura_ResourceSet_Iterator<Asura_HashedLocalisedText_Page,unsigned int,4> PageIterator;
    typedef Asura_ResourceSet_ConstIterator<Asura_HashedLocalisedText_Page,unsigned int,4> PageConstIterator;
    static void Initialise();
    static void Shutdown();
    static const wchar_t *GetString(unsigned int uPageID, unsigned int uStringID);
    static const wchar_t *GetStringByIndex(unsigned int uPageID, unsigned int uIndex);
    static bool IsValidString(unsigned int uPageID, unsigned int uStringID);
    static const Asura_HashedLocalisedText_Page *GetPage(unsigned int uPageID);
    static unsigned int GetNumberOfStrings(unsigned int uPageID);
    static unsigned int GetNumberOfPages();
    // match: 0x010CCD80
    static const Asura_ResourceSet<Asura_HashedLocalisedText_Page,unsigned int,4> &GetPageContainer() { return s_xPageContainer; }
private:
    friend class Asura_Chunk_HashedLocalisedText;
    static Asura_HashedLocalisedText_Page *AllocateStorage(unsigned int uPageID, int iNumEntries, unsigned int uNumBytes);
    static Asura_ResourceSet<Asura_HashedLocalisedText_Page,unsigned int,4> s_xPageContainer;
};

// pdbx: 0xEBE5, 28 bytes
class Asura_HashedLocalisedText_Page {
public:
    Asura_HashedLocalisedText_Page(int iNumEntries, unsigned int uNumBytes);
    ~Asura_HashedLocalisedText_Page();
    const wchar_t *GetString(unsigned int uStringID) const;
    const wchar_t *GetStringByIndex(unsigned int uIndex) const;
    bool IsValidString(unsigned int uStringID) const;
    // match: 0x00CA2E30
    int GetNumberOfStrings() const { return m_iNumStrings; }
private:
    friend class Asura_Chunk_HashedLocalisedText;
    void AddString(unsigned int uHash, wchar_t *wszString);
    // match: 0x00CA3410
    unsigned int GetTableIndex(unsigned int uHash) const { return uHash & m_uTableMask; }
    const Asura_HashedLocalisedText_Node *GetNodeByHash(unsigned int uHash) const;
    /* 0x0000 */ int m_iArraySize;
    /* 0x0004 */ int m_iNumStrings;
    /* 0x0008 */ char *m_pcStringBuffer;
    /* 0x000C */ Asura_HashedLocalisedText_Node *m_pxNodes;
    /* 0x0010 */ unsigned int m_uTableSize;
    /* 0x0014 */ unsigned int m_uTableMask;
    /* 0x0018 */ Asura_HashedLocalisedText_Node **m_ppxHashTable;
};

// guess: Asura_HashedLocalisedText_Node: read by 1 modules; narrowest common header (50 readers)
// pdbx: 0xEBF0, 12 bytes
struct Asura_HashedLocalisedText_Node {
    /* 0x0000 */ unsigned int m_uHash;
    /* 0x0004 */ const wchar_t *m_wszString;
    /* 0x0008 */ Asura_HashedLocalisedText_Node *m_pxNext;
};
