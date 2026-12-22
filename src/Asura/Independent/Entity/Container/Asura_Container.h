#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Graph.h"
#include "Entity/Container/ASURA_CONTAINER_CLASSIFICATION.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/ParticleGenerator/Asura_Entity_PFX_Effect_Data.h"
#include "Rendering/Asura_Colour.h"
#include "Shadows/Asura_Shadow_System.h"
#include "Volume/Asura_VolumeGroup.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_ConstIterator_RandomAccess;
class Asura_ContainerStateMachine;
class Asura_Container_Attachment;
class Asura_Container_Blueprint;
class Asura_Container_OutputState;
class Asura_Event;
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_Matrix_3x3;
class Asura_Physics_Constraint;
class Asura_Quat;
class Asura_Vector_3;











































// pdbx: 0x2485F, 20 bytes, vtable 0x0195DC7C
class Asura_Container {
    friend class Asura_ContainerRegistry; // guess: Asura_ContainerRegistry::CreateAsuraClass (0x00F0FDF0 +0x0072) writes the protected m_uClassification
public:
    // match: 0x00EDCDF0
    Asura_Container() : m_uClassification(0u), m_uContainerHash(0u), m_uBlueprintHash(0u), m_usNumClientInstances(0), m_usVersionNumber(0) { }
    // match: 0x00EDD020
    virtual ~Asura_Container() { } // vtable +0x00
    unsigned int GetHash() const;
    // match: 0x00C19F70
    unsigned int GetClassification() const { return m_uClassification; }
    friend class Asura_Container_System; // guess: Asura_Container_System::CreateClientInstance (0x00EECD20 +0x005E) writes the protected m_usNumClientInstances
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    // match: 0x00EDCE70
    virtual unsigned int GetBlueprintTypeHash() const { return 0x8A84412; } // vtable +0x0C
    unsigned int GetBlueprintHash() const;
    // match: 0x00EDCEB0
    virtual unsigned int GetNumInputs() const { return 1u; } // vtable +0x10

    unsigned short GetVersionNumber() const;
    // match: 0x00C19E00
    void SetVersionNumber(unsigned short usVersionNumber) { m_usVersionNumber = usVersionNumber; }

    // match: 0x00EDCEF0
    virtual bool ShouldBlockWaypointLinks() const { return false; } // vtable +0x14
    // match: 0x00EDCF30
    virtual bool ShouldBlockLinksForAll() const { return false; } // vtable +0x18
    virtual bool ShouldBlockWaypointLinksAtRuntime() const { return false; } // vtable +0x1C

protected:
    /* 0x0004 */ unsigned int m_uClassification;
    /* 0x0008 */ unsigned int m_uContainerHash;
    /* 0x000C */ unsigned int m_uBlueprintHash;
    /* 0x0010 */ unsigned short m_usNumClientInstances;
    /* 0x0012 */ unsigned short m_usVersionNumber;

















    bool GetBlueprintParameter(unsigned int uParameterHash, bool bDefault) const;






















    float GetBlueprintParameter(unsigned int uParameterHash, float fDefault) const;






















