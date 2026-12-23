#pragma once

#include "Camera/Asura_Camera.h"
#include "Core/Asura_Timers.h"
#include "Visibility/Asura_Visibility_System.h"
#include "Core/Asura_LOS.h"
template <typename T> class Asura_DynamicBVH_Node;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;

// guess: Asura_DynamicBVH_ConstructionLeaf: read by 7 modules; narrowest common header (586 readers)
// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_DynamicBVH_ConstructionLeaf {
public:
    /* 0x0000 */ Asura_Bounding_Box m_xAABB;
    /* 0x0018 */ Asura_Vector_3 m_xCentre;
    /* 0x0024 */ T *m_pxLeafObject;
};

// guess: Asura_DynamicBVH_ConstructionStack: read by 7 modules; narrowest common header (586 readers)
// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_DynamicBVH_ConstructionStack {
public:
    /* 0x0000 */ Asura_DynamicBVH_Node<T> *m_pxNode;
    /* 0x0004 */ unsigned int m_uStartIndex;
    /* 0x0008 */ unsigned int m_uEndIndex;
};

// guess: Asura_DynamicBVH_Node: read by 18 modules; narrowest common header (586 readers)
// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_DynamicBVH_Node {
public:
    /* 0x0000 */ Asura_Bounding_Box m_xAABB;
    /* 0x0018 */ unsigned int m_uLeftChild;
    /* 0x001C */ T *m_pxLeafObject;
    /* 0x0020 */ unsigned int m_uVisibilityFrameStamp;
};






















































template<typename T>
class Asura_DynamicBVH_TestRayFunctor_LOS {
public:
    // match: 0x00D91B90
    Asura_DynamicBVH_TestRayFunctor_LOS(const Asura_LOS_InputData &xInputData, Asura_LOS_OutputData &xOutputData) : m_xInputData(xInputData), m_xOutputData(xOutputData) {}

    // match: 0x00D97140
    bool ShouldStop() const { return false; }
    float GetInitialMaxDistance() const { return m_xInputData.m_fInitialMaximumRange; } // match: 0x00D97180
    float GetMaxDistance() const { return m_xOutputData.m_fDistanceToIntersection; } // match: 0x00D971C0
    // match: 0x00D98300
    template<class O> bool ShouldIgnore(const unsigned int uGuid, const O &xObject) const {

        return uGuid == xObject.GetGuid();
    }
    // match: 0x00D98370
    template<class O> bool TestRay(O &xObject, const Asura_LOS_InputData &xInputData) {

        return xObject.LOSTest(&xInputData, &m_xOutputData);
    }
private:
    const Asura_LOS_InputData &m_xInputData;
    Asura_LOS_OutputData &m_xOutputData;
};

// pdbx: class template (8 instances in PDB)
template <typename T>
class Asura_DynamicBVH {
public:



    // match: 0x011DDDD0
    Asura_DynamicBVH()
        : m_pxTree(NULL), m_pfnLeafObjectDeallocator(NULL)
    {
        Reset();
    }
    // match: 0x011DDE40
    ~Asura_DynamicBVH()
    {
        Reset();
    }






















    // match: 0x011DC5E0
    template<class B, class I>
    void CreateOrRefit(I &xIt)
    {

        B xBBRetrievalWrapper;

        CreateOrRefit(xBBRetrievalWrapper, xIt);
    }

    void Reset();
    template<class B, class I> void CreateOrRefit(B &xBBRetrievalWrapper, I &xIt);
    template<class F> void TestVisibility(F &xCBFunctor) const;
    template<class F> void TestPoint(const Asura_Vector_3 &xPoint, F &xCBFunctor) const;
    template<class F> void TestCameraFrustum(F &xCBFunctor) const;
    template<class F> void TestAABB(const Asura_Bounding_Box &xAABB, F &xCBFunctor) const;
    template<class F> void TestOBB(const Asura_OBB &xOBB, F &xCBFunctor) const;
    void RemoveObject(const T *tObject);
    void TestRay(const Asura_LOS_InputData &, Asura_LOS_OutputData &) const;
    template<class F> void TestRay_Functor(const Asura_LOS_InputData &xInputData, F &xFunctor) const;
    unsigned int GetNumberOfLeaves() const;
    unsigned int GetMaxDepth() const;
    void SetLeafObjectDeallocator(void (__cdecl *)(T *));
private:
    template<class B, class I> void Create(B &xBBRetrievalWrapper, I &xIt);
    template<class B> void Refit(B &xBBRetrievalWrapper);
    /* 0x0000 */ Asura_DynamicBVH_Node<T> *m_pxTree;
    /* 0x0004 */ unsigned int m_uNumberOfLeaves;
    /* 0x0008 */ unsigned int m_uNumberOfNodes;
    /* 0x000C */ unsigned int m_uMaxDepth;
    /* 0x0010 */ unsigned int m_uLastRefitStamp;
    /* 0x0014 */ unsigned int m_uNumberOfRefits;
    /* 0x0018 */ unsigned int m_uMaxNumberOfRefits;
    /* 0x001C */ void (__cdecl *m_pfnLeafObjectDeallocator)(T *);
};
















































