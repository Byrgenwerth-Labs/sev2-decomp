#include "Entity/DynamicLight/Asura_ServerEntity_DynamicLight.h"
#include "Animation/Asura_AnimationBlend.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/StaticMessages/Lights/Asura_Message_DynamicLight_Fade.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Colour.h"
#include "SpecialFX/Asura_Corona_System.h"






















// data: 0x01BA2AB4
Asura_Hashed_List<Asura_ServerEntity_DynamicLight> Asura_ServerEntity_DynamicLight::s_xList(6);













// match: 0x00DB87C0
Asura_ServerEntity_DynamicLight::Asura_ServerEntity_DynamicLight(unsigned short usClassification, unsigned int uGuid)
    : Asura_Entity_Server(usClassification, uGuid)
{
    SetAlwaysUpdateClient(false);
    m_xState.InitialiseFromParams(m_xParams);


    s_xList.AddToList(this, true);
}
// match: 0x00DB89B0
Asura_ServerEntity_DynamicLight::~Asura_ServerEntity_DynamicLight()
{
    s_xList.RemoveFromList(this);
}
// match: 0x00DB8A30
Asura_Entity *Asura_ServerEntity_DynamicLight::Create(unsigned int uGuid)
{
    return new Asura_ServerEntity_DynamicLight(AsuraEntityClass_DynamicLight, uGuid);
}
// match: 0x00DB8AE0
void Asura_ServerEntity_DynamicLight::CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream)
{
    Asura_ServerEntity_DynamicLight *pxNew = new Asura_ServerEntity_DynamicLight(AsuraEntityClass_DynamicLight, uGuid);
    pxNew->ReadFromChunkStream(xStream);
}
// match: 0x00DB8BB0
void Asura_ServerEntity_DynamicLight::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= DYNLIGHT_CHUNK_VERSION, "Unhandled Asura_ServerEntity_DynamicLight chunk version");

    if (uVersion >= 11u) {

        PARENT::ReadFromChunkStream(xStream);
    }

    ExtractParamsFromChunkStream(m_xParams, xStream, uVersion);

    bool bHasState = false;
    if (uVersion >= 12u) {

        xStream >> bHasState;

        if (bHasState) {

            m_xState.ExtractFromChunkStream(xStream, uVersion);
        }
    }
    if (!bHasState) {


        m_xState.InitialiseFromParams(m_xParams);
    }

    SetNeverUpdates(true);








}
// match: 0x00DB8D60
void Asura_ServerEntity_DynamicLight::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << DYNLIGHT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);



    WriteParamsToChunkStream(m_xParams, xStream);










    {
        const bool bHasState = true;
        xStream << bHasState;
        m_xState.WriteToChunkStream(xStream);
    }


}

