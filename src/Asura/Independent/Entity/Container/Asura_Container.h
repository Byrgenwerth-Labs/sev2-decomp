#pragma once

#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Graph.h"
#include "Entity/Container/ASURA_CONTAINER_CLASSIFICATION.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/ParticleGenerator/Asura_Entity_PFX_Effect_Data.h"
#include "Rendering/Asura_Colour.h"
#include "Shadows/Asura_Shadow_System.h"
#include "Volume/Asura_VolumeGroup.h"
#include "Core/Events/Asura_Event.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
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
// guess: the container flag enums belong to this header, whose classes test the same bits under the same names
// pdbx: 0x24858, 4 bytes
enum ASURA_CONTAINER_MESH_FLAGS {
    ASURA_CONTAINER_MESH_COLLISION_PROXY_MASK = 15,
    ASURA_CONTAINER_MESH_COLLISION_PROXY_OBB = 0,
    ASURA_CONTAINER_MESH_COLLISION_PROXY_SPHERE = 1,
    ASURA_CONTAINER_MESH_COLLISION_PROXY_SPHERESTACK = 2,
    ASURA_CONTAINER_MESH_COLLISION_PROXY_POLYGONAL = 3,
    ASURA_CONTAINER_MESH_FLAG_NO_COLLISIONS = 16,
    ASURA_CONTAINER_MESH_FLAG_IGNORE_FOR_LOS = 32,
    ASURA_CONTAINER_MESH_FLAG_PHYSICS_OBJECT = 64,
    ASURA_CONTAINER_MESH_FLAG_IGNORE_FOR_DAMAGE = 128,
    ASURA_CONTAINER_MESH_FLAG_HAS_OWN_PHYSICS = 256,
    ASURA_CONTAINER_MESH_FLAG_USE_SELF_ILLUMINATION_COLOUR = 512,
    ASURA_CONTAINER_MESH_FLAG_USE_SELF_ILLUMINATION_FLICKER = 1024,
    ASURA_CONTAINER_MESH_FLAG_USE_SELF_ILLUMINATION_STROBE = 2048,
    ASURA_CONTAINER_MESH_FLAG_ANIMTIMER_RANDOMISE = 4096,
    ASURA_CONTAINER_MESH_FLAG_ANIMTIMER_PRESERVE = 8192,
    ASURA_CONTAINER_MESH_FLAG_DONT_RENDER = 16384,
    ASURA_CONTAINER_MESH_FLAG_BLOCK_NAVDATA_GENERATION = 32768,
    ASURA_CONTAINER_MESH_FLAG_BLOCK_WAYPOINT_LINKS = 65536,
    ASURA_CONTAINER_MESH_FLAG_ANIMTIMER_CHECKPOINT_SAVE = 131072,
    ASURA_CONTAINER_MESH_FLAG_INITIALISE_FROM_SHARED = 262144,
    ASURA_CONTAINER_MESH_FLAG_DETACH_PHYSICS = 524288,
    ASURA_CONTAINER_MESH_FLAG_IGNORE_EXTERNAL_CONTROL_OBJECT_COLLISIONS = 1048576,
    ASURA_CONTAINER_MESH_FLAG_IGNORE_DYNAMIC_OBJECT_COLLISIONS = 2097152,
    ASURA_CONTAINER_MESH_FLAG_PHYSICS_OBJECT_CULLING_ALLOWED = 4194304,
    ASURA_CONTAINER_MESH_FLAG_PLAY_ANIM_BEFORE_PHYSICS = 8388608,
    ASURA_CONTAINER_MESH_FLAG_USE_ANIM_TIME_SCALE_OVERRIDE = 16777216,
    ASURA_CONTAINER_MESH_FLAG_USE_AS_REST_FRAME = 33554432,
    ASURA_CONTAINER_MESH_FLAG_ALWAYS_UPDATE_BONES = 67108864,
    ASURA_CONTAINER_MESH_FLAG_BLOCK_WAYPOINT_LINKS_RUNTIME = 134217728,
};





// vtable: 0x0195DC7C
class Asura_Container {
    friend class Asura_ContainerRegistry; // guess: Asura_ContainerRegistry::CreateAsuraClass (0x00F0FDF0 +0x0072) writes the protected m_uClassification
public:
    // match: 0x00EDCDF0
    Asura_Container() : m_uClassification(0u), m_uContainerHash(0u), m_uBlueprintHash(0u), m_usNumClientInstances(0), m_usVersionNumber(0) { }
    // match: 0x00EDD020
    virtual ~Asura_Container() { } // vtable +0x00
    unsigned int GetHash() const { return m_uContainerHash; } // match: 0x00E9CF20
    // match: 0x00C19F70
    unsigned int GetClassification() const { return m_uClassification; }
    friend class Asura_Container_System; // guess: Asura_Container_System::CreateClientInstance (0x00EECD20 +0x005E) writes the protected m_usNumClientInstances
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream); // vtable +0x04
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const; // vtable +0x08
    // match: 0x00EDCE70
    virtual unsigned int GetBlueprintTypeHash() const { return 0x8A84412; } // vtable +0x0C
    unsigned int GetBlueprintHash() const { return m_uBlueprintHash; } // match: 0x00EB7D60
    // match: 0x00EDCEB0
    virtual unsigned int GetNumInputs() const { return 1u; } // vtable +0x10
    // match: 0x00EED620
    unsigned short GetVersionNumber() const { return m_usVersionNumber; }
    // match: 0x00C19E00
    void SetVersionNumber(unsigned short usVersionNumber) { m_usVersionNumber = usVersionNumber; }

    // match: 0x00EDCEF0
    virtual bool ShouldBlockWaypointLinks() const { return false; } // vtable +0x14
    // match: 0x00EDCF30
    virtual bool ShouldBlockLinksForAll() const { return false; } // vtable +0x18
    virtual bool ShouldBlockWaypointLinksAtRuntime() const { return false; } // match: 0x00EDCF70 // vtable +0x1C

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