    unsigned int GetBlueprintParameter(unsigned int uParameterHash, unsigned int uDefault) const;
};
// pdbx: 0x24861, 72 bytes, vtable 0x0195E578
class Asura_Container_Mesh : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Mesh;
    // match: 0x00EE5940
    Asura_Container_Mesh() : m_uSkinHash(0u), m_uAnimationHash(0u), m_uMeshGroupHash(0u), m_iAnimFlags(13), m_uRenderFlags(0x60000000), m_uContainerMeshFlags(32768u), m_uCollisionGroupFlags(0xFFFFFFFF), m_uCollideWithGroupFlags(0xFFFFFFFF), m_bTween(true), m_bAnimatedTween(false) { m_fSelfIlluminationContribution = 1.0f; m_fSelfIlluminationColourise = 1.0f; m_fInitialDelayDontRender = 0.0f; m_fAnimTimeScaleOverride = 1.0f; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetSkinHash() const;
    unsigned int GetAnimHash() const;
    unsigned int GetMeshGroupHash() const;
    int GetAnimFlags() const;
    unsigned int GetRenderFlags() const;
    bool UseMovementOffset() const;
    bool IsLooping() const;
    bool IsReversed() const;
    bool ShouldTween() const;
    bool ShouldAnimateTween() const;
    bool HasShadow() const;
    bool HasNoCollisions() const;
    bool IsIgnoreForLOS() const;
    bool IsPhysicsObject() const;
    bool IsIgnoreForDamage() const;
    bool HasOwnPhysicsObject() const;
    bool IsInitFromShared() const;
    bool IsDetachPhysics() const;
    bool IsPhysicsObjectCullingAllowed() const;
    bool IsPlayAnimBeforePhysics() const;
    bool IsUsingAnimTimeScaleOverride() const;
    bool ShouldPlayAnimBeforePhysics() const;
    bool ShouldInitFromSharedPhysicsObject() const;
    bool ShouldDetachPhysicsFromAttachment() const;
    bool IsUsingSharedPhysics() const;
    bool IsUsingGraphColourForSelfIllumination() const;
    bool IsUsingGraphFlickerForSelfIllumination() const;
    bool IsUsingStrobeForSelfIllumination() const;
    bool HasSelfIllumination() const;
    float GetSelfIlluminationContribution() const;
    float GetSelfIlluminationColourise() const;
    bool ShouldRandomiseAnimTimer() const;
    bool ShouldPreserveAnimTimer() const;
    bool ShouldSaveAnimTimer() const;
    bool IsDontRender() const;
    float GetInitialDelayDontRender() const;
    bool ShouldBlockNavDataGeneration() const;
    virtual bool ShouldBlockWaypointLinks() const { return (m_uContainerMeshFlags & 0x10000) != 0; }
    virtual bool ShouldBlockLinksForAll() const { return (m_uContainerMeshFlags & 0x10000) != 0; }
    virtual bool ShouldBlockWaypointLinksAtRuntime() const { return (m_uContainerMeshFlags & 0x8000000) != 0; }
    bool ShouldAlwaysUpdateBones() const;
    bool IsMeshFlagSet(unsigned int uFlag) const;
    bool IsFullBright() const;
    float GetAlpha() const;
    float GetTweenDuration() const;
    int GetCollisionProxy() const;
    unsigned int GetCollisionGroupFlags() const;
    unsigned int GetCollideWithGroupFlags() const;
    float GetAnimTimeScaleOverride() const;
protected:
    void ConvertOldAnimFlags();
    /* 0x0014 */ unsigned int m_uSkinHash;
    /* 0x0018 */ unsigned int m_uAnimationHash;
    /* 0x001C */ unsigned int m_uMeshGroupHash;
    /* 0x0020 */ int m_iAnimFlags;
    /* 0x0024 */ unsigned int m_uRenderFlags;
    /* 0x0028 */ unsigned int m_uContainerMeshFlags;
    /* 0x002C */ unsigned int m_uCollisionGroupFlags;
    /* 0x0030 */ unsigned int m_uCollideWithGroupFlags;
    /* 0x0034 */ bool m_bTween;
    /* 0x0035 */ bool m_bAnimatedTween;
    /* 0x0038 */ float m_fSelfIlluminationContribution;
    /* 0x003C */ float m_fSelfIlluminationColourise;
    /* 0x0040 */ float m_fInitialDelayDontRender;
    /* 0x0044 */ float m_fAnimTimeScaleOverride;
};
// pdbx: 0x24862, 28 bytes, vtable 0x0195E5A0
class Asura_Container_SoundEvent : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_SoundEvent;
    // match: 0x00EE5D30
    Asura_Container_SoundEvent() : m_uSoundEventHash(0u), m_uSEFlags(0u) { }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetSoundEventHash() const;
    bool IsTransitionOnly() const;
    bool IsUsingStrobe() const;
    bool IsInvertingStrobe() const;
    bool IsTriggerOnStrobe() const;
