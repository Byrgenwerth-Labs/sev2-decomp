#include "Entity/DynamicLight/Asura_ClientEntity_DynamicLight.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "SpecialFX/Asura_Lightshaft.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Lightshaft/Asura_ClientEntity_Lightshaft.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/StaticMessages/Lights/Asura_Message_DynamicLight_Fade.h"
#include "Interface/Asura_CommandConsole.h"
#include "Light/Asura_Photon.h"
#include "Network/Asura_Message.h"
#include "Rendering/Asura_Colour.h"
#include "SpecialFX/Asura_Corona_System.h"





















// data: 0x01BA2A5C
static bool dvs_bAttachSunToCamera;
// data: 0x01BA2A5D
static bool g_bReadingFromChunkStream;




// data: 0x01BA2A74
Asura_Hashed_List<Asura_ClientEntity_DynamicLight> Asura_ClientEntity_DynamicLight::s_xList(6, false);



// match: 0x00DB05E0
Asura_Entity *Asura_ClientEntity_DynamicLight::CreateFromCreateMessage(const Asura_Message *pxMessage)
{
    ASURA_ASSERT(pxMessage, "No message to create from!");
    if (pxMessage == NULL) {

        return NULL;
    }
    ASURA_ASSERT(pxMessage->GetMsgID() == ASURA_MSG_CLIENTCREATE, "can only create from create message");
    if (pxMessage->GetMsgID() != ASURA_MSG_CLIENTCREATE) {

        return NULL;
    }
    Asura_ClientEntity_DynamicLight *pxNew = new Asura_ClientEntity_DynamicLight(AsuraEntityClass_DynamicLight, pxMessage->GetFromGuid());
    pxNew->HandleMessage(pxMessage);

    return pxNew;
}
