// match: 0x00EA54A0
inline bool Asura_Container::GetBlueprintParameter(unsigned int uParameterHash, bool bDefault) const
{
    if (m_uBlueprintHash == 0u) {

        return bDefault;

    } else {

        const unsigned int uBlueprintTypeHash = GetBlueprintTypeHash();
        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uBlueprintTypeHash, m_uBlueprintHash);

        if (pxBlueprint == NULL) {

            ASURA_ASSERTF(false, "Cannot find blueprint %08X in blueprint-type %08X - using default value.", m_uBlueprintHash, uBlueprintTypeHash);
            return bDefault;

        } else {

            return pxBlueprint->GetParameterAsBool(uParameterHash, bDefault);
        }
    }
}
// match: 0x00EA1590
inline float Asura_Container::GetBlueprintParameter(unsigned int uParameterHash, float fDefault) const
{
    if (m_uBlueprintHash == 0u) {

        return fDefault;

    } else {

        const unsigned int uBlueprintTypeHash = GetBlueprintTypeHash();
        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uBlueprintTypeHash, m_uBlueprintHash);

        if (pxBlueprint == NULL) {

            ASURA_ASSERTF(false, "Cannot find blueprint %08X in blueprint-type %08X - using default value.", m_uBlueprintHash, uBlueprintTypeHash);
            return fDefault;

        } else {

            return pxBlueprint->GetParameterAsFloat(uParameterHash, fDefault);
        }
    }
}
// match: 0x00EA5DE0
inline unsigned int Asura_Container::GetBlueprintParameter(unsigned int uParameterHash, unsigned int uDefault) const
{
    if (m_uBlueprintHash == 0u) {

        return uDefault;

    } else {

        const unsigned int uBlueprintTypeHash = GetBlueprintTypeHash();
        const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uBlueprintTypeHash, m_uBlueprintHash);

        if (pxBlueprint == NULL) {

            ASURA_ASSERTF(false, "Cannot find blueprint %08X in blueprint-type %08X - using default value.", m_uBlueprintHash, uBlueprintTypeHash);
            return uDefault;

        } else {

            return pxBlueprint->GetParameterAsHash(uParameterHash, uDefault);
        }
    }
}