// match: 0x011DC490
template<typename T>
void Asura_DynamicBVH<T>::Reset()
{

    if (m_pfnLeafObjectDeallocator) {

        for (unsigned int u = 0; u < m_uNumberOfNodes; ++u) {

            if (m_pxTree[u].m_pxLeafObject) {

                m_pfnLeafObjectDeallocator(m_pxTree[u].m_pxLeafObject);
                m_pxTree[u].m_pxLeafObject = NULL;
            }
        }
    }

    delete[] m_pxTree;
    m_pxTree = NULL;

    m_uNumberOfLeaves = 0;
    m_uNumberOfNodes = 0;
    m_uMaxDepth = 0;
    m_uLastRefitStamp = 0;
    m_uNumberOfRefits = 0;
    m_uMaxNumberOfRefits = 100;
}

// match: 0x011DCA10
template<typename T>
template<class B, class I>
void Asura_DynamicBVH<T>::CreateOrRefit(B &xBBRetrievalWrapper, I &xIt)
{
    const unsigned int uCurrentFrame = Asura_Timers::GetFrameNumber();







    if (!m_pxTree || (m_uLastRefitStamp != uCurrentFrame && m_uNumberOfRefits >= m_uMaxNumberOfRefits)) {

        Create(xBBRetrievalWrapper, xIt);

        m_uNumberOfRefits = 0;
        m_uLastRefitStamp = uCurrentFrame;
    }

    else if (m_uLastRefitStamp != uCurrentFrame) {

        Refit(xBBRetrievalWrapper);

        ++m_uNumberOfRefits;
        m_uLastRefitStamp = uCurrentFrame;
    }
}