// match: 0x00DB8E10
void Asura_ServerEntity_DynamicLight::ExtractParamsFromChunkStream(Asura_DynamicLight_Parameters &xParams, Asura_Chunk_Stream &xStream, unsigned int uVersion)
{

    if (uVersion > 1u) {

        int iType;
        xStream >> iType;
        xParams.m_eType = static_cast<ASURA_DYNAMICLIGHT_TYPE>(iType);

        xStream >> xParams.m_uFlags;
        xStream >> xParams.m_xPosition;
        xStream >> xParams.m_xOrientation;
        xStream >> xParams.m_fFadeoutStart;
        xStream >> xParams.m_fFadeoutDist;

        if (uVersion >= 11u) {

            unsigned int uBoolVals;
            xStream >> uBoolVals;
            for (unsigned int u = 0u; u < 3u; ++u) {

                xParams.m_abSwing[u] = (uBoolVals & (1 << u)) ? true : false;
            }
            xStream >> xParams.m_xRotSpeed;
            xStream >> xParams.m_xSwingDist;
        }
        else {

            float fTemp;

            for (unsigned int u = 0u; u < 3u; ++u) {

                int iBoolVal;
                xStream >> iBoolVal;
                xParams.m_abSwing[u] = iBoolVal ? true : false;
                xStream >> fTemp;
                xParams.m_xRotSpeed[u] = Asura_Maths::DegToRad(fTemp);
                xStream >> fTemp;
                xParams.m_xSwingDist[u] = Asura_Maths::DegToRad(fTemp);
            }
        }
        xStream >> xParams.m_fRotationOffset;

        xStream >> xParams.m_fPhotonRange;

        if (uVersion >= 11u) {

            xStream >> xParams.m_fLimitingAngleInner;
            xStream >> xParams.m_fLimitingAngleOuter;

        } else if (uVersion > 7u) {

            float fTemp;
            xStream >> fTemp;
            xParams.m_fLimitingAngleInner = Asura_Maths::DegToRad(fTemp);
            xStream >> fTemp;
            xParams.m_fLimitingAngleOuter = Asura_Maths::DegToRad(fTemp);
        }


        if (uVersion > 8u) {




            Asura_String xDummy;
            xStream >> xDummy;

            xStream >> xParams.m_xProjCubeTextureID;
        }

        if (uVersion > 9u) {




            Asura_String xDummy;
            xStream >> xDummy;

            xStream >> xParams.m_xProjCubeBlurredTextureID;
            xStream >> xParams.m_fProjCubeLerpDist;
        }

        if (uVersion > 2u) {


            xStream >> xParams.m_xLightVolume;
        }

        xStream >> xParams.m_xLightVolumeOrient;
        xStream >> xParams.m_uTextureHash;
        xStream >> xParams.m_uDetailTextureHash;
        xStream >> xParams.m_fDetailTextureScaleX;
        if (uVersion > 12u) {

            xStream >> xParams.m_fDetailTextureScaleY;

        } else {

            xParams.m_fDetailTextureScaleY = xParams.m_fDetailTextureScaleX;
        }
        xStream >> xParams.m_fMinRange;
        xStream >> xParams.m_fMaxRange;
        if (uVersion < 17u) {

            xStream.Skip(4u);
        }

        if (uVersion >= 11u) {

            xStream >> xParams.m_fFoV;
            xStream >> xParams.m_fInnerFoV;

        } else {

            float fTemp;
            xStream >> fTemp;
            xParams.m_fFoV = Asura_Maths::DegToRad(fTemp);
            xStream >> fTemp;
            xParams.m_fInnerFoV = Asura_Maths::DegToRad(fTemp);
        }

        xStream >> xParams.m_fScale;
        xStream >> xParams.m_fAspect;
        xStream >> xParams.m_uMasterEntity;
        xStream >> xParams.m_xOffsetFromMaster;
        xStream >> xParams.m_uMasterMarker;

        if (uVersion > 6u) {

            xStream >> xParams.m_uAttachedLightShaft;
        }

        if (uVersion < 14u) {

            xStream.Skip(4u);
        }
        xStream >> xParams.m_fCoronaRadius;
        xStream >> xParams.m_uCoronaTextureHash;

        if (uVersion > 5u) {

            xStream >> xParams.m_fCoronaVolumetricDepthScale;

        } else {

            xParams.m_fCoronaVolumetricDepthScale = Asura_Corona_System::GetDefaultVolumetricDepthScale();
        }

        xStream >> xParams.m_fFalloffInnerRatio;
        xStream >> xParams.m_fFalloffPower;
        xStream >> xParams.m_fBaseIntensity;
        xStream >> xParams.m_fBaseR;
        xStream >> xParams.m_fBaseG;
        xStream >> xParams.m_fBaseB;
        xStream >> xParams.m_fGraphDuration;
        xStream >> xParams.m_fGraphTimerOffset;


        if (xParams.m_fStrobeMinTimeOff > xParams.m_fStrobeMaxTimeOff) {

            xParams.m_fStrobeMaxTimeOff = xParams.m_fStrobeMinTimeOff;
        }
        if (xParams.m_fStrobeMinTimeOn > xParams.m_fStrobeMaxTimeOn) {

            xParams.m_fStrobeMaxTimeOn = xParams.m_fStrobeMinTimeOn;
        }

        xStream >> xParams.m_fStrobeMinTimeOff;
        xStream >> xParams.m_fStrobeMaxTimeOff;
        xStream >> xParams.m_fStrobeMinTimeOn;
        xStream >> xParams.m_fStrobeMaxTimeOn;

        if (uVersion > 3u) {

            xStream >> xParams.m_fUScrollSpeed;
            xStream >> xParams.m_fVScrollSpeed;
            xStream >> xParams.m_fUScrollRange;
            xStream >> xParams.m_fVScrollRange;

        } else {

            xParams.m_fUScrollSpeed = xParams.m_fVScrollSpeed = 0.0f;
            xParams.m_fUScrollRange = xParams.m_fVScrollRange = 0.0f;
        }

        if (uVersion > 4u && uVersion < 17u) {

            xStream.Skip(0x18u);
        }







        Asura_String xDummy;
        xStream >> xDummy;
        xStream >> xDummy;
        xStream >> xDummy;



        xParams.m_xColourRangeGraph.ReadFromChunkStream(xStream);
        xParams.m_xFlickerGraph.ReadFromChunkStream(xStream);



        xParams.m_xShadowParams.ReadFromChunkStream(xStream);
    }

    if (uVersion < 14u) {




        xParams.m_xShadowParams.m_uFlags &= 0x12u;
    }
}



