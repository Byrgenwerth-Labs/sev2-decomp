#include "Knowledge/SenseTypes/Sniper2_Sense_Vision_Vehicle.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Cheat/Sniper2_Cheat_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_LOS.h"
#include "Core/Sniper2_LOS.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Vehicle/Sniper2_ServerEntity_Vehicle.h"
#include "Entity/PhysicalObject/Vehicle/Tank/Sniper2_ServerVehicle_Tank.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Vehicle.h"
// data: 0x01A33710
static float dbg_fOverLoadTimeout = 3.0f;



































// match: 0x014D3A00
// Sniper2_Sense_Vision_Vehicle::Sniper2_Sense_Vision_Vehicle
Sniper2_Sense_Vision_Vehicle::Sniper2_Sense_Vision_Vehicle(Sniper2_Knowledge_System_Vehicle *pxKnowledgeSystem)
    : Sniper2_Sense_Vision(pxKnowledgeSystem), m_pxKnowledgeSystem(pxKnowledgeSystem), m_uBodyViewPortMarkerHash(0u), m_uTurretViewPortMarkerHash(0u), m_fBodyViewportRange(0.0f), m_fTurretViewportRange(0.0f), m_fCupolaViewportRange(0.0f), m_fVisonCanSeeTimer(2.0f), m_fKnowledgeLifetime(10.0f)
{
    for (unsigned int u = 0; u < 3u; ++u) {

        float fAngleValue = 0.0f;

        if (u == 0u) {

            fAngleValue = 45.0f;
        }
        else if (u == 1u || u == 2u) {

            fAngleValue = 22.5f;
        }

        m_fBodyVieportAngles[u] = fAngleValue;
        m_fTurretVieportAngles[u] = fAngleValue;

        if (u == 0u) {

            m_fCupolaVieportAngles[u] = 89.9f;
        }
        else {

            m_fCupolaVieportAngles[u] = fAngleValue;
        }
    }
}

// match: 0x014D3C40
// Sniper2_Sense_Vision_Vehicle::~Sniper2_Sense_Vision_Vehicle
Sniper2_Sense_Vision_Vehicle::~Sniper2_Sense_Vision_Vehicle()
{

}

// match: 0x014D3CA0
// Sniper2_Sense_Vision_Vehicle::ReadFromChunkStream
void Sniper2_Sense_Vision_Vehicle::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;

    xStream >> uVersion;

    Sniper2_Sense_Vision::ReadFromChunkStream(xStream);
}

// match: 0x014D3D50
// Sniper2_Sense_Vision_Vehicle::WriteToChunkStream
void Sniper2_Sense_Vision_Vehicle::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << 1;

    Sniper2_Sense_Vision::WriteToChunkStream(xStream);
}

// match: 0x014D3DC0
// Sniper2_Sense_Vision_Vehicle::InitialiseFromBlueprint
void Sniper2_Sense_Vision_Vehicle::InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint)
{
    Sniper2_Sense_Vision::InitialiseFromBlueprint(xBlueprint);
    unsigned int uKnowledgeBPHash;
    uKnowledgeBPHash = 0u;
    uKnowledgeBPHash = xBlueprint.GetParameterAsHash(0x87FCEFD5, 0u);
    Asura_Blueprint *pxKnowledgeBP;
    pxKnowledgeBP = Asura_Blueprint_System::GetBlueprintByHashID(3112u, uKnowledgeBPHash);








    if (pxKnowledgeBP != NULL) {


        m_uBodyViewPortMarkerHash = pxKnowledgeBP->GetParameterAsHash(0x49877048, 0u);
        m_fBodyViewportRange = pxKnowledgeBP->GetParameterAsFloat(0x7D039A7E, 0.0f);
        m_fBodyVieportAngles[0] = pxKnowledgeBP->GetParameterAsFloat(0x1EC87C3E, 0.0f);
        m_fBodyVieportAngles[1] = pxKnowledgeBP->GetParameterAsFloat(0xAD211C0, 0.0f);
        m_fBodyVieportAngles[2] = pxKnowledgeBP->GetParameterAsFloat(0x3217AB39, 0.0f);


        m_uTurretViewPortMarkerHash = pxKnowledgeBP->GetParameterAsHash(0xECA47996, 0u);
        m_fTurretViewportRange = pxKnowledgeBP->GetParameterAsFloat(0x2D016670, 0.0f);
        m_fTurretVieportAngles[0] = pxKnowledgeBP->GetParameterAsFloat(0xA2BC250C, 0.0f);
        m_fTurretVieportAngles[1] = pxKnowledgeBP->GetParameterAsFloat(0x6ABB0E32, 0.0f);
        m_fTurretVieportAngles[2] = pxKnowledgeBP->GetParameterAsFloat(0x2C991C2B, 0.0f);


        m_uCupolaViewPortMarkerHash = pxKnowledgeBP->GetParameterAsHash(0xCBC68DCC, 0u);
        m_fCupolaViewportRange = pxKnowledgeBP->GetParameterAsFloat(0x6BCF5E7A, 0.0f);
        m_fCupolaVieportAngles[0] = 89.0f;
        m_fCupolaVieportAngles[1] = pxKnowledgeBP->GetParameterAsFloat(0x50492CBC, 0.0f);
        m_fCupolaVieportAngles[2] = pxKnowledgeBP->GetParameterAsFloat(0xDF515535, 0.0f);

        m_fVisonCanSeeTimer = pxKnowledgeBP->GetParameterAsFloat(0x2666301A, 2.0f);
        m_fKnowledgeLifetime = pxKnowledgeBP->GetParameterAsFloat(0xF0665B39, 10.0f);
    }

    InitaliseFOVCones();
}

