#include "Mesh/Asura_CollisionMesh.h"
#include "Core/Asura_Material_System.h"
#include "Core/Asura_LBAABB_Tree.h"
#include "Entity/Container/Asura_ContainerState.h"


































































// match: 0x0102A870
Asura_CollisionMesh::~Asura_CollisionMesh()
{
    delete[] m_pxVertices;
    m_pxVertices = NULL;
    delete[] m_pxPolys;
    m_pxPolys = NULL;
    delete[] m_pusPolygonFlags;
    m_pusPolygonFlags = NULL;




    delete[] m_psMaterialIDs;
    m_psMaterialIDs = NULL;
    delete[] m_puMaterialResponseHashIDs;
    m_puMaterialResponseHashIDs = NULL;
}

















// match: 0x0102AB40
Asura_CollisionMesh::Asura_CollisionMesh()
    : m_uNumberOfVertices(0), m_pxVertices(NULL), m_uNumberOfPolys(0), m_pxPolys(NULL), m_pusPolygonFlags(NULL), m_puMaterialResponseHashIDs(NULL), m_psMaterialIDs(NULL)
{
}



















// match: 0x0102AC10
Asura_CollisionMesh::Asura_CollisionMesh(const char *&pcChunkBuffer)
    : m_uNumberOfVertices(0), m_pxVertices(NULL), m_uNumberOfPolys(0), m_pxPolys(NULL), m_pusPolygonFlags(NULL), m_puMaterialResponseHashIDs(NULL), m_psMaterialIDs(NULL)
{
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    ReadFromChunkStream(xStream, true, NULL);
}
// match: 0x0102AD40
// stop: CRC: $LN base +1 (one label short), exact with an empty else after the tools flags (235..261) or an empty if on the version 8 read (219..224); lines and blocks per the PDB
void Asura_CollisionMesh::ReadFromChunkStream(Asura_Chunk_Stream &xStream, bool bConvertMaterialIDs, int *piOutputVersion) {
    Asura_Chunk_Stream_ReadHelper<10> xReadHelper(xStream);

    if (xReadHelper.ReadAndCheckVersion(13, 0xFFFFFFFF))
    {
        unsigned int uHasFlagsArray = 0;
        unsigned int uHasMaterialArray = 0;
        unsigned int uHasMaterialResponseArray = 0;

        xReadHelper.Read(0, m_uNumberOfVertices);
        xReadHelper.Read(0, m_uNumberOfPolys);
        xReadHelper.Read(0, uHasFlagsArray);
        xReadHelper.Read(2, uHasMaterialArray);

        xReadHelper.Read(9, uHasMaterialResponseArray);


        int iOverallFlags = 0;
        xReadHelper.ReadOld(0, 3, iOverallFlags);
        m_usOverallFlags = static_cast<unsigned short>(iOverallFlags);
        xReadHelper.Read(3, m_usOverallFlags);

        xReadHelper.Read(2, m_sOverallMaterial);


        if (m_sOverallMaterial != -1 && m_sOverallMaterial < 1000 && bConvertMaterialIDs)
        {
            m_sOverallMaterial = static_cast<short>(Asura_Material_System::ConvertIndex(m_sOverallMaterial));
        }

        xReadHelper.Read(9, m_uOverallMaterialResponse);

        xReadHelper.Read(0, m_xBoundingBox);
        xReadHelper.Read(0, m_fBoundingRadius);

        ResetBB();

        if (m_uNumberOfVertices > 0)
        {
            m_pxVertices = new Asura_Vector_3[m_uNumberOfVertices];
            xReadHelper.ReadArray(0, m_uNumberOfVertices, m_pxVertices);
        }

        if (m_uNumberOfPolys > 0)
        {
            m_pxPolys = new Asura_CollisionMesh_Poly[m_uNumberOfPolys];
            xReadHelper.ReadArray(0, m_uNumberOfPolys, m_pxPolys);

            if (uHasFlagsArray)
            {
                m_pusPolygonFlags = (m_uNumberOfPolys > 0) ? new unsigned short[m_uNumberOfPolys] : NULL;
                xReadHelper.ReadArray(1, m_uNumberOfPolys, m_pusPolygonFlags);
            }

            if (uHasMaterialArray)
            {
                m_psMaterialIDs = (m_uNumberOfPolys > 0) ? new short[m_uNumberOfPolys] : NULL;
                for (unsigned int u = 0; u < m_uNumberOfPolys; ++u)
                {
                    xReadHelper.Read(2, m_psMaterialIDs[u]);



                    if (m_psMaterialIDs[u] != -1 && m_psMaterialIDs[u] < 1000 && bConvertMaterialIDs)
                    {
                        m_psMaterialIDs[u] = static_cast<short>(Asura_Material_System::ConvertIndex(m_psMaterialIDs[u]));
                    }
                }
            }

            if (uHasMaterialResponseArray)
            {
                m_puMaterialResponseHashIDs = (m_uNumberOfPolys > 0) ? new unsigned int[m_uNumberOfPolys] : NULL;
                xReadHelper.ReadArray(3, m_uNumberOfPolys, m_puMaterialResponseHashIDs);
            }
        }

        unsigned int uToolsOverallFlags = 0;
        unsigned int uHasToolsFlags = 0;

        xReadHelper.Read(8, uToolsOverallFlags);





        xReadHelper.Read(8, uHasToolsFlags);

        if (uHasToolsFlags) {

            if (m_uNumberOfPolys > 0) {

            unsigned int *puToolsPolygonFlags = new unsigned int[m_uNumberOfPolys];

            xReadHelper.ReadArray(0, m_uNumberOfPolys, puToolsPolygonFlags);
            }
        }


























        if (xReadHelper.GetVersion() < 13)
        {
            PolyTree_CreationFunctor xCreationFunctor(*this);
            Asura_StaticBVH_Creator xCreator(m_xPolyTree, xCreationFunctor, true);

            if (xReadHelper.GetVersion() == 12)
            {
                Asura_LBAABB_Tree xLBAABBTree;


                xLBAABBTree.ReadTreeAndNodesFromChunkStream(xStream);
                xLBAABBTree.DeleteNodes();
            }
        }
        else
        {
            m_xPolyTree.ReadFromChunkStream(xStream);
        }
    }


    if (piOutputVersion)
    {
        *piOutputVersion = xReadHelper.GetVersion();
    }
}





























































































































































































































































































































































































































































































































































































































































































































































































































































































































































