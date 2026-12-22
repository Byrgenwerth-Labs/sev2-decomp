#include "Animation/IK/Asura_Animation_IK_Template.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/IK/Asura_Animation_IK_Chain.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Animation/IK/Asura_Animation_IK_Template_Chain.h"
#include "Animation/IK/Asura_Animation_IK_Template_Chain_LOS.h"
#include "Animation/IK/Asura_Animation_IK_Template_Chain_MarkerPoint.h"
#include "Animation/IK/Asura_Animation_IK_Template_Chain_Tail.h"
#include "Animation/IK/Asura_Animation_IK_Template_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Hash.h"
















// match: 0x00BDCFC0
Asura_Animation_IK_Template::Asura_Animation_IK_Template(const char *szName)
    : m_xName(szName), m_uNumIKChains(0), m_ppxIKChains(NULL), m_uSkinID(0)
{
    m_uHashID = Asura_GetHashID(szName);
    Asura_Animation_IK_Template_System::AddTemplateToTree(*this);
}
// match: 0x00BDD070
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_Animation_IK_Template::~Asura_Animation_IK_Template() {
    for (unsigned int i = 0; i < m_uNumIKChains; i++) {
        delete m_ppxIKChains[i];
    }

    delete[] m_ppxIKChains;

    Asura_Animation_IK_Template_System::RemoveTemplateFromTree(*this);
}

// match: 0x00BDD190
void Asura_Animation_IK_Template::SetupIKSolver(Asura_Animation_IK_Solver *pxSolver, Asura_Animation *pxAnim) const
{
    for (unsigned int i = 0; i < m_uNumIKChains; i++) {

        Asura_Animation_IK_Chain *pxChain = m_ppxIKChains[i]->CreateChainFromTemplate(pxAnim);
        ASURA_ASSERT(pxChain, "");
        if (pxChain != NULL) {

            pxChain->SetOwnedBySolver(true);
            const Asura_Hierarchy_Skin *pxSkin = (pxAnim != NULL) ? pxAnim->GetSkin(0) : NULL;
            pxChain->SetAxesFromRestPose((pxSkin != NULL) ? pxSkin->BoneRestPose : NULL);
            pxSolver->AddChain(*pxChain, m_ppxIKChains[i]->GetHashID());
        }
    }
}

// match: 0x00BDD400
bool Asura_Animation_IK_Template::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    int iVersion;
    xStream >> iVersion;

    if (iVersion > 0) {

        ASURA_ASSERTF(0, "Unrecognised chunk version %d for IK template", iVersion);
        return false;
    }
    xStream >> m_uSkinID;
    xStream >> m_uNumIKChains;
    m_ppxIKChains = (m_uNumIKChains != 0) ? new Asura_Animation_IK_Template_Chain *[m_uNumIKChains] : NULL;


    bool bOkay = true;
    for (unsigned int i = 0; i < m_uNumIKChains; i++) {

        if (bOkay) {



            int iType; xStream >> iType;

            switch (iType) {

            case ASURA_IKCHAIN_LOS:
                m_ppxIKChains[i] = new Asura_Animation_IK_Template_Chain_LOS();
                break;

            case ASURA_IKCHAIN_MARKERPOINT:
                m_ppxIKChains[i] = new Asura_Animation_IK_Template_Chain_MarkerPoint();
                break;

            case ASURA_IKCHAIN_TAIL:
                m_ppxIKChains[i] = new Asura_Animation_IK_Template_Chain_Tail();
                break;

            default:
                ASURA_ASSERTF(0, "Unrecognised IK chain type %d", iType);
                m_ppxIKChains[i] = NULL;
                bOkay = false;
                continue;
            }

            bOkay &= m_ppxIKChains[i]->ReadFromChunkStream(xStream);

        } else {


            m_ppxIKChains[i] = NULL;
        }
    }
    return bOkay;
}