protected:
    /* 0x0014 */ unsigned int m_uSoundEventHash;
    /* 0x0018 */ unsigned int m_uSEFlags;
};

// pdbx: 0x24863, 92 bytes, vtable 0x0195DC54
class Asura_Container_Collection : public Asura_Container {
public:
    struct CachedChildData {
        CachedChildData() { Reset(); }
        void Reset() { m_sHealthIndex = -2; m_sFirstBlueprint = -2; m_sLastBlueprint = -2; }
        /* 0x0000 */ short m_sHealthIndex;
        /* 0x0002 */ short m_sFirstBlueprint;
        /* 0x0004 */ short m_sLastBlueprint;
    };
    static const unsigned int s_uClassification = AsuraContainerClass_Collection;
    typedef Asura_Collection_Vector<unsigned int> ChildCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > ChildIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > ChildConstIterator;
    typedef Asura_Collection_Vector<Asura_Event> EventCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Event> > EventIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Event> > EventConstIterator;
    typedef Asura_Collection_Vector<unsigned int> HashCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<unsigned int> > HashIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<unsigned int> > HashConstIterator;
    Asura_Container_Collection();
    virtual ~Asura_Container_Collection();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetNumChildren() const;
    unsigned int GetChildContainerHash(unsigned int uIndex) const;
    virtual unsigned int GetNumInputs() const { return m_xStateMachine.GetNumInputs(); }
    const Asura_ContainerStateMachine &GetStateMachine() const;
    bool HasDamageOverrideChanged(const Asura_Container_InputState &xInputState, float fOldHealthPercent, float fNewHealthPercent) const;
    void ConvertState(const Asura_Container_InputState &xInputState, float fHealthPercent, Asura_Container_OutputState &xOutputState) const;
    int FindHealthIndex() const;
    const Asura_Container_Blueprint *FindBlueprintContainer(unsigned int uBlueprintTypeHash) const;
    bool FindBlueprintIndices(unsigned int &uFirst, unsigned int &uLast) const;
    bool GetChildMesh(unsigned int uChildIndex, const Asura_Container_Attachment *&pxAttachment, const Asura_Container_Mesh *&pxMesh) const;
    void CheckForEvents();
    Asura_Collection_Vector<unsigned int> &GetChildCollection();
    const Asura_Collection_Vector<unsigned int> &GetChildCollection() const;
    Asura_Collection_Vector<Asura_Event> &GetEventCollection();
    const Asura_Collection_Vector<Asura_Event> &GetEventCollection() const;
    Asura_Collection_Vector<unsigned int> &GetMeshOnAnimFinishEvent();
    const Asura_Collection_Vector<unsigned int> &GetMeshOnAnimFinishEvent() const;
    bool HasMeshOnAnimFinishEvent() const;
    void SetCollectionFlags(unsigned int);
    bool HasOnParentStateChangeEvent() const { return (m_uCollectionFlags & 1) != 0; }
    bool ShouldRegisterChildEvents() const;
protected:
    void Reset();
    void UpdateCachedData() const;
    /* 0x0014 */ Asura_Collection_Vector<Asura_Event> m_xEventCollection;
    /* 0x0024 */ Asura_Collection_Vector<unsigned int> m_xChildCollection;
    /* 0x0034 */ Asura_Collection_Vector<unsigned int> m_xMeshOnAnimFinishEvent;
    /* 0x0044 */ Asura_ContainerStateMachine m_xStateMachine;
    /* 0x0050 */ unsigned int m_uCollectionFlags;
public:
protected:
    /* 0x0054 */ mutable Asura_Container_Collection::CachedChildData m_xCachedData;
};
// pdbx: 0x24865, 64 bytes, vtable 0x0195DD90
class Asura_Container_Attachment : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Attachment;
    Asura_Container_Attachment();
    virtual unsigned int GetNumInputs() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetChildContainerHash() const;
    unsigned int GetMarkerPointHash() const;
    void ApplyOffset(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOri, Asura_Vector_3 &xNewPosition, Asura_Matrix_3x3 &xNewOri) const;
    bool HasOffset() const;
    bool ShouldAttachToPhysicsObject() const;
    bool IsPositionTakenFromCentreOfObject() const;
    // match: 0x00EDE6A0
    bool IsOrientationOffsetInWorldSpace() const { return (m_uAttachmentFlags & 8) != 0; }
    unsigned int GetAttachmentFlags() const;
    void UpdateHasOffsetFlag();
    unsigned int GetChildClassification() const;
    const Asura_Vector_3 &GetAttachPosition() const;
    const Asura_Quat &GetAttachQuat() const;
