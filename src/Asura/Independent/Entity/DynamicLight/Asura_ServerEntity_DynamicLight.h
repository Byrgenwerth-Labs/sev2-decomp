#pragma once

#include "Core/Asura_Graph.h"
#include "Entity/Asura_Entity.h"
#include "Shadows/Asura_Shadow_System.h"
#include "SpecialFX/Asura_Corona_System.h"

class Asura_Any_Type;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
template <typename T> class Asura_Hashed_List;
class Asura_Message;
class Asura_Message_DynamicLight_Fade;
class Asura_NetMsg;
class Asura_RGBA;
class Asura_ServerEntity_DynamicLight_State;
class Asura_Vector_3;

// guess: ASURA_DYNAMICLIGHT_TYPE: read by 7 modules; narrowest common header (7 readers)
enum ASURA_DYNAMICLIGHT_TYPE {
    ASURA_DYNAMICLIGHT_PHOTON = 0,
    ASURA_DYNAMICLIGHT_PROJECTOR = 1,
    ASURA_DYNAMICLIGHT_SPOTLIGHT = 2,
    ASURA_DYNAMICLIGHT_INFINITE = 3,
    ASURA_DYNAMICLIGHT_SUNLIGHT = 4,
};

// guess: the unnamed enum 0x156E4 is in this header: the PDB records it right after ASURA_DYNAMICLIGHT_TYPE (0x156E2)
enum {
    ASURA_DYNAMICLIGHTFLAG_SHOWVOLUME = 1,
    ASURA_DYNAMICLIGHTFLAG_MOVING = 2,
    ASURA_DYNAMICLIGHTFLAG_PARALLELPROJECTION = 4,
    ASURA_DYNAMICLIGHTFLAG_GRAPHISLOOPED = 8,
    ASURA_DYNAMICLIGHTFLAG_USEGRAPHCOLOUR = 16,
    ASURA_DYNAMICLIGHTFLAG_USEGRAPHRANGE = 32,
    ASURA_DYNAMICLIGHTFLAG_USEGRAPHFLICKER = 64,
    ASURA_DYNAMICLIGHTFLAG_USESTROBE = 128,
    ASURA_DYNAMICLIGHTFLAG_USEMASTERORIENT = 256,
    ASURA_DYNAMICLIGHTFLAG_HASCORONA = 512,
    ASURA_DYNAMICLIGHTFLAG_DONTFADECORONAWITHDIST = 1024,
    ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME = 2048,
    ASURA_DYNAMICLIGHTFLAG_ACTIVEATSTART = 4096,
    ASURA_DYNAMICLIGHTFLAG_USEPHOTONLIMITINGANGLES = 16384,
    ASURA_DYNAMICLIGHTFLAG_CORONAUSESMODLINKING = 32768,
    ASURA_DYNAMICLIGHTFLAG_WORLDSPACECLV = 65536,
};

