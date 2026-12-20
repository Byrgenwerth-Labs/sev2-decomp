#include "Network/DLC/Asura_DLC_NamedObject.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedLocalisedText.h"















// match: 0x010CCB30
Asura_DLC_NamedObject::Asura_DLC_NamedObject()
    : m_uTextStringHash(0u), m_uTextPageHash(0u)
{
}

// match: 0x010CCB90
Asura_DLC_NamedObject::~Asura_DLC_NamedObject()
{
}

// match: 0x010CCBD0
const wchar_t *Asura_DLC_NamedObject::GetUserFriendlyName() const
{
    if (m_uTextPageHash != 0u)
    {
        return Asura_HashedLocalisedText::GetString(m_uTextPageHash, m_uTextStringHash);
    }
    else
    {
        Asura_HashedLocalisedText::PageConstIterator xIterator(Asura_HashedLocalisedText::GetPageContainer());
        for (; !xIterator.Done(); xIterator.Next())
        {
            const Asura_HashedLocalisedText_Page *pxPage = xIterator.GetCurrent();
            if (pxPage != NULL)
            {
                if (pxPage->IsValidString(m_uTextStringHash))
                {
                    const wchar_t *pxString = pxPage->GetString(m_uTextStringHash);
                    if (pxString != NULL)
                    {
                        return pxString;
                    }
                }
            }
        }




        ASURA_ASSERT(0, "DLC Named Object: Failed to find string in any page.");
        return NULL;
    }
}

// match: 0x010CCDC0
void Asura_DLC_NamedObject::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    xStream >> m_uTextStringHash;
    xStream >> m_uTextPageHash;
}