// match: 0x014D4080
// Sniper2_Sense_Vision_Vehicle::InitaliseFOVCones
void Sniper2_Sense_Vision_Vehicle::InitaliseFOVCones()
{
    for (unsigned int u = 0; u < 3u; ++u) {

        m_fBodyVieportAngles[u] = Asura_Maths::DegToRad(m_fBodyVieportAngles[u]);
        m_fBodyVieportAngles[u] = Asura_Maths::Tangent(m_fBodyVieportAngles[u]);

        m_fTurretVieportAngles[u] = Asura_Maths::DegToRad(m_fTurretVieportAngles[u]);
        m_fTurretVieportAngles[u] = Asura_Maths::Tangent(m_fTurretVieportAngles[u]);

        m_fCupolaVieportAngles[u] = Asura_Maths::DegToRad(m_fCupolaVieportAngles[u]);
        m_fCupolaVieportAngles[u] = Asura_Maths::Tangent(m_fCupolaVieportAngles[u]);
    }
}

// match: 0x014D4280
// Sniper2_Sense_Vision_Vehicle::SetFOVConesToBody
void Sniper2_Sense_Vision_Vehicle::SetFOVConesToBody()
{
    m_fTanFovX = m_fBodyVieportAngles[0];
    m_fTanFovYDown = m_fBodyVieportAngles[1];
    m_fTanFovYUp = m_fBodyVieportAngles[2];
    m_fRange = m_fBodyViewportRange;
}

// match: 0x014D42F0
// Sniper2_Sense_Vision_Vehicle::SetFOVConesToTurret
void Sniper2_Sense_Vision_Vehicle::SetFOVConesToTurret()
{
    m_fTanFovX = m_fTurretVieportAngles[0];
    m_fTanFovYDown = m_fTurretVieportAngles[1];
    m_fTanFovYUp = m_fTurretVieportAngles[2];
    m_fRange = m_fTurretViewportRange;
}

// match: 0x014D4360
// Sniper2_Sense_Vision_Vehicle::SetFOVConesToCupola
void Sniper2_Sense_Vision_Vehicle::SetFOVConesToCupola()
{
    m_fTanFovX = m_fCupolaVieportAngles[0];
    m_fTanFovYDown = m_fCupolaVieportAngles[1];
    m_fTanFovYUp = m_fCupolaVieportAngles[2];
    m_fRange = m_fCupolaViewportRange;
}

