#include "Entity/PhysicalObject/Projectile/Sniper2_GenericProjectileData.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Dynamics/Asura_Collision_Object.h"




















// data: 0x01E647B8
Asura_TemplateHashTree<Sniper2_GenericProjectileData> Sniper2_GenericProjectileData::s_xHashTree;

// match: 0x015C09F0
// Sniper2_GenericProjectileData::GetDataByHash
const Sniper2_GenericProjectileData *Sniper2_GenericProjectileData::GetDataByHash(const unsigned int uHash, const unsigned int uTypeHash, const unsigned int uMyBPHash)
{
    Sniper2_GenericProjectileData *pxData = s_xHashTree.GetDataByHash(uHash, false);
    if (pxData == NULL)
    {
        pxData = s_xHashTree.AddNode(uHash);
        ASURA_ASSERT(pxData != NULL, "Unable to add new projectile data to tree");
        if (pxData != NULL)
        {
            pxData->InitialiseFromBlueprint(uHash, uTypeHash, uMyBPHash);
        }
    }
    return pxData;
}
































// match: 0x015C0AF0
// Sniper2_GenericProjectileData::Sniper2_GenericProjectileData
Sniper2_GenericProjectileData::Sniper2_GenericProjectileData()
    : m_uSkinHash(0u), m_uContainerTrailHash(0u), m_uPFXTrail(0u), m_uExplosionFX(0u), m_uPFXPreviewArc(0u), m_uMarkerPointTrail(0u), m_uMarkerPointLink(0u), m_uRestAnim(0u), m_uSoundEventHash(0u), m_uHashID(0u), m_uImpactDamageTypeHash(0u), m_uRadialDamageTypeHash(0u), m_uCameraShakeHash(0u), m_uVibrationHash(0u)
    , m_fImpactDamageAtNearRange(0.0f), m_fImpactImpulseAtNearRange(0.0f), m_fImpactNearRange(0.0f), m_fImpactFarRange(1000.0f)
    , m_fRadialDamageAtNearRange(0.0f), m_fRadialImpulseAtNearRange(0.0f), m_fRadialNearRange(0.0f), m_fRadialFarRange(10.0f)
    , m_fVibrationInnerRadius(1.0f), m_fVibrationOuterRadius(1.0f)
    , m_fElasticity(0.2f), m_fMaxBounceVelocity(5.0f), m_fFriction(1.0f), m_fGravityScale(1.0f), m_fMass(1.0f), m_fMuzzleVelocity(20.0f)
    , m_fPitchAdjustment(0.2498f), m_fMinPitch(-Asura_Maths::Deg90), m_fMaxPitch(Asura_Maths::Deg90), m_fTimer(5.0f)
    , m_eCollisionProxy(Asura_Physics_Object::COLLISION_PROXY_OBB), m_eImpactType(IMPACT_NONE), m_pxCollisionBox(NULL)
    , m_fCoverTopAngleLimit(Asura_Maths::Deg180), m_fCoverLeftThrowAngleLimitRight(Asura_Maths::Deg180), m_fCoverLeftThrowAngleLimitLeft(Asura_Maths::Deg180)
    , m_fSafety(0.0f), m_uPickupHash(0u), m_uFlags(0u)
{
}
// match: 0x015C0E30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Sniper2_GenericProjectileData::~Sniper2_GenericProjectileData()
{
    delete m_pxCollisionBox;
}

