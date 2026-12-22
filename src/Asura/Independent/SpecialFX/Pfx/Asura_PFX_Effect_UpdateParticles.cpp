#include "SpecialFX/Pfx/Asura_PFX_Effect.h"

#include "Core/Asura_Spline.h"
#include "SpecialFX/Asura_PerlinNoise_System.h"
#include "SpecialFX/Asura_SimplexNoise_System.h"
#include "SpecialFX/Pfx/Asura_PFX_Classes.h"
#include "SpecialFX/Pfx/Asura_PFX_Templates.h"

// data: 0x01BEE6BC
static bool g_bUseSimplexNoise = false;

// data: 0x01A3061C
static float dbg_fFadeThreshold = 0.999f;

// data: 0x01A30620
static float dbg_fParallelCheckEpsilon = 0.000001f;











// data: 0x01BEE6C8
Asura_Vector_3 Asura_PFX_Effect::s_xGravityDirection(0.0f, 1.0f, 0.0f);












// match: 0x011F4430
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_PFX_Effect::UpdateParticles(Asura_PFX_Particle *pxParticles, unsigned int uNumParticles, const Asura_PFX_Source_Template *pxSourceTemplate, bool bUseCollisionPlane, const Asura_Vector_3 &xCollisionPosition, const Asura_Vector_3 &xCollisionDirection, bool bUsePointGravity, const Asura_Vector_3 &xGravityPosition, const Asura_Vector_3 &xAffectorVelocity, float fSizeScale, float fTimeSlice, float fTurbulencePhase, const Asura_PFX_Particle_Template *pxPcleTemp, const Asura_Spline<Asura_Vector_3> *pxSpline)
{
    if (uNumParticles == 0) { return; }

    if (pxPcleTemp && pxPcleTemp->m_bLooped)
        return;

    ASURA_ASSERT(pxParticles, "No particles");
    ASURA_ASSERT(pxSourceTemplate, "No source template");

    if (pxSourceTemplate->m_bUseTimeScale)
    {
        fTimeSlice *= pxSourceTemplate->m_fTimeScale;
    }

    if (pxSpline)
    {
        if (fTimeSlice > 0.0f)
        {
            for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
            {
                Asura_PFX_Particle &xParticle = pxParticles[uParticle];
                const float fSpeed = xParticle.m_xVelocity.Magnitude();
                const float fAge = pxPcleTemp->GetLifetimeFromSeed(xParticle.m_fSeed) * xParticle.m_fAge;
                const float fDistance = fAge * fSpeed;
                Asura_Vector_3 xOldPosition(xParticle.m_xPosition);
                pxSpline->GetPositionFromDistance(fDistance, xParticle.m_xPosition);
                Asura_Vector_3 xDiff = xParticle.m_xPosition - xOldPosition;
                if (xDiff.MagnitudeSquared() > 0.0f)
                {
                    xParticle.m_xVelocity = xDiff;
                    xParticle.m_xVelocity.Normalise();
                    xParticle.m_xVelocity *= fSpeed;
                }
                else
                {
                    xParticle.m_fAge = 1.0f;
                }
            }
        }
        return;
    }

    for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
    {
        Asura_PFX_Particle *pxParticle = &pxParticles[uParticle];
        pxParticle->m_xPosition += pxParticle->m_xVelocity * fTimeSlice;
    }

    if (bUseCollisionPlane)
    {
        for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
        {
            Asura_PFX_Particle *pxParticle = &pxParticles[uParticle];
            const float fPenetration = (pxParticle->m_xPosition - xCollisionPosition) * xCollisionDirection;
            if (fPenetration < 0.0f)
            {
                pxParticle->m_xPosition -= xCollisionDirection * (2.0f * fPenetration);

                const float fDotProd = pxParticle->m_xVelocity * xCollisionDirection;
                if (fDotProd < 0.0f)
                {
                    const float fElasticity = pxSourceTemplate->m_fParticleBounce + 1.0f;
                    pxParticle->m_xVelocity -= xCollisionDirection * (fElasticity * fDotProd);
                }

                Asura_Vector_3 xDirectionOnFloor = pxParticle->m_xVelocity - xCollisionDirection * fDotProd;
                pxParticle->m_xVelocity -= xDirectionOnFloor * pxSourceTemplate->m_fParticleFriction * fTimeSlice;
            }
        }
    }

    if (bUsePointGravity)
    {
        for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
        {
            Asura_PFX_Particle *pxParticle = &pxParticles[uParticle];
            Asura_Vector_3 xDirection = xGravityPosition - pxParticle->m_xPosition;
            const float fDistance = xDirection.Magnitude();
            const float fMag = (fDistance > 0.0f) ? (fTimeSlice / fDistance) : 0.0f;
            pxParticle->m_xVelocity += xDirection * (pxSourceTemplate->m_xGravityStrength.GetValueAtTime(pxParticle->m_fAge) * fMag);
        }
    }
    else if (pxSourceTemplate->m_bDirectionalGravity)
    {
        Asura_Vector_3 xTemplateGravity(pxSourceTemplate->m_xGravityVector);
        Asura_Vector_3 xWorldGravity(s_xGravityDirection);
        Asura_Quat xTransform;
        xTransform.RotationFromAToB(xTemplateGravity, xWorldGravity);
        Asura_Vector_3 xGravityVector = xTransform.RotateVector(xTemplateGravity);
        for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
        {
            Asura_PFX_Particle *pxParticle = &pxParticles[uParticle];
            pxParticle->m_xVelocity += (xGravityVector * fTimeSlice) * pxSourceTemplate->m_xGravityStrength.GetValueAtTime(pxParticle->m_fAge);
        }
    }

    if (pxSourceTemplate->m_bUseTurbulence)
    {
        for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
        {
            Asura_PFX_Particle *pxParticle = &pxParticles[uParticle];
            const float fAmplitude = pxSourceTemplate->m_xTurbulenceStrength.GetValueAtTime(pxParticle->m_fAge) * fTimeSlice;
            Asura_Vector_3 xNoiseInput = pxParticle->m_xPosition * pxSourceTemplate->m_fTurbulenceFrequency;
            Asura_Vector_3 xTurb;
            if (g_bUseSimplexNoise)
            {
                xTurb.x = Asura_SimplexNoise_System::GetNoise(Asura_Vector_3(xNoiseInput.y, xNoiseInput.z, fTurbulencePhase));
                xTurb.y = Asura_SimplexNoise_System::GetNoise(Asura_Vector_3(xNoiseInput.z, xNoiseInput.x, fTurbulencePhase));
                xTurb.z = Asura_SimplexNoise_System::GetNoise(Asura_Vector_3(xNoiseInput.x, xNoiseInput.y, fTurbulencePhase));
            }
            else
            {
                Asura_PerlinNoise_System::CalculateNoiseVector(xNoiseInput, fTurbulencePhase, xTurb);
            }
            pxParticle->m_xVelocity += xTurb * fAmplitude;
        }
    }

    Asura_Vector_3 xScaledAffectorVelocity(0.0f, 0.0f, 0.0f);
    if (pxSourceTemplate->m_bUseGlobalDirectionalAffectors)
    {
        xScaledAffectorVelocity = xAffectorVelocity * pxSourceTemplate->m_fAffectorScale;
    }























    if (pxSourceTemplate->m_bARPTS)
    {
        ASURA_ASSERT(pxPcleTemp, "No particle template");
        if (pxPcleTemp)
        {
            for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
            {
                Asura_PFX_Particle *pxParticle = &pxParticles[uParticle];
                float fSize = pxPcleTemp->m_xSize.GetValueAtTime(pxParticle->m_fAge);
                if (pxPcleTemp->m_bUseSizeScale)
                {
                    fSize *= fSizeScale;
                }
                const float fScaleFactor = CalculateAirResistanceScale(fSize * pxSourceTemplate->m_fAirResistance, fTimeSlice);
                pxParticle->m_xVelocity = (pxParticle->m_xVelocity - xScaledAffectorVelocity) * fScaleFactor + xScaledAffectorVelocity;
            }
        }
    }
    else if (pxSourceTemplate->m_bFixedAirResistance)
    {
        const float fScaleFactor = CalculateAirResistanceScale(pxSourceTemplate->m_fAirResistance, fTimeSlice);
        for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
        {
            Asura_PFX_Particle *pxParticle = &pxParticles[uParticle];
            pxParticle->m_xVelocity = (pxParticle->m_xVelocity - xScaledAffectorVelocity) * fScaleFactor + xScaledAffectorVelocity;
        }
    }
    else if (pxSourceTemplate->m_bUseGlobalDirectionalAffectors)
    {
        for (unsigned int uParticle = 0; uParticle < uNumParticles; ++uParticle)
        {
            Asura_PFX_Particle *pxParticle = &pxParticles[uParticle];
            pxParticle->m_xPosition += xScaledAffectorVelocity * fTimeSlice;
        }
    }
}

