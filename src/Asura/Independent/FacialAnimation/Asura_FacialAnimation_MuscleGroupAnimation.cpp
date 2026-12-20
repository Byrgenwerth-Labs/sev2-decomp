#include "Asura_FacialAnimation_MuscleGroupAnimation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x019BBB60
const unsigned int Asura_FacialAnimation_MuscleGroupAnimation::s_uChunkVersion = 1;








































































































































































// match: 0x013DE5D0
Asura_FacialAnimation_MuscleGroupAnimation::Asura_FacialAnimation_MuscleGroupAnimation()
    : m_uNumKeyFrames(0), m_pxKeyFrames(0)
{
}











// match: 0x013DE620
Asura_FacialAnimation_MuscleGroupAnimation::Asura_FacialAnimation_MuscleGroupAnimation(const unsigned int uHash, Asura_Chunk_Stream &xStream)
{
    ReadFromChunkStream(xStream);
}










// match: 0x013DE680
Asura_FacialAnimation_MuscleGroupAnimation::~Asura_FacialAnimation_MuscleGroupAnimation()
{
    delete[] m_pxKeyFrames;
}





















































































































































// match: 0x013DE6F0
bool Asura_FacialAnimation_MuscleGroupAnimation::CalculateWeightAndBalance(const float fTime, float &fWeight, float &fBalance) const
{
    const Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame *pxCurrentKeyFrame = m_pxKeyFrames;
    if (!pxCurrentKeyFrame) {
        return false;
    }

    if (pxCurrentKeyFrame->GetTime() > fTime) {
        return false;
    } else {
        fWeight = pxCurrentKeyFrame->GetWeight();
        fBalance = pxCurrentKeyFrame->GetBalance();
        const Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame *pxPreviousKeyFrame = 0;

        for (unsigned int u = 0; u < m_uNumKeyFrames; ++u, ++pxCurrentKeyFrame) {
            const float fKeyFrameTime = pxCurrentKeyFrame->GetTime();
            if (fKeyFrameTime >= fTime) {
                if (pxPreviousKeyFrame) {
                    const float fPreviousTime = pxPreviousKeyFrame->GetTime();
                    const float fParamteric = (fTime - fPreviousTime) / (fKeyFrameTime - fPreviousTime);
                    fWeight = Asura_Maths::Lerp(pxPreviousKeyFrame->GetWeight(), pxCurrentKeyFrame->GetWeight(), fParamteric);
                    fBalance = Asura_Maths::Lerp(pxPreviousKeyFrame->GetBalance(), pxCurrentKeyFrame->GetBalance(), fParamteric);
                }
                return true;
            } else {
                pxPreviousKeyFrame = pxCurrentKeyFrame;
            }
        }
        return true;
    }
}





























// match: 0x013DE980
// stop: match.exe does not resolve function-local static ?ucIgnore@?8? (scope 9) in default: { ASURA_ASSERTF(...); }; bytes and data CRC are exact
void Asura_FacialAnimation_MuscleGroupAnimation::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;


    xStream >> uVersion;

    switch (uVersion) {
    case 1:
        {



            xStream >> m_uNumKeyFrames;

            m_pxKeyFrames = new Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame[m_uNumKeyFrames];
            Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame *pxKeyFrame = m_pxKeyFrames;

            for (unsigned int u = 0; u < m_uNumKeyFrames; ++u, ++pxKeyFrame) {
                float fTime;
                float fWeight;
                float fBalance;
                xStream >> fTime;
                xStream >> fWeight;
                xStream >> fBalance;
                pxKeyFrame->Set(fTime, fWeight, fBalance);
            }
            break;
        }

    default:
        {



        ASURA_ASSERTF(false, "Unexpected chunk-version %d", uVersion);
        }
        break;
    }
}











// match: 0x013DECF0
void Asura_FacialAnimation_MuscleGroupAnimation::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const Asura_FacialAnimation_MuscleGroupAnimation_KeyFrame *pxKeyFrame = m_pxKeyFrames;
    xStream << s_uChunkVersion;
    xStream << m_uNumKeyFrames;

    for (unsigned int u = 0; u < m_uNumKeyFrames; ++u, ++pxKeyFrame) {
        const float fTime = pxKeyFrame->GetTime();
        const float fWeight = pxKeyFrame->GetWeight();
        const float fBalance = pxKeyFrame->GetBalance();
        xStream << fTime;
        xStream << fWeight;
        xStream << fBalance;
    }
}
