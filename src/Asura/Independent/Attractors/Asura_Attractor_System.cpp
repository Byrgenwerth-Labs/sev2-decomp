#include "Attractors/Asura_Attractor_System.h"
#include "Entity/Attractors/Asura_ServerEntity_AttractorController.h"
#include "Network/Asura_Message.h"

// data: 0x01E5CB24
Asura_Attractor_Handler *Asura_Attractor_Handler::s_pxHandlerForCallback = NULL;























// match: 0x013B4270
// Asura_Attractor_Handler::Asura_Attractor_Handler
Asura_Attractor_Handler::Asura_Attractor_Handler() : m_xAttractorList(5, true)
{
    m_iNumCompiledAttractors = 0;
    m_pxCompiledAttractors = NULL;
    m_iNumRelativeAttractors = 0;
    m_pxRelativeAttractors = NULL;
    m_uNumLinks = 0u;
    m_puLinks = NULL;
}
// match: 0x013B4330
// Asura_Attractor_Handler::~Asura_Attractor_Handler
Asura_Attractor_Handler::~Asura_Attractor_Handler()
{
    DestroyTree();
}
// match: 0x013B4390
void Asura_Attractor_Handler::Reset()
{
    DestroyTree();
}


// match: 0x013B43E0
void Asura_Attractor_Handler::DestroyTree()
{
    if (m_iNumCompiledAttractors == 0 && m_iNumRelativeAttractors == 0) {

        return;
    }



    delete[] m_pxCompiledAttractors;
    m_pxCompiledAttractors = NULL;
    m_iNumCompiledAttractors = 0;

    delete[] m_pxRelativeAttractors;
    m_pxRelativeAttractors = NULL;
    m_iNumRelativeAttractors = 0;

    delete[] m_puLinks;
    m_puLinks = NULL;
    m_uNumLinks = 0u;



    m_xAttractorList.Clear();

    m_xAttractorTree.DeleteNodes();
}




// data: 0x01E5CB1C
static float g_fLOSDistance;
// data: 0x01E5CB30
static Asura_Vector_3 g_xLOSPos;
static Asura_Vector_3 g_xLOSDir; // data: 0x01E5CB3C

// match: 0x013B4640
void Asura_Attractor_Handler::CollectAttractors(const Asura_Vector_3 &xPos, const Asura_Vector_3 &xDir, const float fMinDistance, const float fMaxDistance, void (__cdecl *pfnCallback)(void *, const Asura_Attractor_Compiled *const), void *pCallbackData, bool bIncludeInactive)
{

    if (m_iNumCompiledAttractors == 0 && m_iNumRelativeAttractors == 0) {

        return;
    }

    m_pfnCallback = pfnCallback;
    m_pCallbackData = pCallbackData;

    g_xLOSDir = xDir;
    float fDist = g_fLOSDistance = fMaxDistance - fMinDistance;

    g_xLOSPos = xPos + g_xLOSDir * fMinDistance;


    s_pxHandlerForCallback = this;
    if (!bIncludeInactive) {

        m_xAttractorTree.TestTreeWithRay(g_xLOSPos, g_xLOSDir, &fDist, CollectAttractorsCallback, 0);

    } else {

        m_xAttractorTree.TestTreeWithRay(g_xLOSPos, g_xLOSDir, &fDist, CollectAllAttractorsCallback, 0);
    }
    s_pxHandlerForCallback = NULL;


    Asura_Attractor_EntityRelative *pxAttractor = m_pxRelativeAttractors;
    for (int i = 0; i < m_iNumRelativeAttractors; ++i, ++pxAttractor) {

        if (!pxAttractor->IsActive() && !bIncludeInactive) continue;
        if (!pxAttractor->UpdatePosition()) continue;

        if (pxAttractor->LOSTest(g_xLOSPos, g_xLOSDir, g_fLOSDistance)) {

            m_pfnCallback(m_pCallbackData, pxAttractor);
        }
    }
}


// match: 0x013B49C0
void Asura_Attractor_Handler::CollectAttractors(const Asura_Bounding_Box &xBB, void (__cdecl *pfnCallback)(void *, const Asura_Attractor_Compiled *const), void *pCallbackData)
{
    if (m_iNumCompiledAttractors == 0 && m_iNumRelativeAttractors == 0) {

        return;
    }

    m_pfnCallback = pfnCallback;
    m_pCallbackData = pCallbackData;


    s_pxHandlerForCallback = this;
    m_xAttractorTree.TestTreeWithBB(xBB, CollectAttractorsBBCallback, 0);
    s_pxHandlerForCallback = NULL;


    Asura_Attractor_EntityRelative *pxAttractor = m_pxRelativeAttractors;
    for (int i = 0; i < m_iNumRelativeAttractors; ++i, ++pxAttractor) {

        if (!pxAttractor->IsActive()) continue;
        if (!pxAttractor->UpdatePosition()) continue;

        if (pxAttractor->CouldIntersect(xBB)) {

            m_pfnCallback(m_pCallbackData, pxAttractor);
        }
    }
}