// vtable: 0x0195E578
class Asura_Container_Mesh : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Mesh;
    // match: 0x00EE5940
    Asura_Container_Mesh() : m_uSkinHash(0u), m_uAnimationHash(0u), m_uMeshGroupHash(0u), m_iAnimFlags(13), m_uRenderFlags(0x60000000), m_uContainerMeshFlags(32768u), m_uCollisionGroupFlags(0xFFFFFFFF), m_uCollideWithGroupFlags(0xFFFFFFFF), m_bTween(true), m_bAnimatedTween(false) { m_fSelfIlluminationContribution = 1.0f; m_fSelfIlluminationColourise = 1.0f; m_fInitialDelayDontRender = 0.0f; m_fAnimTimeScaleOverride = 1.0f; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetSkinHash() const { return m_uSkinHash; } // match: 0x00EA07E0
    unsigned int GetAnimHash() const { return m_uAnimationHash; } // match: 0x00E9F7C0
    unsigned int GetMeshGroupHash() const { return m_uMeshGroupHash; } // match: 0x00E9F800
    int GetAnimFlags() const { return m_iAnimFlags; } // match: 0x00E9F840
    unsigned int GetRenderFlags() const { return m_uRenderFlags; } // match: 0x00EA2610
    bool UseMovementOffset() const { return (m_iAnimFlags & 0x1000000) != 0; } // match: 0x00EA0FE0
    bool IsLooping() const;
    bool IsReversed() const;
    bool ShouldTween() const { return (m_bTween | m_bAnimatedTween) != 0; } // match: 0x00EA0820
    bool ShouldAnimateTween() const { return m_bAnimatedTween != 0; } // match: 0x00EA0870
    bool HasShadow() const { return (m_uRenderFlags & 0x40000000) != 0x40000000; } // match: 0x00EA20D0
    bool HasNoCollisions() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_NO_COLLISIONS) != 0; } // match: 0x00EA0970
    bool IsIgnoreForLOS() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_IGNORE_FOR_LOS) != 0; } // match: 0x00EA2130
    bool IsPhysicsObject() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_PHYSICS_OBJECT) != 0; } // match: 0x00EA09C0
    bool IsIgnoreForDamage() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_IGNORE_FOR_DAMAGE) != 0; } // match: 0x00E9FA80
    bool HasOwnPhysicsObject() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_HAS_OWN_PHYSICS) != 0; } // match: 0x00EA2180
    bool IsInitFromShared() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_INITIALISE_FROM_SHARED) != 0; } // match: 0x00EA22C0
    bool IsDetachPhysics() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_DETACH_PHYSICS) != 0; } // match: 0x00EA10C0
    bool IsPhysicsObjectCullingAllowed() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_PHYSICS_OBJECT_CULLING_ALLOWED) != 0; } // match: 0x00EA21D0
    bool IsPlayAnimBeforePhysics() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_PLAY_ANIM_BEFORE_PHYSICS) != 0; } // match: 0x00EA0A10
    bool IsUsingAnimTimeScaleOverride() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_USE_ANIM_TIME_SCALE_OVERRIDE) != 0; } // match: 0x00EA3940
    bool ShouldPlayAnimBeforePhysics() const { return IsPlayAnimBeforePhysics() && IsPhysicsObject() && !HasNoCollisions() && GetAnimHash() != 0u; } // match: 0x00EA08C0
    bool ShouldInitFromSharedPhysicsObject() const { return IsInitFromShared() && IsPhysicsObject() && HasOwnPhysicsObject(); } // match: 0x00EA2220
    bool ShouldDetachPhysicsFromAttachment() const { return IsDetachPhysics() && IsPhysicsObject(); } // match: 0x00EA1030
    bool IsUsingSharedPhysics() const { return IsPhysicsObject() && !HasNoCollisions() && !HasOwnPhysicsObject(); } // match: 0x00ED0D80
    bool IsUsingGraphColourForSelfIllumination() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_USE_SELF_ILLUMINATION_COLOUR) != 0; } // match: 0x00EA3D60
    bool IsUsingGraphFlickerForSelfIllumination() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_USE_SELF_ILLUMINATION_FLICKER) != 0; } // match: 0x00EA3DB0
    bool IsUsingStrobeForSelfIllumination() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_USE_SELF_ILLUMINATION_STROBE) != 0; } // match: 0x00EA3E00
    bool HasSelfIllumination() const { return (m_uContainerMeshFlags & 3584) != 0; } // match: 0x00EA3E50
    float GetSelfIlluminationContribution() const { return m_fSelfIlluminationContribution; } // match: 0x00EA3EA0
    float GetSelfIlluminationColourise() const { return m_fSelfIlluminationColourise; } // match: 0x00EA3EE0
    bool ShouldRandomiseAnimTimer() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_ANIMTIMER_RANDOMISE) != 0; } // match: 0x00EA0A60
    bool ShouldPreserveAnimTimer() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_ANIMTIMER_PRESERVE) != 0; } // match: 0x00EA0AB0
    bool ShouldSaveAnimTimer() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_ANIMTIMER_CHECKPOINT_SAVE) != 0 || ShouldPlayAnimBeforePhysics(); } // match: 0x00EA0B00
    bool IsDontRender() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_DONT_RENDER) != 0; } // match: 0x00EA2780
    float GetInitialDelayDontRender() const { return m_fInitialDelayDontRender; } // match: 0x00EA27D0
    bool ShouldBlockNavDataGeneration() const;
    virtual bool ShouldBlockWaypointLinks() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_BLOCK_WAYPOINT_LINKS) != 0; } // match: 0x00EE5A70
    virtual bool ShouldBlockLinksForAll() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_BLOCK_WAYPOINT_LINKS) != 0; } // match: 0x00EE5AC0
    virtual bool ShouldBlockWaypointLinksAtRuntime() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_BLOCK_WAYPOINT_LINKS_RUNTIME) != 0; } // match: 0x00EE5B10
    bool ShouldAlwaysUpdateBones() const { return (m_uContainerMeshFlags & ASURA_CONTAINER_MESH_FLAG_ALWAYS_UPDATE_BONES) != 0; } // match: 0x00EA3990
    bool IsMeshFlagSet(unsigned int uFlag) const { return (m_uContainerMeshFlags & uFlag) == uFlag; } // match: 0x00EA1110
    bool IsFullBright() const { return false; } // match: 0x00EA2650
    float GetAlpha() const { return 1.0f; } // match: 0x00EA2690
    float GetTweenDuration() const { return 0.100000001f; } // match: 0x00EA0B90
    int GetCollisionProxy() const;
    unsigned int GetCollisionGroupFlags() const { return m_uCollisionGroupFlags; } // match: 0x00EA1160
    unsigned int GetCollideWithGroupFlags() const { return m_uCollideWithGroupFlags; } // match: 0x00EA11A0
    float GetAnimTimeScaleOverride() const { return m_fAnimTimeScaleOverride; } // match: 0x00EA39E0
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
// vtable: 0x0195E5A0
class Asura_Container_SoundEvent : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_SoundEvent;
    // match: 0x00EE5D30
    Asura_Container_SoundEvent() : m_uSoundEventHash(0u), m_uSEFlags(0u) { }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EA5D80
    unsigned int GetSoundEventHash() const { return GetBlueprintParameter(0xEBEBFAEB, m_uSoundEventHash); }
    // match: 0x00EA5430
    bool IsTransitionOnly() const { return GetBlueprintParameter(0x889EDA81, (m_uSEFlags & 1) != 0); }
    // match: 0x00EA5A70
    bool IsUsingStrobe() const { return GetBlueprintParameter(0x1718B968, (m_uSEFlags & 2) != 0); }
    // match: 0x00EA5AE0
    bool IsInvertingStrobe() const { return GetBlueprintParameter(0x4069DC77, (m_uSEFlags & 4) != 0); }
    // match: 0x00EA5B50
    bool IsTriggerOnStrobe() const { return GetBlueprintParameter(0x18437D78, (m_uSEFlags & 8) != 0); }
protected:
    /* 0x0014 */ unsigned int m_uSoundEventHash;
    /* 0x0018 */ unsigned int m_uSEFlags;
};


