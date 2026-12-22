#include "ChunkSystem/Asura_Chunk_Navigation.h"
#include "AI/Asura_AI_Navigation.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_AABB_Tree.h"
#include "Core/Asura_LBAABB_Tree.h"
#include "Core/Asura_StaticBVH.h"


























































// match: 0x00C417E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Chunk_Navigation::Process(Asura_Chunk_Stream &xStream) const
{
    ASURA_ASSERT(Asura_AI_Navigation_System::GetInstance(), "Navigation System Instance missing, this is bad.\n");
    if (!Asura_AI_Navigation_System::GetInstance()) {
        return false;
    }

    Asura_AI_NavVertex *pxWaypointStorage = Asura_AI_Navigation_System::s_pxWaypointStorage;
    Asura_AI_NavConnection *pxNavConnectionStorage = Asura_AI_Navigation_System::s_pxNavConnectionStorage;
    unsigned char *pucWaypointWeights = Asura_AI_Navigation_System::s_pucWaypointWeights;
    int iNastyPointer;

    if (pxWaypointStorage != NULL) {

        ASURA_ASSERT(false, "Asura_Chunk_Navigation::Process - already loaded navigation data");
        return false;
    }

    if (Version > 21) {

        ASURA_ASSERT(false, "Asura_Chunk_Navigation::Process - navigation chunk version is too new. You need a new executable.");
        return false;
    }

    if (Version < 17) {













        ASURA_ASSERTF(false, "Unsupported version %i. Must be greater than or equal to 17.", Version);
        return false;
    }

    unsigned int uNumConnections = 0;
    if (m_iNumWaypoints != 0) {




        pxWaypointStorage = new Asura_AI_NavVertex[m_iNumWaypoints];

        for (int w = 0; w < m_iNumWaypoints; ++w) {
            Asura_AI_NavVertex &xNV = pxWaypointStorage[w];
            xStream >> xNV.m_xPosition;

            float fRadius;
            xStream >> fRadius;
            xNV.SetRadius(fRadius);

            if (Version < 11) {
                xStream >> iNastyPointer;
            }

            xStream >> xNV.m_ucNumConnections;
            if (Version >= 16) {
                xStream >> xNV.m_usZone;
            } else {
                unsigned char ucZone;
                xStream >> ucZone;
                xNV.m_usZone = ucZone;
            }

            xStream >> xNV.m_usFlags;
            if (Version >= 14) {
                xStream >> xNV.m_ucNormalIndex;
            }

            Asura_ChunkLoading_System::YieldBackgroundProcessing();
        }

        xStream >> uNumConnections;














        ASURA_ASSERT(uNumConnections < 65536 * 32, "num connections looks too big, aborting");
        if (uNumConnections >= 65536 * 32) {
            return false;
        }


        pxNavConnectionStorage = (uNumConnections > 0) ? new Asura_AI_NavConnection[uNumConnections] : NULL;
        for (unsigned int c = 0; c < uNumConnections; ++c) {
            Asura_AI_NavConnection &xNC = pxNavConnectionStorage[c];
            xStream >> xNC.m_usIndex;
            xStream >> xNC.m_usFlags;

            float fLength;
            xStream >> fLength;
            xNC.SetLength(fLength);
            xNC.m_usFlags &= ~1;

            Asura_ChunkLoading_System::YieldBackgroundProcessing();
        }











        pucWaypointWeights = (m_iNumWaypoints > 0) ? new unsigned char[m_iNumWaypoints] : NULL;
        Asura_Mem::Set(pucWaypointWeights, 0, m_iNumWaypoints);
        Asura_ChunkLoading_System::YieldBackgroundProcessing();
    }

    if (m_iDeprecated != 0) {
            for (int w = 0; w < m_iNumWaypoints; ++w) {
                if (Version < 11) {
                    xStream.Skip(4);
                }
                xStream.Skip(2);
                xStream.Skip4BytePadding();
                Asura_ChunkLoading_System::YieldBackgroundProcessing();
            }

            unsigned int uNumCoverpointIndices = 0;
            xStream >> uNumCoverpointIndices;
            if (Version >= 11) {
                xStream.Skip4BytePadding();
            }

            for (unsigned int u = 0; u < uNumCoverpointIndices; ++u) {
                xStream.Skip(2);
            }

            for (int c = 0; c < m_iDeprecated; ++c) {
                xStream.Skip(16);
                Asura_ChunkLoading_System::YieldBackgroundProcessing();
            }
        }

        unsigned int uCurrentNavConnection = 0;
        for (int i = 0; i < m_iNumWaypoints; ++i) {
            Asura_AI_NavVertex &xWaypoint = pxWaypointStorage[i];
            if (xWaypoint.m_ucNumConnections) {
                xWaypoint.m_pxConnections = &pxNavConnectionStorage[uCurrentNavConnection];
                uCurrentNavConnection += xWaypoint.m_ucNumConnections;
            } else {
                xWaypoint.m_pxConnections = NULL;
            }
            Asura_ChunkLoading_System::YieldBackgroundProcessing();
        }

        if (m_iNumWaypoints != 0) {
            Asura_AI_Navigation_System::s_xWaypointTree.Reset();
            if (Version == 21) {
                Asura_AI_Navigation_System::s_xWaypointTree.ReadFromChunkStream(xStream);
            } else if (Version == 20) {





















                Asura_LBAABB_Tree *pxWaypointTree = new Asura_LBAABB_Tree();
                pxWaypointTree->ReadTreeAndNodesFromChunkStream(xStream);
                pxWaypointTree->DeleteNodes();
                delete pxWaypointTree;
            } else {


                Asura_AABB_Tree *pxAABBTree = new Asura_AABB_Tree();
                xStream >> pxAABBTree->RootBoundingBox;
                Asura_ChunkLoading_System::YieldBackgroundProcessing();

                if (m_iNumWaypoints > 1) {





                    pxAABBTree->Nodes = new Asura_AABB_Tree_Node[m_iNumWaypoints - 1];
                    for (int w = 0; w < m_iNumWaypoints - 1; ++w) {
                        pxAABBTree->Nodes[w].ReadFromChunkStream(xStream);
                        Asura_ChunkLoading_System::YieldBackgroundProcessing();
                    }
                }
                delete pxAABBTree;
            }
        }

        if (Flags & ChunkFlag_IncludeUserDefinedWaypoints) {
            if (Version >= 17) {
                Asura_AI_Navigation_System::GetInstance()->ReadUDWDataFromChunkStream(xStream);
            } else {
                unsigned int uNumUDWs;
                xStream >> uNumUDWs;
                if (uNumUDWs > 0) {
                    Asura_Vector_3 *pxUDWPositions = NULL;
                    Asura_Quat *pxUDWOrientQs = NULL;
                    unsigned int *puUDWFlags = NULL;















                    pxUDWPositions = new Asura_Vector_3[uNumUDWs];
                    pxUDWOrientQs = new Asura_Quat[uNumUDWs];
                    puUDWFlags = new unsigned int[uNumUDWs];

                    if (pxUDWPositions && pxUDWOrientQs && puUDWFlags) {
                        for (unsigned int u = 0; u < uNumUDWs; ++u) {
                            xStream >> pxUDWPositions[u];
                        }
                        if (Version >= 15) {
                            for (unsigned int u = 0; u < uNumUDWs; ++u) {
                                xStream >> pxUDWOrientQs[u];
                            }
                        } else {
                            for (unsigned int u = 0; u < uNumUDWs; ++u) {
                                pxUDWOrientQs[u] = Asura_Maths::IdentityQuat;
                            }
                        }
                        if (Version >= 13) {
                            for (unsigned int u = 0; u < uNumUDWs; ++u) {
                                xStream >> puUDWFlags[u];
                            }
                        } else {
                            for (unsigned int u = 0; u < uNumUDWs; ++u) {
                                puUDWFlags[u] = 0;
                            }
                        }

                        Asura_ChunkLoading_System::YieldBackgroundProcessing();

                        for (unsigned int u = 0; u < uNumUDWs; ++u) {
                            Asura_AI_Navigation_System::UserDefinedWaypoint *pxUDW = Asura_AI_Navigation_System::GetInstance()->CreateUserDefinedWaypoint();
                            pxUDW->AquireID();
                            pxUDW->m_xPosition = pxUDWPositions[u];
                            pxUDW->m_xOrientQ = pxUDWOrientQs[u];
                            pxUDW->m_uFlags = puUDWFlags[u];
                            delete pxUDW;
                        }

                        delete[] pxUDWPositions;
                        delete[] pxUDWOrientQs;
                        delete[] puUDWFlags;
                    }
                }
            }
        }

        if (Flags & ChunkFlag_IncludeWaypointLane) {
            Asura_AI_Navigation_System::GetInstance()->ReadWPLDataFromChunkStream(xStream);
        }

        if (Flags & ChunkFlag_IncludeAsuraInterZoneWaypoints) {
            unsigned int uNum;
            xStream >> uNum;
            xStream.Skip(uNum * sizeof(unsigned int) * 2);
        }

        if (Flags & ChunkFlag_IncludeToolsInterZoneWaypoints) {
            unsigned int uNum;
            xStream >> uNum;
            xStream.Skip(uNum * sizeof(Asura_Vector_3) * 2);
        }

        Asura_AI_Navigation_System::s_usNumWaypoints = static_cast<unsigned short>(m_iNumWaypoints);
        Asura_AI_Navigation_System::s_uNumConnections = uNumConnections;
        Asura_AI_Navigation_System::s_pxWaypointStorage = pxWaypointStorage;
        Asura_AI_Navigation_System::s_pxNavConnectionStorage = pxNavConnectionStorage;
        Asura_AI_Navigation_System::s_pucWaypointWeights = pucWaypointWeights;

        if (m_iNumWaypoints > 0) {
            Asura_AI_Navigation_System::s_bWaypointsValid = true;
        }

        if (Version >= 18) {
            Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
            if (pxLOFData != NULL) {
                pxLOFData->ReadFromChunkStream(xStream);
            }
        }

        if (Version >= 19) {
            Asura_AI_Navigation_System::GetInstance()->GetGS2WaypointData().ReadFromChunkStream(xStream);
        }

        if (Version < 21) {
            Asura_AI_Navigation_System::GetInstance()->CreateWaypointTree();
        }

    return true;
}
