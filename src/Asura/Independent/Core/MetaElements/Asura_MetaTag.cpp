#include "Core/MetaElements/Asura_MetaTag.h"

// data: 0x0193C5C8
const unsigned int Asura_MetaTag::s_uChunkVersion = 2;











































// match: 0x00D11620
bool Asura_MetaTag::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion)
    {
    case 2:
        {
            xStream >> m_xName;
            xStream >> m_uParentHash;
            xStream >> m_uOrderIndex;
            m_uHash = m_xName.GetHash();
            return true;
        }
    case 1:
        {
            xStream >> m_xName;
            xStream >> m_uParentHash;
            m_uOrderIndex = 0xFFFFFFFF;
            m_uHash = m_xName.GetHash();
            return true;
        }
    default:
        {








            ASURA_ASSERTF(false, "Unexpected chunk-version found in \"Asura_MetaTag::ReadFromChunkStream()\" (found %u expecting %u)", uVersion, s_uChunkVersion);
            return false;
        }
    }
}

// match: 0x00D117F0
bool Asura_MetaTag::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_xName;
    xStream << m_uParentHash;
    xStream << m_uOrderIndex;
    return true;
}
