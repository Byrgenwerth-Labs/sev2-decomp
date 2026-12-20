#include "Animation/IK/Asura_Animation_IK_Chain_MarkerPoint.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/IK/Asura_Animation_IK_Link.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Interface/Asura_CommandConsole.h"

// data: 0x01A4362C
static bool g_bRenderDebugInfo = false;

















// match: 0x00BD6F30
void Asura_Animation_IK_Chain_MarkerPoint::AddConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Animation.IK.RenderMPDebugInfo", &g_bRenderDebugInfo);
}












// match: 0x00BD6F90
Asura_Animation_IK_Chain_MarkerPoint::Asura_Animation_IK_Chain_MarkerPoint(const unsigned int uNumBones, const unsigned int uMarkerPointHash, Asura_Animation *pxAnim, bool bUseOri)
    : PARENT(uNumBones), m_uMarkerPointHash(uMarkerPointHash), m_pxAnim(pxAnim), m_bUseOri(bUseOri), m_iAttachmentID(-1), m_bAddOriOffset(false)
{
}






// match: 0x00BD70C0
Asura_Animation_IK_Chain_MarkerPoint::Asura_Animation_IK_Chain_MarkerPoint(const int *piBoneIDs, const int *piTwistBoneIDs, const unsigned int uMarkerPointHash, Asura_Animation *pxAnim, bool bUseOri)
    : PARENT(piBoneIDs, piTwistBoneIDs), m_uMarkerPointHash(uMarkerPointHash), m_pxAnim(pxAnim), m_bUseOri(bUseOri), m_iAttachmentID(-1), m_bAddOriOffset(false)
{
}

// match: 0x00BD7190
Asura_Animation_IK_Chain_MarkerPoint::~Asura_Animation_IK_Chain_MarkerPoint()
{
}

// match: 0x00BD71F0
void Asura_Animation_IK_Chain_MarkerPoint::SetMatrixOffset(const Asura_Matrix_3x3 &xOriOffset)
{
    m_bAddOriOffset = true;
    m_xOriOffset = xOriOffset;
}
// match: 0x00BD7260
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Animation_IK_Chain_MarkerPoint::CalculateTarget() {
    Asura_Vector_3 xPos;
    Asura_Matrix_3x3 xOri;
    if (m_pxAnim == NULL) {

        ASURA_ASSERT(false, "No anim for getting marker point location.");
        return false;
    }

    bool bOK = m_pxAnim->GetMarkerLocationFromHash(m_uMarkerPointHash, &xPos, &xOri, true, m_iAttachmentID);
    if (bOK) {

        if (m_bAddOriOffset) {

            xOri = xOri * m_xOriOffset;
        }

        m_xTargetPosition = xPos;
        if (m_bUseOri) {

            Asura_Quat xInvEndOri = m_pxLastLink->GetAnimQuat();
            xInvEndOri.Invert();
            m_xTargetOrientationDelta = Asura_Quat(xOri) * xInvEndOri;
        }

        if (g_bRenderDebugInfo) {

            Asura_DebugLineRender::AddLine(m_xTargetPosition - Asura_AVector3(0.1f, 0.0f, 0.0f), m_xTargetPosition + Asura_AVector3(0.1f, 0.0f, 0.0f), 0xFF00FF00);
            Asura_DebugLineRender::AddLine(m_xTargetPosition - Asura_AVector3(0.0f, 0.1f, 0.0f), m_xTargetPosition + Asura_AVector3(0.0f, 0.1f, 0.0f), 0xFF00FF00);
            Asura_DebugLineRender::AddLine(m_xTargetPosition - Asura_AVector3(0.0f, 0.0f, 0.1f), m_xTargetPosition + Asura_AVector3(0.0f, 0.0f, 0.1f), 0xFF00FF00);
        }
    }

    return bOK;
}