// match: 0x00DB9820
void Asura_ServerEntity_DynamicLight::WriteParamsToChunkStream(const Asura_DynamicLight_Parameters &xParams, Asura_Chunk_Stream &xStream)
{
    Asura_String xNullString;
    xStream << xParams.m_eType;
    xStream << xParams.m_uFlags;
    xStream << xParams.m_xPosition;
    xStream << xParams.m_xOrientation;
    xStream << xParams.m_fFadeoutStart;
    xStream << xParams.m_fFadeoutDist;

    unsigned int uBoolVals = 0u;
    for (unsigned int u = 0u; u < 3u; ++u) {

        if (xParams.m_abSwing[u]) {

            uBoolVals += 1 << u;
        }
    }
    xStream << uBoolVals;
    xStream << xParams.m_xRotSpeed;
    xStream << xParams.m_xSwingDist;
    xStream << xParams.m_fRotationOffset;

    xStream << xParams.m_fPhotonRange;
    xStream << xParams.m_fLimitingAngleInner;
    xStream << xParams.m_fLimitingAngleOuter;




    xStream << xNullString;

    xStream << xParams.m_xProjCubeTextureID;



    xStream << xNullString;

    xStream << xParams.m_xProjCubeBlurredTextureID;
    xStream << xParams.m_fProjCubeLerpDist;
    xStream << xParams.m_xLightVolume;
    xStream << xParams.m_xLightVolumeOrient;
    xStream << xParams.m_uTextureHash;
    xStream << xParams.m_uDetailTextureHash;
    xStream << xParams.m_fDetailTextureScaleX;
    xStream << xParams.m_fDetailTextureScaleY;
    xStream << xParams.m_fMinRange;
    xStream << xParams.m_fMaxRange;
    xStream << xParams.m_fFoV;
    xStream << xParams.m_fInnerFoV;
    xStream << xParams.m_fScale;
    xStream << xParams.m_fAspect;
    xStream << xParams.m_uMasterEntity;
    xStream << xParams.m_xOffsetFromMaster;
    xStream << xParams.m_uMasterMarker;
    xStream << xParams.m_uAttachedLightShaft;
    xStream << xParams.m_fCoronaRadius;
    xStream << xParams.m_uCoronaTextureHash;
    xStream << xParams.m_fCoronaVolumetricDepthScale;
    xStream << xParams.m_fFalloffInnerRatio;
    xStream << xParams.m_fFalloffPower;
    xStream << xParams.m_fBaseIntensity;
    xStream << xParams.m_fBaseR;
    xStream << xParams.m_fBaseG;
    xStream << xParams.m_fBaseB;
    xStream << xParams.m_fGraphDuration;
    xStream << xParams.m_fGraphTimerOffset;
    xStream << xParams.m_fStrobeMinTimeOff;
    xStream << xParams.m_fStrobeMaxTimeOff;
    xStream << xParams.m_fStrobeMinTimeOn;
    xStream << xParams.m_fStrobeMaxTimeOn;

    xStream << xParams.m_fUScrollSpeed;
    xStream << xParams.m_fVScrollSpeed;
    xStream << xParams.m_fUScrollRange;
    xStream << xParams.m_fVScrollRange;







    xStream << xNullString;
    xStream << xNullString;
    xStream << xNullString;



    bool bSamplesOnly = true;




    xParams.m_xColourRangeGraph.WriteToChunkStream(xStream, bSamplesOnly, false);
    xParams.m_xFlickerGraph.WriteToChunkStream(xStream, bSamplesOnly, false);


    xParams.m_xShadowParams.WriteToChunkStream(xStream);
}