protected:
    /* 0x0014 */ unsigned int m_uChildContainerHash;
    /* 0x0018 */ unsigned int m_uMarkerPointHash;
    /* 0x001C */ Asura_Vector_3 m_xAttachPosition;
    /* 0x0028 */ Asura_Quat m_xAttachQuat;
    /* 0x0038 */ unsigned int m_uAttachmentFlags;
    /* 0x003C */ mutable unsigned int m_uCachedChildClass;
};
// pdbx: 0x24866, 108 bytes, vtable 0x0195E5C8
class Asura_Container_PFX : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_PFX;
    // match: 0x00EE61A0
    Asura_Container_PFX() : m_uPFXFlags(0u) { m_fInitialDelay = 0.0f; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetEffectTemplateHash() const;
    const Asura_Entity_PFX_Effect_Data &GetPFXData() const;
    bool IsUsingStrobe() const;
    bool IsTransitionOnly() const;
    bool IsRetriggerAllowed() const;
    float GetInitialDelay() const;
protected:
    /* 0x0014 */ Asura_Entity_PFX_Effect_Data m_xPFXData;
    /* 0x0064 */ unsigned int m_uPFXFlags;
    /* 0x0068 */ float m_fInitialDelay;
};
// pdbx: 0xE34E, 32 bytes
class Asura_Container_Corona_Param {
public:
    // match: 0x00EE6480
    Asura_Container_Corona_Param() { ResetToDefaults(); }
    void ResetToDefaults();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsUsingStrobe() const;
    bool IsUsingGraphColour() const;
    bool IsUsingGraphFlicker() const;
    bool IsUsingDirectionFadeout() const;
    bool IsUsingGraph() const;
    /* 0x0000 */ unsigned int m_uCoronaTextureHash;
    /* 0x0004 */ float m_fCoronaSize;
    /* 0x0008 */ float m_fCoronaDepth;
    /* 0x000C */ Asura_RGBA m_xCoronaColour;
    /* 0x001C */ unsigned int m_uCoronaFlags;
};

// pdbx: 0x24867, 52 bytes, vtable 0x0195E5F0
class Asura_Container_Corona : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Corona;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool HasNoDistanceFadeOut() const;
    bool UsesVisibilityTest() const;
    bool IsUsingStrobe() const;
    bool IsUsingDirectionFadeout() const;
    unsigned int GetTextureHash() const;
    float GetRadius() const;
    float GetDepth() const;
    const Asura_RGBA &GetColour() const;
    const Asura_Container_Corona_Param &GetParam() const;
