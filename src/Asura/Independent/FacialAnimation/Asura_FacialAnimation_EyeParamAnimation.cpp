#include "Asura_FacialAnimation_EyeParamAnimation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x019BB6A0
const unsigned int Asura_FacialAnimation_EyeParamAnimation::s_uChunkVersion = 1;

















// match: 0x013DB250
Asura_FacialAnimation_EyeParamAnimation::Asura_FacialAnimation_EyeParamAnimation()
    : m_uNumKeyFrames(0), m_pxKeyFrames(0)
{
}
// match: 0x013DB2A0
Asura_FacialAnimation_EyeParamAnimation::~Asura_FacialAnimation_EyeParamAnimation()
{
    delete[] m_pxKeyFrames;
}






















































































































// match: 0x013DB310
bool Asura_FacialAnimation_EyeParamAnimation::CalculateValue(const float fTime, float &fValue) const
{
    const Asura_FacialAnimation_EyeParamAnimation_KeyFrame *pxCurrentKeyFrame = m_pxKeyFrames;

    if (pxCurrentKeyFrame->GetTime() > fTime) {
        return false;
    } else {
        fValue = pxCurrentKeyFrame->GetValue();
        const Asura_FacialAnimation_EyeParamAnimation_KeyFrame *pxPreviousKeyFrame = 0;

        for (unsigned int u = 0; u < m_uNumKeyFrames; ++u, ++pxCurrentKeyFrame) {
            const float fKeyFrameTime = pxCurrentKeyFrame->GetTime();
            if (fKeyFrameTime >= fTime) {
                if (pxPreviousKeyFrame) {
                    const float fPreviousTime = pxPreviousKeyFrame->GetTime();
                    const float fParamteric = (fTime - fPreviousTime) / (fKeyFrameTime - fPreviousTime);
                    fValue = Asura_Maths::Lerp(pxPreviousKeyFrame->GetValue(), pxCurrentKeyFrame->GetValue(), fParamteric);
                }
                return true;
            } else {
                pxPreviousKeyFrame = pxCurrentKeyFrame;
            }
        }
        return true;
    }
}


















// match: 0x013DB500
// stop: match.exe does not resolve function-local static ?ucIgnore@?8? (scope 9) in default: { ASURA_ASSERTF(...); }; bytes and data CRC are exact
void Asura_FacialAnimation_EyeParamAnimation::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;


    xStream >> uVersion;

    switch (uVersion) {
    case 1:
        {



            xStream >> m_uNumKeyFrames;

            m_pxKeyFrames = new Asura_FacialAnimation_EyeParamAnimation_KeyFrame[m_uNumKeyFrames];
            Asura_FacialAnimation_EyeParamAnimation_KeyFrame *pxKeyFrame = m_pxKeyFrames;

            for (unsigned int u = 0; u < m_uNumKeyFrames; ++u, ++pxKeyFrame) {
                float fTime;
                float fValue;
                xStream >> fTime;
                xStream >> fValue;
                pxKeyFrame->Set(fTime, fValue);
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

// match: 0x013DB830
void Asura_FacialAnimation_EyeParamAnimation::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const Asura_FacialAnimation_EyeParamAnimation_KeyFrame *pxKeyFrame = m_pxKeyFrames;
    xStream << s_uChunkVersion;
    xStream << m_uNumKeyFrames;

    for (unsigned int u = 0; u < m_uNumKeyFrames; ++u, ++pxKeyFrame) {
        const float fTime = pxKeyFrame->GetTime();
        const float fValue = pxKeyFrame->GetValue();
        xStream << fTime;
        xStream << fValue;
    }
}