// match: 0x014D43E0
// Sniper2_Sense_Vision_Vehicle::ShouldCullOnFOV
bool Sniper2_Sense_Vision_Vehicle::ShouldCullOnFOV(const float fRange, const Asura_Vector_3 &xThreatPos)
{
    Sniper2_ServerEntity_Vehicle *pxOurVehicle = m_pxKnowledgeSystem->GetOwnerVehicle();

    if (pxOurVehicle == NULL) {

        return true;
    }

    Asura_Matrix_3x3 xMarkerOri;
    Asura_Vector_3 xMarkerPos = pxOurVehicle->GetPosition();
    Asura_Vector_3 xToThreat = xThreatPos - xMarkerPos;
    bool bCanSee = false;

    if (m_uBodyViewPortMarkerHash != 0u) {


        if (pxOurVehicle->GetWorldSpaceMarkerPoint(m_uBodyViewPortMarkerHash, &xMarkerPos, &xMarkerOri)) {
            float fDistanceSq;
            xToThreat = xThreatPos - xMarkerPos;

            fDistanceSq = xToThreat.MagnitudeSquared();

            if (m_fBodyViewportRange * m_fBodyViewportRange > fDistanceSq) {

                SetFOVConesToBody();

                Asura_Matrix_3x3 xOrientMatrix;
                Asura_Vector_3 xFwd = xMarkerOri.GetColumn2();
                xFwd.Normalise();

                Asura_Maths::OrientationFromDirection(xOrientMatrix, xFwd);
                Asura_Vector_3 xLocalSpacePoint = xOrientMatrix.ApplyTranspose(xToThreat);

                bCanSee = IsPointInFrustum(xLocalSpacePoint);

                if (bCanSee) {

                    return false;
                }
            }
        }
    }

    if (m_uTurretViewPortMarkerHash != 0u) {


        if (pxOurVehicle->GetWorldSpaceMarkerPoint(m_uTurretViewPortMarkerHash, &xMarkerPos, &xMarkerOri)) {
            float fDistanceSq;
            xToThreat = xThreatPos - xMarkerPos;

            fDistanceSq = xToThreat.MagnitudeSquared();

            if (m_fTurretViewportRange * m_fTurretViewportRange > fDistanceSq) {

                SetFOVConesToTurret();

                Asura_Matrix_3x3 xOrientMatrix;
                Asura_Vector_3 xFwd = xMarkerOri.GetColumn2();
                xFwd.Normalise();

                Asura_Maths::OrientationFromDirection(xOrientMatrix, xFwd);
                Asura_Vector_3 xLocalSpacePoint = xOrientMatrix.ApplyTranspose(xToThreat);

                bCanSee = IsPointInFrustum(xLocalSpacePoint);

                if (bCanSee) {

                    return false;
                }
            }
        }
    }

    if (m_uCupolaViewPortMarkerHash != 0u) {


        if (pxOurVehicle->GetWorldSpaceMarkerPoint(m_uCupolaViewPortMarkerHash, &xMarkerPos, &xMarkerOri)) {
            float fDistanceSq;
            xToThreat = xThreatPos - xMarkerPos;

            fDistanceSq = xToThreat.MagnitudeSquared();

            if (m_fCupolaViewportRange * m_fCupolaViewportRange > fDistanceSq) {

                SetFOVConesToCupola();


                {
                    Asura_Matrix_3x3 xOrientMatrix;
                    Asura_Vector_3 xFwd = xMarkerOri.GetColumn2();
                    xFwd.Normalise();
                    Asura_Maths::OrientationFromDirection(xOrientMatrix, xFwd);
                    Asura_Vector_3 xLocalSpacePoint = xOrientMatrix.ApplyTranspose(xToThreat);

                    bCanSee = IsPointInFrustum(xLocalSpacePoint);

                    if (bCanSee) {

                        return false;
                    }
                }

                {
                    Asura_Matrix_3x3 xOrientMatrix;
                    Asura_Vector_3 xFwd = xMarkerOri.GetColumn2();
                    xFwd = xMarkerOri.GetColumn2();
                    xFwd = -xFwd;
                    xFwd.Normalise();
                    Asura_Maths::OrientationFromDirection(xOrientMatrix, xFwd);
                    Asura_Vector_3 xLocalSpacePoint = xOrientMatrix.ApplyTranspose(xToThreat);

                    bCanSee = IsPointInFrustum(xLocalSpacePoint);

                    if (bCanSee) {

                        return false;
                    }
                }
            }
        }
    }

    return true;
}