// match: 0x00DB9E70
bool Asura_ServerEntity_DynamicLight::HandleMessage(const Asura_Message *pxMessage)
{

    switch (pxMessage->GetMsgID()) {


    case ASURA_MSG_TRIGGER:


        m_xState.Trigger();
        SetNeverUpdates(false);

        if (IsEntityActive()) {


            Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
        }
        return true;



    case ASURA_MSG_UNTRIGGER:
        m_xState.Untrigger();
        SetNeverUpdates(false);

        if (IsEntityActive()) {


            Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
        }
        return true;

    case ASURA_MSG_DYNAMICLIGHT_FADE:

    {
        const Asura_Message_DynamicLight_Fade *pxData = static_cast<const Asura_Message_DynamicLight_Fade *>(pxMessage->GetData());

        m_xState.StartFade(pxData);


        if (m_xState.m_uFadeFlags & 8u) {

            SetEntityActive(true);
        }
        SetNeverUpdates(false);

        if (IsEntityActive()) {


            Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
        }
        return true;
    }
    }

    return PARENT::HandleMessage(pxMessage);


}
// match: 0x00DBA050
void Asura_ServerEntity_DynamicLight::Update()
{
    PARENT::Update();

    if (!m_xState.UpdateFade(m_xParams)) {


        SetEntityActive(false);
    }

    if (!m_xState.m_bIsFadeActive && !m_xState.m_bGraphFadeActive) {


        SetNeverUpdates(true);
    }
}










































































// match: 0x00DBA110
void Asura_ServerEntity_DynamicLight::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Chunk_Memory_Stream &xStream = AcquireCreateStream();





    WriteToClientCreateStream(xStream);

    unsigned int uSize = xStream.GetPosition();

    Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_CLIENTCREATE, uSize, GetClassification(), xStream.GetStartAddress());
    if (pxMessage != NULL) {

        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {

            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}
// match: 0x00DBA260
void Asura_ServerEntity_DynamicLight::WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const
{

    WriteParamsToChunkStream(m_xParams, xStream);


    m_xState.WriteToChunkStream(xStream);
}
// match: 0x00DBA2E0
void Asura_ServerEntity_DynamicLight::MakeClientUpdateMessage()
{
    Asura_Message *pxMsg = Asura_Network::CreateMessage(ASURA_MSG_CLIENTUPDATE, sizeof(Asura_Message_DynamicLight_ClientUpdate), GetClassification(), NULL);
    if (pxMsg == NULL) { return; }

    Asura_Message_DynamicLight_ClientUpdate *pxMsgData = static_cast<Asura_Message_DynamicLight_ClientUpdate *>(pxMsg->GetData());
    pxMsgData->FillInLight(m_xState);

    Send(pxMsg, 2);
}


// match: 0x00DBA390
bool Asura_ServerEntity_DynamicLight::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    switch (uProperty) {

    case 0x02A6AF24u:

        xValue = m_xParams.m_xPosition;
        return true;
    }



    return PARENT::GetProperty(uProperty, xValue, xAdditionalData);


}






