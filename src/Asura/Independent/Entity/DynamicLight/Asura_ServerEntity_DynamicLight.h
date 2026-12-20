#pragma once

#include "Core/Asura_Graph.h"
#include "Entity/Asura_Entity.h"
#include "Shadows/Asura_Shadow_System.h"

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
// pdbx: 0x156E2, 4 bytes
enum ASURA_DYNAMICLIGHT_TYPE {
    ASURA_DYNAMICLIGHT_PHOTON = 0,
    ASURA_DYNAMICLIGHT_PROJECTOR = 1,
    ASURA_DYNAMICLIGHT_SPOTLIGHT = 2,
    ASURA_DYNAMICLIGHT_INFINITE = 3,
    ASURA_DYNAMICLIGHT_SUNLIGHT = 4,
};

// pdbx: 0x1579D, 356 bytes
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

// pdbx: 0x157E0, 16 bytes
class Asura_Message_DynamicLight_ClientUpdate {
public:
    void FillInLight(const Asura_ServerEntity_DynamicLight_State &xState);
    void FillOutLight(Asura_ServerEntity_DynamicLight_State &xState) const;
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
private:
    unsigned char PackColour(float fCol) const;
    float UnpackColour(unsigned char ucCol) const;
    /* 0x0000 */ char m_cGraphFade;
    /* 0x0001 */ unsigned char m_ucDestR;
    /* 0x0002 */ unsigned char m_ucDestG;
    /* 0x0003 */ unsigned char m_ucDestB;
    /* 0x0004 */ float m_fDestIntensity;
    /* 0x0008 */ float m_fDestRange;
    /* 0x000C */ float m_fFadeDuration;
};

// guess: Asura_ServerEntity_DynamicLight_State: out-of-line functions in Asura_ServerEntity_DynamicLight.cpp (7)
// pdbx: 0x157CC, 88 bytes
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

// pdbx: 0x157BD, 484 bytes, vtable 0x0194A748
class Asura_ServerEntity_DynamicLight : public Asura_Entity_Server {
public:
    Asura_ServerEntity_DynamicLight(unsigned short usClassification, unsigned int uGuid);
    static Asura_Entity *Create(unsigned int uGuid);
    static void CreateFromChunkStream(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static void ExtractParamsFromChunkStream(Asura_DynamicLight_Parameters &xParams, Asura_Chunk_Stream &xStream, unsigned int uVersion);
    static void WriteParamsToChunkStream(const Asura_DynamicLight_Parameters &xParams, Asura_Chunk_Stream &xStream);
    const Asura_DynamicLight_Parameters &GetParams() const;
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool CanBeSavedToChunk() const;
    static Asura_ServerEntity_DynamicLight *FindEntity(unsigned int);
    static const Asura_Hashed_List<Asura_ServerEntity_DynamicLight> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void Update();
    virtual bool GetHasCreateMessage() const;
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual void MakeClientUpdateMessage();
    static const unsigned int DYNLIGHT_CHUNK_VERSION;
protected:
    virtual ~Asura_ServerEntity_DynamicLight();
    /* 0x0028 */ Asura_DynamicLight_Parameters m_xParams;
    /* 0x018C */ Asura_ServerEntity_DynamicLight_State m_xState;
private:
    static Asura_Hashed_List<Asura_ServerEntity_DynamicLight> s_xList;
public:
    typedef Asura_Entity_Server PARENT;
};
