#include "Asura_EffectVolume_EntityParameters.h"
#include "Asura_EffectVolume_Effect.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Volume/Asura_Volume_Cuboid.h"
#include "Volume/Asura_Volume_Sphere.h"
#include "Volume/Asura_Volume_Cylinder.h"


























// data: 0x0195A1D8
const unsigned int Asura_EffectVolume_EntityParameters::s_uChunkVersion = 2;

// match: 0x00E975D0
Asura_EffectVolume_EntityParameters::Asura_EffectVolume_EntityParameters()
    : m_fFadeInDuration(0.0f),
      m_fFadeOutDuration(0.0f),
      m_uPriority(5),
      m_uNumEffects(0),
      m_pxEffects(NULL)
{
    m_pxVolumeGroup = new Asura_VolumeGroup;
    m_pxTransitionVolumeGroup = new Asura_VolumeGroup;
}

// match: 0x00E97740
Asura_EffectVolume_EntityParameters::~Asura_EffectVolume_EntityParameters()
{
    if (m_pxVolumeGroup) {

        delete m_pxVolumeGroup;
        m_pxVolumeGroup = NULL;
    }

    if (m_pxTransitionVolumeGroup) {

        delete m_pxTransitionVolumeGroup;
        m_pxTransitionVolumeGroup = NULL;
    }

    RemoveAllEffects();
}

// match: 0x00E97890
void Asura_EffectVolume_EntityParameters::Clear()
{
    m_pxVolumeGroup->Clear();
    m_pxTransitionVolumeGroup->Clear();
    RemoveAllEffects();
}

// match: 0x00E97900
bool Asura_EffectVolume_EntityParameters::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Clear();

    unsigned int uVersion;

    xStream >> uVersion;
    if (uVersion > s_uChunkVersion) {

        ASURA_ASSERT(false, "Unexpected EffectVolume_EntityParameters chunk version");
        return false;
    }

    xStream >> m_fFadeInDuration;
    xStream >> m_fFadeOutDuration;
    xStream >> m_uPriority;

    xStream >> m_uNumEffects;

    if (m_uNumEffects != 0) {


        m_pxEffects = new Asura_EffectVolume_Effect *[m_uNumEffects];

        for (unsigned int u = 0; u < m_uNumEffects; ++u) {

            m_pxEffects[u] = NULL;

            unsigned int uType;
            xStream >> uType;

            switch (uType) {

            case ASURA_EFFECTVOLUME_EFFECT_FOG: {

                m_pxEffects[u] = new Asura_EffectVolume_Effect_Fog;
                break;
            }


            case ASURA_EFFECTVOLUME_EFFECT_FSFX: {

                m_pxEffects[u] = new Asura_EffectVolume_Effect_FSFX;
                break;
            }



            case ASURA_EFFECTVOLUME_EFFECT_HDRBLOOM: {

                m_pxEffects[u] = new Asura_EffectVolume_Effect_HDRBloom;
                break;
            }


            case ASURA_EFFECTVOLUME_EFFECT_WEATHER: {

                m_pxEffects[u] = new Asura_EffectVolume_Effect_Weather;
                break;
            }

            case ASURA_EFFECTVOLUME_EFFECT_SHELTER: {

                m_pxEffects[u] = new Asura_EffectVolume_Effect_Shelter;
                break;
            }

            case ASURA_EFFECTVOLUME_EFFECT_PFX: {

                m_pxEffects[u] = new Asura_EffectVolume_Effect_PFX;
                break;
            }

            default: {

                ASURA_ASSERT(false, "Cannot reach this code! Asura_EffectVolume_EntityParameters::ReadFromChunkStream.");
                break;
            }
            }
            if (m_pxEffects[u]) {

                bool bSuccess = m_pxEffects[u]->ReadFromChunkStream(xStream);


                if (!bSuccess) {

                    return false;
                }
            }
        }
    }

    if (uVersion == 1) {

        unsigned int m_uNumTransitionVolumes;
        xStream >> m_uNumTransitionVolumes;
    }

    if (uVersion >= 2) {

        m_pxTransitionVolumeGroup->ReadFromChunkStream(xStream);
    }

    m_pxVolumeGroup->ReadFromChunkStream(xStream);

    return true;
}

