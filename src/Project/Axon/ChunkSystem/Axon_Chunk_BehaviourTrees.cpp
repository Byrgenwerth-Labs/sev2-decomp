#include "ChunkSystem/Axon_Chunk_BehaviourTrees.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "BehaviourTrees/Axon_BehaviourTree_System.h"
#include "Blackboard/Asura_Blackboard_System.h"



















#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_DynamicBVH.h"
#include "Core/Asura_FunctionSequencer.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Asura_Iterator_RandomAccessData.h"
#include "Collections/Asura_Iterator_ListData.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"

// match: 0x01875890
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
// Axon_Chunk_BehaviourTrees::Process
bool Axon_Chunk_BehaviourTrees::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);

    bool bOk = true;
    if (Version == iCURRENT_VERSION) {

        if (Flags & uEXPORTED_CHUNK_FLAG) {

            bOk &= Axon_BehaviourTree_System::GetInstance()->ImportFromChunkStream(xStream);

        } else {

            int iNumBTs;
            xStream >> iNumBTs;

            for (int i = 0; i < iNumBTs; i++) {

                Axon_BehaviourTree *pxBT = new Axon_BehaviourTree;
                if (pxBT == NULL)

                    return false;
                else {
                    if (!(pxBT->ReadFromChunkStream(xStream) && Axon_BehaviourTree_System::AddBT(pxBT))) {

                        delete pxBT;
                        return false;
                    }
                }
            }
        }
    } else {

        ASURA_ASSERTF(false, "Axon_Chunk_BehaviourTrees::Process - unhandled chunk version (%d)", Version);
        bOk = false;
    }

    return bOk;
}








































// match: 0x01875C10
// Axon_Chunk_Blackboards::Process
bool Axon_Chunk_Blackboards::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);

    bool bOk = true;
    if (Version == iCURRENT_VERSION) {

        if (Flags & uEXPORTED_CHUNK_FLAG) {

            bOk &= Asura_Blackboard_System::GetInstance()->ImportFromChunkStream(xStream);

        } else {

            int iNumBlackboards;
            xStream >> iNumBlackboards;
            for (int i = 0; i < iNumBlackboards; i++) {

                if (!Asura_Blackboard_System::AddBBTemplateFromStream(xStream)) {

                    return false;
                }
            }

        }
    } else {

        ASURA_ASSERTF(false, "Process - unhandled chunk version (%d)", Version);
        bOk = false;
    }

    return bOk;
}