// match: 0x014D4BD0
// Sniper2_Sense_Vision_Vehicle::IsPositioninBodyFOV
bool Sniper2_Sense_Vision_Vehicle::IsPositioninBodyFOV(const Asura_Vector_3 &xTestPosition)
{
    Sniper2_ServerEntity_Vehicle *pxOurVehicle = m_pxKnowledgeSystem->GetOwnerVehicle();

    if (pxOurVehicle == NULL) {

        return false;
    }

    Asura_Matrix_3x3 xMarkerOri;
    Asura_Vector_3 xMarkerPos = pxOurVehicle->GetPosition();
    bool bCanSee = false;


    if (pxOurVehicle->GetWorldSpaceMarkerPoint(m_uBodyViewPortMarkerHash, &xMarkerPos, &xMarkerOri)) {

        SetFOVConesToBody();

        Asura_Matrix_3x3 xOrientMatrix;
        Asura_Vector_3 xFwd = xMarkerOri.GetColumn2();
        xFwd.Normalise();
        Asura_Vector_3 xToThreat = xTestPosition - xMarkerPos;
        Asura_Maths::OrientationFromDirection(xOrientMatrix, xFwd);
        Asura_Vector_3 xLocalSpacePoint = xOrientMatrix.ApplyTranspose(xToThreat);

        bCanSee = IsPointInFrustum(xLocalSpacePoint);

        if (bCanSee) {

            return true;
        }
    }

    return false;
}

// match: 0x014D4E50
// Sniper2_Sense_Vision_Vehicle::HandleMessage
bool Sniper2_Sense_Vision_Vehicle::HandleMessage(const Asura_Message *pxMessage)
{
    return false;
}

// match: 0x014D4E90
// Sniper2_Sense_Vision_Vehicle::Update
void Sniper2_Sense_Vision_Vehicle::Update(const float fTimeslice)
{
    m_pxKnowledgeSystem->UpdatePositionAndDirection(m_xPosition, m_xDirection);

    Sniper2_Sense_Vision::Update(fTimeslice);

    DepricatedCurrentKnowledge(fTimeslice);

    AddNewActorKnowledge();
    AddNewVehicleKnowledge();
}

// match: 0x014D4F30
// Sniper2_Sense_Vision_Vehicle::DepricatedCurrentKnowledge
void Sniper2_Sense_Vision_Vehicle::DepricatedCurrentKnowledge(const float fTimeslice)
{
    Asura_Hashed_List_Deleter_It<Sniper2_Knowledge> xVisionIter(&m_xVisionList);

    while (!xVisionIter.Done()) {

        Sniper2_Knowledge *pxKnowledge = xVisionIter.GetCurrent();



        Sniper2_ServerEntity_PhysicalObject *pxThreat = NULL;
        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(pxKnowledge->GetGuid());

        if (pxActor == NULL) {

            pxThreat = Sniper2_ServerEntity_Vehicle::FindEntity(pxKnowledge->GetGuid());
        }
        else {

            pxThreat = pxActor;
        }


        if (pxThreat == NULL || pxThreat->IsDead() || (pxThreat->IsPlayer() && Sniper2_Cheat_System::IsCheatActive(0xB902289B))) {

            xVisionIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxKnowledge);
            xVisionIter.Next();
            continue;
        }










        pxKnowledge->m_fAge += fTimeslice;
        pxKnowledge->m_fTimer -= fTimeslice;

        if (0.0f >= pxKnowledge->m_fTimer) {

            pxKnowledge->m_fTimer = 0.0f;
        }

        if (pxKnowledge->m_fAge >= m_fKnowledgeLifetime) {

            xVisionIter.DeleteCurrent();
            m_pxKnowledgeSystem->DestroyKnowledge(pxKnowledge);
            xVisionIter.Next();
            continue;
        }

        xVisionIter.Next();
    }
}

// match: 0x014D51B0
// Sniper2_Sense_Vision_Vehicle::AddNewActorKnowledge
void Sniper2_Sense_Vision_Vehicle::AddNewActorKnowledge()
{
    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_Actor> xIt(Sniper2_ServerEntity_Actor::GetList(), true); !xIt.Done(); xIt.Next()) {

        AddNewKnowledge(xIt.GetCurrent());
    }
}
// match: 0x014D5280
// Sniper2_Sense_Vision_Vehicle::AddNewVehicleKnowledge
void Sniper2_Sense_Vision_Vehicle::AddNewVehicleKnowledge()
{
    for (Asura_Hashed_List_ConstIt<Sniper2_ServerEntity_Vehicle> xIt(Sniper2_ServerEntity_Vehicle::GetList(), true); !xIt.Done(); xIt.Next()) {

        AddNewKnowledge(xIt.GetCurrent());
    }
}