// match: 0x011F5570
void Asura_PFX_Effect::GetInitialParticleColour(const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate, Asura_RGBA &xColour)
{
    xColour = xTemplate.m_xColour.GetValueAtTime_Discrete(xParticle.m_fAge);
}

// match: 0x011F55E0
void Asura_PFX_Effect::CalculateParticleColour(const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate, const Asura_RGBA &xLightColour, Asura_RGBA &xColour, bool bIsPFXRenderSkybox, const Asura_Vector_3 &xCameraPosition)
{
    Asura_Vector_3 xParticlePosition(xParticle.m_xPosition);
    if (bIsPFXRenderSkybox)
    {
        xParticlePosition += xCameraPosition;
    }

    if (xTemplate.m_bUseLighting)
    {
        xColour.m_fR *= xLightColour.m_fR;
        xColour.m_fG *= xLightColour.m_fG;
        xColour.m_fB *= xLightColour.m_fB;
    }

    if (xTemplate.m_bNearCameraFade || xTemplate.m_bFarCameraFade)
    {
        const float fDist = (xCameraPosition - xParticlePosition).Magnitude();

        if (fDist < xTemplate.m_fNearFadeDistance && xTemplate.m_bNearCameraFade)
        {
            if (xTemplate.m_fNearFadeDistance - xTemplate.m_fNearZeroDistance == 0.0f)
            {
                xColour.m_fA = 0.0f;
            }
            else
            {
                xColour.m_fA = ((fDist - xTemplate.m_fNearZeroDistance) / (xTemplate.m_fNearFadeDistance - xTemplate.m_fNearZeroDistance)) * xColour.m_fA;
            }
        }

        if (fDist > xTemplate.m_fFarFadeDistance && xTemplate.m_bFarCameraFade)
        {
            if (xTemplate.m_fFarFadeDistance - xTemplate.m_fFarZeroDistance == 0.0f)
            {
                xColour.m_fA = 0.0f;
            }
            else
            {
                xColour.m_fA = ((fDist - xTemplate.m_fFarZeroDistance) / (xTemplate.m_fFarFadeDistance - xTemplate.m_fFarZeroDistance)) * xColour.m_fA;
            }
        }
    }
}