class Asura_DynamicLight_Parameters {
public:
    /* 0x0000 */ ASURA_DYNAMICLIGHT_TYPE m_eType;
    /* 0x0004 */ unsigned int m_uFlags;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ Asura_Matrix_3x3 m_xOrientation;
    /* 0x0038 */ float m_fFadeoutStart;
    /* 0x003C */ float m_fFadeoutDist;
    /* 0x0040 */ bool m_abSwing[3];
    /* 0x0044 */ Asura_Euler_3 m_xRotSpeed;
    /* 0x0050 */ Asura_Euler_3 m_xSwingDist;
    /* 0x005C */ float m_fRotationOffset;
    /* 0x0060 */ float m_fPhotonRange;
    /* 0x0064 */ Asura_Bounding_Box m_xLightVolume;
    /* 0x007C */ Asura_Quat m_xLightVolumeOrient;
    /* 0x008C */ float m_fLimitingAngleInner;
    /* 0x0090 */ float m_fLimitingAngleOuter;
    /* 0x0094 */ unsigned int m_xProjCubeTextureID;
    /* 0x0098 */ unsigned int m_xProjCubeBlurredTextureID;
    /* 0x009C */ float m_fProjCubeLerpDist;
    /* 0x00A0 */ unsigned int m_uTextureHash;
    /* 0x00A4 */ unsigned int m_uDetailTextureHash;
    /* 0x00A8 */ float m_fDetailTextureScaleX;
    /* 0x00AC */ float m_fDetailTextureScaleY;
    /* 0x00B0 */ float m_fMinRange;
    /* 0x00B4 */ float m_fMaxRange;
    /* 0x00B8 */ float m_fFoV;
    /* 0x00BC */ float m_fInnerFoV;
    /* 0x00C0 */ float m_fScale;
    /* 0x00C4 */ float m_fAspect;
    /* 0x00C8 */ float m_fUScrollSpeed;
    /* 0x00CC */ float m_fVScrollSpeed;
    /* 0x00D0 */ float m_fUScrollRange;
    /* 0x00D4 */ float m_fVScrollRange;
    /* 0x00D8 */ float m_fFalloffInnerRatio;
    /* 0x00DC */ float m_fFalloffPower;
    /* 0x00E0 */ float m_fBaseIntensity;
    /* 0x00E4 */ float m_fBaseR;
    /* 0x00E8 */ float m_fBaseG;
    /* 0x00EC */ float m_fBaseB;
    /* 0x00F0 */ float m_fGraphDuration;
    /* 0x00F4 */ float m_fGraphTimerOffset;
    /* 0x00F8 */ Asura_Graph<Asura_RGBA> m_xColourRangeGraph;
    /* 0x010C */ Asura_Graph<float> m_xFlickerGraph;
    /* 0x0120 */ float m_fStrobeMinTimeOff;
    /* 0x0124 */ float m_fStrobeMaxTimeOff;
    /* 0x0128 */ float m_fStrobeMinTimeOn;
    /* 0x012C */ float m_fStrobeMaxTimeOn;
    /* 0x0130 */ unsigned int m_uMasterEntity;
    /* 0x0134 */ Asura_Vector_3 m_xOffsetFromMaster;
    /* 0x0140 */ unsigned int m_uMasterMarker;
    /* 0x0144 */ unsigned int m_uAttachedLightShaft;
    /* 0x0148 */ Asura_ShadowParameters m_xShadowParams;
    /* 0x0158 */ float m_fCoronaRadius;
    /* 0x015C */ unsigned int m_uCoronaTextureHash;
    /* 0x0160 */ float m_fCoronaVolumetricDepthScale;
    Asura_DynamicLight_Parameters();
    Asura_DynamicLight_Parameters(const Asura_DynamicLight_Parameters &);
    ~Asura_DynamicLight_Parameters();
    Asura_DynamicLight_Parameters &operator=(const Asura_DynamicLight_Parameters &xParams);
    void CopyToThis(const Asura_DynamicLight_Parameters &xParams, bool bLightType, bool bPosOrient, bool bFadeAndFalloff, bool bMovement, bool bColourAndFlicker, bool bShadows, bool bSpecialFX);
};