// match: 0x0102B680
bool Asura_CollisionMesh::RayIntersectsPolygon(const Asura_Vector_3 &xAlpha, const Asura_Vector_3 &xBeta, const unsigned int uPolyIndex, const unsigned int uFlagsToIgnore, float &fMaxDistance) const
{
    const unsigned int uFlags = GetFlags(uPolyIndex);

    if ((uFlags & uFlagsToIgnore) == 0)
    {
        const Asura_CollisionMesh_Poly &xPoly = m_pxPolys[uPolyIndex];
        const unsigned int uVertexIndex0 = xPoly.m_usVertexID[0];
        const unsigned int uVertexIndex1 = xPoly.m_usVertexID[1];
        const unsigned int uVertexIndex2 = xPoly.m_usVertexID[2];
        bool bFacingToward;
        float fDistance = Asura_Maths::RayIntersectsTri(xAlpha, xBeta, m_pxVertices[uVertexIndex0], m_pxVertices[uVertexIndex1], m_pxVertices[uVertexIndex2], bFacingToward);

        if (fDistance >= 0.0f && fDistance < fMaxDistance)
        {
            fMaxDistance = fDistance;
            return true;
        }
        else if (xPoly.IsQuad())
        {
            const unsigned int uVertexIndex3 = xPoly.m_usVertexID[3];


            fDistance = Asura_Maths::RayIntersectsTri(xAlpha, xBeta, m_pxVertices[uVertexIndex2], m_pxVertices[uVertexIndex3], m_pxVertices[uVertexIndex0], bFacingToward);

            if (fDistance >= 0.0f && fDistance < fMaxDistance)
            {
                fMaxDistance = fDistance;
                return true;
            }
        }
    }
    return false;
}
// match: 0x0102BAD0
void Asura_CollisionMesh::PolyTree_TestRayFunctor::operator()(const unsigned int uIndex)
{
    float fDistance = m_fMaxDistance;

    if (m_xCollisionMesh.RayIntersectsPolygon(m_xAlpha, m_xBeta, uIndex, m_uFlagsToIgnore, fDistance))
    {
        m_uHitPolyIndex = uIndex;
        m_fMaxDistance = fDistance;
        m_bHitPoly = true;
    }
}