// match: 0x00E98450
void Asura_EffectVolume_EntityParameters::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;

    xStream << m_fFadeInDuration;
    xStream << m_fFadeOutDuration;
    xStream << m_uPriority;
    xStream << m_uNumEffects;

    for (unsigned int u = 0; u < m_uNumEffects; ++u) {

        unsigned int uType = m_pxEffects[u]->GetEffectTypeHash();
        xStream << uType;
        m_pxEffects[u]->WriteToChunkStream(xStream);
    }

    m_pxTransitionVolumeGroup->WriteToChunkStream(xStream, false, NULL);
    m_pxVolumeGroup->WriteToChunkStream(xStream, false, NULL);
}












































// match: 0x00E985F0
void Asura_EffectVolume_EntityParameters::AddNewEffect(Asura_EffectVolume_Effect *pxNewEffect)
{

    ++m_uNumEffects;


    Asura_EffectVolume_Effect **pxNewList = new Asura_EffectVolume_Effect *[m_uNumEffects];


    for (unsigned int u = 0; u < m_uNumEffects - 1; ++u) {

        pxNewList[u] = m_pxEffects[u];
    }


    pxNewList[m_uNumEffects - 1] = pxNewEffect;



    if (m_pxEffects) {

        delete[] m_pxEffects;
    }

    m_pxEffects = pxNewList;
}

// match: 0x00E98730
void Asura_EffectVolume_EntityParameters::RemoveEffect(unsigned int uNumOfEffectToRemove)
{
    if (uNumOfEffectToRemove >= m_uNumEffects) {

        ASURA_ASSERT(false, "");
        return;
    }

    if (m_uNumEffects == 1) {

        RemoveAllEffects();
    }
    else {


        Asura_EffectVolume_Effect **pxNewList = new Asura_EffectVolume_Effect *[m_uNumEffects - 1];


        unsigned int uCurrent = 0;
        for (unsigned int u = 0; u < m_uNumEffects; ++u) {


            if (u == uNumOfEffectToRemove) {

                delete m_pxEffects[u];
                m_pxEffects[u] = NULL;
            }
            else {

                pxNewList[uCurrent] = m_pxEffects[u];
                ++uCurrent;
            }
        }


        delete[] m_pxEffects;

        m_pxEffects = pxNewList;

        --m_uNumEffects;
    }
}

// match: 0x00E98990
Asura_EffectVolume_Effect *Asura_EffectVolume_EntityParameters::GetEffect(unsigned int uNumOfEffectToGet)
{
    if (uNumOfEffectToGet >= m_uNumEffects) {

        ASURA_ASSERT(false, "");
        return NULL;
    }
    else {

        return m_pxEffects[uNumOfEffectToGet];
    }
}

