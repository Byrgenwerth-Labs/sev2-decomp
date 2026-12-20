#include "ChunkSystem/Asura_Chunk_Env.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Mesh/Asura_CollisionMesh.h"
#include "Mesh/Asura_Env.h"
#include "Mesh/Asura_Env_System.h"
#include "Rendering/Asura_Module.h"






















































// match: 0x00C27380
// stop: relocation CRC 0x0A0C6A86 vs 0x1304F79E (data CRC 0xBD72D05E and all 1485/1485 bytes/referents match; ucIgnore scope / $LN numbering)
bool Asura_Chunk_Environment_ModuleList::Process(int fileHandle)
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_ENVIRONMENT_MODULELIST_VERSION, "Unknown chunk version");



    ASURA_ASSERT(Version >= 6, "");





    const char *envname = Asura_FileAccess::ReadString(fileHandle, NULL, NULL);










    Asura_Environment *pxEnvironment = NULL;
    Asura_Module_Handler &xModuleHandler = Asura_Module_System::GetCurrentHandler();




    if (Asura_Environment_System::GetNumEnvironments()) {





        ASURA_ASSERTF(false, "Attempting to load an environment chunk when an envioronment already exists.\nOnly one environment is expected in non-streaming builds.\nThis may happen if a skin file has been exported as an environment by mistake.\nFile being loaded : %s", Asura_FileAccess::GetFilename(fileHandle));

        return false;
    }















    pxEnvironment = Asura_Environment_System::CreateEnvironment(envname);

    if (pxEnvironment == NULL) {

        ASURA_ASSERTF(false, "Failed to get environment \"%s\" when loading file \"%s\".", envname, Asura_FileAccess::GetFilename(fileHandle));

        return false;
    }



    Asura_Environment_System::SetCurrentEnvironment(pxEnvironment);

    pxEnvironment->CreateModules(m_iNumberOfModules);
    xModuleHandler.AllocateModuleStorage(*pxEnvironment);





    Asura_Environment_Module *pxDestEnvModule = NULL;




    pxDestEnvModule = pxEnvironment->Modules;


    for (int iModule = 0; iModule < m_iNumberOfModules; iModule++) {




        Asura_FileAccess::ReadString(fileHandle, NULL, NULL);

        Asura_Module *pxDestModule = NULL;











        pxDestModule = &xModuleHandler.m_pxModuleStorage[iModule];







        Asura_FileAccess::ReadData(fileHandle, &pxDestModule->Position, sizeof(Asura_Vector_3), false);






































        Asura_FileAccess::ReadData(fileHandle, &pxDestEnvModule->m_uRegion, sizeof(unsigned int), false);









        Asura_FileAccess::ReadData(fileHandle, &pxDestEnvModule->m_uReqdRegions, sizeof(unsigned int), false);
        ASURA_ASSERT(pxDestEnvModule->m_uReqdRegions & (1u << pxDestEnvModule->m_uRegion), "");






        Asura_FileAccess::ReadData(fileHandle, &pxDestEnvModule->m_uModuleFlags, sizeof(unsigned int), false);


        if (Version >= 7) {




            Asura_FileAccess::SkipData(fileHandle, sizeof(unsigned int), false);
        }







        {
            int iChunkSize = 0;
            Asura_FileAccess::ReadData(fileHandle, &iChunkSize, sizeof(int), false);
            if (iChunkSize > 0) {


                ASURA_ASSERTF(!pxDestModule->m_pxCollisionMesh, "Duplicate collision mesh for module %i.", iModule);


                char *acChunkBuffer = iChunkSize > 0 ? new char[iChunkSize] : NULL;
                Asura_FileAccess::ReadData(fileHandle, acChunkBuffer, iChunkSize, false);

                const char *pcChunkBuffer = acChunkBuffer;
                pxDestModule->m_pxCollisionMesh = new Asura_CollisionMesh(pcChunkBuffer);
                ASURA_ASSERT(int(pcChunkBuffer - acChunkBuffer) == iChunkSize, "Incorrect chunk size");

                delete[] acChunkBuffer;
                acChunkBuffer = NULL;
            }
        }






























        ASURA_ASSERT(pxDestModule->m_pxCollisionMesh, "No collision mesh for module. Re-export the level.");






        pxDestEnvModule++;


        Asura_ChunkLoading_System::YieldBackgroundProcessing();
    }











    return true;
}