// match: 0x011DCB00
template<typename T>
template<class B, class I>
void Asura_DynamicBVH<T>::Create(B &xBBRetrievalWrapper, I &xIt)
{

    Reset();

    for (xIt.Restart(); !xIt.Done(); xIt.Next()) {

        ++m_uNumberOfLeaves;
    }

    if (!m_uNumberOfLeaves) return; // RULE-EXCEPTION: R35, braces shift both ucIgnore scopes and the relocation CRC.

    m_uNumberOfNodes = 2 * m_uNumberOfLeaves - 1;




    Asura_DynamicBVH_Node<T> *pxTree = new Asura_DynamicBVH_Node<T>[m_uNumberOfNodes];



    Asura_DynamicBVH_ConstructionLeaf<T> *pxLeafConstruction = new Asura_DynamicBVH_ConstructionLeaf<T>[m_uNumberOfLeaves];

    Asura_Bounding_Box &xRootAABB = pxTree[0].m_xAABB;

    xRootAABB.Reset();

    unsigned int uOut = 0;
    for (xIt.Restart(); !xIt.Done(); xIt.Next()) {

        T *pxObject = xIt.GetCurrent();

        Asura_Bounding_Box xAABB;
        xBBRetrievalWrapper.GetAABB(*pxObject, xAABB);

        pxLeafConstruction[uOut].m_xAABB = xAABB;
        pxLeafConstruction[uOut].m_xCentre = xAABB.CalculateCentre();
        pxLeafConstruction[uOut].m_pxLeafObject = pxObject;
        ++uOut;

        xRootAABB.Set(xAABB);
    }
    ASURA_ASSERT(uOut == m_uNumberOfLeaves, "");

    unsigned int *puLeafIndices = new unsigned int[m_uNumberOfLeaves];

    for (unsigned int u = 0; u < m_uNumberOfLeaves; ++u) {

        puLeafIndices[u] = u;
    }

    Asura_DynamicBVH_ConstructionStack<T> axStack[32];
    unsigned int uStack = 0;


    axStack[uStack].m_pxNode = pxTree;
    axStack[uStack].m_uStartIndex = 0;
    axStack[uStack].m_uEndIndex = m_uNumberOfLeaves;
    ++uStack;

    unsigned int uFreeNode = 1;


    while (uStack) {


        --uStack;

        m_uMaxDepth = Asura_Maths::Max(m_uMaxDepth, uStack);




        if (uStack >= 31) {

            ASURA_ASSERT(false, "Code bug: stack overflow - tree must be very unbalanced");

            delete[] puLeafIndices;
            delete[] pxLeafConstruction;


            m_pxTree = pxTree;
            Reset();

            return;
        }

        Asura_DynamicBVH_Node<T> *pxNode = axStack[uStack].m_pxNode;
        unsigned int uStart = axStack[uStack].m_uStartIndex;
        unsigned int uEnd = axStack[uStack].m_uEndIndex;

        if (uEnd - uStart > 1) {

            float fTestValue;
            unsigned int uAxis;
            Asura_Bounding_Box xLeftBB;
            Asura_Bounding_Box xRightBB;
            unsigned int uRight = uStart;

            {
                float fScore[3];


                fScore[0] = pxNode->m_xAABB.MaxX - pxNode->m_xAABB.MinX;
                fScore[1] = pxNode->m_xAABB.MaxY - pxNode->m_xAABB.MinY;
                fScore[2] = pxNode->m_xAABB.MaxZ - pxNode->m_xAABB.MinZ;

                uAxis = 2;
                if (fScore[0] > fScore[1]) {

                    if (fScore[0] > fScore[2]) {

                        uAxis = 0;
                    }
                } else {


                    if (fScore[1] > fScore[2]) {

                        uAxis = 1;
                    }
                }

                fTestValue = pxNode->m_xAABB.CalculateCentre().GetElement(uAxis);

                xLeftBB.Reset();
                xRightBB.Reset();

                for (unsigned int u = uStart; u < uEnd; ++u) {

                    unsigned int uIndex = puLeafIndices[u];

                    const Asura_Bounding_Box &xLeafAABB = pxLeafConstruction[uIndex].m_xAABB;

                    if (pxLeafConstruction[uIndex].m_xCentre.GetElement(uAxis) > fTestValue) {

                        puLeafIndices[u] = puLeafIndices[uRight];
                        puLeafIndices[uRight] = uIndex;

                        ++uRight;

                        xRightBB.Set(xLeafAABB);
                    } else {



                        xLeftBB.Set(xLeafAABB);
                    }
                }
            }



            if (uRight == uStart) {

                uRight = (uStart + uEnd + 1) / 2;
                uAxis = 0; // NOTE: the fallback resets the axis after its last use.


                xRightBB.Reset();
                for (unsigned int u = uStart; u < uRight; ++u) {

                    unsigned int uIndex = puLeafIndices[u];

                    const Asura_Bounding_Box &xLeafAABB = pxLeafConstruction[uIndex].m_xAABB;
                    xRightBB.Set(xLeafAABB);
                }
                xLeftBB.Reset();
                for (unsigned int u = uRight; u < uEnd; ++u) {

                    unsigned int uIndex = puLeafIndices[u];

                    const Asura_Bounding_Box &xLeafAABB = pxLeafConstruction[uIndex].m_xAABB;
                    xLeftBB.Set(xLeafAABB);
                }
            }

            pxNode->m_uLeftChild = uFreeNode++;
            ++uFreeNode;
            pxNode->m_pxLeafObject = NULL;
            pxNode->m_uVisibilityFrameStamp = 0;

            Asura_DynamicBVH_Node<T> *pxLeftNode = &pxTree[pxNode->m_uLeftChild];
            Asura_DynamicBVH_Node<T> *pxRightNode = &pxTree[pxNode->m_uLeftChild + 1];

            pxLeftNode->m_xAABB = xLeftBB;
            pxRightNode->m_xAABB = xRightBB;


            axStack[uStack].m_pxNode = pxLeftNode;
            axStack[uStack].m_uStartIndex = uRight;
            axStack[uStack].m_uEndIndex = uEnd;
            ++uStack;

            axStack[uStack].m_pxNode = pxRightNode;
            axStack[uStack].m_uStartIndex = uStart;
            axStack[uStack].m_uEndIndex = uRight;
            ++uStack;


        } else {

            pxNode->m_uLeftChild = 0;
            pxNode->m_pxLeafObject = pxLeafConstruction[puLeafIndices[uStart]].m_pxLeafObject;
            pxNode->m_uVisibilityFrameStamp = 0;
        }





    }


    m_pxTree = pxTree;

    delete[] puLeafIndices;
    delete[] pxLeafConstruction;
}
// match: 0x011DDA20
template<typename T>
template<class B>
void Asura_DynamicBVH<T>::Refit(B &xBBRetrievalWrapper)
{

    for (unsigned int u = m_uNumberOfNodes; u-- > 0;) {

        Asura_DynamicBVH_Node<T> &xNode = m_pxTree[u];

        T *pxObject = xNode.m_pxLeafObject;
        unsigned int uChild = xNode.m_uLeftChild;


        if (pxObject) {

            xBBRetrievalWrapper.GetAABB(*pxObject, xNode.m_xAABB);
        }
        else if (uChild) {

            xNode.m_xAABB = m_pxTree[uChild].m_xAABB;
            xNode.m_xAABB.Set(m_pxTree[uChild + 1].m_xAABB);
        }

    }
}