// match: 0x00DBA430
void Asura_ServerEntity_DynamicLight_State::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << m_uDynamicLight_Flags;

    xStream << m_fGraphFadeDir;
    xStream << m_fGraphFadePos;

    float fFadeProgress = m_fFadeStart - Asura_Timers::GetLocalScaledTime();
    xStream << fFadeProgress;
    xStream << m_fFadeDuration;
    xStream << m_uFadeFlags;

    xStream << m_fSrcR;
    xStream << m_fSrcG;
    xStream << m_fSrcB;
    xStream << m_fSrcIntensity;
    xStream << m_fSrcRange;
    xStream << m_fDestR;
    xStream << m_fDestG;
    xStream << m_fDestB;
    xStream << m_fDestIntensity;
    xStream << m_fDestRange;

    xStream << m_fCurrentBaseR;
    xStream << m_fCurrentBaseG;
    xStream << m_fCurrentBaseB;
    xStream << m_fCurrentBaseIntensity;
    xStream << m_fCurrentBaseRange;
}

// match: 0x00DBA660
void Asura_ServerEntity_DynamicLight_State::ExtractFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion)
{
    xStream >> m_uDynamicLight_Flags;

    if (uVersion < 16u) {

        xStream.Skip(0x40u);
    }

    xStream >> m_fGraphFadeDir;
    xStream >> m_fGraphFadePos;

    float fFadeProgress;
    xStream >> fFadeProgress;
    m_fFadeStart = Asura_Timers::GetLocalScaledTime() + fFadeProgress;

    xStream >> m_fFadeDuration;
    xStream >> m_uFadeFlags;

    xStream >> m_fSrcR;
    xStream >> m_fSrcG;
    xStream >> m_fSrcB;
    xStream >> m_fSrcIntensity;
    xStream >> m_fSrcRange;
    xStream >> m_fDestR;
    xStream >> m_fDestG;
    xStream >> m_fDestB;
    xStream >> m_fDestIntensity;
    xStream >> m_fDestRange;

    xStream >> m_fCurrentBaseR;
    xStream >> m_fCurrentBaseG;
    xStream >> m_fCurrentBaseB;
    xStream >> m_fCurrentBaseIntensity;
    xStream >> m_fCurrentBaseRange;
}
// match: 0x00DBA8B0
void Asura_ServerEntity_DynamicLight_State::InitialiseFromParams(const Asura_DynamicLight_Parameters &xParams)
{
    m_uDynamicLight_Flags = 0;
    m_fGraphFadeDir = 1.0f;
    m_fGraphFadePos = 0.0f;

    m_fFadeStart = 0.0f;
    m_fFadeDuration = 0.0f;
    m_uFadeFlags = 0;

    m_fCurrentBaseR = m_fSrcR = m_fDestR = xParams.m_fBaseR;
    m_fCurrentBaseG = m_fSrcG = m_fDestG = xParams.m_fBaseG;
    m_fCurrentBaseB = m_fSrcB = m_fDestB = xParams.m_fBaseB;
    m_fCurrentBaseIntensity = m_fSrcIntensity = m_fDestIntensity = xParams.m_fBaseIntensity;
    m_fCurrentBaseRange = m_fSrcRange = m_fDestRange = xParams.m_fPhotonRange;
}
// match: 0x00DBAA40
void Asura_ServerEntity_DynamicLight_State::Trigger()
{

    m_bGraphFadeActive = true;
    m_fGraphFadeDir = 1.0f;

    if (m_fGraphFadePos <= 0.0f || m_fGraphFadePos >= 1.0f) {

        m_fGraphFadePos = 0.0f;
    }
}
// match: 0x00DBAAE0
void Asura_ServerEntity_DynamicLight_State::Untrigger()
{

    m_bGraphFadeActive = true;
    m_fGraphFadeDir = -1.0f;
}

