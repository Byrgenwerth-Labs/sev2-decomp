#include "ChunkSystem/Asura_Chunk_StartPosition.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Mesh/Asura_Env.h"
#include "Mesh/Asura_Env_System.h"























// match: 0x00C5C390
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (4/4 functions MATCH, target Asura_Chunk_StartPosition.obj has no .rtc contributions)
bool Asura_Chunk_StartPosition::Process(int fileHandle) const
{
    Asura_Environment *env = Asura_Environment_System::GetEnvironment();



















































    int index = 0;
    if (Version >= 2) {

        Asura_FileAccess::ReadData(fileHandle, &index, 4, false);
    }
    if (index >= env->NumberOfStartPositions) {








        ASURA_ASSERT(env->NumberOfStartPositions==0, "Not getting the start positions in the expected order");

        env->NumberOfStartPositions = index + 1;
        delete[] env->StartPositions;
        env->StartPositions = new Asura_Environment_StartPosition[env->NumberOfStartPositions];
        for (int i = 0; i < env->NumberOfStartPositions; i++) {
            env->StartPositions[i].Orientation.Identity();
            env->StartPositions[i].Position.Zero();
            env->StartPositions[i].Position.y -= 0.2f;
            env->StartPositions[i].TeamNumber = 0;
        }
    }
    env->StartPositions[index].Orientation = Orientation;
    env->StartPositions[index].Position = Position;
    if (Version >= 3) {
        int iTemp;
        Asura_FileAccess::ReadData(fileHandle, &iTemp, 4, false);
        env->StartPositions[index].TeamNumber = iTemp;
    }

    return true;
}