// match: 0x011F5890
float Asura_PFX_Effect::CalculateParticleSize(float fEffectSizeScale, const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate)
{
    float fSize = xTemplate.m_xSize.GetValueAtTime_Discrete(xParticle.m_fAge);
    if (xTemplate.m_bUseSizeScale)
    {
        fSize *= fEffectSizeScale;
    }

    fSize *= 1.0f - xTemplate.m_xSizeVariation.GetValueAtTime_Discrete(xParticle.m_fAge) * xParticle.m_fSeed;

    return fSize;
}

// match: 0x011F5950
float Asura_PFX_Effect::CalculateParticleAngle(const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate)
{
    float fTheta;
    if (xTemplate.m_bFixedRotation)
    {
        fTheta = Asura_Maths::DegToRad(xTemplate.m_fFixedRotation);

        if (xTemplate.m_uNumFixedRotations > 1)
        {
            int iRotation = Asura_Maths::FloatToInt_Chop(xTemplate.m_uNumFixedRotations * xParticle.m_fSeed);
            fTheta += (iRotation * Pi * 2.0f) / xTemplate.m_uNumFixedRotations;
        }
    }
    else if (xTemplate.m_b3DRotation || !xTemplate.m_bUseMotionBlur)
    {
        fTheta = (xTemplate.m_xRotation.GetValueAtTime_Discrete(xParticle.m_fAge) + xParticle.m_fSeed) * Pi * 2.0f;

        if (xTemplate.m_bMirrorRotation)
        {
            const float *pFloat = &xParticle.m_fSeed;
            // RULE-EXCEPTION: R4, original bit-puns float seed as int for parity check
            const int *piRandom = reinterpret_cast<const int *>(pFloat);
            if ((*piRandom) % 2 != 0)
            {
                fTheta = -fTheta;
            }
        }
    }
    else
    {
        fTheta = 0.0f;
    }

    return fTheta;
}