// match: 0x00DBAB40
void Asura_ServerEntity_DynamicLight_State::StartFade(const Asura_Message_DynamicLight_Fade *pxData)
{
    m_fSrcIntensity = m_fDestIntensity = m_fCurrentBaseIntensity;
    m_fSrcRange = m_fDestRange = m_fCurrentBaseRange;
    m_fSrcR = m_fDestR = m_fCurrentBaseR;
    m_fSrcG = m_fDestG = m_fCurrentBaseG;
    m_fSrcB = m_fDestB = m_fCurrentBaseB;

    m_uFadeFlags = pxData->GetFlags();
    m_fFadeStart = Asura_Timers::GetLocalScaledTime();
    m_fFadeDuration = pxData->GetDuration();
    m_bIsFadeActive = true;

    if (m_uFadeFlags & 1u) {

        m_fDestR = pxData->GetTargetRedValue();
        m_fDestG = pxData->GetTargetGreenValue();
        m_fDestB = pxData->GetTargetBlueValue();
    }

    if (m_uFadeFlags & 4u) {

        m_fDestIntensity = pxData->GetTargetIntensityValue();
    }

    if (m_uFadeFlags & 2u) {

        m_fDestRange = pxData->GetTargetRangeValue();
    }
}
// match: 0x00DBAEA0
bool Asura_ServerEntity_DynamicLight_State::UpdateFade(const Asura_DynamicLight_Parameters &xParams)
{
    bool bDeactivate = false;

    m_fFadeTimer = 0.0f;

    if (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_GRAPHISLOOPED) {


        m_fFadeTimer = Asura_Maths::FloatMod((Asura_Timers::GetLocalScaledTime() + xParams.m_fGraphTimerOffset) / xParams.m_fGraphDuration, 1.0f);

    } else {


        m_fFadeTimer = m_fGraphFadePos;

        if (m_bGraphFadeActive) {

            float fStep = Asura_Timers::GetFrameTime() / xParams.m_fGraphDuration;

            m_fGraphFadePos += fStep * m_fGraphFadeDir;

            if (m_fGraphFadePos >= 1.0f || m_fGraphFadePos <= 0.0f) {

                m_fGraphFadePos = Asura_Maths::ClampToRange(m_fGraphFadePos, 0.0f, 1.0f);
                m_bGraphFadeActive = false;
            }
        }
    }

    if (m_bIsFadeActive) {

        float fTime = Asura_Timers::GetLocalScaledTime();

        float fFade = 1.0f;

        if (m_fFadeDuration > 0.0f) {

            fFade = (fTime - m_fFadeStart) / m_fFadeDuration;
        }

        if (fFade >= 1.0f) {

            m_bIsFadeActive = false;
            if (m_uFadeFlags & 0x10u) {

                bDeactivate = true;
            }
        }

        fFade = Asura_Maths::ClampToRange(fFade, 0.0f, 1.0f);
        float fOneMinusFade = 1.0f - fFade;

        m_fCurrentBaseR = (m_fDestR * fFade) + (m_fSrcR * fOneMinusFade);
        m_fCurrentBaseG = (m_fDestG * fFade) + (m_fSrcG * fOneMinusFade);
        m_fCurrentBaseB = (m_fDestB * fFade) + (m_fSrcB * fOneMinusFade);
        m_fCurrentBaseIntensity = (m_fDestIntensity * fFade) + (m_fSrcIntensity * fOneMinusFade);
        m_fCurrentBaseRange = (m_fDestRange * fFade) + (m_fSrcRange * fOneMinusFade);
    }

    return !bDeactivate;
}






