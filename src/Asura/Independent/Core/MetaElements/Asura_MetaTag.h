#pragma once

#include "Core/Asura_String.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

class Asura_MetaTag {
public:
    Asura_MetaTag();
    Asura_MetaTag(const char *szName, const unsigned int uParentHash);
    Asura_MetaTag(const Asura_String &xName, const unsigned int uParentHash);
    Asura_MetaTag(const Asura_MetaTag &xOther);
    Asura_MetaTag &operator=(const Asura_MetaTag &xOther);
    bool operator==(const Asura_MetaTag &xOther) const;

    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void RegisterAnimation();
    void UnregisterAnimation();

    // match: 0x00D16400
    // Asura_MetaTag::GetName
    const Asura_String &GetName() const { return m_xName; }

    // match: 0x00D11B00
    // Asura_MetaTag::GetHash
    unsigned int GetHash() const { return m_uHash; }

    // match: 0x00D11B40
    // Asura_MetaTag::GetParentHash
    unsigned int GetParentHash() const { return m_uParentHash; }

    bool HasParent() const;

    // match: 0x00D127E0
    // Asura_MetaTag::GetOrderIndex
    unsigned int GetOrderIndex() const { return m_uOrderIndex; }

private:
    Asura_String m_xName;
    unsigned int m_uHash;
    unsigned int m_uParentHash;
    unsigned int m_uOrderIndex;
    static const unsigned int s_uChunkVersion;
};

// match: 0x00D139B0
inline Asura_MetaTag::Asura_MetaTag()
    : m_xName()
    , m_uHash(0)
    , m_uParentHash(0)
    , m_uOrderIndex(0xFFFFFFFF)
{
}

// match: 0x00D156F0
inline Asura_MetaTag::Asura_MetaTag(const Asura_MetaTag &xOther)
    : m_xName(xOther.m_xName)
    , m_uHash(xOther.m_uHash)
    , m_uParentHash(xOther.m_uParentHash)
    , m_uOrderIndex(xOther.m_uOrderIndex)
{
}

// match: 0x00D14750
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_MetaTag &xMetaTag)
{
    xMetaTag.ReadFromChunkStream(xStream);
    return xStream;
}