// match: 0x011F5B60
void Asura_PFX_Effect::CalculateParticleDimensions(const Asura_Matrix_3x3 *pxEffectOrientation, const Asura_PFX_Particle &xParticle, const Asura_PFX_Particle_Template &xTemplate, const float fSize, const float fTheta, const Asura_Vector_3 &xCameraDeltaX, const Asura_Vector_3 &xCameraDeltaY, Asura_Vector_3 &xDeltaX, Asura_Vector_3 &xDeltaY)
{
    if (xTemplate.m_b3DRotation)
    {
        Asura_Euler_3 xEuler(fTheta, fTheta, 0.0f);
        Asura_Matrix_3x3 xMatrix;
        xEuler.ToMatrix(xMatrix);

        xDeltaX.x = xMatrix.e11;
        xDeltaX.y = xMatrix.e21;
        xDeltaX.z = xMatrix.e31;

        xDeltaY.x = xMatrix.e12;
        xDeltaY.y = xMatrix.e22;
        xDeltaY.z = xMatrix.e32;
    }
    else if (xTemplate.m_bAlignEffectX && pxEffectOrientation)
    {
        xDeltaX.x = pxEffectOrientation->e12;
        xDeltaX.y = pxEffectOrientation->e22;
        xDeltaX.z = pxEffectOrientation->e32;

        xDeltaY.x = pxEffectOrientation->e13;
        xDeltaY.y = pxEffectOrientation->e23;
        xDeltaY.z = pxEffectOrientation->e33;
    }
    else if (xTemplate.m_bAlignEffectY && pxEffectOrientation)
    {
        xDeltaX.x = pxEffectOrientation->e11;
        xDeltaX.y = pxEffectOrientation->e21;
        xDeltaX.z = pxEffectOrientation->e31;

        xDeltaY.x = pxEffectOrientation->e13;
        xDeltaY.y = pxEffectOrientation->e23;
        xDeltaY.z = pxEffectOrientation->e33;
    }
    else if (xTemplate.m_bAlignEffectZ && pxEffectOrientation)
    {
        xDeltaX.x = pxEffectOrientation->e11;
        xDeltaX.y = pxEffectOrientation->e21;
        xDeltaX.z = pxEffectOrientation->e31;

        xDeltaY.x = pxEffectOrientation->e12;
        xDeltaY.y = pxEffectOrientation->e22;
        xDeltaY.z = pxEffectOrientation->e32;
    }
    else if (xTemplate.m_bBillboardJustY && pxEffectOrientation)
    {
        xDeltaX = xCameraDeltaX;
        xDeltaY.x = pxEffectOrientation->e13;
        xDeltaY.y = pxEffectOrientation->e23;
        xDeltaY.z = pxEffectOrientation->e33;
    }
    else if (xTemplate.m_bBillboardJustX && pxEffectOrientation)
    {
        xDeltaX = xCameraDeltaX;
        xDeltaY.x = pxEffectOrientation->e12;
        xDeltaY.y = pxEffectOrientation->e22;
        xDeltaY.z = pxEffectOrientation->e32;
    }
    else
    {
        xDeltaX = xCameraDeltaX;
        xDeltaY = xCameraDeltaY;
    }
}