// guess: Asura_ServerEntity_DynamicLight_State: out-of-line functions in Asura_ServerEntity_DynamicLight.cpp (7)
class Asura_ServerEntity_DynamicLight_State {
public:
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ExtractFromChunkStream(Asura_Chunk_Stream &xStream, unsigned int uVersion);
    void InitialiseFromParams(const Asura_DynamicLight_Parameters &xParams);
    void Trigger();
    void Untrigger();
    void StartFade(const Asura_Message_DynamicLight_Fade *pxData);
    bool UpdateFade(const Asura_DynamicLight_Parameters &xParams);
    union {
        /* 0x0000 */ unsigned int m_uDynamicLight_Flags;
        struct {
            /* 0x0000:0 */ unsigned int m_bStrobeLightOn : 1;
            /* 0x0000:1 */ unsigned int m_bIsFadeActive : 1;
            /* 0x0000:2 */ unsigned int m_bFoundMaster : 1;
            /* 0x0000:3 */ unsigned int m_bSleeping : 1;
            /* 0x0000:4 */ unsigned int m_bGraphFadeActive : 1;
            /* 0x0000:5 */ unsigned int m_bDynamicLightsUnusedBits : 27;
        };
    };
    /* 0x0004 */ float m_fGraphFadeDir;
    /* 0x0008 */ float m_fGraphFadePos;
    /* 0x000C */ float m_fFadeStart;
    /* 0x0010 */ float m_fFadeDuration;
    /* 0x0014 */ unsigned int m_uFadeFlags;
    /* 0x0018 */ float m_fFadeTimer;
    /* 0x001C */ float m_fSrcR;
    /* 0x0020 */ float m_fSrcG;
    /* 0x0024 */ float m_fSrcB;
    /* 0x0028 */ float m_fSrcIntensity;
    /* 0x002C */ float m_fSrcRange;
    /* 0x0030 */ float m_fDestR;
    /* 0x0034 */ float m_fDestG;
    /* 0x0038 */ float m_fDestB;
    /* 0x003C */ float m_fDestIntensity;
    /* 0x0040 */ float m_fDestRange;
    /* 0x0044 */ float m_fCurrentBaseR;
    /* 0x0048 */ float m_fCurrentBaseG;
    /* 0x004C */ float m_fCurrentBaseB;
    /* 0x0050 */ float m_fCurrentBaseIntensity;
    /* 0x0054 */ float m_fCurrentBaseRange;
};












































// match: 0x00DB0BA0
inline Asura_DynamicLight_Parameters::Asura_DynamicLight_Parameters()
{

    m_eType = ASURA_DYNAMICLIGHT_PHOTON;
    m_uFlags = ASURA_DYNAMICLIGHTFLAG_ACTIVEATSTART | ASURA_DYNAMICLIGHTFLAG_USEMASTERORIENT | ASURA_DYNAMICLIGHTFLAG_GRAPHISLOOPED;
    m_xPosition.Zero();
    m_xOrientation.Identity();
    m_fFadeoutStart = 100.0f;
    m_fFadeoutDist = 10.0f;

    for (int i = 0; i < 3; i++) {

        m_abSwing[i] = false;
    }
    float fInitValue = Asura_Maths::DegToRad(10.0f);
    m_xRotSpeed = Asura_Euler_3(fInitValue, fInitValue, fInitValue);
    m_xSwingDist = Asura_Euler_3(fInitValue, fInitValue, fInitValue);

    m_fRotationOffset = 0.0f;
    m_fPhotonRange = 10.0f;
    m_xLightVolumeOrient.Identity();
    m_uTextureHash = 0;
    m_uDetailTextureHash = 0;
    m_xProjCubeTextureID = 0;
    m_xProjCubeBlurredTextureID = 0;
    m_fProjCubeLerpDist = 5.0f;
    m_fDetailTextureScaleX = 4.0f;
    m_fDetailTextureScaleY = 4.0f;
    m_fMinRange = 0.0f;
    m_fMaxRange = 15.0f;
    m_fFoV = Asura_Maths::Deg90 / 2.0f;
    m_fInnerFoV = Asura_Maths::Deg90 / 4.0f;
    m_fScale = 1.0f;
    m_fAspect = 1.0f;
    m_uMasterEntity = ASURA_GUID_UNREGISTERED;
    m_uAttachedLightShaft = ASURA_GUID_UNREGISTERED;
    m_xOffsetFromMaster.Zero();
    m_uMasterMarker = 0;
    m_xShadowParams.m_uFlags = 0;
    m_fCoronaRadius = 1.0f;
    m_fCoronaVolumetricDepthScale = Asura_Corona_System::GetDefaultVolumetricDepthScale();
    m_uCoronaTextureHash = 0;
    m_fFalloffInnerRatio = 0.0f;
    m_fFalloffPower = 1.0f;
    m_fBaseIntensity = 1.0f;
    m_fBaseR = 1.0f;
    m_fBaseG = 1.0f;
    m_fBaseB = 1.0f;
    m_fGraphDuration = 10.0f;
    m_fGraphTimerOffset = 0.0f;
    m_fStrobeMinTimeOff = 1.0f;
    m_fStrobeMaxTimeOff = 1.0f;
    m_fStrobeMinTimeOn = 1.0f;
    m_fStrobeMaxTimeOn = 1.0f;

    m_fUScrollSpeed = 0.0f;
    m_fVScrollSpeed = 0.0f;
    m_fUScrollRange = 0.0f;
    m_fVScrollRange = 0.0f;

    m_fLimitingAngleInner = Asura_Maths::Deg180;
    m_fLimitingAngleOuter = Asura_Maths::DegToRad(200.0f);


    m_xColourRangeGraph.Initialise(16, Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f), Asura_RGBA(1.0f, 1.0f, 1.0f, 1.0f), 0.0f, 1.0f);
    m_xFlickerGraph.Initialise(16, 0.0f, 0.0f, 0.0f, 1.0f);
}