protected:
    /* 0x0014 */ Asura_Container_Corona_Param m_xParam;
};
// pdbx: 0xE375, 124 bytes
class Asura_Container_LightShaft_Param {
public:
    // match: 0x00EE6720
    Asura_Container_LightShaft_Param() { ResetToDefaults(); }
    void ResetToDefaults();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    /* 0x0000 */ float m_afRadius[2];
    /* 0x0008 */ float m_afDistance[2];
    /* 0x0010 */ Asura_RGBA m_axColour[2];
    /* 0x0030 */ unsigned int m_auTextureHash[2];
    /* 0x0038 */ float m_afTextureUScale[2];
    /* 0x0040 */ float m_afTextureScrollRate[2];
    /* 0x0048 */ float m_fDistFadeStart;
    /* 0x004C */ float m_fDistFadeRange;
    /* 0x0050 */ float m_fCloseFadeStart;
    /* 0x0054 */ float m_fCloseFadeRange;
    /* 0x0058 */ float m_fCoronaAngleRange;
    /* 0x005C */ Asura_Container_Corona_Param m_xCoronaParam;
};

// pdbx: 0x24868, 144 bytes, vtable 0x0195E618
class Asura_Container_LightShaft : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_LightShaft;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsUsingStrobe() const;
    const Asura_Container_LightShaft_Param &GetParam() const;
    const Asura_Container_Corona_Param &GetCoronaParam() const;
protected:
    /* 0x0014 */ Asura_Container_LightShaft_Param m_xParam;
};
// pdbx: 0xE397, 88 bytes
class Asura_Container_Projector_Param {
public:
    // match: 0x00EE69F0
    Asura_Container_Projector_Param() { ResetToDefaults(); }
    void ResetToDefaults();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsSpotLight() const;
    bool IsParallel() const;
    bool IsUsingStrobe() const;
    bool IsUsingGraphColour() const;
    bool IsUsingGraphRange() const;
    bool IsUsingGraphFlicker() const;
    bool IsUsingGraph() const;
    bool operator==(const Asura_Container_Projector_Param &) const;
    /* 0x0000 */ unsigned int m_uTextureHash;
    /* 0x0004 */ unsigned int m_uDetailTextureHash;
    /* 0x0008 */ float m_fFoV;
    /* 0x000C */ float m_fMinRange;
    /* 0x0010 */ float m_fMaxRange;
    /* 0x0014 */ float m_fParallelScale;
    /* 0x0018 */ float m_afRGB[3];
    /* 0x0024 */ float m_fInnerFoV;
    /* 0x0028 */ float m_fFalloffInnerRatio;
    /* 0x002C */ float m_fFalloffPower;
    /* 0x0030 */ float m_fUScrollSpeed;
    /* 0x0034 */ float m_fVScrollSpeed;
    /* 0x0038 */ float m_fUScrollRange;
    /* 0x003C */ float m_fVScrollRange;
    /* 0x0040 */ float m_fDetailTextureScaleX;
    /* 0x0044 */ float m_fDetailTextureScaleY;
    /* 0x0048 */ float m_fUVAspect;
    /* 0x004C */ unsigned int m_uFlags;
    /* 0x0050 */ float m_fDistFadeStart;
    /* 0x0054 */ float m_fDistFadeRange;
};

// pdbx: 0x24869, 124 bytes, vtable 0x0195E640
class Asura_Container_Projector : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Projector;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_Container_Projector_Param &GetParam() const;
    const Asura_ShadowParameters &GetShadowParam() const;
protected:
    /* 0x0014 */ Asura_Container_Projector_Param m_xParam;
    /* 0x006C */ Asura_ShadowParameters m_xShadowParam;
};
// pdbx: 0xE3B8, 96 bytes
class Asura_Container_Photon_Param {
public:
    // match: 0x00EE6CA0
    Asura_Container_Photon_Param() { ResetToDefaults(); }
    void ResetToDefaults();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsUsingLightVolume() const;
    bool IsUsingLimitingAngles() const;
    bool IsUsingStrobe() const;
    bool IsUsingGraphColour() const;
    bool IsUsingGraphRange() const;
    bool IsUsingGraphFlicker() const;
    bool IsUsingGraph() const;
    bool operator==(const Asura_Container_Photon_Param &) const;
    /* 0x0000 */ float m_afRGB[3];
    /* 0x000C */ float m_fPhotonRange;
    /* 0x0010 */ Asura_Bounding_Box m_xLightVolume;
    /* 0x0028 */ Asura_Quat m_xLightVolumeOrient;
    /* 0x0038 */ float m_fLimitingAngleInner;
    /* 0x003C */ float m_fLimitingAngleOuter;
    /* 0x0040 */ unsigned int m_uProjCubeTextureHash;
    /* 0x0044 */ unsigned int m_uProjCubeBlurredTextureHash;
    /* 0x0048 */ float m_fProjCubeLerpDist;
    /* 0x004C */ float m_fFalloffInnerRatio;
    /* 0x0050 */ float m_fFalloffPower;
    /* 0x0054 */ unsigned int m_uFlags;
    /* 0x0058 */ float m_fDistFadeStart;
    /* 0x005C */ float m_fDistFadeRange;
};