// match: 0x013B4B10
void Asura_Attractor_Handler::CollectAttractorsCallback(const unsigned int uIndex)
{
    ASURA_ASSERT(s_pxHandlerForCallback, "");

    const Asura_Attractor_Compiled *const pxAttractor = &s_pxHandlerForCallback->m_pxCompiledAttractors[uIndex];
    if (!pxAttractor->IsActive()) return;
    if (pxAttractor->LOSTest(g_xLOSPos, g_xLOSDir, g_fLOSDistance)) {

        s_pxHandlerForCallback->m_pfnCallback(s_pxHandlerForCallback->m_pCallbackData, pxAttractor);
    }
}
// match: 0x013B4C40
void Asura_Attractor_Handler::CollectAllAttractorsCallback(const unsigned int uIndex)
{
    ASURA_ASSERT(s_pxHandlerForCallback, "");

    const Asura_Attractor_Compiled *const pxAttractor = &s_pxHandlerForCallback->m_pxCompiledAttractors[uIndex];


    if (pxAttractor->LOSTest(g_xLOSPos, g_xLOSDir, g_fLOSDistance)) {

        s_pxHandlerForCallback->m_pfnCallback(s_pxHandlerForCallback->m_pCallbackData, pxAttractor);
    }
}
// match: 0x013B4D50
void Asura_Attractor_Handler::CollectAttractorsBBCallback(const unsigned int uIndex) {
    ASURA_ASSERT(s_pxHandlerForCallback, "");

    const Asura_Attractor_Compiled *const pxAttractor = &s_pxHandlerForCallback->m_pxCompiledAttractors[uIndex];
    if (!pxAttractor->IsActive()) return;



    s_pxHandlerForCallback->m_pfnCallback(s_pxHandlerForCallback->m_pCallbackData, pxAttractor);

}
















// data: 0x01E5CB20
Asura_Attractor_System *Asura_Attractor_System::s_pxInstance = NULL;

// match: 0x013B4E50
Asura_Attractor_System *Asura_Attractor_System::Initialise()
{
    s_pxInstance = new Asura_Attractor_System;
    return s_pxInstance;
}

// match: 0x013B4F60
void Asura_Attractor_System::Shutdown()
{
    delete s_pxInstance;
    s_pxInstance = NULL;
}

// match: 0x013B50C0
void Asura_Attractor_System::Reset()
{

    s_pxInstance->m_xHandler.Reset();
}


// match: 0x013B5110
void Asura_Attractor_System::CollectAttractors(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOrient, const float fMinDistance, const float fMaxDistance, void (__cdecl *pfnCallback)(void *, const Asura_Attractor_Compiled *const), void *pCallbackData, bool bIncludeInactive)
{
    Asura_Vector_3 xDir(xOrient.e13, xOrient.e23, xOrient.e33);

    CollectAttractors(xPos, xDir, fMinDistance, fMaxDistance, pfnCallback, pCallbackData, bIncludeInactive);
}
// match: 0x013B5200
void Asura_Attractor_System::CollectAttractors(const Asura_Vector_3 &xPos, const Asura_Vector_3 &xDir, const float fMinDistance, const float fMaxDistance, void (__cdecl *pfnCallback)(void *, const Asura_Attractor_Compiled *const), void *pCallbackData, bool bIncludeInactive)
{

    GetCurrentHandler().CollectAttractors(xPos, xDir, fMinDistance, fMaxDistance, pfnCallback, pCallbackData, bIncludeInactive);
}

// match: 0x013B5290
void Asura_Attractor_System::CollectAttractors(const Asura_Bounding_Box &xBB, void (__cdecl *pfnCallback)(void *, const Asura_Attractor_Compiled *const), void *pCallbackData)
{

    GetCurrentHandler().CollectAttractors(xBB, pfnCallback, pCallbackData);
}
// match: 0x013B5300
void Asura_Attractor_System::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {

    case ASURA_MSG_ATTRACTOR_FLAGS:
        {
            const Asura_Message_AttractorFlags *pxData = static_cast<const Asura_Message_AttractorFlags *>(pxMessage->GetData());
            const unsigned int *puAttractorID = static_cast<const unsigned int *>(static_cast<const void *>(pxData + 1));


            Asura_Attractor_Handler *pxHandler = &GetCurrentHandler();

            if (!pxHandler) {

                ASURA_ASSERT(pxHandler, "Failed to get attractor (env hook) handler");
                return;
            }

            for (unsigned int i = 0; i < pxData->m_uNumAttractorIDs; ++i, ++puAttractorID) {

                Asura_Attractor_Compiled *pxAttractor = GetCurrentHandler().GetAttractorByID(*puAttractorID);
                if (pxAttractor) {

                    unsigned int uFlags = pxAttractor->GetFlags();
                    uFlags &= ~pxData->m_uFlagsToSet;
                    uFlags |= pxData->m_uFlags & pxData->m_uFlagsToSet;
                    pxAttractor->SetFlags(uFlags);
                }
            }

            return;
        }

    case ASURA_MSG_SET_ATTRACTOR_LINKS:
        {   const Asura_Message_AttractorSetLinks *pxData = static_cast<const Asura_Message_AttractorSetLinks *>(pxMessage->GetData());
            const unsigned int *puAttractorID = static_cast<const unsigned int *>(static_cast<const void *>(pxData + 1));


            Asura_Attractor_Handler *pxHandler = &GetCurrentHandler();

            if (!pxHandler) {

                ASURA_ASSERT(pxHandler, "Failed to get attractor (env hook) handler");
                return;
            }

            Asura_Attractor_Compiled *pxAttractor = GetCurrentHandler().GetAttractorByID(pxData->m_uAttractorID);
            if (pxAttractor) {

                if (pxData->m_uNumAttractorLinkIDs == 0u) {

                    pxAttractor->SetLinks(0u, NULL);

                } else {

                    unsigned int *puLinks = new unsigned int[pxData->m_uNumAttractorLinkIDs];


                    for (unsigned int i = 0; i < pxData->m_uNumAttractorLinkIDs; ++i, ++puAttractorID) {

                        puLinks[i] = *puAttractorID;
                    }
                    pxAttractor->SetLinks(pxData->m_uNumAttractorLinkIDs, puLinks);
                }
            }
            return;
        }

    default:
        ASURA_ASSERT(0, "Unexpected message.");
        break;
    }
}