// match: 0x00DB0810
Asura_ClientEntity_DynamicLight::Asura_ClientEntity_DynamicLight(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity(usClassification, uGuid), Asura_Entity_Client(usClassification, uGuid), m_pxPhoton(NULL), m_iCoronaHandle(ASURA_INVALID_HANDLE), m_uLightShaftGUID(ASURA_GUID_UNREGISTERED), m_pxLightShaft(NULL)
{
    m_xState.m_uDynamicLight_Flags = 0;
    m_xState.m_fRed = 1.0f;
    m_xState.m_fGreen = 1.0f;
    m_xState.m_fBlue = 1.0f;
    m_xState.m_fRangeScale = 1.0f;
    m_xState.m_xPos = Asura_Maths::ZeroVector3;
    m_xState.m_xOrient = Asura_Maths::IdentityMatrix3x3;
    m_xState.m_fStrobeTimer = 0.0f;
    m_xState.m_fGraphFadeDir = 1.0f;
    m_xState.m_fGraphFadePos = 0.0f;
    m_xState.m_fFadeStart = 0.0f;
    m_xState.m_fFadeDuration = 0.0f;
    m_xState.m_uFadeFlags = 0;
    m_xState.m_fSrcR = 1.0f;
    m_xState.m_fSrcG = 1.0f;
    m_xState.m_fSrcB = 1.0f;
    m_xState.m_fSrcIntensity = 1.0f;
    m_xState.m_fSrcRange = 0.0f;
    m_xState.m_fDestR = 1.0f;
    m_xState.m_fDestG = 1.0f;
    m_xState.m_fDestB = 1.0f;
    m_xState.m_fDestIntensity = 1.0f;
    m_xState.m_fDestRange = 0.0f;
    m_xState.m_fCurrentBaseR = 1.0f;
    m_xState.m_fCurrentBaseG = 1.0f;
    m_xState.m_fCurrentBaseB = 1.0f;
    m_xState.m_fCurrentBaseIntensity = 1.0f;
    m_xState.m_fCurrentBaseRange = 0.0f;

    s_xList.AddToList(this, true);
}


// match: 0x00DB1320
Asura_ClientEntity_DynamicLight::~Asura_ClientEntity_DynamicLight()
{
    s_xList.RemoveFromList(this);

    if (m_iCoronaHandle != ASURA_INVALID_HANDLE) {

        Asura_Corona_System::DestroyCorona(m_iCoronaHandle);
        m_iCoronaHandle = ASURA_INVALID_HANDLE;
    }

    if (m_pxPhoton != NULL) {

        Asura_Photon_System::DestroyPhoton(m_pxPhoton);
        m_pxPhoton = NULL;
    }
}

// match: 0x00DB14D0
void Asura_ClientEntity_DynamicLight::ReadFromClientCreateStream(Asura_Chunk_Stream &xStream)
{
    const unsigned int uVersion = Asura_ServerEntity_DynamicLight::DYNLIGHT_CHUNK_VERSION;

    Asura_ServerEntity_DynamicLight::ExtractParamsFromChunkStream(m_xParams, xStream, uVersion);

    m_xState.ExtractFromChunkStream(xStream, uVersion);
    SetState(&m_xState);



}

// match: 0x00DB1570
void Asura_ClientEntity_DynamicLight::PostCreateInitialise()
{
    PARENT::PostCreateInitialise();

    if (ShouldUpdate()) {

        AddToUpdateableClientList(this);
    }
}

// match: 0x00DB1600
void Asura_ClientEntity_DynamicLight::OnEntityActivate()
{
    if (ShouldUpdate()) {

        AddToUpdateableClientList(this);
    }

    PARENT::OnEntityActivate();


    if (m_xParams.m_eType == ASURA_DYNAMICLIGHT_SUNLIGHT) {

        if (!Asura_CommandConsole::VarExists(L"Render.CSM.AttachSunToCamera")) {


            Asura_CommandConsole::AddVar(L"Render.CSM.AttachSunToCamera", &dvs_bAttachSunToCamera).SetRemoveType(Asura_CommandConsole::REMOVE_AT_RESET);
        }
    }


    UpdateParams();
}
// match: 0x00DB16F0
void Asura_ClientEntity_DynamicLight::OnEntityDeactivate()
{
    if (ShouldUpdate()) {

        RemoveFromUpdateableClientList(this);
    }

    PARENT::OnEntityDeactivate();

    UpdateParams();


    m_xState.m_bGraphFadeActive = false;
    m_xState.m_fGraphFadePos = 0.0f;
}


// match: 0x00DB17C0
bool Asura_ClientEntity_DynamicLight::ShouldUpdate()
{


    if (m_xState.m_bIsFadeActive || (m_xParams.m_uFlags & (ASURA_DYNAMICLIGHTFLAG_USEGRAPHCOLOUR | ASURA_DYNAMICLIGHTFLAG_USEGRAPHRANGE | ASURA_DYNAMICLIGHTFLAG_USEGRAPHFLICKER | ASURA_DYNAMICLIGHTFLAG_USESTROBE))) {

        return true;
    }

    if (m_xParams.m_uAttachedLightShaft != m_uLightShaftGUID) {

        return true;
    }

    if (m_xParams.m_eType == ASURA_DYNAMICLIGHT_SUNLIGHT) {

        return true;
    }

    return false;
}


// match: 0x00DB1860
void Asura_ClientEntity_DynamicLight::Update()
{



    if (m_xState.m_bIsFadeActive || (m_xParams.m_uFlags & (ASURA_DYNAMICLIGHTFLAG_USEGRAPHCOLOUR | ASURA_DYNAMICLIGHTFLAG_USEGRAPHRANGE | ASURA_DYNAMICLIGHTFLAG_USEGRAPHFLICKER | ASURA_DYNAMICLIGHTFLAG_USESTROBE))) {

        m_xState.UpdateFade(m_xParams);
        m_xState.UpdateCurrentRGB(m_xParams);



        UpdateLightColourAndRange();
    }

    if (m_xParams.m_uAttachedLightShaft != m_uLightShaftGUID) {

        UpdateLightShaft();
    }

    if (m_xParams.m_eType == ASURA_DYNAMICLIGHT_SUNLIGHT && IsEntityActive()) { // RULE-EXCEPTION: R17, the original body (lines 262-275) emits no code: compiled out in this build












    }

}


// match: 0x00DB1970
void Asura_ClientEntity_DynamicLight::SetParams(const Asura_DynamicLight_Parameters &xNewParams)
{

    m_xParams = xNewParams;



    m_xState.m_fCurrentBaseR = m_xParams.m_fBaseR;
    m_xState.m_fCurrentBaseG = m_xParams.m_fBaseG;
    m_xState.m_fCurrentBaseB = m_xParams.m_fBaseB;
    m_xState.m_fCurrentBaseIntensity = m_xParams.m_fBaseIntensity;
    m_xState.m_fCurrentBaseRange = m_xParams.m_fPhotonRange;


    m_xState.m_xPos = m_xParams.m_xPosition;
    m_xState.m_xOrient = m_xParams.m_xOrientation;
    m_xState.m_fRangeScale = 1.0f;
    m_xState.m_fRed = m_xParams.m_fBaseR * m_xParams.m_fBaseIntensity;
    m_xState.m_fGreen = m_xParams.m_fBaseG * m_xParams.m_fBaseIntensity;
    m_xState.m_fBlue = m_xParams.m_fBaseB * m_xParams.m_fBaseIntensity;

    UpdateParams();
}
// match: 0x00DB25D0
void Asura_ClientEntity_DynamicLight::UpdateParams()
{




    if ((m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME) && !(m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_WORLDSPACECLV)) {

        Asura_Vector_3 xRelPos = m_xParams.m_xLightVolume.CalculateCentre();
        m_xParams.m_xLightVolume.Displace(-xRelPos);
        Asura_Vector_3 xAbsPos = m_xParams.m_xPosition + xRelPos * m_xParams.m_xOrientation;

        Asura_Matrix_3x3 xOrient;
        m_xParams.m_xLightVolumeOrient.ToMatrix(xOrient);
        xOrient = xOrient * m_xParams.m_xOrientation;
        m_xParams.m_xLightVolumeOrient.FromMatrix(xOrient);
        m_xParams.m_xLightVolume.Displace(xAbsPos);



        m_xParams.m_uFlags |= ASURA_DYNAMICLIGHTFLAG_WORLDSPACECLV;
    }


    bool bDoActiveStuff = IsEntityActive();



















    if (bDoActiveStuff) {

        float fUOffset = 0.0f;
        float fVOffset = 0.0f;

        if (m_pxPhoton != NULL) {





            fUOffset = m_pxPhoton->m_fUScrollOfs;
            fVOffset = m_pxPhoton->m_fVScrollOfs;
            m_pxPhoton->ResetParameters();

        } else {


            m_pxPhoton = Asura_Photon_System::CreatePhoton();
        }

        if (m_pxPhoton != NULL) {


            switch (m_xParams.m_eType) {



            case ASURA_DYNAMICLIGHT_PHOTON:

            {

                m_pxPhoton->SetAsActive(true);
                m_pxPhoton->SetRange(0.0f, m_xParams.m_fPhotonRange);

                m_pxPhoton->SetFalloffPower(m_xParams.m_fFalloffPower);
                m_pxPhoton->SetFalloffScale(1.0f / (1.0f - m_xParams.m_fFalloffInnerRatio));

                m_pxPhoton->SetIsDirectional(false);

                if (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME) {

                    m_pxPhoton->SetCustomLightVolumeEnable(true);
                    m_pxPhoton->SetCustomLightVolume(m_xParams.m_xLightVolume);
                    m_pxPhoton->SetCustomLightVolumeOrient(m_xParams.m_xLightVolumeOrient);

                } else {

                    m_pxPhoton->SetCustomLightVolumeEnable(false);
                }

                m_pxPhoton->SetDistanceFade(true, m_xParams.m_fFadeoutStart, m_xParams.m_fFadeoutDist);

                int iProjCubeTexture = Asura_Texture_Management::GetIndexFromHashID(m_xParams.m_xProjCubeTextureID);
                m_pxPhoton->SetProjCubeTextureIndex(iProjCubeTexture);
                int iProjCubeBlurredTexture = Asura_Texture_Management::GetIndexFromHashID(m_xParams.m_xProjCubeBlurredTextureID);
                m_pxPhoton->SetProjCubeBlurredTextureIndex(iProjCubeBlurredTexture);

                m_pxPhoton->SetProjCubeLerpDist(m_xParams.m_fProjCubeLerpDist);

                break;
            }





            case ASURA_DYNAMICLIGHT_INFINITE:
            {
                m_pxPhoton->SetAsActive(true);
                m_pxPhoton->SetRange(0.0f, m_xParams.m_fPhotonRange);

                m_pxPhoton->SetFalloffPower(m_xParams.m_fFalloffPower);
                m_pxPhoton->SetFalloffScale(1.0f / (1.0f - m_xParams.m_fFalloffInnerRatio));

                m_pxPhoton->SetIsDirectional(true);


                m_pxPhoton->SetOrientation(m_xState.m_xOrient);

                if (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME) {

                    m_pxPhoton->SetCustomLightVolumeEnable(true);
                    m_pxPhoton->SetCustomLightVolume(m_xParams.m_xLightVolume);
                    m_pxPhoton->SetCustomLightVolumeOrient(m_xParams.m_xLightVolumeOrient);

                } else {

                    m_pxPhoton->SetCustomLightVolumeEnable(false);
                }

                m_pxPhoton->SetDistanceFade(true, m_xParams.m_fFadeoutStart, m_xParams.m_fFadeoutDist);

                break;
            }




            case ASURA_DYNAMICLIGHT_PROJECTOR:

            {
                int iTexture = Asura_Texture_Management::GetIndexFromHashID(m_xParams.m_uTextureHash);
                int iDetailTexture = Asura_Texture_Management::GetIndexFromHashID(m_xParams.m_uDetailTextureHash);

                m_pxPhoton->m_iTextureIndex = iTexture;
                m_pxPhoton->m_iDetailTextureIndex = iDetailTexture;
                m_pxPhoton->m_fDetailTextureScaleX = m_xParams.m_fDetailTextureScaleX;
                m_pxPhoton->m_fDetailTextureScaleY = m_xParams.m_fDetailTextureScaleY;


                m_pxPhoton->m_fFoV = m_xParams.m_fFoV;
                m_pxPhoton->m_fMinRange = m_xParams.m_fMinRange;
                m_pxPhoton->m_fMaxRange = m_xParams.m_fMaxRange;
                m_pxPhoton->m_bIsDirectional = (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_PARALLELPROJECTION) != 0;

                m_pxPhoton->m_fUVAspect = m_xParams.m_fAspect;
                m_pxPhoton->m_fScale = m_xParams.m_fScale;


                m_pxPhoton->m_bIsProjector = true;
                m_pxPhoton->m_bIsSpotlight = false;

                m_pxPhoton->m_fDistanceFadeStart = m_xParams.m_fFadeoutStart;
                m_pxPhoton->m_fDistanceFadeDist = m_xParams.m_fFadeoutDist;
                m_pxPhoton->m_fIntensity = 1.0f;

                m_pxPhoton->m_fFalloffPower = m_xParams.m_fFalloffPower;
                m_pxPhoton->m_fFalloffScale = 1.0f / (1.0f - m_xParams.m_fFalloffInnerRatio);

                m_pxPhoton->m_fUScrollSpeed = m_xParams.m_fUScrollSpeed;
                m_pxPhoton->m_fVScrollSpeed = m_xParams.m_fVScrollSpeed;
                m_pxPhoton->m_fUScrollRange = m_xParams.m_fUScrollRange;
                m_pxPhoton->m_fVScrollRange = m_xParams.m_fVScrollRange;


                if (m_xParams.m_fUScrollSpeed != 0.0f && m_xParams.m_fUScrollRange == 0.0f) {

                    m_pxPhoton->m_fUScrollOfs = fUOffset;
                }
                if (m_xParams.m_fVScrollSpeed != 0.0f && m_xParams.m_fVScrollRange == 0.0f) {

                    m_pxPhoton->m_fVScrollOfs = fVOffset;
                }

                if (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME) {

                    m_pxPhoton->SetCustomLightVolumeEnable(true);
                    m_pxPhoton->SetCustomLightVolume(m_xParams.m_xLightVolume);
                    m_pxPhoton->SetCustomLightVolumeOrient(m_xParams.m_xLightVolumeOrient);

                } else {

                    m_pxPhoton->SetCustomLightVolumeEnable(false);
                }
                break;
            }







            case ASURA_DYNAMICLIGHT_SPOTLIGHT:
            {
                m_pxPhoton->SetAngularFalloff(m_xParams.m_fInnerFoV, m_xParams.m_fFoV);
                m_pxPhoton->m_fFoV = m_xParams.m_fFoV;
                m_pxPhoton->m_fMinRange = m_xParams.m_fMinRange;
                m_pxPhoton->m_fMaxRange = m_xParams.m_fMaxRange;
                m_pxPhoton->m_bIsDirectional = false;


                m_pxPhoton->m_bIsProjector = true;
                m_pxPhoton->m_bIsSpotlight = true;

                m_pxPhoton->m_fDistanceFadeStart = m_xParams.m_fFadeoutStart;
                m_pxPhoton->m_fDistanceFadeDist = m_xParams.m_fFadeoutDist;
                m_pxPhoton->m_fIntensity = 1.0f;

                m_pxPhoton->m_fFalloffPower = m_xParams.m_fFalloffPower;
                m_pxPhoton->m_fFalloffScale = 1.0f / (1.0f - m_xParams.m_fFalloffInnerRatio);

                if (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME) {

                    m_pxPhoton->SetCustomLightVolumeEnable(true);
                    m_pxPhoton->SetCustomLightVolume(m_xParams.m_xLightVolume);
                    m_pxPhoton->SetCustomLightVolumeOrient(m_xParams.m_xLightVolumeOrient);

                } else {

                    m_pxPhoton->SetCustomLightVolumeEnable(false);
                }
                break;
            }





            case ASURA_DYNAMICLIGHT_SUNLIGHT:
            {
                m_pxPhoton->SetAsActive(true);
                m_pxPhoton->SetIsDirectional(false);
                m_pxPhoton->SetCustomLightVolumeEnable(false);
                m_pxPhoton->SetDistanceFade(false, 0.0f, 0.0f);
                m_pxPhoton->SetIsSunlight(true);

                Asura_ShadowParameters xShadowParams(0, 1.0f, 0.0f, 1.0f);
                m_pxPhoton->SetShadowParameters(xShadowParams);

                m_pxPhoton->SetProjCubeTextureIndex(ASURA_TEXTURE_NONE);
                m_pxPhoton->SetProjCubeBlurredTextureIndex(ASURA_TEXTURE_NONE);

                break;
            }

            default:
            {
                ASURA_ASSERTF(false, "Unknown dynamic light type (%d).", m_xParams.m_eType);
                Asura_Photon_System::DestroyPhoton(m_pxPhoton);
                m_pxPhoton = NULL;
            }
            }




            m_pxPhoton->SetShadowParameters(m_xParams.m_xShadowParams);
        }




        UpdatePosition();
        UpdateCorona();
        UpdateLightColourAndRange();

    } else {



        if (m_pxPhoton != NULL) {

            Asura_Photon_System::DestroyPhoton(m_pxPhoton);
            m_pxPhoton = NULL;
        }

        if (m_iCoronaHandle != ASURA_INVALID_HANDLE) {

            Asura_Corona_System::DestroyCorona(m_iCoronaHandle);
            m_iCoronaHandle = ASURA_INVALID_HANDLE;
        }

        if (m_pxLightShaft != NULL) {

            m_pxLightShaft->SetEnable(false);
        }

    }
}


// match: 0x00DB3B80
void Asura_ClientEntity_DynamicLight::SetPositionAndOrientation(const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xMat)
{


    m_xParams.m_xPosition = xPos;
    m_xParams.m_xOrientation = xMat;
    UpdatePosition();
}
// match: 0x00DB3C00
void Asura_ClientEntity_DynamicLight::UpdatePosition()
{



    m_xState.m_xPos = m_xParams.m_xPosition;
    m_xState.m_xOrient = m_xParams.m_xOrientation;





    if (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_MOVING) {

        Asura_Euler_3 xAngles;
        Asura_Matrix_3x3 xRot;

        float fTime = Asura_Timers::GetLocalScaledTime();
        float fPhase = m_xParams.m_fRotationOffset;


        for (unsigned int u = 0; u < 3; u++) {

            xAngles[u] = (fPhase + fTime) * m_xParams.m_xRotSpeed[u];

            if (m_xParams.m_abSwing[u]) {

                xAngles[u] = m_xParams.m_xSwingDist[u] * Asura_Maths::Sine(xAngles[u]);
            }
        }

        xAngles.ToMatrix(xRot);

        m_xState.m_xOrient = m_xState.m_xOrient * xRot;
    }





    if (m_xParams.m_uMasterEntity != ASURA_GUID_UNREGISTERED) {


        Asura_ServerEntity_PhysicalObject *pxMasterSvr = Asura_ServerEntity_PhysicalObject::FindEntity(m_xParams.m_uMasterEntity);
        Asura_ClientEntity_PhysicalObject *pxMasterClient = Asura_ClientEntity_PhysicalObject::FindEntity(m_xParams.m_uMasterEntity);

        if (pxMasterSvr != NULL || pxMasterClient != NULL) {

            Asura_Matrix_3x3 xMasterOrient;
            Asura_Vector_3 xMasterPos;


            bool bNoMaster = false;

            if (pxMasterClient != NULL) {

                xMasterOrient = pxMasterClient->GetCurrentOrientation();
                xMasterPos = pxMasterClient->GetCurrentPosition();
                bNoMaster = pxMasterClient->IsDestroyed();

            } else {

                xMasterOrient = pxMasterSvr->GetOrientation();
                xMasterPos = pxMasterSvr->GetPosition();
                bNoMaster = pxMasterSvr->IsDestroyed();
            }


            if (bNoMaster && m_xState.m_bFoundMaster) {


                SetSleeping(true);
                m_xState.m_bFoundMaster = false;














            } else {

                m_xState.m_bFoundMaster = true;
                SetSleeping(false);




























                if (m_xParams.m_uMasterMarker != 0 && pxMasterClient != NULL) {

                    pxMasterClient->GetMarkerLocationFromHash(m_xParams.m_uMasterMarker, &m_xState.m_xPos, &m_xState.m_xOrient, true, -1, false);

                } else {

                    m_xState.m_xPos = m_xParams.m_xOffsetFromMaster;
                    m_xState.m_xPos = m_xState.m_xPos * xMasterOrient;
                    m_xState.m_xPos = xMasterPos + m_xState.m_xPos;
                    m_xState.m_xOrient = xMasterOrient;
                }
            }


        } else {

            if (!g_bReadingFromChunkStream) {


                SetSleeping(true);
            }
        }
    }













    if (m_pxPhoton != NULL) {

        m_pxPhoton->SetPosition(m_xState.m_xPos);

        m_pxPhoton->SetOrientation(m_xState.m_xOrient);

        if (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEPHOTONLIMITINGANGLES) {

            m_pxPhoton->SetLimitAnglesEnabled(true);


            m_pxPhoton->SetAngularFalloff(m_xParams.m_fLimitingAngleInner, m_xParams.m_fLimitingAngleOuter);
            m_pxPhoton->SetFOV(m_xParams.m_fLimitingAngleOuter);

        } else {

            m_pxPhoton->SetLimitAnglesEnabled(false);
        }

        m_pxPhoton->UpdateVertices();
    }

    if (m_iCoronaHandle != ASURA_INVALID_HANDLE) {

        Asura_Corona_System::SetPosition(m_iCoronaHandle, m_xState.m_xPos);
    }

    UpdateLightShaft();
}

// match: 0x00DB4530
void Asura_ClientEntity_DynamicLight::UpdateLightShaft()
{


    if (m_xParams.m_uAttachedLightShaft != m_uLightShaftGUID) {


        Asura_ClientEntity_LightShaft *pxShaft = Asura_ClientEntity_LightShaft::FindEntity(m_uLightShaftGUID);
        if (pxShaft != NULL) {

            pxShaft->DetachFromLight();

            if (m_pxLightShaft != NULL) {

                m_pxLightShaft = NULL;
                m_uLightShaftGUID = ASURA_GUID_UNREGISTERED;
            }
        }

        if (m_xParams.m_uAttachedLightShaft != ASURA_GUID_UNREGISTERED) {

            pxShaft = Asura_ClientEntity_LightShaft::FindEntity(m_xParams.m_uAttachedLightShaft);

            if (pxShaft != NULL) {

                m_pxLightShaft = pxShaft->GetLightShaft();

                if (m_pxLightShaft != NULL) {

                    pxShaft->AttachToLight();

                    m_uLightShaftGUID = m_xParams.m_uAttachedLightShaft;
                    UpdatePosition();
                }
            }
        }
    }

    if (m_pxLightShaft != NULL) {

        m_pxLightShaft->SetPosition(m_xState.m_xPos);
        m_pxLightShaft->SetOrientation(m_xState.m_xOrient);
        m_pxLightShaft->UpdateBoundingBox();
        m_pxLightShaft->SetEnable(IsEntityActive());
    }
}

// match: 0x00DB4860
void Asura_ClientEntity_DynamicLight::UpdateCorona()
{
    if (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_HASCORONA) {

        if (m_iCoronaHandle == ASURA_INVALID_HANDLE) {

            m_iCoronaHandle = Asura_Corona_System::CreateCorona();
        }

        int iTextureIndex = Asura_Texture_Management::GetIndexFromHashID(m_xParams.m_uCoronaTextureHash);


        Asura_Corona_System::SetPosition(m_iCoronaHandle, m_xParams.m_xPosition);
        Asura_Corona_System::SetRadius(m_iCoronaHandle, m_xParams.m_fCoronaRadius);
        Asura_Corona_System::SetTextureIndex(m_iCoronaHandle, iTextureIndex);
        Asura_Corona_System::SetFlag_DontFadeWithDistance(m_iCoronaHandle, (m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_DONTFADECORONAWITHDIST) != 0);
        Asura_Corona_System::SetVolumetricDepthScale(m_iCoronaHandle, m_xParams.m_fCoronaVolumetricDepthScale);



    } else if (m_iCoronaHandle != ASURA_INVALID_HANDLE) {

        Asura_Corona_System::DestroyCorona(m_iCoronaHandle);
        m_iCoronaHandle = ASURA_INVALID_HANDLE;
    }
}


// match: 0x00DB4A60
void Asura_ClientEntity_DynamicLight::UpdateLightColourAndRange()
{


    if (m_pxPhoton != NULL) {

        m_pxPhoton->SetColours(m_xState.m_fRed, m_xState.m_fGreen, m_xState.m_fBlue);

        if (m_pxPhoton->GetIsProjector()) {

            m_pxPhoton->m_fFoV = m_xParams.m_fFoV * m_xState.m_fRangeScale;


            if (m_pxPhoton->GetIsSpotlight()) {

                m_pxPhoton->SetAngularFalloff(m_xParams.m_fInnerFoV * m_xState.m_fRangeScale, m_xParams.m_fFoV * m_xState.m_fRangeScale);
            }

            m_pxPhoton->UpdateVertices();

        } else {

            m_pxPhoton->SetRange(0.0f, m_xState.m_fCurrentBaseRange * m_xState.m_fRangeScale);
        }
    }


    if (m_iCoronaHandle != ASURA_INVALID_HANDLE) {


        float fCoronaRed = Asura_Maths::ClampToRange<float>(m_xState.m_fRed * 2.0f, 0.0f, 1.0f);
        float fCoronaGreen = Asura_Maths::ClampToRange<float>(m_xState.m_fGreen * 2.0f, 0.0f, 1.0f);
        float fCoronaBlue = Asura_Maths::ClampToRange<float>(m_xState.m_fBlue * 2.0f, 0.0f, 1.0f);
        Asura_Corona_System::SetColour(m_iCoronaHandle, fCoronaRed, fCoronaGreen, fCoronaBlue);
    }


    if (m_pxLightShaft != NULL) {

        Asura_RGBA xColour(m_xState.m_fRed, m_xState.m_fGreen, m_xState.m_fBlue, 1.0f);
        m_pxLightShaft->SetInheritedColour(xColour);
    }
}


// match: 0x00DB5070
void Asura_ClientEntity_DynamicLight::UpdatePositionAfterEntityUpdate()
{
    if (IsEntityActive() || m_xState.m_bSleeping) {





        if ((m_xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_MOVING) || m_xParams.m_uMasterEntity != ASURA_GUID_UNREGISTERED || m_xParams.m_uAttachedLightShaft != m_uLightShaftGUID) {

            UpdatePosition();
        }
    }
}
// match: 0x00DB5130
void Asura_ClientEntity_DynamicLight::SetSleeping(bool bSleep)
{
    m_xState.m_bSleeping = bSleep;

    if (m_pxPhoton != NULL) {

        m_pxPhoton->SetAsActive(!bSleep);
    }
    if (m_iCoronaHandle != ASURA_INVALID_HANDLE) {

        Asura_Corona_System::SetFlag_Hidden(m_iCoronaHandle, bSleep);
    }
    if (m_pxLightShaft != NULL) {

        m_pxLightShaft->SetEnable(!bSleep);
    }
}
// match: 0x00DB52B0
int Asura_ClientEntity_DynamicLight::GetDynamicLightSourceHandle() const
{
    return m_pxPhoton ? m_pxPhoton->GetHandle() : ASURA_INVALID_HANDLE;
}
// match: 0x00DB5380
const Asura_Vector_3 &Asura_ClientEntity_DynamicLight::GetDynamicLightPosition() const
{
    return m_pxPhoton ? m_pxPhoton->GetPosition() : Asura_Maths::ZeroVector3;
}
// match: 0x00DB5460
const Asura_Matrix_3x3 &Asura_ClientEntity_DynamicLight::GetDynamicLightOrientation() const
{
    return m_pxPhoton ? m_pxPhoton->GetOrientation() : Asura_Maths::IdentityMatrix3x3;
}


// match: 0x00DB5540
void Asura_ClientEntity_DynamicLight::RenderLightVolume()
{
    if (m_pxPhoton != NULL) {

        m_pxPhoton->RenderLightVolume(0xFFFFFF00, false);
    }
}



// match: 0x00DB55B0
bool Asura_ClientEntity_DynamicLight::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_CLIENTCREATE:

    {
        g_bReadingFromChunkStream = true;

        Asura_Chunk_Memory_Stream xStream(pxMessage->GetDataSize(), pxMessage->GetData());
        ReadFromClientCreateStream(xStream);











        SetParams(m_xParams);


        g_bReadingFromChunkStream = false;

        return true;
    }

    case ASURA_MSG_CLIENTUPDATE:
    {
        const Asura_Message_DynamicLight_ClientUpdate *pxUpdate = static_cast<const Asura_Message_DynamicLight_ClientUpdate *>(pxMessage->GetData());
        if (pxUpdate != NULL) {

            pxUpdate->FillOutLight(m_xState);
        }

        if (ShouldUpdate()) {

            AddToUpdateableClientList(this);
        }

        return true;
    }


    case ASURA_MSG_TRIGGER:
        m_xState.Trigger();
        return true;


    case ASURA_MSG_UNTRIGGER:
        m_xState.Untrigger();
        return true;

    case ASURA_MSG_DYNAMICLIGHT_FADE:
    {
        const Asura_Message_DynamicLight_Fade *pxData = static_cast<const Asura_Message_DynamicLight_Fade *>(pxMessage->GetData());
        m_xState.StartFade(pxData);

        if (ShouldUpdate()) {

            AddToUpdateableClientList(this);
        }

        return true;
    }


    default:
        return PARENT::HandleMessage(pxMessage);
    }
}




