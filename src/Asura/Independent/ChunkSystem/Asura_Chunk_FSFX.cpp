#include "ChunkSystem/Asura_Chunk_FSFX.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "FSFX/Asura_FSFX_System.h"
#include "FSFX/Asura_FSFX_Template.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"






















// match: 0x00C2AE00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Asura_Chunk_FSFX::Process
bool Asura_Chunk_FSFX::Process(int iFileHandle) const
{
    ASURA_ASSERT(( Version > 0 ) && ( Version <= CHUNK_VERSION ), "Wrong version number");
    Asura_Chunk_File_Stream xStream(iFileHandle);


    Asura_FSFX_Template *const pxTemplate = new Asura_FSFX_Template;
    pxTemplate->ReadFromChunkStream(xStream, Version);
















    Asura_FSFX_System::AddTemplate(pxTemplate);


    xStream.Skip4BytePadding();

    return true;
}