// match: 0x00DB1460
inline Asura_DynamicLight_Parameters::~Asura_DynamicLight_Parameters()
{

}








// match: 0x00DB1AF0
inline Asura_DynamicLight_Parameters &Asura_DynamicLight_Parameters::operator=(const Asura_DynamicLight_Parameters &xParams)
{
    CopyToThis(xParams, true, true, true, true, true, true, true);
    return *this;
}








// match: 0x00DB1B60
inline void Asura_DynamicLight_Parameters::CopyToThis(const Asura_DynamicLight_Parameters &xParams, bool bLightType, bool bPosOrient, bool bFadeAndFalloff, bool bMovement, bool bColourAndFlicker, bool bShadows, bool bSpecialFX)
{

    bool bFlagMoving = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_MOVING) ? true : false;
    bool bFlagParallel = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_PARALLELPROJECTION) ? true : false;
    bool bFlagLooped = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_GRAPHISLOOPED) ? true : false;
    bool bFlagGraphColour = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHCOLOUR) ? true : false;
    bool bFlagGraphRange = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHRANGE) ? true : false;
    bool bFlagGraphFlicker = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHFLICKER) ? true : false;
    bool bFlagStrobe = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_USESTROBE) ? true : false;
    bool bFlagMasterOrient = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEMASTERORIENT) ? true : false;
    bool bFlagCorona = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_HASCORONA) ? true : false;
    bool bFlagDontFadeCorona = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_DONTFADECORONAWITHDIST) ? true : false;
    bool bFlagCustomVolume = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME) ? true : false;
    bool bFlagActive = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_ACTIVEATSTART) ? true : false;
    bool bFlagLimitingAngles = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEPHOTONLIMITINGANGLES) ? true : false;
    bool bFlagCoronaUsesModLinking = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_CORONAUSESMODLINKING) ? true : false;
    bool bFlagWorldSpaceCLV = (m_uFlags & ASURA_DYNAMICLIGHTFLAG_WORLDSPACECLV) ? true : false;

    if (bLightType) {

        m_eType = xParams.m_eType;
        bFlagActive = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_ACTIVEATSTART) ? true : false;
    }

    if (bPosOrient) {

        m_xPosition = xParams.m_xPosition;
        m_xOrientation = xParams.m_xOrientation;
        m_xOffsetFromMaster = xParams.m_xOffsetFromMaster;
        m_uMasterMarker = xParams.m_uMasterMarker;
        bFlagMasterOrient = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEMASTERORIENT) ? true : false;
    }

    if (bMovement) {

        for (int i = 0; i < 3; i++) {

            m_abSwing[i] = xParams.m_abSwing[i];
        }
        m_xRotSpeed = xParams.m_xRotSpeed;
        m_xSwingDist = xParams.m_xSwingDist;

        bFlagMoving = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_MOVING) ? true : false;
    }

    m_fRotationOffset = xParams.m_fRotationOffset;

    if (bLightType) {

        m_fPhotonRange = xParams.m_fPhotonRange;
        m_xLightVolume = xParams.m_xLightVolume;
        m_xLightVolumeOrient = xParams.m_xLightVolumeOrient;

        m_fLimitingAngleInner = xParams.m_fLimitingAngleInner;
        m_fLimitingAngleOuter = xParams.m_fLimitingAngleOuter;
        bFlagLimitingAngles = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEPHOTONLIMITINGANGLES) ? true : false;

        m_xProjCubeTextureID = xParams.m_xProjCubeTextureID;




        m_xProjCubeBlurredTextureID = xParams.m_xProjCubeBlurredTextureID;



        m_fProjCubeLerpDist = xParams.m_fProjCubeLerpDist;

        m_uTextureHash = xParams.m_uTextureHash;



        m_uDetailTextureHash = xParams.m_uDetailTextureHash;



        m_fDetailTextureScaleX = xParams.m_fDetailTextureScaleX;
        m_fDetailTextureScaleY = xParams.m_fDetailTextureScaleY;
        m_fMinRange = xParams.m_fMinRange;
        m_fMaxRange = xParams.m_fMaxRange;
        m_fFoV = xParams.m_fFoV;
        m_fInnerFoV = xParams.m_fInnerFoV;
        m_fScale = xParams.m_fScale;
        m_fAspect = xParams.m_fAspect;
        m_uMasterEntity = xParams.m_uMasterEntity;
        m_uAttachedLightShaft = xParams.m_uAttachedLightShaft;

        bFlagParallel = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_PARALLELPROJECTION) ? true : false;
        bFlagCustomVolume = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME) ? true : false;
        bFlagWorldSpaceCLV = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_WORLDSPACECLV) ? true : false;

        m_fUScrollSpeed = xParams.m_fUScrollSpeed;
        m_fVScrollSpeed = xParams.m_fVScrollSpeed;
        m_fUScrollRange = xParams.m_fUScrollRange;
        m_fVScrollRange = xParams.m_fVScrollRange;
    }


    if (bShadows) {

        m_xShadowParams = xParams.m_xShadowParams;
    }


    if (bSpecialFX) {

        m_fCoronaRadius = xParams.m_fCoronaRadius;
        m_uCoronaTextureHash = xParams.m_uCoronaTextureHash;



        m_fCoronaVolumetricDepthScale = xParams.m_fCoronaVolumetricDepthScale;

        bFlagCorona = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_HASCORONA) ? true : false;
        bFlagDontFadeCorona = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_DONTFADECORONAWITHDIST) ? true : false;
        bFlagCoronaUsesModLinking = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_CORONAUSESMODLINKING) ? true : false;
    }

    if (bFadeAndFalloff) {

        m_fFalloffInnerRatio = xParams.m_fFalloffInnerRatio;
        m_fFalloffPower = xParams.m_fFalloffPower;
        m_fBaseIntensity = xParams.m_fBaseIntensity;
        m_fFadeoutStart = xParams.m_fFadeoutStart;
        m_fFadeoutDist = xParams.m_fFadeoutDist;
    }


    if (bColourAndFlicker) {

        m_fBaseR = xParams.m_fBaseR;
        m_fBaseG = xParams.m_fBaseG;
        m_fBaseB = xParams.m_fBaseB;
        m_fGraphDuration = xParams.m_fGraphDuration;
        m_fGraphTimerOffset = xParams.m_fGraphTimerOffset;
        m_xColourRangeGraph = xParams.m_xColourRangeGraph;
        m_xFlickerGraph = xParams.m_xFlickerGraph;
        m_fStrobeMinTimeOff = xParams.m_fStrobeMinTimeOff;
        m_fStrobeMaxTimeOff = xParams.m_fStrobeMaxTimeOff;
        m_fStrobeMinTimeOn = xParams.m_fStrobeMinTimeOn;
        m_fStrobeMaxTimeOn = xParams.m_fStrobeMaxTimeOn;

        bFlagLooped = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_GRAPHISLOOPED) ? true : false;
        bFlagGraphColour = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHCOLOUR) ? true : false;
        bFlagGraphRange = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHRANGE) ? true : false;
        bFlagGraphFlicker = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USEGRAPHFLICKER) ? true : false;
        bFlagStrobe = (xParams.m_uFlags & ASURA_DYNAMICLIGHTFLAG_USESTROBE) ? true : false;
    }


    m_uFlags = 0;
    if (bFlagMoving) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_MOVING; }
    if (bFlagParallel) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_PARALLELPROJECTION; }
    if (bFlagLooped) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_GRAPHISLOOPED; }
    if (bFlagGraphColour) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_USEGRAPHCOLOUR; }
    if (bFlagGraphRange) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_USEGRAPHRANGE; }
    if (bFlagGraphFlicker) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_USEGRAPHFLICKER; }
    if (bFlagStrobe) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_USESTROBE; }
    if (bFlagMasterOrient) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_USEMASTERORIENT; }
    if (bFlagCorona) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_HASCORONA; }
    if (bFlagDontFadeCorona) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_DONTFADECORONAWITHDIST; }
    if (bFlagCustomVolume) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_USECUSTOMLIGHTVOLUME; }
    if (bFlagActive) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_ACTIVEATSTART; }
    if (bFlagLimitingAngles) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_USEPHOTONLIMITINGANGLES; }
    if (bFlagCoronaUsesModLinking) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_CORONAUSESMODLINKING; }
    if (bFlagWorldSpaceCLV) { m_uFlags |= ASURA_DYNAMICLIGHTFLAG_WORLDSPACECLV; }
}








































