// match: 0x011F5EF0
void Asura_PFX_Effect::CalculateParticlePosition_Blurred(Asura_Vector_3 *pxVertexPos, const Asura_PFX_Particle *const pxParticle, const Asura_PFX_Particle_Template &xTemplate, const Asura_Vector_2 &xWidthHeight, const Asura_Vector_3 &xCameraForward, bool bIsPFXRenderSkybox, const Asura_Vector_3 &xCameraPosition)
{
    Asura_Vector_3 xParticlePosition(pxParticle->m_xPosition);
    if (bIsPFXRenderSkybox)
    {
        xParticlePosition += xCameraPosition;
    }

    const float fAgeInSeconds = xTemplate.GetLifetimeFromSeed(pxParticle->m_fSeed) * pxParticle->m_fAge;
    const float fLength = Asura_Maths::Min<float>(xTemplate.m_fBlurLength, fAgeInSeconds);
    Asura_Vector_3 xDelta = pxParticle->m_xVelocity * fLength;
    Asura_Vector_3 xPrevPosition = xParticlePosition - xDelta;
    Asura_Vector_3 xDeltaX(xDelta);
    Asura_Vector_3 xDeltaY = xDelta ^ xCameraForward;

    if (xDelta.MagnitudeSquared() > 0.0f)
    {
        xDelta.Normalise();
        xDeltaX = xDelta;
        xDeltaY = xDelta ^ xCameraForward;
        xDeltaY.Normalise();
        xDeltaX *= xWidthHeight.x;
        xDeltaY *= xWidthHeight.y;
    }
    else
    {
        xDeltaX.Zero();
        xDeltaY.Zero();
    }

    pxVertexPos[0] = xPrevPosition - xDeltaX + xDeltaY;
    pxVertexPos[1] = xParticlePosition + xDeltaX + xDeltaY;
    pxVertexPos[2] = xParticlePosition + xDeltaX - xDeltaY;
    pxVertexPos[3] = xPrevPosition - xDeltaX - xDeltaY;
}

// match: 0x011F6250
void Asura_PFX_Effect::CalculateParticlePosition_Rotated(Asura_Vector_3 *pxVertexPos, const Asura_PFX_Particle *const pxParticle, const Asura_PFX_Particle_Template &xTemplate, const float fTheta, const Asura_Vector_2 &xWidthHeight, const Asura_Vector_3 &xDeltaX, const Asura_Vector_3 &xDeltaY, bool bIsPFXRenderSkybox, const Asura_Vector_3 &xCameraPosition)
{
    Asura_Vector_3 xParticlePosition(pxParticle->m_xPosition);
    if (bIsPFXRenderSkybox)
    {
        xParticlePosition += xCameraPosition;
    }

    Asura_Vector_3 xVerts[4];
    xVerts[0] = Asura_Vector_3(-1.0f, -1.0f, 0.0f);
    xVerts[1] = Asura_Vector_3(1.0f, -1.0f, 0.0f);
    xVerts[2] = Asura_Vector_3(1.0f, 1.0f, 0.0f);
    xVerts[3] = Asura_Vector_3(-1.0f, 1.0f, 0.0f);

    Asura_Vector_2 xRot0;
    Asura_Vector_2 xRot1;
    Asura_Vector_2 xRotated;
    Asura_Maths::SinCos(-fTheta, xRot0.y, xRot0.x);

    for (int i = 0; i < 4; ++i)
    {
        xVerts[i].x *= xWidthHeight.x;
        xVerts[i].y *= xWidthHeight.y;
        xRot1.x = xRot0.y;
        xRot1.y = -xRot0.x;
        xRotated.x = xRot0 * Asura_Vector_2(xVerts[i].x, xVerts[i].y);
        xRotated.y = -(xRot1 * Asura_Vector_2(xVerts[i].x, xVerts[i].y));
        xVerts[i].x = xRotated.x * xDeltaX.x + xRotated.y * xDeltaY.x;
        xVerts[i].y = xRotated.x * xDeltaX.y + xRotated.y * xDeltaY.y;
        xVerts[i].z = xRotated.x * xDeltaX.z + xRotated.y * xDeltaY.z;
        pxVertexPos[i] = xParticlePosition + xVerts[i];
    }
}

