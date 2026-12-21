#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"
#include "Entity/PhysicalObject/Moves/Sniper2_PhysicalObject_MovementSystem.h"
#include "Actor/Sniper2_Actor_TaggingSystem.h"
#include "Network/Sniper2_Player.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Interface/Asura_CommandConsole.h"
#include "Physics/Asura_Physics_Object.h"
#include "Rendering/Asura_SortedRender.h"
#include "Core/Sniper2_Game_Core.h"


























































// data: 0x01E6415C
Asura_Classified_List<Sniper2_ClientEntity_PhysicalObject> Sniper2_ClientEntity_PhysicalObject::s_xList(5);
// data: 0x01E6413C
bool Sniper2_ClientEntity_PhysicalObject::s_bUsePredictiveLOS = false;

// data: 0x01E64190
Asura_Vector_3 Sniper2_ClientEntity_PhysicalObject::s_xPredictiveLOSOrigin(Asura_Maths::ZeroVector3);
// data: 0x01E6419C
Asura_Vector_3 Sniper2_ClientEntity_PhysicalObject::s_xLastPredictiveLOSHitEntityPos(Asura_Maths::ZeroVector3);
// data: 0x01E6413D
bool Sniper2_ClientEntity_PhysicalObject::s_bFullDetailPredictiveLOS = false;
// data: 0x01A34770
float Sniper2_ClientEntity_PhysicalObject::s_fPredictiveLOSSpeed = 300.0f;
// data: 0x01E64140
unsigned int Sniper2_ClientEntity_PhysicalObject::s_uLOSIgnoreGuid = 0;
// data: 0x01E6413E
bool Sniper2_ClientEntity_PhysicalObject::s_bUseIgnoreForAIVisionFlagInLOSTest = false;












// match: 0x0152E370
// Sniper2_ClientEntity_PhysicalObject::Sniper2_ClientEntity_PhysicalObject
Sniper2_ClientEntity_PhysicalObject::Sniper2_ClientEntity_PhysicalObject(unsigned short usClassification)
    : Asura_Entity(usClassification, ASURA_GUID_UNREGISTERED), Asura_ClientEntity_PhysicalObject(usClassification), m_xSmoothedVelocity(Asura_Maths::ZeroVector3), m_xLastPosForSmoothedVelocity(Asura_Maths::ZeroVector3), m_uNextVelocitySmoothSample(uVELOCITYSMOOTHINGFRAMES), m_fVelocitySmoothSampleTimer(0.0f), m_pxDynamicObject(NULL), m_uCFXHash(0), m_uSurfaceTypeHash(0), m_uAllegianceBPHashID(0), m_uBulletCamBlueprintOverride(0), m_pxDetailedLOS_Result(NULL), m_bControlledByBulletCam(false), m_uFlags(0)
{
    for (unsigned int u = 0; u < uVELOCITYSMOOTHINGFRAMES; u++)
    {
        m_axSmoothedVelocitySamples[u].Zero();
    }

    s_xList.AddToList(this, true);
}


// match: 0x0152F020
// Sniper2_ClientEntity_PhysicalObject::~Sniper2_ClientEntity_PhysicalObject
Sniper2_ClientEntity_PhysicalObject::~Sniper2_ClientEntity_PhysicalObject()
{
    delete m_pxDetailedLOS_Result;

    s_xList.RemoveFromList(this);
}

// data: 0x01A34774
static float dvs_fVelocitySmoothSampleTime = 0.2f;
// match: 0x0152F1E0
// Sniper2_ClientEntity_PhysicalObject::CreateConsoleVars
void Sniper2_ClientEntity_PhysicalObject::CreateConsoleVars()
{
    Asura_CommandConsole::AddVar(L"Sniper2.PhysicalObject.VelocitySmoothSampleTime", &dvs_fVelocitySmoothSampleTime, 0.05f, 1.0f);

}


// match: 0x0152F250
// Sniper2_ClientEntity_PhysicalObject::GetBulletCamBlueprintHash
unsigned int Sniper2_ClientEntity_PhysicalObject::GetBulletCamBlueprintHash() const
{
    if (m_uBulletCamBlueprintOverride != 0)
    {
        return m_uBulletCamBlueprintOverride;
    }

    const Asura_Blueprint *pxBlueprint = GetBlueprint();
    if (pxBlueprint != NULL)
    {
        return pxBlueprint->GetParameterAsHash(0x3C3875A6, 0);
    }

    return 0;
}

// data: 0x01E641A8
static const float fCOS45 = Asura_Maths::Cosine(Asura_Maths::Deg90 * 0.5f);

// match: 0x0152F2F0
// Sniper2_ClientEntity_PhysicalObject::GetBulletImpactCamPreferredInitialDirection
void Sniper2_ClientEntity_PhysicalObject::GetBulletImpactCamPreferredInitialDirection(Asura_Vector_3 &xPreferredDir, const Asura_Vector_3 &xImpactPos) const
{
    const Asura_Matrix_3x3 &xOri = GetCurrentOrientation();
    Asura_Vector_3 xFacingDir(xOri.e13, 0.0f, xOri.e33);
    if (xFacingDir.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1e-6f))
    {
        xFacingDir.x = 0.0f;
        xFacingDir.z = 1.0f;
    }

    Asura_Vector_3 xFlatOffsetFromImpact = GetCurrentPosition() - xImpactPos;
    xFlatOffsetFromImpact.y = 0.0f;

    const float fDot = xFlatOffsetFromImpact * xFacingDir;
    const float fCrossVert = (xFlatOffsetFromImpact ^ xFacingDir).y;

    xPreferredDir.y = 0.0f;

    if (fDot > 0.0f)
    {
        xPreferredDir.z = -fCOS45;
    }
    else
    {
        xPreferredDir.z = fCOS45;
    }

    if (fCrossVert > 0.0f)
    {
        xPreferredDir.x = fCOS45;
    }
    else
    {
        xPreferredDir.x = -fCOS45;
    }

    Asura_Matrix_3x3 xFlatOri;
    Asura_Maths::OrientationFromDirection(xFlatOri, xFacingDir);
    xPreferredDir = xPreferredDir * xFlatOri;
}