// match: 0x00DB5900
void Asura_ClientEntity_DynamicLight::SetState(Asura_ClientEntity_DynamicLight_State *pxState)
{
    m_xState = *pxState;

    m_xState.UpdateCurrentRGB(m_xParams);
    UpdatePosition();
    UpdateLightColourAndRange();
    UpdateCorona();
    UpdateLightShaft();
}



// match: 0x00DB5A80
void Asura_ClientEntity_DynamicLight_State::UpdateCurrentRGB(const Asura_DynamicLight_Parameters &xParams)
{
    m_fRed = m_fCurrentBaseR * m_fCurrentBaseIntensity;
    m_fGreen = m_fCurrentBaseG * m_fCurrentBaseIntensity;
    m_fBlue = m_fCurrentBaseB * m_fCurrentBaseIntensity;


    Asura_RGBA xRGBA = xParams.m_xColourRangeGraph.GetValueAtTime(m_fFadeTimer);

    if (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHCOLOUR) {

        m_fRed *= xRGBA.m_fR;
        m_fGreen *= xRGBA.m_fG;
        m_fBlue *= xRGBA.m_fB;
    }

    if (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHRANGE) {


        m_fRangeScale = Asura_Maths::Max(0.0f, xRGBA.m_fA);
    }


    if (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHFLICKER) {




        float fFlickerAmount = xParams.m_xFlickerGraph.GetValueAtTime(m_fFadeTimer) * Asura_Timers::GetGameTimeScale();

        float fMin = Asura_Maths::ClampToRange<float>(1.0f - fFlickerAmount, 0.0f, 1.0f);
        float fFlicker = Asura_Random::GetFloat(fMin, 1.0f);

        m_fRed *= fFlicker;
        m_fGreen *= fFlicker;
        m_fBlue *= fFlicker;
    }



    if (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USESTROBE) {

        if (Asura_Timers::GetLocalScaledTime() > m_fStrobeTimer) {

            m_bStrobeLightOn = !m_bStrobeLightOn;

            if (m_bStrobeLightOn) {

                m_fStrobeTimer = Asura_Timers::GetLocalScaledTime() + Asura_Random::GetFloat(xParams.m_fStrobeMinTimeOn, xParams.m_fStrobeMaxTimeOn);

            } else {

                m_fStrobeTimer = Asura_Timers::GetLocalScaledTime() + Asura_Random::GetFloat(xParams.m_fStrobeMinTimeOff, xParams.m_fStrobeMaxTimeOff);
            }
        }

        if (!m_bStrobeLightOn) {



            m_fRed = m_fGreen = m_fBlue = 0.0f;
        }
    }

}