// match: 0x011F6730
void Asura_PFX_Effect::CalculateParticleTextureCoords(Asura_Vector_2 *pxUV, Asura_Vector_2 *pxUV2, float &fWeight, const Asura_PFX_Particle *const pxParticle, const Asura_PFX_Particle_Template &xTemplate, Asura_Vector_3 *pxDeltaX, Asura_Vector_2 *xWidthHeight, const Asura_Vector_3 &xCameraPosition)
{
    const Asura_PFX_TextureFrame *pxTextureFrame;
    const Asura_PFX_TextureFrame *pxTextureFrame2;
    unsigned int uRandomFrameOffset = 0;
    if (xTemplate.m_xTextureInfo.m_bRandomStartFrame)
    {
        union
        {
            float f;
            unsigned int u;
        } xSeed;
        xSeed.f = pxParticle->m_fSeed;
        uRandomFrameOffset = xSeed.u;
    }

    xTemplate.GetTextureFrames(pxParticle->m_fAge, pxTextureFrame, pxTextureFrame2, fWeight, uRandomFrameOffset);

    if (xTemplate.m_bUseUVAsAspect)
    {
        const float fDV = pxTextureFrame->m_afTextureUVs[3] - pxTextureFrame->m_afTextureUVs[1];
        if (fDV != 0.0f)
        {
            const float fDU = pxTextureFrame->m_afTextureUVs[2] - pxTextureFrame->m_afTextureUVs[0];
            xWidthHeight->x = (fDU / fDV) * xWidthHeight->x;
        }
    }

    float fVOffset = 0.0f;
    if (xTemplate.m_bSpriteRotation)
    {
        Asura_Vector_3 xParticleDirection(pxParticle->m_xVelocity);
        Asura_Vector_3 xCameraDirection = pxParticle->m_xPosition - xCameraPosition;
        xParticleDirection.y = 0.0f;
        xCameraDirection.y = 0.0f;

        if (xParticleDirection.Normalise() > 0.0f && xCameraDirection.Normalise() > 0.0f)
        {
            const float fParticleYAngle = Asura_Maths::ArcTangent(xParticleDirection.x, xParticleDirection.z);
            const float fCameraYAngle = Asura_Maths::ArcTangent(xCameraDirection.x, xCameraDirection.z);
            const float fAngleDiff = Asura_Maths::RadiansToZeroMinimumRange(Asura_Maths::DegToRad(22.5f) + fParticleYAngle - fCameraYAngle);
            const unsigned int uFrameOffset = Asura_Maths::FloatToInt_Chop(fAngleDiff / Asura_Maths::DegToRad(45.0f));
            fVOffset = uFrameOffset * (pxTextureFrame->m_afTextureUVs[3] - pxTextureFrame->m_afTextureUVs[1]);
        }
    }

    const float fU1_0 = pxTextureFrame->m_afTextureUVs[0];
    const float fU1_1 = pxTextureFrame->m_afTextureUVs[2];
    const float fU2_0 = pxTextureFrame2->m_afTextureUVs[0];
    const float fU2_1 = pxTextureFrame2->m_afTextureUVs[2];

    if (xTemplate.m_bFlipU && pxParticle->m_fSeed > 0.5f)
    {
        pxUV[0].x = fU1_1;
        pxUV[1].x = fU1_0;
        pxUV[3].x = fU1_1;
        pxUV[2].x = fU1_0;
        pxUV2[0].x = fU2_1;
        pxUV2[1].x = fU2_0;
        pxUV2[3].x = fU2_1;
        pxUV2[2].x = fU2_0;
    }
    else
    {
        pxUV[0].x = fU1_0;
        pxUV[1].x = fU1_1;
        pxUV[3].x = fU1_0;
        pxUV[2].x = fU1_1;
        pxUV2[0].x = fU2_0;
        pxUV2[1].x = fU2_1;
        pxUV2[3].x = fU2_0;
        pxUV2[2].x = fU2_1;
    }

    const float fV1_0 = pxTextureFrame->m_afTextureUVs[1];
    const float fV1_1 = pxTextureFrame->m_afTextureUVs[3];
    const float fV2_0 = pxTextureFrame2->m_afTextureUVs[1];
    const float fV2_1 = pxTextureFrame2->m_afTextureUVs[3];

    if (xTemplate.m_bFlipV && pxParticle->m_fSeed > 0.25f && pxParticle->m_fSeed <= 0.75f)
    {
        pxUV[0].y = fV1_1;
        pxUV[1].y = fV1_1;
        pxUV[2].y = fV1_0;
        pxUV[3].y = fV1_0;
        pxUV2[0].y = fV2_1;
        pxUV2[1].y = fV2_1;
        pxUV2[2].y = fV2_0;
        pxUV2[3].y = fV2_0;
    }
    else
    {
        pxUV[0].y = fV1_0;
        pxUV[1].y = fV1_0;
        pxUV[2].y = fV1_1;
        pxUV[3].y = fV1_1;
        pxUV2[0].y = fV2_0;
        pxUV2[1].y = fV2_0;
        pxUV2[2].y = fV2_1;
        pxUV2[3].y = fV2_1;
    }

    if (xTemplate.m_bSpriteRotation)
    {
        for (int i = 0; i < 4; ++i)
        {
            pxUV[i].y += fVOffset;
            pxUV2[i].y += fVOffset;
        }
    }
}
// match: 0x011F7100
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_PFX_Effect::CalculateTrailElementPosition(Asura_AVector3 &xPos, const float fElementParametric, const float fTurbulenceTime, const Asura_PFX_Trail_Template *pxTemplate, const Asura_AVector3 &xSkyboxOffset)
{
    if (pxTemplate->m_bUseGravity)
    {
        const float fStrength = pxTemplate->m_xGravityStrength.GetValueAtTime_Discrete(fElementParametric);
        xPos += Asura_AVector3(pxTemplate->m_xGravityDirection * fStrength);
    }

    if (pxTemplate->m_bUseTurbulence)
    {
        const float fStrength = pxTemplate->m_xTurbulenceStrength.GetValueAtTime_Discrete(fElementParametric);
        Asura_AVector3 xOffset;
        Asura_AVector3 xInput;
        xInput.SetX(xPos.GetX() * pxTemplate->m_fTurbulenceFrequencyHorizontal);
        xInput.SetY(xPos.GetY() * pxTemplate->m_fTurbulenceFrequencyVertical);
        xInput.SetZ(xPos.GetZ() * pxTemplate->m_fTurbulenceFrequencyHorizontal);
        Asura_PerlinNoise_System::CalculateNoiseVector(xInput, fTurbulenceTime, xOffset);
        xPos += xOffset * fStrength;
    }

    xPos += xSkyboxOffset;
}
// match: 0x011F73A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_PFX_Effect::CalculateTrailElementColour(Asura_RGBA &xColour, const float fElementParametric, const float fTrailAge, const Asura_AVector3 &xElementPos, const Asura_AVector3 &xCameraPos, const Asura_RGBA &xLightColour, const Asura_PFX_Trail_Template *pxTemplate)
{
    xColour = pxTemplate->m_xColour.GetValueAtTime_Discrete(fElementParametric);
    xColour.m_fA *= pxTemplate->m_xAlpha.GetValueAtTime_Discrete(fTrailAge);

    if (pxTemplate->m_bNearCameraFade || pxTemplate->m_bFarCameraFade)
    {
        const float fDist = (xCameraPos - xElementPos).Magnitude();

        if (fDist < pxTemplate->m_fNearFadeDistance && pxTemplate->m_bNearCameraFade)
        {
            const float fRange = pxTemplate->m_fNearFadeDistance - pxTemplate->m_fNearZeroDistance;
            if (fRange == 0.0f)
            {
                xColour.m_fA = 0.0f;
            }
            else
            {
                xColour.m_fA = ((fDist - pxTemplate->m_fNearZeroDistance) / fRange) * xColour.m_fA;
            }
        }

        if (fDist > pxTemplate->m_fFarFadeDistance && pxTemplate->m_bFarCameraFade)
        {
            const float fRange = pxTemplate->m_fFarFadeDistance - pxTemplate->m_fFarZeroDistance;
            if (fRange == 0.0f)
            {
                xColour.m_fA = 0.0f;
            }
            else
            {
                xColour.m_fA = ((fDist - pxTemplate->m_fFarZeroDistance) / fRange) * xColour.m_fA;
            }
        }
    }

    if (pxTemplate->m_bUseLighting)
    {
        xColour.m_fR *= xLightColour.m_fR;
        xColour.m_fG *= xLightColour.m_fG;
        xColour.m_fB *= xLightColour.m_fB;
    }

    xColour.m_fA = Asura_Maths::ClampToRange<float>(xColour.m_fA, 0.0f, 1.0f);
}

