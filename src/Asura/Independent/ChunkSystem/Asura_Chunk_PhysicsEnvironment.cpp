#include "ChunkSystem/Asura_Chunk_PhysicsEnvironment.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Logfile.h"
#include "Physics/Asura_Physics_Environment.h"



















// match: 0x00C55300
// Asura_Chunk_PhysicsEnvironment::Process
bool Asura_Chunk_PhysicsEnvironment::Process(int hFile) const
{







    if (Version > CHUNK_VERSION) {

        ASURA_ASSERT(false, "Chunk version is too new. You need a new executable.");
        return false;
    }


    if (Version < CHUNK_VERSION) {

        ASURA_ASSERT(false, "Physics environment chunk version is too old. You need to re-export.");
        return false;
    }
    if (Version < CHUNK_VERSION) {

        ASURA_OUTPUT_TO_DEBUGGER("INFO: Loading chunk v%i (current version is v%i.)\n", Version, CHUNK_VERSION);
    }



    Asura_Chunk_File_Stream xStream(hFile);

    return Asura_Physics_Environment::ReadFromChunkStream(xStream, Version);

}
