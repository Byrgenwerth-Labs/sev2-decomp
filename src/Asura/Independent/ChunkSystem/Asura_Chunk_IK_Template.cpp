#include "ChunkSystem/Asura_Chunk_IK_Template.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/IK/Asura_Animation_IK_Template.h"
#include "Animation/IK/Asura_Animation_IK_Template_System.h"

















// match: 0x00C37510
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Chunk_IK_Template::Process(Asura_Chunk_Stream &xStream) const
{


    if (Version > 0)
    {
        ASURA_ASSERTF(false, "Unknown chunk version %d for IK Template", Version);
        return false;
    }

    char acName[128];
    xStream.ReadString(acName, 128);


    if (Asura_Animation_IK_Template_System::FindTemplate(Asura_GetHashID(acName)))
    {



        return false;
    }


    Asura_Animation_IK_Template *pxTemplate = new Asura_Animation_IK_Template(acName);
    bool bReadOkay = pxTemplate->ReadFromChunkStream(xStream);

    if (!bReadOkay)
    {
        delete pxTemplate;
    }
    return bReadOkay;
}