// match: 0x014D53E0
// Sniper2_Sense_Vision_Vehicle::AddNewKnowledge
void Sniper2_Sense_Vision_Vehicle::AddNewKnowledge(const Sniper2_ServerEntity_PhysicalObject *pxThreat)
{
    Sniper2_ServerEntity_Vehicle *pxOurVehicle = GetVehicleKnowledgeSystem()->GetOwnerVehicle();

    if (pxThreat == NULL || pxThreat->IsADeadBody() || pxThreat->IsDead() || !pxThreat->IsEntityActive()) { return; }
    if (pxThreat->GetGuid() == pxOurVehicle->GetGuid()) return;
    if (pxThreat->GetAllegianceBPHashID() == pxOurVehicle->GetAllegianceBPHashID()) return;

    const Sniper2_ClientEntity_PhysicalObject *pxClientThreat = Sniper2_ClientEntity_PhysicalObject::FindEntity(pxThreat->GetGuid(), true);

    Sniper2_Knowledge *pxExistingKnowledge = m_xVisionList.FindObject(pxThreat->GetGuid(), true);


    if (pxThreat->IsPlayer()) { if (Sniper2_Cheat_System::IsCheatActive(0xB902289B)) {

        if (pxExistingKnowledge != NULL) {

            m_xVisionList.RemoveFromList(pxExistingKnowledge);
            m_pxKnowledgeSystem->DestroyKnowledge(pxExistingKnowledge);
            return;
        }
    } }







    if (pxClientThreat == NULL || pxClientThreat->GetAnimation() == NULL || pxClientThreat->GetAnimation()->GetTweenStore() == NULL || !pxClientThreat->GetAnimation()->GetTweenStore()->IsPositionDataValid()) {

        return;
    }

    Asura_Vector_3 xThreatPosition;


    if (pxThreat->GetClassification() == SNIPER2_ENTITYCLASS_ACTOR) {

        const Sniper2_ServerEntity_Actor *pxThreatActor = static_cast<const Sniper2_ServerEntity_Actor *>(pxThreat);
        pxThreatActor->GetChestPosition(xThreatPosition, true);
    }
    else {

        xThreatPosition = pxThreat->GetPosition();
    }

    Asura_Vector_3 xDirection = xThreatPosition - pxOurVehicle->GetPosition();
    float fDistance = xDirection.Normalise();

    if (ShouldCullOnFOV(fDistance, xThreatPosition) || ShouldCullOnLOS(pxThreat)) {

        if (pxExistingKnowledge != NULL) {

            if (pxExistingKnowledge->m_uStateInformation == 0u && pxExistingKnowledge->m_uSourceClassification == SNIPER2_ENTITYCLASS_ACTOR) {

                m_xVisionList.RemoveFromList(pxExistingKnowledge);
                m_pxKnowledgeSystem->DestroyKnowledge(pxExistingKnowledge);
                return;
            }
            else {

                pxExistingKnowledge->m_uStateInformation = 2u;
                pxExistingKnowledge->m_fTimer = m_fVisonCanSeeTimer + 0.1f;
            }
        }

        return;
    }

    if (pxExistingKnowledge != NULL) {


        if (pxExistingKnowledge->m_fTimer == 0.0f) {

            pxExistingKnowledge->m_fAge = 0.0f;
            pxExistingKnowledge->m_xPosition = xThreatPosition;
            pxExistingKnowledge->m_xFootPosition = pxThreat->GetPosition();
            pxExistingKnowledge->m_xDirection = xDirection;
            pxExistingKnowledge->m_uStateInformation = 1u;
        }

        return;
    }
    {
        Sniper2_Knowledge *pxKnowledge = m_pxKnowledgeSystem->CreateKnowledge();
        if (pxKnowledge != NULL) {

            pxKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
            pxKnowledge->m_uSourceGuid = pxThreat->GetGuid();
            pxKnowledge->m_uSourceClassification = pxThreat->GetClassification();
            pxKnowledge->m_iSenseID = 0;
            pxKnowledge->m_uTypeInformation = 1u;
            pxKnowledge->m_fAge = 0.0f;
            pxKnowledge->m_xPosition = xThreatPosition;
            pxKnowledge->m_xDirection = xDirection;
            pxKnowledge->m_fDistance = fDistance;
            pxKnowledge->m_uStateInformation = 0u;
            pxKnowledge->m_fTimer = m_fVisonCanSeeTimer;
            pxKnowledge->m_xPosition = xThreatPosition;
            pxKnowledge->m_xFootPosition = pxThreat->GetPosition();


            m_xVisionList.AddToList(pxKnowledge, true);
        }
    }
}