// pdbx: 0xDEC7, 4 bytes
enum ASURA_CONTAINER_SE_FLAGS {
    ASURA_CONTAINER_SE_FLAG_TRANSITION_ONLY = 1,
    ASURA_CONTAINER_SE_FLAG_USE_STROBE = 2,
    ASURA_CONTAINER_SE_FLAG_INVERT_STROBE = 4,
    ASURA_CONTAINER_SE_FLAG_TRIGGER_ON_STROBE = 8,
};
// pdbx: 0xDEB3, 4 bytes
enum ASURA_CONTAINER_ATTACH_FLAGS {
    ASURA_CONTAINER_ATTACH_FLAG_HAS_OFFSET = 1,
    ASURA_CONTAINER_ATTACH_FLAG_ATTACH_TO_SHARED_OBJECT = 2,
    ASURA_CONTAINER_ATTACH_FLAG_POSITION_FROM_OBJECT_CENTRE = 4,
    ASURA_CONTAINER_ATTACH_FLAG_ORIENTATION_IN_WORLDSPACE = 8,
};
// pdbx: 0xDEB5, 4 bytes
enum ASURA_CONTAINER_PFX_FLAGS {
    ASURA_CONTAINER_PFX_FLAG_TRANSITION_ONLY = 1,
    ASURA_CONTAINER_PFX_FLAG_ALLOW_RETRIGGER_IF_STOPPED = 2,
    ASURA_CONTAINER_PFX_FLAG_USE_STROBE = 4,
};
// pdbx: 0xDEB7, 4 bytes
enum ASURA_CONTAINER_CORONA_FLAGS {
    ASURA_CONTAINER_CORONA_FLAG_NO_DISTANCE_FADEOUT = 1,
    ASURA_CONTAINER_CORONA_FLAG_USE_VISIBILTY_TEST = 2,
    ASURA_CONTAINER_CORONA_FLAG_USE_STROBE = 4,
    ASURA_CONTAINER_CORONA_FLAG_USE_GRAPH_COLOUR = 8,
    ASURA_CONTAINER_CORONA_FLAG_USE_GRAPH_FLICKER = 16,
    ASURA_CONTAINER_CORONA_FLAG_USE_DIRECTION_FADEOUT = 32,
};
// pdbx: 0xDEBB, 4 bytes
enum ASURA_CONTAINER_PROJECTOR_FLAGS {
    ASURA_CONTAINER_PROJECTOR_FLAG_TYPE_MASK = 255,
    ASURA_CONTAINER_PROJECTOR_FLAG_DYNAMIC_SPOTLIGHT = 2,
    ASURA_CONTAINER_PROJECTOR_FLAG_PARALLEL = 256,
    ASURA_CONTAINER_PROJECTOR_FLAG_TOOLS_RENDER_FRUSTRUM = 1024,
    ASURA_CONTAINER_PROJECTOR_FLAG_USE_STROBE = 2048,
    ASURA_CONTAINER_PROJECTOR_FLAG_USE_GRAPH_COLOUR = 4096,
    ASURA_CONTAINER_PROJECTOR_FLAG_USE_GRAPH_RANGE = 8192,
    ASURA_CONTAINER_PROJECTOR_FLAG_USE_GRAPH_FLICKER = 16384,
};
// pdbx: 0xDEBD, 4 bytes
enum ASURA_CONTAINER_PHOTON_FLAGS {
    ASURA_CONTAINER_PHOTON_FLAG_USE_LIGHT_VOLUME = 1,
    ASURA_CONTAINER_PHOTON_FLAG_TOOLS_RENDER_LIGHT_VOLUME = 2,
    ASURA_CONTAINER_PHOTON_FLAG_USE_LIMITING_ANGLES = 4,
    ASURA_CONTAINER_PHOTON_FLAG_USE_STROBE = 8,
    ASURA_CONTAINER_PHOTON_FLAG_USE_GRAPH_COLOUR = 16,
    ASURA_CONTAINER_PHOTON_FLAG_USE_GRAPH_RANGE = 32,
    ASURA_CONTAINER_PHOTON_FLAG_USE_GRAPH_FLICKER = 64,
};
// pdbx: 0xDEC3, 4 bytes
enum ASURA_CONTAINER_GRAPHCOLOUR_FLAGS {
    ASURA_CONTAINER_GRAPHCOLOUR_FLAG_ENABLE_GRAPH_FLICKER = 1,
    ASURA_CONTAINER_GRAPHCOLOUR_FLAG_ENABLE_GRAPH_COLOUR = 2,
    ASURA_CONTAINER_GRAPHCOLOUR_FLAG_ENABLE_GRAPH_RANGE = 4,
    ASURA_CONTAINER_GRAPHCOLOUR_FLAG_GRAPH_IS_LOOPED = 8,
};
// pdbx: 0xDECC, 4 bytes
enum ASURA_CONTAINER_COLLECTION_FLAGS {
    ASURA_CONTAINER_COLLECTION_FLAG_ON_PARENT_STATE_EVENT = 1,
    ASURA_CONTAINER_COLLECTION_FLAG_REGISTER_CHILD_EVENTS = 2,
};
// pdbx: 0xDED5, 4 bytes
enum ASURA_CONTAINER_WPB_FLAGS {
    ASURA_CONTAINER_WPB_FLAG_BLOCK_WP_GEN = 1,
    ASURA_CONTAINER_WPB_FLAG_BLOCK_LINK_ALL = 2,
    ASURA_CONTAINER_WPB_FLAG_PROJECT_MASK = -65536,
};






















































































