// match: 0x00BD64D0
template<typename T> template<class F>
void Asura_DynamicBVH<T>::TestRay_Functor(const Asura_LOS_InputData &xInputData, F &xFunctor) const
{
    if (xFunctor.ShouldStop()) {
        return;
    }

    if (m_pxTree == NULL) {
        return;
    }

    const Asura_Vector_3 &xRayDirection = xInputData.m_xDirection;
    const Asura_Vector_3 &xRayOrigin = xInputData.m_xOrigin;
    Asura_Vector_3 xOneOverBeta;
    for (int i = 0; i < 3; ++i) {
        const float fBETAEPSILON = 1.0e-6f;
        if (Asura_Maths::Abs(xRayDirection[i]) < fBETAEPSILON) {
            xOneOverBeta[i] = 0.0f;
        } else {
            xOneOverBeta[i] = 1.0f / xRayDirection[i];
        }
    }

    float fMaxDistance = xFunctor.GetInitialMaxDistance();
    float fDistance = fMaxDistance;
    if (!m_pxTree[0].m_xAABB.DoesRayIntersect_NoDivisions(xRayOrigin, xOneOverBeta, fDistance)) {
        return;
    }

    const unsigned int uIgnore = xInputData.m_uEntityToIgnore;
    unsigned int auStack[32];
    unsigned int uStack = 0;
    auStack[uStack] = 0;
    ++uStack;

    while (uStack != 0) {
        --uStack;
        const Asura_DynamicBVH_Node<T> &xNode = m_pxTree[auStack[uStack]];
        T *pxLeafObject = xNode.m_pxLeafObject;
        if (pxLeafObject != NULL) {
            if (uIgnore == 0 || !xFunctor.ShouldIgnore(uIgnore, *pxLeafObject)) {
                if (xFunctor.TestRay(*pxLeafObject, xInputData)) {
                    fMaxDistance = xFunctor.GetMaxDistance();
                }
                if (xFunctor.ShouldStop()) {
                    return;
                }
            }
        } else if (xNode.m_uLeftChild != 0) {
            const Asura_DynamicBVH_Node<T> &xLeftNode = m_pxTree[xNode.m_uLeftChild];
            const Asura_DynamicBVH_Node<T> &xRightNode = m_pxTree[xNode.m_uLeftChild + 1];

            float fLeftDistance = fMaxDistance;
            bool bHitLeft = xLeftNode.m_xAABB.DoesRayIntersect_NoDivisions(xRayOrigin, xOneOverBeta, fLeftDistance);

            float fRightDistance = fMaxDistance;
            bool bHitRight = xRightNode.m_xAABB.DoesRayIntersect_NoDivisions(xRayOrigin, xOneOverBeta, fRightDistance);

            if (bHitLeft && bHitRight && fLeftDistance < fRightDistance) {
                auStack[uStack++] = xNode.m_uLeftChild + 1;
                auStack[uStack++] = xNode.m_uLeftChild;
            } else {
                if (bHitLeft) {
                    auStack[uStack++] = xNode.m_uLeftChild;
                }
                if (bHitRight) {
                    auStack[uStack++] = xNode.m_uLeftChild + 1;
                }
            }
        }
    }
}




































