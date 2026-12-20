#include "ChunkSystem/Asura_Chunk_RagdollDescription.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Physics/Asura_Physics_Ragdoll_Description.h"

























// match: 0x00C554F0
// Asura_Chunk_RagdollDescription::Process
bool Asura_Chunk_RagdollDescription::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 19)
    {
        ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Chunk_RagdollDescription", Version);
        return false;
    }

    Asura_String xName;
    xStream >> xName;
    Asura_Physics_Ragdoll_Description *const pxRagdollDescription = Asura_Physics_Ragdoll_System::CreateNewRagdollDescription(xName);
    if (pxRagdollDescription != NULL)
    {
        pxRagdollDescription->ReadFromChunkStream(xStream, Version);
        return true;
    }
    else
    {

        ASURA_ASSERTF(false, "Failed to create new ragdoll description. Name '%s' already in use?", xName.GetString());
        return false;
    }
}