// match: 0x0102BBD0
bool Asura_CollisionMesh::LOSTestPolygons(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{

    const unsigned int uFlagsToIgnore = pxInput->m_uPolyFlagsToIgnore;
    if (m_usOverallFlags & uFlagsToIgnore)
    {
        return false;
    }


    float fDistance;
    Asura_Vector_3 xCentre = xPosition + m_xBoundingBox.CalculateCentre() * xOrient;

    if (Asura_Maths::RayIntersectsSphere(pxInput->m_xOrigin, pxInput->m_xDirection, xCentre, m_fBoundingRadius, &fDistance, false) && fDistance < pxOutput->m_fDistanceToIntersection)
    {


        Asura_Vector_3 xAlpha(pxInput->m_xOrigin);
        Asura_Vector_3 xBeta(pxInput->m_xDirection);
        xAlpha -= xPosition;

        Asura_Matrix_3x3 xMat(xOrient);
        xMat.Transpose();

        xAlpha = xAlpha * xMat;
        xBeta = xBeta * xMat;
        if (Asura_Maths::RayIntersectsBoundingBox(xAlpha, xBeta, m_xBoundingBox, &fDistance, NULL, NULL, NULL))
        {

            if (fDistance < pxOutput->m_fDistanceToIntersection)
            {


                float fLowest = pxOutput->m_fDistanceToIntersection;

                PolyTree_TestRayFunctor xFunctor(*this, xAlpha, xBeta, uFlagsToIgnore, fLowest);


                m_xPolyTree.TestRay(xFunctor);

                if (xFunctor.DidHitPoly())
                {
                    const unsigned int uClosestPoly = xFunctor.GetHitPolyIndex();


                    pxOutput->m_fDistanceToIntersection = fLowest;
                    pxOutput->m_iHitBoneID = -1;
                    pxOutput->m_iHitAttachmentID = -1;

                    pxOutput->m_usPolyFlags = GetFlags(uClosestPoly);

                    pxOutput->m_uMaterialResponseHashID = GetMaterialResponseHashID(uClosestPoly);


                    Asura_Vector_3 xTemp;
                    GetNormal(uClosestPoly, xTemp);
                    pxOutput->m_xNormal = xTemp * xOrient;

                    return true;
                }
            }
        }
    }
    return false;
}







// match: 0x0102C310
int Asura_CollisionMesh::FillPolyArray(int iMaxNumber, Asura_Collision_Poly *&pxPolyPtr, const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 *pxOrient) const
{

    if (iMaxNumber <= 0) return 0;
    if (pxPolyPtr == NULL) return 0;


    int iNumberAdded = 0;

    ASURA_ASSERTF(m_uNumberOfPolys < 200, "ARTIST WARNING: Collision mesh of object at (X: %f Y: %f Z: %f) has large number of polygons. This will cause huge slowdown in the dynamics.", Asura_Maths::FtoD(xPosition.x), Asura_Maths::FtoD(xPosition.y), Asura_Maths::FtoD(xPosition.z));

    for (unsigned int uPoly = 0; uPoly < m_uNumberOfPolys; ++uPoly)
    {
        if (iMaxNumber == iNumberAdded)
        {
            break;
        }

        if (GetFlags(uPoly) & 4)
        {
            continue;
        }


        Asura_Vector_3 axVertex[4];
        GetVertices(axVertex, uPoly);

        const int iVert = GetNumVerticesInPoly(uPoly);
        for (int i = 0; i < iVert; ++i)
        {
            if (pxOrient)
            {
                axVertex[i] = axVertex[i] * (*pxOrient);
            }
            axVertex[i] += xPosition;
        }


        for (int i = 0; i < 3; ++i)
        {
            pxPolyPtr->Vertex[i] = axVertex[i];
        }


        pxPolyPtr->Normal = (axVertex[1] - axVertex[0]) ^ (axVertex[2] - axVertex[0]);
        pxPolyPtr->Normal.Normalise();

        const Asura_Vector_3 &xFirstNormal = pxPolyPtr->Normal;

        pxPolyPtr++;
        iNumberAdded++;


        if (IsQuad(uPoly))
        {
            if (iMaxNumber == iNumberAdded)
            {
                break;
            }

            pxPolyPtr->Vertex[0] = axVertex[2];
            pxPolyPtr->Vertex[1] = axVertex[3];
            pxPolyPtr->Vertex[2] = axVertex[0];

            pxPolyPtr->Normal = xFirstNormal;
            pxPolyPtr++;
            iNumberAdded++;
        }
    }

    return iNumberAdded;
}























































































// match: 0x0102CAC0
void Asura_CollisionMesh::SetAllMaterialIDs(short iMaterialID)
{
    if (m_psMaterialIDs)
    {
        delete[] m_psMaterialIDs;
        m_psMaterialIDs = NULL;
    }
    m_sOverallMaterial = iMaterialID;
}
// match: 0x0102CB50
void Asura_CollisionMesh::SetAllMaterialResponseHashIDs(unsigned int uMaterialResponseHashID)
{
    if (m_puMaterialResponseHashIDs)
    {
        delete[] m_puMaterialResponseHashIDs;
        m_puMaterialResponseHashIDs = NULL;
    }
    m_uOverallMaterialResponse = uMaterialResponseHashID;
}











































































































































































































































































































































































































































// match: 0x0102CBE0
Asura_CollisionMesh::PolyTree_CreationFunctor::PolyTree_CreationFunctor(Asura_CollisionMesh &xCollisionMesh)
    : m_xCollisionMesh(xCollisionMesh),
      m_uNumberOfPolys(xCollisionMesh.GetNumberOfPolys()),
      m_xPolys(m_uNumberOfPolys, NULL),
      m_xPolygonFlags(m_uNumberOfPolys, NULL),
      m_xMaterialResponseHashIDs(m_uNumberOfPolys, NULL),
      m_xMaterialIDs(m_uNumberOfPolys, NULL),
      m_xPolyBBs(m_uNumberOfPolys, NULL),
      m_xPolyCentres(m_uNumberOfPolys, NULL)
{

    for (unsigned int u = 0; u < m_uNumberOfPolys; ++u)
    {
        const Asura_CollisionMesh_Poly &xPoly = m_xCollisionMesh.m_pxPolys[u];
        const Asura_Vector_3 &xVertex0 = m_xCollisionMesh.m_pxVertices[xPoly.m_usVertexID[0]];
        const Asura_Vector_3 &xVertex1 = m_xCollisionMesh.m_pxVertices[xPoly.m_usVertexID[1]];
        const Asura_Vector_3 &xVertex2 = m_xCollisionMesh.m_pxVertices[xPoly.m_usVertexID[2]];


        Asura_Bounding_Box xPolyBB;
        xPolyBB.SetToPoint(xVertex0);
        xPolyBB.Set(xVertex1);
        xPolyBB.Set(xVertex2);

        if (xPoly.IsQuad())
        {
            const Asura_Vector_3 &xVertex3 = m_xCollisionMesh.m_pxVertices[xPoly.m_usVertexID[3]];

            xPolyBB.Set(xVertex3);
        }


        m_xPolys.PushBack(xPoly);
        m_xPolyBBs.PushBack(xPolyBB);
        m_xPolyCentres.PushBack(xPolyBB.CalculateCentre());

        if (m_xCollisionMesh.m_pusPolygonFlags)
        {
            m_xPolygonFlags.PushBack(m_xCollisionMesh.m_pusPolygonFlags[u]);
        }






        if (m_xCollisionMesh.m_puMaterialResponseHashIDs)
        {
            m_xMaterialResponseHashIDs.PushBack(m_xCollisionMesh.m_puMaterialResponseHashIDs[u]);
        }
        if (m_xCollisionMesh.m_psMaterialIDs)
        {
            m_xMaterialIDs.PushBack(m_xCollisionMesh.m_psMaterialIDs[u]);
        }
    }
}



// match: 0x0102CEF0
void Asura_CollisionMesh::PolyTree_CreationFunctor::ReorderItems(unsigned int *puNewOrder)
{

    for (unsigned int u = 0; u < m_uNumberOfPolys; ++u)
    {
        const unsigned int uMappedIndex = puNewOrder[u];


        m_xCollisionMesh.m_pxPolys[u] = m_xPolys[uMappedIndex];

        if (m_xCollisionMesh.m_pusPolygonFlags)
        {
            m_xCollisionMesh.m_pusPolygonFlags[u] = m_xPolygonFlags[uMappedIndex];
        }






        if (m_xCollisionMesh.m_puMaterialResponseHashIDs)
        {
            m_xCollisionMesh.m_puMaterialResponseHashIDs[u] = m_xMaterialResponseHashIDs[uMappedIndex];
        }
        if (m_xCollisionMesh.m_psMaterialIDs)
        {
            m_xCollisionMesh.m_psMaterialIDs[u] = m_xMaterialIDs[uMappedIndex];
        }
    }
}