// match: 0x00D8DCF0
template<typename T>
void Asura_DynamicBVH<T>::TestRay(const Asura_LOS_InputData &xInputData, Asura_LOS_OutputData &xOutputData) const
{
    Asura_DynamicBVH_TestRayFunctor_LOS<T> xFunctor(xInputData, xOutputData);
    TestRay_Functor(xInputData, xFunctor);
}
// match: 0x0101F6B0
template<class T>
template<class F>
void Asura_DynamicBVH<T>::TestPoint(const Asura_Vector_3 &xPoint, F &xCBFunctor) const
{
    if (m_pxTree == NULL || !m_pxTree[0].m_xAABB.Contains(xPoint) || xCBFunctor.ShouldStop()) {
        return;
    }
    unsigned int auNodeStack[32];
    unsigned int uNodeStackIdx = 0u;
    auNodeStack[uNodeStackIdx++] = 0u;
    while (uNodeStackIdx) {
        const Asura_DynamicBVH_Node<T> &xNode = m_pxTree[auNodeStack[--uNodeStackIdx]];
        if (xNode.m_pxLeafObject != NULL) {
            xCBFunctor(*xNode.m_pxLeafObject);
            if (xCBFunctor.ShouldStop()) {
                return;
            }
        } else if (xNode.m_uLeftChild != 0u) {
            const unsigned int uLeftChild = xNode.m_uLeftChild;
            if (m_pxTree[uLeftChild].m_xAABB.Contains(xPoint)) {
                auNodeStack[uNodeStackIdx++] = uLeftChild;
            }
            const unsigned int uRightChild = uLeftChild + 1;
            if (m_pxTree[uRightChild].m_xAABB.Contains(xPoint)) {
                auNodeStack[uNodeStackIdx++] = uRightChild;
            }
        }
    }
}
















// match: 0x010278D0
template<typename T>
template<class F>
void Asura_DynamicBVH<T>::TestAABB(const Asura_Bounding_Box &xAABB, F &xCBFunctor) const
{
    if (m_pxTree == NULL || !m_pxTree->m_xAABB.Intersects(xAABB) || xCBFunctor.ShouldStop()) {
        return;
    }
    unsigned int auNodeStack[32];
    unsigned int uNodeStackIdx = 0u;
    auNodeStack[uNodeStackIdx++] = 0u;
    while (uNodeStackIdx != 0u) {
        const Asura_DynamicBVH_Node<T> &xNode = m_pxTree[auNodeStack[--uNodeStackIdx]];
        if (xNode.m_pxLeafObject != NULL) {
            xCBFunctor(*xNode.m_pxLeafObject);
            if (xCBFunctor.ShouldStop()) {
                return;
            }
        } else if (xNode.m_uLeftChild != 0u) {
            const unsigned int uLeftChild = xNode.m_uLeftChild;
            if (m_pxTree[uLeftChild].m_xAABB.Intersects(xAABB)) {
                auNodeStack[uNodeStackIdx++] = uLeftChild;
            }
            const unsigned int uRightChild = uLeftChild + 1;
            if (m_pxTree[uRightChild].m_xAABB.Intersects(xAABB)) {
                auNodeStack[uNodeStackIdx++] = uRightChild;
            }
        }
    }
}















