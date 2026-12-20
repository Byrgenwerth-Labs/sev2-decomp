#include "Core/MetaElements/Asura_MetaTag_Query.h"
#include "Core/MetaElements/Asura_MetaTag_Library.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"








// match: 0x00D15DD0
bool Asura_MetaTag_Query::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);

    if (xReadHelper.ReadAndCheckVersion(s_uChunkVersion))
    {
        unsigned int uNumElements;
        if (xReadHelper.Read(1, uNumElements))
        {
            for (unsigned int u = 0; u < uNumElements; ++u)
            {



                unsigned int uTagHash;
                unsigned int uFallbackMode;
                xReadHelper.Read(1, uTagHash);
                xReadHelper.Read(1, uFallbackMode);
                ASURA_ASSERT(u < ASURA_METATAG_QUERY_MAX_SIZE, "Too many elements in query chunk");
                if (u < ASURA_METATAG_QUERY_MAX_SIZE)
                {
                    m_axElements[u] = Asura_Metatag_Query_Element(uTagHash, static_cast<Asura_Metatag_Query_Element::FallBackMode>(uFallbackMode));
                }
            }
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

// match: 0x00D16050
bool Asura_MetaTag_Query::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uNumElements = GetSize();
    xStream << s_uChunkVersion;
    xStream << uNumElements;
    for (ConstIterator xIterator = GetBegin(); xIterator.IsIterating(); xIterator.Next())
    {
        const Asura_Metatag_Query_Element &xElement = xIterator.GetData();
        const unsigned int uTagHash = xElement.GetTagHash();
        const unsigned int uFallbackMode = xElement.GetFallBackMode();

        xStream << uTagHash;
        xStream << uFallbackMode;
    }
    return true;
}

// data: 0x01A2D02C
static const char *s_aszFallBackAssertNames[Asura_Metatag_Query_Element::NUM_FALL_BACK_MODES] = {
    "Required",
    "FallBack",
    "FallBackToRoot",
    "FallBackToNoTag"
};

// match: 0x00D16200
void Asura_MetaTag_Query::WriteTagsToString(Asura_StringBuffer<256> &xStringBuffer, const Asura_MetaTag_Library *pxLib) const
{
    ConstIterator xItr = GetBegin();
    while (xItr != GetEnd())
    {
        xStringBuffer += "<";
        const char *szTagName = NULL;
        if (pxLib)
        {
            const Asura_MetaTag *pxTag = pxLib->FindMetaTag(xItr.GetData().GetTagHash());
            if (pxTag)
            {
                szTagName = pxTag->GetName().GetString();
            }
        }
        if (szTagName)
        {
            xStringBuffer.CatPrint("%s: %s", szTagName, s_aszFallBackAssertNames[xItr.GetData().GetFallBackMode()]);
        }
        else
        {
            xStringBuffer.CatPrint("0x%08X: %s", xItr.GetData().GetTagHash(), s_aszFallBackAssertNames[xItr.GetData().GetFallBackMode()]);
        }
        xStringBuffer += ">";
        xItr.Next();
        if (xItr != GetEnd())
        {
            xStringBuffer += " / ";
        }
    }
}