// vtable: 0x0195DC54
class Asura_Container_Collection : public Asura_Container {
public:
    struct CachedChildData {
        CachedChildData() { Reset(); } // match: 0x00EDD100
        void Reset() { m_sHealthIndex = -2; m_sFirstBlueprint = -2; m_sLastBlueprint = -2; } // match: 0x00EDD160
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
    unsigned int GetNumChildren() const { return m_xChildCollection.GetSize(); } // match: 0x00EA66F0
    // match: 0x00EA6750
    unsigned int GetChildContainerHash(unsigned int uIndex) const
    {
        if (m_xChildCollection.IsIndexValid(uIndex)) {

            return m_xChildCollection[uIndex];

        } else {

            ASURA_ASSERT(0, "Invalid child index");
            return 0u;
        }
    }
    virtual unsigned int GetNumInputs() const { return m_xStateMachine.GetNumInputs(); } // match: 0x00EDD060
    const Asura_ContainerStateMachine &GetStateMachine() const { return m_xStateMachine; } // match: 0x00EACE70
    bool HasDamageOverrideChanged(const Asura_Container_InputState &xInputState, float fOldHealthPercent, float fNewHealthPercent) const { return m_xStateMachine.HasDamageOverrideChanged(xInputState, fOldHealthPercent, fNewHealthPercent); } // match: 0x00EA7680
    void ConvertState(const Asura_Container_InputState &xInputState, float fHealthPercent, Asura_Container_OutputState &xOutputState) const { m_xStateMachine.ConvertState(xInputState, fHealthPercent, xOutputState); } // match: 0x00EA7210
    int FindHealthIndex() const;
    const Asura_Container_Blueprint *FindBlueprintContainer(unsigned int uBlueprintTypeHash) const;
    bool FindBlueprintIndices(unsigned int &uFirst, unsigned int &uLast) const;
    bool GetChildMesh(unsigned int uChildIndex, const Asura_Container_Attachment *&pxAttachment, const Asura_Container_Mesh *&pxMesh) const;
    void CheckForEvents();
    Asura_Collection_Vector<unsigned int> &GetChildCollection();
    const Asura_Collection_Vector<unsigned int> &GetChildCollection() const;
    Asura_Collection_Vector<Asura_Event> &GetEventCollection();
    const Asura_Collection_Vector<Asura_Event> &GetEventCollection() const { return m_xEventCollection; } // match: 0x00EA9BD0
    Asura_Collection_Vector<unsigned int> &GetMeshOnAnimFinishEvent();
    const Asura_Collection_Vector<unsigned int> &GetMeshOnAnimFinishEvent() const { return m_xMeshOnAnimFinishEvent; } // match: 0x00EA91B0
    bool HasMeshOnAnimFinishEvent() const { return !m_xMeshOnAnimFinishEvent.IsEmpty(); } // match: 0x00EA91F0
    void SetCollectionFlags(unsigned int);
    bool HasOnParentStateChangeEvent() const { return (m_uCollectionFlags & ASURA_CONTAINER_COLLECTION_FLAG_ON_PARENT_STATE_EVENT) != 0; } // match: 0x00EA68D0
    bool ShouldRegisterChildEvents() const { return (m_uCollectionFlags & ASURA_CONTAINER_COLLECTION_FLAG_REGISTER_CHILD_EVENTS) != 0; } // match: 0x00EBC120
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
// vtable: 0x0195DD90
class Asura_Container_Attachment : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Attachment;
    Asura_Container_Attachment();
    virtual unsigned int GetNumInputs() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetChildContainerHash() const { return m_uChildContainerHash; } // match: 0x00EADA80
    unsigned int GetMarkerPointHash() const { return m_uMarkerPointHash; } // match: 0x00EAEA30
    void ApplyOffset(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOri, Asura_Vector_3 &xNewPosition, Asura_Matrix_3x3 &xNewOri) const;
    bool HasOffset() const { return (m_uAttachmentFlags & ASURA_CONTAINER_ATTACH_FLAG_HAS_OFFSET) != 0; } // match: 0x00B9DAF0
    bool ShouldAttachToPhysicsObject() const { return (m_uAttachmentFlags & ASURA_CONTAINER_ATTACH_FLAG_ATTACH_TO_SHARED_OBJECT) != 0; } // match: 0x00EAEA70
    bool IsPositionTakenFromCentreOfObject() const { return (m_uAttachmentFlags & ASURA_CONTAINER_ATTACH_FLAG_POSITION_FROM_OBJECT_CENTRE) != 0; } // match: 0x00EAF1B0
    // match: 0x00EDE6A0
    bool IsOrientationOffsetInWorldSpace() const { return (m_uAttachmentFlags & ASURA_CONTAINER_ATTACH_FLAG_ORIENTATION_IN_WORLDSPACE) != 0; }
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
// vtable: 0x0195E5C8
class Asura_Container_PFX : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_PFX;
    // match: 0x00EE61A0
    Asura_Container_PFX() : m_uPFXFlags(0u) { m_fInitialDelay = 0.0f; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetEffectTemplateHash() const;
    const Asura_Entity_PFX_Effect_Data &GetPFXData() const { return m_xPFXData; } // match: 0x00EAF9E0
    bool IsUsingStrobe() const { return (m_uPFXFlags & ASURA_CONTAINER_PFX_FLAG_USE_STROBE) != 0; } // match: 0x00EAFED0
    bool IsTransitionOnly() const { return (m_uPFXFlags & ASURA_CONTAINER_PFX_FLAG_TRANSITION_ONLY) != 0; } // match: 0x00EAF640
    bool IsRetriggerAllowed() const;
    float GetInitialDelay() const { return m_fInitialDelay; } // match: 0x00EB0390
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
    bool IsUsingStrobe() const { return (m_uCoronaFlags & ASURA_CONTAINER_CORONA_FLAG_USE_STROBE) != 0; } // match: 0x00EB0880
    bool IsUsingGraphColour() const { return (m_uCoronaFlags & ASURA_CONTAINER_CORONA_FLAG_USE_GRAPH_COLOUR) != 0; } // match: 0x00EB1160
    bool IsUsingGraphFlicker() const { return (m_uCoronaFlags & ASURA_CONTAINER_CORONA_FLAG_USE_GRAPH_FLICKER) != 0; } // match: 0x00EB11B0
    bool IsUsingDirectionFadeout() const { return (m_uCoronaFlags & ASURA_CONTAINER_CORONA_FLAG_USE_DIRECTION_FADEOUT) != 0; } // match: 0x00EB0DC0
    bool IsUsingGraph() const { return (m_uCoronaFlags & 24) != 0; } // match: 0x00EB1200
    /* 0x0000 */ unsigned int m_uCoronaTextureHash;
    /* 0x0004 */ float m_fCoronaSize;
    /* 0x0008 */ float m_fCoronaDepth;
    /* 0x000C */ Asura_RGBA m_xCoronaColour;
    /* 0x001C */ unsigned int m_uCoronaFlags;
};
// vtable: 0x0195E5F0
class Asura_Container_Corona : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Corona;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EB0D10
    bool HasNoDistanceFadeOut() const { return (m_xParam.m_uCoronaFlags & ASURA_CONTAINER_CORONA_FLAG_NO_DISTANCE_FADEOUT) != 0; }
    bool UsesVisibilityTest() const;
    bool IsUsingStrobe() const { return m_xParam.IsUsingStrobe(); } // match: 0x00EB0820
    bool IsUsingDirectionFadeout() const { return m_xParam.IsUsingDirectionFadeout(); } // match: 0x00EB0D60
    unsigned int GetTextureHash() const { return m_xParam.m_uCoronaTextureHash; } // match: 0x00EB0E10
    float GetRadius() const { return m_xParam.m_fCoronaSize; } // match: 0x00EB0E50
    float GetDepth() const { return m_xParam.m_fCoronaDepth; } // match: 0x00EB0E90
    const Asura_RGBA &GetColour() const { return m_xParam.m_xCoronaColour; } // match: 0x00EB0ED0
    const Asura_Container_Corona_Param &GetParam() const { return m_xParam; } // match: 0x00EB0600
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
// vtable: 0x0195E618
class Asura_Container_LightShaft : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_LightShaft;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EB2000
    bool IsUsingStrobe() const { return m_xParam.m_xCoronaParam.IsUsingStrobe(); }
    const Asura_Container_LightShaft_Param &GetParam() const { return m_xParam; } // match: 0x00EB1D50
    const Asura_Container_Corona_Param &GetCoronaParam() const { return m_xParam.m_xCoronaParam; } // match: 0x00EB1E30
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
    bool IsUsingStrobe() const { return (m_uFlags & ASURA_CONTAINER_PROJECTOR_FLAG_USE_STROBE) != 0; } // match: 0x00EB3160
    bool IsUsingGraphColour() const { return (m_uFlags & ASURA_CONTAINER_PROJECTOR_FLAG_USE_GRAPH_COLOUR) != 0; } // match: 0x00EB3D80
    bool IsUsingGraphRange() const { return (m_uFlags & ASURA_CONTAINER_PROJECTOR_FLAG_USE_GRAPH_RANGE) != 0; } // match: 0x00EB3DD0
    bool IsUsingGraphFlicker() const { return (m_uFlags & ASURA_CONTAINER_PROJECTOR_FLAG_USE_GRAPH_FLICKER) != 0; } // match: 0x00EB3E20
    bool IsUsingGraph() const { return (m_uFlags & 28672) != 0; } // match: 0x00EB3E70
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
// vtable: 0x0195E640
class Asura_Container_Projector : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Projector;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EB3410
    const Asura_Container_Projector_Param &GetParam() const { return m_xParam; }
    const Asura_ShadowParameters &GetShadowParam() const { return m_xShadowParam; } // match: 0x00EB34F0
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
    bool IsUsingLightVolume() const { return (m_uFlags & ASURA_CONTAINER_PHOTON_FLAG_USE_LIGHT_VOLUME) != 0; } // match: 0x00EB50C0
    bool IsUsingLimitingAngles() const { return (m_uFlags & ASURA_CONTAINER_PHOTON_FLAG_USE_LIMITING_ANGLES) != 0; } // match: 0x00EB5110
    bool IsUsingStrobe() const { return (m_uFlags & ASURA_CONTAINER_PHOTON_FLAG_USE_STROBE) != 0; } // match: 0x00EB4900
    bool IsUsingGraphColour() const { return (m_uFlags & ASURA_CONTAINER_PHOTON_FLAG_USE_GRAPH_COLOUR) != 0; } // match: 0x00EB5450
    bool IsUsingGraphRange() const { return (m_uFlags & ASURA_CONTAINER_PHOTON_FLAG_USE_GRAPH_RANGE) != 0; } // match: 0x00EB54A0
    bool IsUsingGraphFlicker() const { return (m_uFlags & ASURA_CONTAINER_PHOTON_FLAG_USE_GRAPH_FLICKER) != 0; } // match: 0x00EB54F0
    bool IsUsingGraph() const { return (m_uFlags & 112) != 0; } // match: 0x00EB5540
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
// vtable: 0x0195E668
class Asura_Container_Photon : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Photon;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EB4BB0
    const Asura_Container_Photon_Param &GetParam() const { return m_xParam; }
    const Asura_ShadowParameters &GetShadowParam() const { return m_xShadowParam; } // match: 0x00EB4C90
protected:
    /* 0x0014 */ Asura_Container_Photon_Param m_xParam;
    /* 0x0074 */ Asura_ShadowParameters m_xShadowParam;
};
// vtable: 0x0195E08C
class Asura_Container_Strobe : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Strobe;
    Asura_Container_Strobe();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EB5FF0
    float GetMinTimeOff() const { return GetBlueprintParameter(0x27C744F0, m_fMinTimeOff); }
    float GetMaxTimeOff() const { return GetBlueprintParameter(0x946F8D9E, m_fMaxTimeOff); } // match: 0x00EB6060
    float GetMinTimeOn() const { return GetBlueprintParameter(0x4359023E, m_fMinTimeOn); } // match: 0x00EB60D0
    float GetMaxTimeOn() const { return GetBlueprintParameter(0x154DEBD0, m_fMaxTimeOn); } // match: 0x00EB6140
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
    // match: 0x00EB6AC0
    bool IsFlickerEnabled() const { return (m_uFlags & ASURA_CONTAINER_GRAPHCOLOUR_FLAG_ENABLE_GRAPH_FLICKER) != 0; }
    bool IsColourEnabled() const { return (m_uFlags & ASURA_CONTAINER_GRAPHCOLOUR_FLAG_ENABLE_GRAPH_COLOUR) != 0; } // match: 0x00EB6B10
    bool IsRangeEnabled() const { return (m_uFlags & ASURA_CONTAINER_GRAPHCOLOUR_FLAG_ENABLE_GRAPH_RANGE) != 0; } // match: 0x00EB6B60
    bool IsLooped() const { return (m_uFlags & ASURA_CONTAINER_GRAPHCOLOUR_FLAG_GRAPH_IS_LOOPED) != 0; } // match: 0x00EB6BB0
    /* 0x0000 */ unsigned int m_uFlags;
    /* 0x0004 */ float m_fGraphDuration;
    /* 0x0008 */ Asura_Graph<Asura_RGBA> m_xColourRangeGraph;
    /* 0x001C */ Asura_Graph<float> m_xFlickerGraph;
};
// pdbx: 0xE3FD, 20 bytes
class Asura_Container_GraphColour_Output {
public:
    // match: 0x00EA3F20
    Asura_Container_GraphColour_Output() { Reset(); }
    void Reset() { m_fIntensity = 1.0f; m_xColour.Set(1.0f, 1.0f, 1.0f, 1.0f); } // match: 0x00EA3F80
    Asura_Container_GraphColour_Output &operator*=(const Asura_Container_GraphColour_Output &xRight) { m_fIntensity *= xRight.m_fIntensity; m_xColour.m_fR *= xRight.m_xColour.m_fR; m_xColour.m_fG *= xRight.m_xColour.m_fG; m_xColour.m_fB *= xRight.m_xColour.m_fB; m_xColour.m_fA *= xRight.m_xColour.m_fA; return *this; } // match: 0x00EB6C00
    /* 0x0000 */ float m_fIntensity;
    /* 0x0004 */ Asura_RGBA m_xColour;
};
// vtable: 0x0195E690
class Asura_Container_GraphColour : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_GraphColour;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EB65A0
    const Asura_Container_GraphColour_Param &GetParam() const { return m_xParam; }
