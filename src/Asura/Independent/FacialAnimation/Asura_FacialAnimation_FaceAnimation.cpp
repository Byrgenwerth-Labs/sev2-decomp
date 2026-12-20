#include "Asura_FacialAnimation_FaceAnimation.h"
#include "Asura_FacialAnimation_MuscleGroupAnimation.h"
#include "Asura_FacialAnimation_EyeParamAnimation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x019BB90C
const unsigned int Asura_FacialAnimation_FaceAnimation::s_uChunkVersion = 2;




































































// match: 0x013DD020
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_FacialAnimation_MuscleGroupAnimation *Asura_FacialAnimation_FaceAnimation::CreateMuscleGroupAnimations(const unsigned int uNumMuscleGroups)
{
    delete[] m_pxMuscleGroupAnimations;

    m_uNumMuscleGroups = uNumMuscleGroups;
    m_pxMuscleGroupAnimations = new Asura_FacialAnimation_MuscleGroupAnimation[uNumMuscleGroups];

    return m_pxMuscleGroupAnimations;
}














// match: 0x013DD260
Asura_FacialAnimation_FaceAnimation::Asura_FacialAnimation_FaceAnimation()
    : m_uFaceTypeHash(0),
      m_fDuration(0.0f),
      m_uNumMuscleGroups(0),
      m_pxMuscleGroupAnimations(NULL),
      m_pxEyeParamAnimations(NULL)
{
}











// match: 0x013DD2E0
Asura_FacialAnimation_FaceAnimation::Asura_FacialAnimation_FaceAnimation(const unsigned int uHash, Asura_Chunk_Stream &xStream)
    : m_uFaceTypeHash(0),
      m_fDuration(0.0f),
      m_uNumMuscleGroups(0),
      m_pxMuscleGroupAnimations(NULL),
      m_pxEyeParamAnimations(NULL)
{
    ReadFromChunkStream(xStream);
}










// match: 0x013DD380
Asura_FacialAnimation_FaceAnimation::~Asura_FacialAnimation_FaceAnimation()
{
    delete[] m_pxMuscleGroupAnimations;
    delete[] m_pxEyeParamAnimations;
}


















































































































// match: 0x013DD530
bool Asura_FacialAnimation_FaceAnimation::Update(const float fTime, float *pfWeights, float *pfBalances, float *pfEyeValues) const
{
    if (fTime <= m_fDuration) {

        const Asura_FacialAnimation_MuscleGroupAnimation *pxMuscleGroupAnimation = m_pxMuscleGroupAnimations;

        for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u, ++pxMuscleGroupAnimation) {

            const float fAbsWeight = Asura_Maths::Abs(pfWeights[u]);
            const float fAbsBalance = Asura_Maths::Abs(pfBalances[u]);

            float fNewWeight;
            float fNewBalance;

            if (pxMuscleGroupAnimation->CalculateWeightAndBalance(fTime, fNewWeight, fNewBalance)) {


                if (Asura_Maths::Abs(fNewWeight) > fAbsWeight) {

                    pfWeights[u] = fNewWeight;
                }
                if (Asura_Maths::Abs(fNewBalance) > fAbsBalance) {

                    pfBalances[u] = fNewBalance;
                }
            }
        }
        if (pfEyeValues && m_pxEyeParamAnimations) {

            for (unsigned int i = 0; i < ASURA_FACIALANIMATION_EYE_NUMPARAM; ++i) {

                float fNewValue;
                if (m_pxEyeParamAnimations[i].CalculateValue(fTime, fNewValue)) {

                    if (i == ASURA_FACIALANIMATION_EYE_TARGETMIX || i == ASURA_FACIALANIMATION_EYE_SQUINT) {


                        if (Asura_Maths::Abs(fNewValue) < Asura_Maths::Abs(pfEyeValues[i])) {

                            pfEyeValues[i] = fNewValue;
                        }

                    } else {

                        if (Asura_Maths::Abs(fNewValue) > Asura_Maths::Abs(pfEyeValues[i])) {

                            pfEyeValues[i] = fNewValue;
                        }
                    }
                }
            }
        }
        return true;

    } else {

        return false;
    }
}










// match: 0x013DD860
void Asura_FacialAnimation_FaceAnimation::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion;

    xStream >> uVersion;

    switch (uVersion) {

    case 1: {

        xStream >> m_fDuration;
        xStream >> m_uNumMuscleGroups;

        CreateMuscleGroupAnimations(m_uNumMuscleGroups);

        for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u) {

            m_pxMuscleGroupAnimations[u].ReadFromChunkStream(xStream);
        }
        break;
    }

    case 2: {

        xStream >> m_fDuration;
        xStream >> m_uNumMuscleGroups;

        CreateMuscleGroupAnimations(m_uNumMuscleGroups);

        for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u) {

            m_pxMuscleGroupAnimations[u].ReadFromChunkStream(xStream);
        }

        int iNumEyeParam;

        xStream >> iNumEyeParam;
        if (iNumEyeParam) {


            ASURA_ASSERT(iNumEyeParam == ASURA_FACIALANIMATION_EYE_NUMPARAM, "Wrong number of animations for eye parameters");
            delete[] m_pxEyeParamAnimations;
            m_pxEyeParamAnimations = new Asura_FacialAnimation_EyeParamAnimation[ASURA_FACIALANIMATION_EYE_NUMPARAM];

            for (int i = 0; i < ASURA_FACIALANIMATION_EYE_NUMPARAM; ++i) {

                m_pxEyeParamAnimations[i].ReadFromChunkStream(xStream);
            }
        }

        break;
    }


    default: {

        ASURA_ASSERTF(false, "Unexpected chunk-version %d", uVersion);
        break;
    }
    }
}










// match: 0x013DDC50
void Asura_FacialAnimation_FaceAnimation::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << s_uChunkVersion;

    xStream << m_fDuration;
    xStream << m_uNumMuscleGroups;

    for (unsigned int u = 0; u < m_uNumMuscleGroups; ++u) {

        m_pxMuscleGroupAnimations[u].WriteToChunkStream(xStream);
    }

    if (m_pxEyeParamAnimations) {

        xStream << ASURA_FACIALANIMATION_EYE_NUMPARAM;
        for (int i = 0; i < ASURA_FACIALANIMATION_EYE_NUMPARAM; ++i) {

            m_pxEyeParamAnimations[i].WriteToChunkStream(xStream);
        }

    } else {

        xStream << 0;
    }
}