// match: 0x014D5BA0
// Sniper2_Sense_Vision_Vehicle::AddNewKnowledgeToList
void Sniper2_Sense_Vision_Vehicle::AddNewKnowledgeToList(Sniper2_Knowledge *pxKnowledge)
{
    Sniper2_Knowledge_System_Vehicle *pxKnowledgeSystem = GetVehicleKnowledgeSystem();

    if (pxKnowledgeSystem == NULL) {

        return;
    }

    bool bExists = false;

    Sniper2_Knowledge *pxExistingKnowledge = NULL;

    Asura_Hashed_List_It<Sniper2_Knowledge> xVisionIter(GetList(), true);

    while (!xVisionIter.Done()) {

        Sniper2_Knowledge *pxIterKnowledge = xVisionIter.GetCurrent();

        if (pxKnowledge->m_uSourceGuid == pxIterKnowledge->m_uSourceGuid) {

            pxExistingKnowledge = pxIterKnowledge;
            bExists = true;
            break;
        }

        xVisionIter.Next();
    }

    if (bExists) {

        pxExistingKnowledge->m_uSourceGuid = pxKnowledge->GetGuid();
        pxExistingKnowledge->m_uSourceClassification = pxKnowledge->m_uSourceClassification;
        pxExistingKnowledge->m_iSenseID = pxKnowledge->m_iSenseID;
        pxExistingKnowledge->m_uTypeInformation = pxKnowledge->m_uTypeInformation;

        pxExistingKnowledge->m_fAge = pxKnowledge->m_fAge;
        pxExistingKnowledge->m_fThreatValue = 0.0f;
        pxExistingKnowledge->m_xPosition = pxKnowledge->m_xPosition;
        pxExistingKnowledge->m_xFootPosition = pxKnowledge->m_xFootPosition;
        pxExistingKnowledge->m_xDirection = pxKnowledge->m_xPosition - pxKnowledgeSystem->GetOwnerVehicle()->GetPosition();
        pxExistingKnowledge->m_fDistance = pxExistingKnowledge->m_xDirection.Normalise();
        pxExistingKnowledge->m_fTimer = 0.0f;
    }
    else {

        Sniper2_Knowledge *pxNewKnowledge = m_pxKnowledgeSystem->CreateKnowledge();


        if (pxKnowledge != NULL) {

            pxNewKnowledge->m_uKnowledgeID = Axon_Knowledge_System<Sniper2_Knowledge>::GetNewKnowledgeID();
            pxNewKnowledge->m_uSourceGuid = pxKnowledge->GetGuid();
            pxNewKnowledge->m_uSourceClassification = pxKnowledge->m_uSourceClassification;
            pxNewKnowledge->m_iSenseID = pxKnowledge->m_iSenseID;
            pxNewKnowledge->m_uTypeInformation = pxKnowledge->m_uTypeInformation;
            pxNewKnowledge->m_uStateInformation = 2u;
            pxNewKnowledge->m_fAge = pxKnowledge->m_fAge;
            pxNewKnowledge->m_fThreatValue = 0.0f;
            pxNewKnowledge->m_xPosition = pxKnowledge->m_xPosition;
            pxNewKnowledge->m_xFootPosition = pxKnowledge->m_xFootPosition;
            pxNewKnowledge->m_xDirection = pxKnowledge->m_xDirection;
            pxNewKnowledge->m_fDistance = pxKnowledge->m_fDistance;
            pxNewKnowledge->m_fTimer = 0.0f;


            m_xVisionList.AddToList(pxNewKnowledge, true);
        }
    }
}

// match: 0x014D5F20
// Sniper2_Sense_Vision_Vehicle::IsCorrectClassification
bool Sniper2_Sense_Vision_Vehicle::IsCorrectClassification(unsigned int uClassification)
{
    if (uClassification != SNIPER2_ENTITYCLASS_ACTOR && uClassification != SNIPER2_ENTITYCLASS_TANK && uClassification != SNIPER2_ENTITYCLASS_TRUCK) {

        return false;
    }
    else {

        return true;
    }

}