protected:
    /* 0x0014 */ Asura_Container_GraphColour_Param m_xParam;
};
// vtable: 0x0195E18C
class Asura_Container_Health : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Health;
    Asura_Container_Health();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EB7350
    float GetInitialHealth() const { return GetBlueprintParameter(0x19E0D6A0, m_fInitialHealth); }
    float GetMaxHealth() const { return GetBlueprintParameter(0x960CC0, m_fMaxHealth); } // match: 0x00EB7620
    float GetEnergyAbsorption() const { return GetBlueprintParameter(0x1B29EF57, m_fEnergyAbsorption); } // match: 0x00F271A0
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
    float GetInvMass() const { const float fMass = GetMass(); return (fMass > 0.0f) ? 1.0f / fMass : 10.0f; }
    /* 0x0000 */ float m_fGravityScale;
    /* 0x0004 */ float m_fElasticity;
    /* 0x0008 */ float m_fFriction;
    /* 0x000C */ float m_fDrag;
    /* 0x0010 */ float m_fAngularDrag;
    /* 0x0014 */ float m_fMass;
};
// vtable: 0x0195E6B8
class Asura_Container_Physics : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_Physics;
    // match: 0x00EE73A0
    Asura_Container_Physics() { }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetGravityScale() const { return GetBlueprintParameter(0xB65BD7BC, m_xParam.m_fGravityScale); } // match: 0x00EA1520
    float GetElasticity() const { return GetBlueprintParameter(0xD97F79B9, m_xParam.m_fElasticity); } // match: 0x00EA16E0
    float GetFriction() const { return GetBlueprintParameter(0xAB1486FA, m_xParam.m_fFriction); } // match: 0x00EA1750
    float GetDrag() const { return GetBlueprintParameter(0x2F2D34, m_xParam.m_fDrag); } // match: 0x00EA17C0
    float GetAngularDrag() const { return GetBlueprintParameter(0x80C53A16, m_xParam.m_fAngularDrag); } // match: 0x00EA1830
    float GetMass() const { return GetBlueprintParameter(0x3306F4, m_xParam.m_fMass); } // match: 0x00EA1940
    // match: 0x00EA18A0
    float GetInvMass() const { const float fMass = GetMass(); return (fMass > 0.0f) ? 1.0f / fMass : 10.0f; }