// pdbx: 0x2486A, 132 bytes, vtable 0x0195E668
class Asura_Container_Photon : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Photon;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_Container_Photon_Param &GetParam() const;
    const Asura_ShadowParameters &GetShadowParam() const;
protected:
    /* 0x0014 */ Asura_Container_Photon_Param m_xParam;
    /* 0x0074 */ Asura_ShadowParameters m_xShadowParam;
};

// pdbx: 0x2486B, 36 bytes, vtable 0x0195E08C
class Asura_Container_Strobe : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Strobe;
    Asura_Container_Strobe();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetMinTimeOff() const;
    float GetMaxTimeOff() const;
    float GetMinTimeOn() const;
    float GetMaxTimeOn() const;
protected:
    /* 0x0014 */ float m_fMinTimeOff;
    /* 0x0018 */ float m_fMaxTimeOff;
    /* 0x001C */ float m_fMinTimeOn;
    /* 0x0020 */ float m_fMaxTimeOn;
};

// pdbx: 0xE3F0, 48 bytes
class Asura_Container_GraphColour_Param {
public:
    Asura_Container_GraphColour_Param();
    void ResetToDefaults(bool bInitialiseGraphs);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, bool bExporting) const;
    bool IsFlickerEnabled() const;
    bool IsColourEnabled() const;
    bool IsRangeEnabled() const;
    bool IsLooped() const;
    /* 0x0000 */ unsigned int m_uFlags;
    /* 0x0004 */ float m_fGraphDuration;
    /* 0x0008 */ Asura_Graph<Asura_RGBA> m_xColourRangeGraph;
    /* 0x001C */ Asura_Graph<float> m_xFlickerGraph;
};

// pdbx: 0xE3FD, 20 bytes
class Asura_Container_GraphColour_Output {
public:
    Asura_Container_GraphColour_Output();
    void Reset();
    Asura_Container_GraphColour_Output &operator*=(const Asura_Container_GraphColour_Output &xRight);
    /* 0x0000 */ float m_fIntensity;
    /* 0x0004 */ Asura_RGBA m_xColour;
};

// pdbx: 0x2486C, 68 bytes, vtable 0x0195E690
class Asura_Container_GraphColour : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_GraphColour;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_Container_GraphColour_Param &GetParam() const;
protected:
    /* 0x0014 */ Asura_Container_GraphColour_Param m_xParam;
};

// pdbx: 0x2486D, 32 bytes, vtable 0x0195E18C
class Asura_Container_Health : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Health;
    Asura_Container_Health();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetInitialHealth() const;
    float GetMaxHealth() const;
    float GetEnergyAbsorption() const;