// match: 0x014D5F90
// Sniper2_Sense_Vision_Vehicle::TargetingPrioritiesChanged
void Sniper2_Sense_Vision_Vehicle::TargetingPrioritiesChanged()
{

}

// match: 0x014D5FD0
// Sniper2_Sense_Vision_Vehicle::GetVisionKnowledgeOfActor
const Sniper2_Knowledge *Sniper2_Sense_Vision_Vehicle::GetVisionKnowledgeOfActor(const unsigned int uActorGuid) const
{
    return NULL;
}


// match: 0x014D6010
// Sniper2_Sense_Vision_Vehicle::RenderDebugInfo
void Sniper2_Sense_Vision_Vehicle::RenderDebugInfo()
{

}



// match: 0x014D6050
// Sniper2_Sense_Vision_Vehicle::GetVehicleKnowledgeSystem
Sniper2_Knowledge_System_Vehicle *Sniper2_Sense_Vision_Vehicle::GetVehicleKnowledgeSystem()
{
    return m_pxKnowledgeSystem;
}

// match: 0x014D6090
// Sniper2_Sense_Vision_Vehicle::AddKnowledgeToList
Sniper2_Knowledge *Sniper2_Sense_Vision_Vehicle::AddKnowledgeToList(const Sniper2_ServerEntity_PhysicalObject *pxThreatActor, const Asura_Vector_3 &xUsToThreatVec, const float fUsToThreatDist, Sniper2_Knowledge *pxKnowledge)
{
    return NULL;
}

// match: 0x014D60D0
// Sniper2_Sense_Vision_Vehicle::ShouldCullOnLOS
bool Sniper2_Sense_Vision_Vehicle::ShouldCullOnLOS(const Sniper2_ServerEntity_PhysicalObject *pxThreatActor)
{
    Sniper2_ServerEntity_Vehicle *pxOurVehicle = GetVehicleKnowledgeSystem()->GetOwnerVehicle();

    Asura_Vector_3 xUsToThreatVec = pxThreatActor->GetPosition() - m_xPosition;

    if (pxThreatActor->GetClassification() == SNIPER2_ENTITYCLASS_ACTOR) {

        const Sniper2_ServerEntity_Actor *pxActor = static_cast<const Sniper2_ServerEntity_Actor *>(pxThreatActor);

        if (pxActor != NULL) {

            Asura_Vector_3 xThreatPos;
            pxActor->GetChestPosition(xThreatPos, true);
            xUsToThreatVec = xThreatPos - m_xPosition;
        }
    }

    float fUsToThreatDist = xUsToThreatVec.Normalise();

    Asura_LOS_InputData xInputData(m_xPosition, xUsToThreatVec, pxOurVehicle->GetGuid(), fUsToThreatDist, true, 32776u);

    unsigned int uNumPassengers;
    unsigned int *pauPassengerGuids;

    if (pxOurVehicle->GetClassification() == SNIPER2_ENTITYCLASS_TANK) {

        uNumPassengers = 1u;
        pauPassengerGuids = new unsigned int[1];

        Sniper2_ServerVehicle_Tank *pxTank = static_cast<Sniper2_ServerVehicle_Tank *>(pxOurVehicle);

        if (pxTank != NULL) {

            *pauPassengerGuids = pxTank->GetCommanderGuid();
        }
    }
    else {

        uNumPassengers = 8u;
        pauPassengerGuids = new unsigned int[uNumPassengers];

        for (unsigned int u = 0; u < uNumPassengers; ++u) {

            pauPassengerGuids[u] = pxOurVehicle->GetPassengerGuid(u);
        }
    }

    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(true);

    const Asura_LOS_OutputData *pxOutputData = Sniper2_LOS::TestAgainstAlmostEverything(&xInputData, 0u, NULL, uNumPassengers, pauPassengerGuids);

    Sniper2_ClientEntity_PhysicalObject::SetUseIgnoreForAIVisionFlagInLOSTest(false);


    bool bHitEnvironment = pxOutputData->m_bHitEnvironment;
    unsigned int uHitGuid = pxOutputData->m_uHitEntity;
    float fDistToIntersection = pxOutputData->m_fDistanceToIntersection;

    delete[] pauPassengerGuids;

    if (!bHitEnvironment && (uHitGuid == pxThreatActor->GetGuid() || 0.01f > Asura_Maths::Abs(fDistToIntersection - fUsToThreatDist))) {

        return false;
    }

    return true;
}
