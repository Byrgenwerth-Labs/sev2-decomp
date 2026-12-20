#pragma once

// guess: ASURA_CONTAINER_CLASSIFICATION: named after this header; read by 58 modules (58 readers)
// pdbx: 0xDEB9, 4 bytes
enum ASURA_CONTAINER_CLASSIFICATION {
    AsuraContainerClass_NotSet = 0,
    AsuraContainerClass_Mesh = 1,
    AsuraContainerClass_SoundEvent = 2,
    AsuraContainerClass_Collection = 3,
    AsuraContainerClass_Attachment = 4,
    AsuraContainerClass_PFX = 5,
    AsuraContainerClass_Corona = 6,
    AsuraContainerClass_LightShaft = 7,
    AsuraContainerClass_Projector = 8,
    AsuraContainerClass_Photon = 9,
    AsuraContainerClass_Strobe = 10,
    AsuraContainerClass_GraphColour = 11,
    AsuraContainerClass_Health = 12,
    AsuraContainerClass_Physics = 13,
    AsuraContainerClass_Blueprint = 14,
    AsuraContainerClass_RadialForce = 15,
    AsuraContainerClass_LinearForce = 16,
    AsuraContainerClass_TwoBodyConstraint = 17,
    AsuraContainerClass_OneBodyConstraint = 18,
    AsuraContainerClass_WaypointBlocker = 19,
    AsuraContainerClass_LastEngineClassification = 20,
    AsuraContainerClass_ProjectSpecific = 32768,
};

// guess: ASURA_CONTAINER_RADIALFORCE_FLAGS: read by 58 modules; narrowest common header (58 readers)
// pdbx: 0xDECE, 4 bytes
enum ASURA_CONTAINER_RADIALFORCE_FLAGS {
    ASURA_CONTAINER_RADIALFORCE_FLAG_TRANSITION_ONLY = 1,
    ASURA_CONTAINER_RADIALFORCE_FLAG_APPLY_OTHERS = 2,
    ASURA_CONTAINER_RADIALFORCE_FLAG_APPLY_THIS = 4,
};