// match: 0x011F76A0
void Asura_PFX_Effect::CalculateTrailElementTexCoords(Asura_Vector_2 *pxUV, Asura_Vector_2 *pxUV2, float &fWeight, const float fElementAge, const float fTrailAge, const Asura_PFX_Trail_Template *pxTemplate)
{
    const Asura_PFX_TextureFrame *pxTextureFrame;
    const Asura_PFX_TextureFrame *pxTextureFrame2;
    pxTemplate->GetTextureFrames(fTrailAge, pxTextureFrame, pxTextureFrame2, fWeight);

    const float fFrame0U0 = pxTextureFrame->m_afTextureUVs[0];
    const float fFrame0U1 = pxTextureFrame->m_afTextureUVs[2];
    const float fFrame0V0 = pxTextureFrame->m_afTextureUVs[1];
    const float fFrame0V1 = pxTextureFrame->m_afTextureUVs[3];

    const float fFrame1U0 = pxTextureFrame2 ? pxTextureFrame2->m_afTextureUVs[0] : 0.0f;
    const float fFrame1U1 = pxTextureFrame2 ? pxTextureFrame2->m_afTextureUVs[2] : 0.0f;
    const float fFrame1V0 = pxTextureFrame2 ? pxTextureFrame2->m_afTextureUVs[1] : 0.0f;
    const float fFrame1V1 = pxTextureFrame2 ? pxTextureFrame2->m_afTextureUVs[3] : 0.0f;

    const float fScrollPosition = pxTemplate->m_fTextureScrollSpeed * fTrailAge;
    const float fFrame0U = Asura_Maths::Lerp(fFrame0U0, fFrame0U1, fElementAge) + fScrollPosition;
    const float fFrame1U = Asura_Maths::Lerp(fFrame1U0, fFrame1U1, fElementAge) + fScrollPosition;

    pxUV[0].x = fFrame0U;
    pxUV[0].y = fFrame0V0;
    pxUV[1].x = fFrame0U;
    pxUV[1].y = fFrame0V1;

    pxUV2[0].x = fFrame1U;
    pxUV2[0].y = fFrame1V0;
    pxUV2[1].x = fFrame1U;
    pxUV2[1].y = fFrame1V1;
}