// match: 0x01531060
// Sniper2_ClientEntity_PhysicalObject::Update
void Sniper2_ClientEntity_PhysicalObject::Update()
{
    PARENT_ASURA::Update();

    UpdateSmoothedVelocity();
}

// match: 0x015310E0
// Sniper2_ClientEntity_PhysicalObject::UpdateSmoothedVelocity
void Sniper2_ClientEntity_PhysicalObject::UpdateSmoothedVelocity()
{
    if (m_uNextVelocitySmoothSample == uVELOCITYSMOOTHINGFRAMES)
    {
        for (unsigned int u = 0; u < uVELOCITYSMOOTHINGFRAMES; u++)
        {
            m_axSmoothedVelocitySamples[u].Zero();
        }
        m_uNextVelocitySmoothSample = 0;
        m_xLastPosForSmoothedVelocity = GetCurrentPosition();
        m_xSmoothedVelocity.Zero();
        m_fVelocitySmoothSampleTimer = 0.0f;
    }
    else if (Asura_Timers::GetGameTimeSlice() > 0.0f)
    {
        Asura_Vector_3 xVelocity = GetCurrentPosition() - m_xLastPosForSmoothedVelocity;
        xVelocity *= 1.0f / Asura_Timers::GetGameTimeSlice();
        m_xLastPosForSmoothedVelocity = GetCurrentPosition();

        m_xSmoothedVelocity = xVelocity;
        for (unsigned int u = 0; u < uVELOCITYSMOOTHINGFRAMES; u++)
        {
            m_xSmoothedVelocity += m_axSmoothedVelocitySamples[u];
        }
        m_xSmoothedVelocity *= 1.0f / (uVELOCITYSMOOTHINGFRAMES + 1);

        m_fVelocitySmoothSampleTimer += Asura_Timers::GetGameTimeSlice();
        if (m_fVelocitySmoothSampleTimer >= dvs_fVelocitySmoothSampleTime)
        {
            m_fVelocitySmoothSampleTimer = 0.0f;
            m_axSmoothedVelocitySamples[m_uNextVelocitySmoothSample] = xVelocity;
            m_uNextVelocitySmoothSample++;
            if (m_uNextVelocitySmoothSample >= uVELOCITYSMOOTHINGFRAMES)
            {
                m_uNextVelocitySmoothSample = 0;
            }
        }
    }
}

// match: 0x015313F0
// Sniper2_ClientEntity_PhysicalObject::Render
void Sniper2_ClientEntity_PhysicalObject::Render()
{
    if (m_xAnimProjectData.HasAnyCustomRendersActive())
    {
        Asura_SortedRender::PushCustomRenderer(&m_xAnimProjectData);
        PARENT_ASURA::Render();
        Asura_SortedRender::PopCustomRenderer();
    }
    else
    {
        PARENT_ASURA::Render();
    }
}

// match: 0x01534200
// Sniper2_ClientEntity_PhysicalObject::SetPredictiveLOS
void Sniper2_ClientEntity_PhysicalObject::SetPredictiveLOS(const Asura_Vector_3 &xOrigin, float fSpeed, bool bFullDetail)
{
    s_bUsePredictiveLOS = true;
    s_bFullDetailPredictiveLOS = bFullDetail;
    s_xPredictiveLOSOrigin = xOrigin;
    s_fPredictiveLOSSpeed = fSpeed;
}

// match: 0x01534280
// Sniper2_ClientEntity_PhysicalObject::UnsetPredictiveLOS
void Sniper2_ClientEntity_PhysicalObject::UnsetPredictiveLOS()
{
    s_bUsePredictiveLOS = false;
}

// match: 0x015342C0
// Sniper2_ClientEntity_PhysicalObject::SetLOSIgnoreGuid
void Sniper2_ClientEntity_PhysicalObject::SetLOSIgnoreGuid(unsigned int uIgnore)
{
    s_uLOSIgnoreGuid = uIgnore;
}

// match: 0x01534300
// Sniper2_ClientEntity_PhysicalObject::UnsetLOSIgnoreGuid
void Sniper2_ClientEntity_PhysicalObject::UnsetLOSIgnoreGuid()
{
    s_uLOSIgnoreGuid = 0;
}

// match: 0x01534340
// Sniper2_ClientEntity_PhysicalObject::ReportTagToPlayerTaggingSystem
void Sniper2_ClientEntity_PhysicalObject::ReportTagToPlayerTaggingSystem(const Sniper2_ClientEntity_PhysicalObject *pxPhysObj)
{
    if (Sniper2_Game_Core::GetPlayer() && Sniper2_Game_Core::GetPlayer()->GetTaggingSystem())
    {
        Sniper2_Game_Core::GetPlayer()->GetTaggingSystem()->AddTag(pxPhysObj, false, true);
    }
}
