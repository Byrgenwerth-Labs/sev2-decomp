#include "ChunkSystem/Asura_Chunk_HashedLocalisedText.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "FileAccess/Asura_FileAccess.h"






















// match: 0x00C2E770
bool Asura_Chunk_HashedLocalisedText::Process(int iFileHandle) const
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_HASHEDLOCALISEDTEXT_VERSION, "");

    if (m_iNumberOfStrings == 0) return false;

    unsigned int uPageID = 0x25C2AF8A;
    unsigned int uSizeForStrings;
    if (Version >= 1)
    {
        Asura_FileAccess::ReadData(iFileHandle, &uPageID, sizeof(uPageID), false);
        Asura_FileAccess::ReadData(iFileHandle, &uSizeForStrings, sizeof(uSizeForStrings), false);
    }
    else
    {



        uSizeForStrings = Size - sizeof(Asura_Chunk_HashedLocalisedText);
        uSizeForStrings -= m_iNumberOfStrings * (sizeof(unsigned int) + sizeof(int));
    }


    Asura_HashedLocalisedText_Page *pxPage = Asura_HashedLocalisedText::AllocateStorage(uPageID, m_iNumberOfStrings, uSizeForStrings);
    if (pxPage == NULL) return false;

    // RULE-EXCEPTION: R4, m_pcStringBuffer is char* in PDB while strings are Asura_UnicodeChar*
    Asura_UnicodeChar *wszString = reinterpret_cast<Asura_UnicodeChar*>(pxPage->m_pcStringBuffer);

    for (int i = 0; i < m_iNumberOfStrings; i++)
    {
        unsigned int uHash;
        Asura_FileAccess::ReadData(iFileHandle, &uHash, sizeof(uHash), false);
        int iLength;
        Asura_FileAccess::ReadData(iFileHandle, &iLength, sizeof(iLength), false);
        Asura_FileAccess::ReadData(iFileHandle, wszString, iLength * sizeof(Asura_UnicodeChar), false);

        pxPage->AddString(uHash, wszString);

        wszString += iLength;
    }
    // RULE-EXCEPTION: R4, original assert expression uses reinterpret_cast<Asura_UnicodeChar*>
    ASURA_ASSERT(wszString == reinterpret_cast<Asura_UnicodeChar*>(pxPage->m_pcStringBuffer + uSizeForStrings), "alloc error in hashed strings");

    if (Version >= 2)
    {
        Asura_String xPageName(Asura_FileAccess::ReadString(iFileHandle, NULL, NULL));




    }

    if (Version >= 1)
    {
        unsigned int uSizeForIDs;
        Asura_FileAccess::ReadData(iFileHandle, &uSizeForIDs, sizeof(uSizeForIDs), false);
















        Asura_FileAccess::SkipData(iFileHandle, uSizeForIDs, false);
    }


    return true;
}
