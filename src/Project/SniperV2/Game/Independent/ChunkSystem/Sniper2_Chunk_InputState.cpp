#include "ChunkSystem/Sniper2_Chunk_InputState.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Sniper2_Game_Core.h"
#include "Network/Sniper2_Player.h"
#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Camera/Asura_Camera.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"




















// match: 0x014E49A0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Sniper2_Chunk_InputState::WriteToChunkStream
void Sniper2_Chunk_InputState::WriteToChunkStream(Asura_Chunk_Stream &xChunkStream)
{
    if (Sniper2_Game_Core::GetPlayer()) {
        if (Sniper2_Game_Core::GetPlayer()->GetInputHandler()) {
            xChunkStream.WriteChunk_Start(0x74706E69, 0, 0);
            Sniper2_Game_Core::GetPlayer()->GetInputHandler()->WriteToChunkStream(xChunkStream);
            xChunkStream.WriteChunk_End();
        }
    }
}
// match: 0x014E4AC0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
// Sniper2_Chunk_InputState::ReadFromChunkStream
bool Sniper2_Chunk_InputState::ReadFromChunkStream(Asura_Chunk_Stream &xChunkStream)
{
    if (Version == 0)
    {
        if (Sniper2_Game_Core::GetPlayer())
        {
            if (Sniper2_Game_Core::GetPlayer()->GetInputHandler())
            {
                Sniper2_Game_Core::GetPlayer()->GetInputHandler()->ReadFromChunkStream(xChunkStream);
            }
        }

        return true;
    }
    ASURA_ASSERT(0, "Old version of Sniper2_Chunk_InputState, ignoring");
    return false;
}
