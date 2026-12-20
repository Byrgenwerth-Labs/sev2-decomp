#include "Animation/IK/Asura_Animation_IK_Template_Chain_LOS.h"
#include "Animation/IK/Asura_Animation_IK_Chain_LOS.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Logfile.h"



















// match: 0x00BDE440
Asura_Animation_IK_Template_Chain_LOS::Asura_Animation_IK_Template_Chain_LOS()
    : m_xLocalLOSDirection(0.0f, 1.0f, 0.0f), m_iLockTargetFlag(0)
{
    m_bRootBoneMover = 1;
}

// match: 0x00BDE5F0
Asura_Animation_IK_Chain *Asura_Animation_IK_Template_Chain_LOS::CreateChainFromTemplate(Asura_Animation *pxAnim) const
{
    Asura_AVector3 xLosDir(m_xLocalLOSDirection);
    if (xLosDir.MagnitudeSquared() == 0.0f) {
        __Asura_OutputToDebugger("LOS chain with hash 0x%08X has invalid direction", GetHashID());
    } else {
        xLosDir.Normalise();
    }







    Asura_Animation_IK_Chain_LOS *pxChain = new Asura_Animation_IK_Chain_LOS(GetBoneArray(), GetTwistBoneArray(), xLosDir);
    pxChain->SetLockTargetAnimFlag(m_iLockTargetFlag);
    SetupChain(pxChain);
    return pxChain;
}









// match: 0x00BDE860
bool Asura_Animation_IK_Template_Chain_LOS::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReader(xStream);
    xReader.ReadAndCheckVersion(1u, 0xFFFFFFFFu);
    Asura_Animation_IK_Template_Chain::ReadFromChunkStream(xStream);
    xReader.Read<Asura_Vector_3>(0u, m_xLocalLOSDirection, Asura_Vector_3(0.0f, 1.0f, 0.0f));
    xReader.Read<int>(1u, m_iLockTargetFlag, 0);
    return true;
}