// match: 0x011F7BE0
void Asura_PFX_Effect::CalculateTrailElementVertexPositions(Asura_AVector3 *pxPositions, Asura_RGBA &xColour, const Asura_AVector3 &xElementPos, Asura_AVector3 &xAxis, const Asura_AVector3 &xCameraPos, const float fElementParametric, const float fTrailAge, const Asura_PFX_Trail_Template *pxTemplate)
{
    const float fParametric = pxTemplate->m_bUniform ? fTrailAge : fElementParametric;
    float fWidth = pxTemplate->m_xWidth.GetValueAtTime_Discrete(fParametric) * 0.5f;

    if (pxTemplate->m_bUseWidthAnim)
    {
        const float fAnimSpeed = pxTemplate->m_fWidthAnimSpeed;
        const float fOffset = (Asura_Maths::Sign(fAnimSpeed) + fTrailAge) * fAnimSpeed;
        const float fAnimDistance = fElementParametric * pxTemplate->m_fWidthAnimFrequency + fOffset;
        const float fAnimParametric = Asura_Maths::FloatMod(fAnimDistance, 1.0f);
        fWidth *= pxTemplate->m_xWidthAnim.GetValueAtTime_Discrete(fAnimParametric);
    }

    Asura_AVector3 xDelta(Asura_Maths::ZeroVector3);
    if (pxTemplate->m_bCameraFacing)
    {
        Asura_AVector3 xToCamera = xCameraPos - xElementPos;
        if (xToCamera.NormaliseReturningMagnitude() > 0.0f && xAxis.NormaliseReturningMagnitude() > 0.0f)
        {
            const float fDotProd = Asura_Maths::Abs(xAxis * xToCamera);
            if (fDotProd < 1.0f - dbg_fParallelCheckEpsilon)
            {
                xDelta = xAxis ^ xToCamera;
                xDelta.Normalise();
            }

            if (pxTemplate->m_bFadeParallelToCamera && fDotProd > dbg_fFadeThreshold)
            {
                const float fScale = (1.0f - fDotProd) / (1.0f - dbg_fFadeThreshold);
                xColour.m_fA *= fScale;
            }
        }
    }
    else
    {
        xDelta = xAxis;
    }

    xDelta *= fWidth;
    pxPositions[0] = xElementPos - xDelta;
    pxPositions[1] = xElementPos + xDelta;
}
