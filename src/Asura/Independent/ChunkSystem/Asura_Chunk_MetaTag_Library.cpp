#include "ChunkSystem/Asura_Chunk_MetaTag_Library.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Core/MetaElements/Asura_MetaTag_Library.h"







// match: 0x00C41350
// Asura_Chunk_MetaTag_Library_Animation::Process
bool Asura_Chunk_MetaTag_Library_Animation::Process(Asura_Chunk_Stream &xStream) const
{
    const int iVersion = Version & 0xFFFF;


    switch (iVersion)
    {
    case 1:
        {
            Asura_Animation_System::GetMetaTagLibrary().Clear();
            return Asura_Animation_System::GetMetaTagLibrary().ReadFromChunkStream(xStream);
        }

    default:
        {
            ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Container", iVersion);
            return false;
        }
    }
}