protected:
    /* 0x0014 */ Asura_Container_Physics_Param m_xParam;
};
// vtable: 0x0195E6E0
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
// vtable: 0x0195E2C0
class Asura_Container_RadialForce : public Asura_Container {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_RadialForce;
    Asura_Container_RadialForce();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    bool IsTransitionOnly() const { return (m_uRadialForceFlags & 1) != 0; } // match: 0x00EB7EA0
    bool ShouldApplyToOtherEntities() const { return (m_uRadialForceFlags & 2) != 0; } // match: 0x00EB8350
    bool ShouldApplyToThisEntity() const { return (m_uRadialForceFlags & 4) != 0; } // match: 0x00EB83A0
    float GetInitialDelay() const { return m_fInitialDelay; } // match: 0x00EB8090
    float GetRepeatInterval() const { return m_fRepeatInterval; } // match: 0x00EB83F0
protected:
    /* 0x0014 */ unsigned int m_uRadialForceFlags;
    /* 0x0018 */ float m_fInitialDelay;
    /* 0x001C */ float m_fRepeatInterval;
};
// vtable: 0x0195E330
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
    // match: 0x00EB86D0
    bool IsTransitionOnly() const { return (m_uLinearForceFlags & 1) != 0; }
    bool ShouldApplyToOtherEntities() const { return (m_uLinearForceFlags & 2) != 0; } // match: 0x00EB94C0
    bool ShouldApplyToThisEntity() const { return (m_uLinearForceFlags & 4) != 0; } // match: 0x00EB9510
    float GetInitialDelay() const { return m_fInitialDelay; } // match: 0x00EB88D0
    float GetRepeatInterval() const { return m_fRepeatInterval; } // match: 0x00EB9560
    float GetSphereRadius() const { return m_fSphericalVolumeRadius; } // match: 0x00EB95A0
    const Asura_VolumeGroup &GetVolumeGroup() const { return m_xVolumeGroup; } // match: 0x00EB95E0
    bool GetUsingVolumeGroup() const { return 0u < m_xVolumeGroup.GetNumberOfVolumes(); } // match: 0x00EB9620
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
    // match: 0x00EB9D40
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
// vtable: 0x0195E414
class Asura_Container_BaseConstraint : public Asura_Container {
public:
    // match: 0x00EE2F70
    Asura_Container_BaseConstraint() { }
    // match: 0x00EE3050
    virtual ~Asura_Container_BaseConstraint() { }
    const Asura_Container_Constraint_Param &GetParam() const { return m_xParam; } // match: 0x00EB9D80
protected:
    /* 0x0014 */ Asura_Container_Constraint_Param m_xParam;
};
// vtable: 0x0195E3EC
class Asura_Container_TwoBodyConstraint : public Asura_Container_BaseConstraint {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_TwoBodyConstraint;
    Asura_Container_TwoBodyConstraint();
    virtual ~Asura_Container_TwoBodyConstraint();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    unsigned int GetMeshGroupAHash() const { return m_uMeshGroupAHash; } // match: 0x00EBACE0
    unsigned int GetMeshGroupBHash() const { return m_uMeshGroupBHash; } // match: 0x00EBAD20
protected:
    /* 0x0030 */ unsigned int m_uMeshGroupAHash;
    /* 0x0034 */ unsigned int m_uMeshGroupBHash;
};
// vtable: 0x0195E48C
class Asura_Container_OneBodyConstraint : public Asura_Container_BaseConstraint {
public:
    static const unsigned int s_uClassification = AsuraContainerClass_OneBodyConstraint;
    Asura_Container_OneBodyConstraint();
    virtual ~Asura_Container_OneBodyConstraint();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EBB560
    unsigned int GetMeshGroupHash() const { return m_uMeshGroupHash; }
protected:
    /* 0x0030 */ unsigned int m_uMeshGroupHash;
};
// vtable: 0x0195E504
class Asura_Container_WaypointBlocker : public Asura_Container {
public:
    typedef Asura_Container PARENT;
    static const unsigned int s_uClassification = AsuraContainerClass_WaypointBlocker;
    Asura_Container_WaypointBlocker();
    virtual ~Asura_Container_WaypointBlocker();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x00EBBA50
    const Asura_VolumeGroup &GetVolumeGroup() const { return m_xVolumeGroup; }
    bool IsUsingVolumeGroup() const;
    // match: 0x00F1DE50
    unsigned int GetWaypointBlockerFlags() const { return m_uWaypointBlockerFlags; }
    bool ShouldBlockNavDataGeneration() const;
    // match: 0x00EE3740
    virtual bool ShouldBlockLinksForAll() const { return (m_uWaypointBlockerFlags & ASURA_CONTAINER_WPB_FLAG_BLOCK_LINK_ALL) != 0; }
    // match: 0x00EE3790
    virtual bool ShouldBlockWaypointLinks() const { return ShouldBlockLinksForAll(); }
protected:
    /* 0x0014 */ Asura_VolumeGroup m_xVolumeGroup;
    /* 0x0024 */ unsigned int m_uWaypointBlockerFlags;
    static const int iCURRENT_VERSION;
};