protected:
    /* 0x0014 */ float m_fInitialHealth;
    /* 0x0018 */ float m_fMaxHealth;
    /* 0x001C */ float m_fEnergyAbsorption;
};
// pdbx: 0xE42C, 24 bytes
class Asura_Container_Physics_Param {
public:
    // match: 0x00EE7410
    Asura_Container_Physics_Param() { ResetToDefaults(); }
    void ResetToDefaults();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetGravityScale() const;
    float GetElasticity() const;
    float GetFriction() const;
    float GetDrag() const;
    float GetAngularDrag() const;
    float GetMass() const;
    float GetInvMass() const;
    /* 0x0000 */ float m_fGravityScale;
    /* 0x0004 */ float m_fElasticity;
    /* 0x0008 */ float m_fFriction;
    /* 0x000C */ float m_fDrag;
    /* 0x0010 */ float m_fAngularDrag;
    /* 0x0014 */ float m_fMass;
};
// pdbx: 0x2486E, 44 bytes, vtable 0x0195E6B8
class Asura_Container_Physics : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Physics;
    // match: 0x00EE73A0
    Asura_Container_Physics() { }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetGravityScale() const;
    float GetElasticity() const;
    float GetFriction() const;
    float GetDrag() const;
    float GetAngularDrag() const;
    float GetMass() const;
    float GetInvMass() const;
protected:
    /* 0x0014 */ Asura_Container_Physics_Param m_xParam;
};
// pdbx: 0x24864, 24 bytes, vtable 0x0195E6E0
class Asura_Container_Blueprint : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Blueprint;
    // match: 0x00EE7640
    Asura_Container_Blueprint() : m_uBlueprintTypeHash(0u) { }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EE76B0
    virtual unsigned int GetBlueprintTypeHash() const { return m_uBlueprintTypeHash; }
protected:
    /* 0x0014 */ unsigned int m_uBlueprintTypeHash;
};
// pdbx: 0x2486F, 32 bytes, vtable 0x0195E2C0
class Asura_Container_RadialForce : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_RadialForce;
    Asura_Container_RadialForce();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsTransitionOnly() const;
    bool ShouldApplyToOtherEntities() const;
    bool ShouldApplyToThisEntity() const;
    float GetInitialDelay() const;
    float GetRepeatInterval() const;
protected:
    /* 0x0014 */ unsigned int m_uRadialForceFlags;
    /* 0x0018 */ float m_fInitialDelay;
    /* 0x001C */ float m_fRepeatInterval;
};

// pdbx: 0x24870, 52 bytes, vtable 0x0195E330
class Asura_Container_LinearForce : public Asura_Container {
public:
    enum ASURA_CONTAINER_RADIALFORCE_FLAGS {
        ASURA_CONTAINER_LINEARFORCE_FLAG_TRANSITION_ONLY = 1,
        ASURA_CONTAINER_LINEARFORCE_FLAG_APPLY_OTHERS = 2,
        ASURA_CONTAINER_LINEARFORCE_FLAG_APPLY_THIS = 4,
    };
    static const unsigned int s_uClassification = AsuraContainerClass_LinearForce;
    Asura_Container_LinearForce();
    virtual ~Asura_Container_LinearForce();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsTransitionOnly() const;
    bool ShouldApplyToOtherEntities() const;
    bool ShouldApplyToThisEntity() const;
    float GetInitialDelay() const;
    float GetRepeatInterval() const;
    float GetSphereRadius() const;
    const Asura_VolumeGroup &GetVolumeGroup() const;
    bool GetUsingVolumeGroup() const;
protected:
    /* 0x0014 */ unsigned int m_uLinearForceFlags;
    /* 0x0018 */ float m_fInitialDelay;
    /* 0x001C */ float m_fRepeatInterval;
    /* 0x0020 */ float m_fSphericalVolumeRadius;
    /* 0x0024 */ Asura_VolumeGroup m_xVolumeGroup;
};