// match: 0x00E98A60
void Asura_EffectVolume_EntityParameters::RemoveAllEffects()
{
    if (m_pxEffects) {

        for (unsigned int u = 0; u < m_uNumEffects; ++u) {

            delete m_pxEffects[u];
            m_pxEffects[u] = NULL;
        }
        delete[] m_pxEffects;
        m_pxEffects = NULL;
    }
    m_uNumEffects = 0;
}
// match: 0x00E98BA0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
float Asura_EffectVolume_EntityParameters::CalculateStrengthFromTransitionVolume(const Asura_Vector_3 &xPosition) const
{
    float fStrength = 0.0f;

    unsigned int uNumOfVolumes = m_pxTransitionVolumeGroup->GetNumberOfVolumes();

    for (unsigned int uIndex = 0; uIndex < uNumOfVolumes; ++uIndex) {

        Asura_Volume *pxVolume = m_pxTransitionVolumeGroup->GetVolume(uIndex);

        switch (pxVolume->GetClassification()) {

        case ASURA_VOLUME_CLASSIFICATION_CUBOID: {

            Asura_Volume_Cuboid *pxCuboid = static_cast<Asura_Volume_Cuboid *>(pxVolume);

            Asura_Bounding_Box *pxBB = pxCuboid->GetVolumeBox();
            Asura_Quat *pxOri = pxCuboid->GetVolumeOrient();

            Asura_Vector_3 xPoint;


            if (pxOri->w == 1.0f) {

                xPoint = xPosition;
            }
            else {




                Asura_Vector_3 xCentre = pxBB->CalculateCentre();
                Asura_Vector_3 xRelative = xPosition - xCentre;


                Asura_Quat xOrientInverse = *pxOri;
                xOrientInverse.Invert();
                xRelative = xOrientInverse.RotateVector(xRelative);

                xPoint = xRelative + xCentre;
            }

            if (pxBB->Contains(xPoint)) {

                float fMaxZ = pxBB->GetMax().z;
                float fMinZ = pxBB->GetMin().z;

                float fLength = fMaxZ - fMinZ;

                if (fLength > 0.0f) {

                    float fStr = (xPoint.z - fMinZ) / fLength;

                    if (fStr <= 1.0f && fStr > fStrength) {

                        fStrength = fStr;
                    }
                }
            }

            break;
        }
        case ASURA_VOLUME_CLASSIFICATION_SPHERE: {

            Asura_Volume_Sphere *pxSphere = static_cast<Asura_Volume_Sphere *>(pxVolume);

            Asura_Vector_3 *pxPosition = pxSphere->GetPositionPtr();
            float fRadius = *pxSphere->GetRadiusPtr();

            if (fRadius > 0.0f) {

                float fRadiusSqr = fRadius * fRadius;
                float fToSqr = (*pxPosition - xPosition).MagnitudeSquared();

                float fStr = 1.0f - fToSqr / fRadiusSqr;

                if (fStr <= 1.0f && fStr > fStrength) {

                    fStrength = fStr;
                }
            }

            break;
        }
        case ASURA_VOLUME_CLASSIFICATION_CYLINDER: {

            Asura_Volume_Cylinder *pxCylinder = static_cast<Asura_Volume_Cylinder *>(pxVolume);

            Asura_Vector_3 *pxPosition = pxCylinder->GetPositionPtr();
            float *pfRadius = pxCylinder->GetRadiusPtr();
            float *pfHeight = pxCylinder->GetHeightPtr();
            Asura_Quat *pfOri = pxCylinder->GetVolumeOrient();

            Asura_Vector_3 xLoc;


            if (pfOri->w == 1.0f) {

                xLoc = xPosition;
            }
            else {


                Asura_Vector_3 xRelative = xPosition - *pxPosition;


                Asura_Quat xOrientInverse = *pfOri;
                xOrientInverse.Invert();
                xRelative = xOrientInverse.RotateVector(xRelative);

                xLoc = xRelative + *pxPosition;
            }


            // RULE-EXCEPTION: R35, braces on the height tests change the scope of the assertion static.
            if (xLoc.y > pxPosition->y) return 0.0f;
            if (xLoc.y < pxPosition->y - *pfHeight) return 0.0f;

            const float fRadiusSqr = *pfRadius * *pfRadius;
            Asura_Vector_3 xToSqr = *pxPosition - xLoc;
            xToSqr.y = 0.0f;
            const float fToSqr = xToSqr.MagnitudeSquared();

            if (fToSqr < fRadiusSqr && fRadiusSqr != 0.0f) {

                float fStr = 1.0f - fToSqr / fRadiusSqr;

                if (fStr <= 1.0f && fStr > fStrength) {

                    fStrength = fStr;
                }
            }

            break;
        }
        default: {

            ASURA_ASSERT(false, "Strange type of Asura_Volume");
            break;
        }
        }
    }

    return fStrength;
}