// match: 0x01576E10
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template<typename T>
template<class F>
void Asura_DynamicBVH<T>::TestOBB(const Asura_OBB &xOBB, F &xCBFunctor) const
{
    if (m_pxTree == NULL) {

        return;
    }


    Asura_Bounding_Box xAABB;
    const Asura_Bounding_Box &xRootAABB = m_pxTree[0].m_xAABB;
    xOBB.CalculateEnclosingAABB(xAABB);

    if (!xAABB.Intersects(xRootAABB) || !xOBB.Intersects(Asura_OBB(xRootAABB)) || xCBFunctor.ShouldStop()) {

        return;
    }

    unsigned int auNodeStack[32];
    unsigned int uNodeStackIdx = 0u;


    auNodeStack[uNodeStackIdx++] = 0u;

    while (uNodeStackIdx != 0u) {



        const Asura_DynamicBVH_Node<T> &xNode = m_pxTree[auNodeStack[--uNodeStackIdx]];

        if (xNode.m_pxLeafObject != NULL) {

            xCBFunctor(*xNode.m_pxLeafObject);
            if (xCBFunctor.ShouldStop()) {

                return;

            }
        } else if (xNode.m_uLeftChild != 0u) {

            const unsigned int uLeftChild = xNode.m_uLeftChild;
            const Asura_Bounding_Box &xLeftAABB = m_pxTree[uLeftChild].m_xAABB;
            if (xAABB.Intersects(xLeftAABB) && xOBB.Intersects(Asura_OBB(xLeftAABB))) {

                auNodeStack[uNodeStackIdx++] = uLeftChild;
            }

            const unsigned int uRightChild = uLeftChild + 1;
            const Asura_Bounding_Box &xRightAABB = m_pxTree[uRightChild].m_xAABB;
            if (xAABB.Intersects(xRightAABB) && xOBB.Intersects(Asura_OBB(xRightAABB))) {

                auNodeStack[uNodeStackIdx++] = uRightChild;
            }
        }
    }
}
// match: 0x0114A390
template<typename T>
template<class F>
void Asura_DynamicBVH<T>::TestCameraFrustum(F &xCBFunctor) const
{
    if (m_pxTree == NULL) {
        return;
    }
    unsigned int auNodeStack[32];
    unsigned int auClipMask[32];
    unsigned int uNodeStackIdx = 0;
    auNodeStack[uNodeStackIdx] = 0;
    auClipMask[0] = 31;
    ++uNodeStackIdx;
    while (uNodeStackIdx != 0) {
        --uNodeStackIdx;
        Asura_DynamicBVH_Node<T> &xNode = m_pxTree[auNodeStack[uNodeStackIdx]];
        unsigned int uClipMask = auClipMask[uNodeStackIdx];
        if (uClipMask != 0) {
            if (!Asura_Camera::IsAABBInFrustum(xNode.m_xAABB, uClipMask, uClipMask)) {
                continue;
            }
        }
        if (xNode.m_pxLeafObject != NULL) {
            xCBFunctor(*xNode.m_pxLeafObject);
        } else if (xNode.m_uLeftChild != 0) {
            const unsigned int uLeftChild = xNode.m_uLeftChild;
            auNodeStack[uNodeStackIdx] = uLeftChild;
            auClipMask[uNodeStackIdx] = uClipMask;
            ++uNodeStackIdx;
            const unsigned int uRightChild = uLeftChild + 1;
            auNodeStack[uNodeStackIdx] = uRightChild;
            auClipMask[uNodeStackIdx] = uClipMask;
            ++uNodeStackIdx;
        }
    }
}






































// match: 0x011DC690
template<typename T>
template<class F>
void Asura_DynamicBVH<T>::TestVisibility(F &xCBFunctor) const
{












    if (!m_pxTree) { return; }


    const unsigned int uCurrentFrameStamp = Asura_Timers::GetFrameNumber();



    unsigned int auNodeStack[32];
    unsigned int auClipMask[32];
    unsigned int uNodeStackIdx = 0;


    auNodeStack[uNodeStackIdx] = 0;
    auClipMask[0] = 0x1F;
    ++uNodeStackIdx;

    while (uNodeStackIdx) {



        --uNodeStackIdx;

        Asura_DynamicBVH_Node<T> &xNode = m_pxTree[auNodeStack[uNodeStackIdx]];
        unsigned int uClipMask = auClipMask[uNodeStackIdx];





        if (uClipMask) {

            if (!Asura_Camera::IsAABBInFrustum(xNode.m_xAABB, uClipMask, uClipMask)) {


                continue;
            }
        }

        bool bIsLeaf = xNode.m_pxLeafObject != NULL;


        if (xNode.m_uVisibilityFrameStamp < uCurrentFrameStamp) {

            if (!Asura_Visibility_System::IsAABBVisible(xNode.m_xAABB, false, bIsLeaf)) { continue; }


            xNode.m_uVisibilityFrameStamp = uCurrentFrameStamp + Asura_Random::GetIntU(10, 20);
        }

        if (bIsLeaf) {

            xCBFunctor(*xNode.m_pxLeafObject);
        }
        else if (xNode.m_uLeftChild) {


            const unsigned int uLeftChild = xNode.m_uLeftChild;
            auNodeStack[uNodeStackIdx] = uLeftChild;
            auClipMask[uNodeStackIdx] = uClipMask;
            ++uNodeStackIdx;

            const unsigned int uRightChild = uLeftChild + 1;
            auNodeStack[uNodeStackIdx] = uRightChild;
            auClipMask[uNodeStackIdx] = uClipMask;
            ++uNodeStackIdx;
        }
    }
}
// match: 0x00D7DA40
template<typename T> void Asura_DynamicBVH<T>::RemoveObject(const T *tObject)
{






    for (unsigned int u = m_uNumberOfNodes; u-- > 0;)
    {
        Asura_DynamicBVH_Node<T> &xNode = m_pxTree[u];

        if (xNode.m_pxLeafObject == tObject)
        {

            xNode.m_pxLeafObject = NULL;


            xNode.m_uLeftChild = 0;


            break;
        }
    }
}