// pdbx: 0xE473, 28 bytes
class Asura_Container_Constraint_Param {
public:
    Asura_Container_Constraint_Param();
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetFlags() const;
    float GetHealth() const { return m_fHealth; }
    float GetImpulseThreshold() const;
    float GetSeparationLimit() const;
    float GetSwingLimitX() const;
    float GetSwingLimitY() const;
    float GetTwistLimitZ() const;
    bool GetUseSwingLimitX() const;
    bool GetUseSwingLimitY() const;
    bool GetUseTwistLimitZ() const;
    bool GetUseCombinedSwing() const;
    void CopyToConstraint(Asura_Physics_Constraint *pxConstraint, float fCurrentHealth) const;
    /* 0x0000 */ float m_fHealth;
    /* 0x0004 */ float m_fImpulseThreshold;
    /* 0x0008 */ float m_fSeparationLimit;
    /* 0x000C */ float m_fSwingLimitX;
    /* 0x0010 */ float m_fSwingLimitY;
    /* 0x0014 */ float m_fTwistLimitZ;
    union {
        struct {
            /* 0x0018:0 */ unsigned int m_bIsDestructible : 1;
            /* 0x0018:1 */ unsigned int m_bUseSwingLimitX : 1;
            /* 0x0018:2 */ unsigned int m_bUseSwingLimitY : 1;
            /* 0x0018:3 */ unsigned int m_bUseTwistLimitZ : 1;
            /* 0x0018:4 */ unsigned int m_bUseCombinedSwing : 1;
            /* 0x0018:5 */ unsigned int m_bUseDamageHealth : 1;
            /* 0x0018:6 */ unsigned int m_bUseDamageImpulse : 1;
        };
        /* 0x0018 */ unsigned int m_uFlags;
    };
};
// pdbx: 0x24871, 48 bytes, vtable 0x0195E414
class Asura_Container_BaseConstraint : public Asura_Container {
public:
    // match: 0x00EE2F70
    Asura_Container_BaseConstraint() { }
    // match: 0x00EE3050
    virtual ~Asura_Container_BaseConstraint() { }
    const Asura_Container_Constraint_Param &GetParam() const { return m_xParam; }
protected:
    /* 0x0014 */ Asura_Container_Constraint_Param m_xParam;
};
// pdbx: 0x24872, 56 bytes, vtable 0x0195E3EC
class Asura_Container_TwoBodyConstraint : public Asura_Container_BaseConstraint {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_TwoBodyConstraint;
    Asura_Container_TwoBodyConstraint();
    virtual ~Asura_Container_TwoBodyConstraint();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetMeshGroupAHash() const;
    unsigned int GetMeshGroupBHash() const;
protected:
    /* 0x0030 */ unsigned int m_uMeshGroupAHash;
    /* 0x0034 */ unsigned int m_uMeshGroupBHash;
};

// pdbx: 0x24873, 52 bytes, vtable 0x0195E48C
class Asura_Container_OneBodyConstraint : public Asura_Container_BaseConstraint {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_OneBodyConstraint;
    Asura_Container_OneBodyConstraint();
    virtual ~Asura_Container_OneBodyConstraint();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetMeshGroupHash() const;
protected:
    /* 0x0030 */ unsigned int m_uMeshGroupHash;
};

// pdbx: 0x24874, 40 bytes, vtable 0x0195E504
class Asura_Container_WaypointBlocker : public Asura_Container {
public:
    typedef Asura_Container PARENT;
    static const unsigned int s_uClassification = AsuraContainerClass_WaypointBlocker;
    Asura_Container_WaypointBlocker();
    virtual ~Asura_Container_WaypointBlocker();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    const Asura_VolumeGroup &GetVolumeGroup() const;
    bool IsUsingVolumeGroup() const;
    unsigned int GetWaypointBlockerFlags() const { return m_uWaypointBlockerFlags; }
    bool ShouldBlockNavDataGeneration() const;
    // match: 0x00EE3740
    virtual bool ShouldBlockLinksForAll() const { return (m_uWaypointBlockerFlags & 2) != 0; }
    // match: 0x00EE3790
    virtual bool ShouldBlockWaypointLinks() const { return ShouldBlockLinksForAll(); }
protected:
    /* 0x0014 */ Asura_VolumeGroup m_xVolumeGroup;
    /* 0x0024 */ unsigned int m_uWaypointBlockerFlags;
    static const int iCURRENT_VERSION;
};