// match: 0x015C0EE0
// Sniper2_GenericProjectileData::InitialiseFromBlueprint
void Sniper2_GenericProjectileData::InitialiseFromBlueprint(const unsigned int uBlueprintHash, const unsigned int uTypeBP, const unsigned int uMyBP)
{
    m_uHashID = uBlueprintHash;
    Asura_Value xValue;

    Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uTypeBP, uMyBP);
    if (pxBlueprint != NULL)
    {
        if (pxBlueprint->GetParameterValueByHashID(0x35E57D, xValue))
        {
            m_uSkinHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x34274E25, xValue))
        {
            m_uContainerTrailHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x599CBA04, xValue))
        {
            m_uPFXTrail = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xABA3CEA7, xValue))
        {
            m_uExplosionFX = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x32D3284C, xValue))
        {
            m_uPFXPreviewArc = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x54AA30, xValue))
        {
            m_uMarkerPointTrail = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xFF85A8EF, xValue))
        {
            m_uImpactDamageTypeHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xACE07ED, xValue))
        {
            m_fImpactDamageAtNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x2B2E5EF3, xValue))
        {
            m_fImpactImpulseAtNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x153FDB8F, xValue))
        {
            m_fImpactNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xD97B9BCC, xValue))
        {
            m_fImpactFarRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xDE875A88, xValue))
        {
            m_uRadialDamageTypeHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xC76DDD6C, xValue))
        {
            m_uCameraShakeHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x3E470834, xValue))
        {
            m_fRadialDamageAtNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x66D5678C, xValue))
        {
            m_fRadialImpulseAtNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xEAE512D6, xValue))
        {
            m_fRadialNearRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x5C3EDFA5, xValue))
        {
            m_fRadialFarRange = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xD97F79B9, xValue))
        {
            m_fElasticity = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xC63B91C9, xValue))
        {
            m_fMaxBounceVelocity = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xAB1486FA, xValue))
        {
            m_fFriction = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xB65BD7BC, xValue))
        {
            m_fGravityScale = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x3306F4, xValue))
        {
            m_fMass = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xDA28923E, xValue))
        {
            m_fMuzzleVelocity = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x6324AADA, xValue))
        {
            m_fPitchAdjustment = Asura_Maths::DegToRad(xValue.GetFloatValue());
        }

        if (pxBlueprint->GetParameterValueByHashID(0xF84C91C1, xValue))
        {
            m_fMinPitch = Asura_Maths::DegToRad(xValue.GetFloatValue());
        }

        if (pxBlueprint->GetParameterValueByHashID(0xEB32B7D3, xValue))
        {
            m_fMaxPitch = Asura_Maths::DegToRad(xValue.GetFloatValue());
        }

        if (pxBlueprint->GetParameterValueByHashID(0x6940745, xValue))
        {
            m_fTimer = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xED23327C, xValue))
        {
            int iNum = xValue.GetIntValue();
            ASURA_ASSERT(iNum >= 0 && iNum <= Asura_Physics_Object::NUM_COLLISION_PROXIES, "Not a CollisionProxy");
            m_eCollisionProxy = static_cast<Asura_Physics_Object::COLLISION_PROXY>(iNum);
        }

        float fPhysicsRadiusOverride = pxBlueprint->GetParameterAsFloat(0x35E1B465, -1.0f);
        if (fPhysicsRadiusOverride > 0.0f)
        {
            if (m_eCollisionProxy == Asura_Physics_Object::COLLISION_PROXY_SPHERESTACK)
            {
                const Asura_Hierarchy_Skin *pxSkin = Asura_Animation_System::GetSkinByHash(m_uSkinHash);
                if (pxSkin != NULL)
                {
                    Asura_Bounding_Box xBB = pxSkin->GetBB();
                    m_pxCollisionBox = new Asura_Collision_Box(-fPhysicsRadiusOverride, fPhysicsRadiusOverride, -fPhysicsRadiusOverride, fPhysicsRadiusOverride, xBB.MinZ, xBB.MaxZ);
                }
            }
            else
            {


                m_pxCollisionBox = new Asura_Collision_Box(-fPhysicsRadiusOverride, fPhysicsRadiusOverride, -fPhysicsRadiusOverride, fPhysicsRadiusOverride, -fPhysicsRadiusOverride, fPhysicsRadiusOverride);
            }
        }



        if (pxBlueprint->GetParameterValueByHashID(0x808BB980, xValue))
        {
            int iNum = xValue.GetIntValue();
            ASURA_ASSERT(iNum >= 0 && iNum <= NUM_IMPACT_TYPES, "Not an impact type");
            m_eImpactType = static_cast<ImpactType>(iNum);
        }

        if (pxBlueprint->GetParameterValueByHashID(0x59C43147, xValue))
        {
            m_bDoBallisticAdjustment = xValue.GetBoolValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x45819193, xValue))
        {
            m_bAvoidedByAI = xValue.GetBoolValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xCDC0C752, xValue))
        {
            m_bForwardPredictedByAI = xValue.GetBoolValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x181F8800, xValue))
        {
            m_bUseRenderMeshForCollisions = xValue.GetBoolValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x29494A90, xValue))
        {
            m_uMarkerPointLink = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xD0A1AD65, xValue))
        {
            m_uRestAnim = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x688C90F, xValue))
        {
            m_uSoundEventHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xCA24922D, xValue))
        {
            m_uVibrationHash = xValue.GetHashIDValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0xE8F54096, xValue))
        {
            m_fVibrationInnerRadius = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x8DEE22FB, xValue))
        {
            m_fVibrationOuterRadius = xValue.GetFloatValue();
        }

        if (pxBlueprint->GetParameterValueByHashID(0x6B0B4369, xValue))
        {
            m_fCoverTopAngleLimit = Asura_Maths::DegToRad(xValue.GetFloatValue());
        }
        if (pxBlueprint->GetParameterValueByHashID(0x4A8263E0, xValue))
        {
            m_fCoverLeftThrowAngleLimitRight = Asura_Maths::DegToRad(xValue.GetFloatValue());
        }
        if (pxBlueprint->GetParameterValueByHashID(0x1B2AB5C3, xValue))
        {
            m_fCoverLeftThrowAngleLimitLeft = Asura_Maths::DegToRad(xValue.GetFloatValue());
        }


        m_fSafety = pxBlueprint->GetParameterAsFloat(0xFA448933, m_fSafety);

        m_uPickupHash = pxBlueprint->GetParameterAsHash(0xC5150A7C, m_uPickupHash);
    }
    else
    {
        m_eCollisionProxy = Asura_Physics_Object::NUM_COLLISION_PROXIES;
    }
}