// vtable: 0x0194A748
class Asura_ServerEntity_DynamicLight : public Asura_Entity_Server {
public:
    Asura_ServerEntity_DynamicLight(unsigned short usClassification, unsigned int uGuid);
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static void ExtractParamsFromChunkStream(Asura_DynamicLight_Parameters &xParams, Asura_Chunk_Stream &xStream, unsigned int uVersion);
    static void WriteParamsToChunkStream(const Asura_DynamicLight_Parameters &xParams, Asura_Chunk_Stream &xStream);


    // match: 0x0160EAE0
    const Asura_DynamicLight_Parameters &GetParams() const { return m_xParams; }

    // match: 0x00D8FDF0
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const { Asura_Vector_3 xDistance = m_xParams.m_xPosition - xPosition; return xDistance.MagnitudeSquared(); }

    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;




    // match: 0x00DB88C0
    virtual bool CanBeSavedToChunk() const { return true; }
    static Asura_ServerEntity_DynamicLight *FindEntity(unsigned int);
    // match: 0x00D86BF0
    static const Asura_Hashed_List<Asura_ServerEntity_DynamicLight> *GetList() { return &s_xList; }
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();








    // match: 0x00DB8900
    virtual bool GetHasCreateMessage() const { return true; }
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void MakeClientUpdateMessage();
    static const unsigned int DYNLIGHT_CHUNK_VERSION = 17;
protected:
    virtual ~Asura_ServerEntity_DynamicLight();
    /* 0x0028 */ Asura_DynamicLight_Parameters m_xParams;
    /* 0x018C */ Asura_ServerEntity_DynamicLight_State m_xState;
private:
    static Asura_Hashed_List<Asura_ServerEntity_DynamicLight> s_xList;
public:
    typedef Asura_Entity_Server PARENT;
};
















class Asura_Message_DynamicLight_ClientUpdate {
public:
    void FillInLight(const Asura_ServerEntity_DynamicLight_State &xState);
    void FillOutLight(Asura_ServerEntity_DynamicLight_State &xState) const;
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);




    // match: 0x00DBBD90
    static unsigned char GetNumFields() { return 7; }
private:

    // match: 0x00DBB5C0
    unsigned char PackColour(float fCol) const { return static_cast<unsigned char>(Asura_Maths::ClampToRange(Asura_Maths::FloatToInt_Near(fCol * 255.0f), 0, 255)); }
    // match: 0x00DBB990
    float UnpackColour(unsigned char ucCol) const { return ucCol / 255.0f; }
    /* 0x0000 */ char m_cGraphFade;
    /* 0x0001 */ unsigned char m_ucDestR;
    /* 0x0002 */ unsigned char m_ucDestG;
    /* 0x0003 */ unsigned char m_ucDestB;
    /* 0x0004 */ float m_fDestIntensity;
    /* 0x0008 */ float m_fDestRange;
    /* 0x000C */ float m_fFadeDuration;
};