// match: 0x00DBB490
void Asura_Message_DynamicLight_ClientUpdate::FillInLight(const Asura_ServerEntity_DynamicLight_State &xState)
{
    if (xState.m_bGraphFadeActive) {

        m_cGraphFade = xState.m_fGraphFadeDir > 0.0f ? 1 : -1;

    } else {

        m_cGraphFade = 0;
    }
    m_ucDestR = PackColour(xState.m_fDestR);
    m_ucDestG = PackColour(xState.m_fDestG);
    m_ucDestB = PackColour(xState.m_fDestB);
    m_fDestIntensity = xState.m_fDestIntensity;
    m_fDestRange = xState.m_fDestRange;
    m_fFadeDuration = xState.m_fFadeDuration;
}
// match: 0x00DBB6F0
void Asura_Message_DynamicLight_ClientUpdate::FillOutLight(Asura_ServerEntity_DynamicLight_State &xState) const
{
    if (m_cGraphFade != 0) {

        float fDir = m_cGraphFade == 1 ? 1.0f : -1.0f;

        if (xState.m_fGraphFadeDir != fDir) {

            if (fDir > 0.0f) {

                xState.Trigger();

            } else {

                xState.Untrigger();
            }
        }
    }





    if (m_ucDestR != PackColour(xState.m_fDestR) || m_ucDestG != PackColour(xState.m_fDestG) || m_ucDestB != PackColour(xState.m_fDestB) || m_fDestIntensity != xState.m_fDestIntensity || m_fFadeDuration != xState.m_fFadeDuration) {

        Asura_Message_DynamicLight_Fade xFadeMessage;
        xFadeMessage.SetTargetRedValue(UnpackColour(m_ucDestR));
        xFadeMessage.SetTargetGreenValue(UnpackColour(m_ucDestG));
        xFadeMessage.SetTargetBlueValue(UnpackColour(m_ucDestB));
        xFadeMessage.SetTargetRangeValue(m_fDestRange);
        xFadeMessage.SetTargetIntensityValue(m_fDestIntensity);
        xFadeMessage.SetDuration(m_fFadeDuration);
        xFadeMessage.SetFlags(7u);

        xState.StartFade(&xFadeMessage);
    }


}



// match: 0x00DBBC20
bool Asura_Message_DynamicLight_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{
    if (usMsgID == ASURA_MSG_CLIENTUPDATE) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");

        unsigned char ucNumFields = GetNumFields();

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, ucNumFields, sizeof(Asura_Message_DynamicLight_ClientUpdate));
        RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }
    return false;
}
// match: 0x00DBBDC0
void Asura_Message_DynamicLight_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Asura_Message_DynamicLight_ClientUpdate xDummy;
    pxNetMsg->RegisterField("m_cGraphFade", Asura_FieldType_char, reinterpret_cast<unsigned int>(&xDummy.m_cGraphFade) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, the bytes subtract the two addresses at run time (lea, lea, sub); offsetof folds to a constant
    pxNetMsg->RegisterField("m_ucDestR", Asura_FieldType_uchar, reinterpret_cast<unsigned int>(&xDummy.m_ucDestR) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, the bytes subtract the two addresses at run time (lea, lea, sub); offsetof folds to a constant
    pxNetMsg->RegisterField("m_ucDestG", Asura_FieldType_uchar, reinterpret_cast<unsigned int>(&xDummy.m_ucDestG) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, the bytes subtract the two addresses at run time (lea, lea, sub); offsetof folds to a constant
    pxNetMsg->RegisterField("m_ucDestB", Asura_FieldType_uchar, reinterpret_cast<unsigned int>(&xDummy.m_ucDestB) - reinterpret_cast<unsigned int>(&xDummy), 8u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, the bytes subtract the two addresses at run time (lea, lea, sub); offsetof folds to a constant
    pxNetMsg->RegisterField("m_fDestIntensity", Asura_FieldType_float, reinterpret_cast<unsigned int>(&xDummy.m_fDestIntensity) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, the bytes subtract the two addresses at run time (lea, lea, sub); offsetof folds to a constant
    pxNetMsg->RegisterField("m_fDestRange", Asura_FieldType_float, reinterpret_cast<unsigned int>(&xDummy.m_fDestRange) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, the bytes subtract the two addresses at run time (lea, lea, sub); offsetof folds to a constant
    pxNetMsg->RegisterField("m_fFadeDuration", Asura_FieldType_float, reinterpret_cast<unsigned int>(&xDummy.m_fFadeDuration) - reinterpret_cast<unsigned int>(&xDummy), 32u, 1, Asura_Threshold_AnyChange, 0.0f); // RULE-EXCEPTION: R4, the bytes subtract the two addresses at run time (lea, lea, sub); offsetof folds to a constant
}
