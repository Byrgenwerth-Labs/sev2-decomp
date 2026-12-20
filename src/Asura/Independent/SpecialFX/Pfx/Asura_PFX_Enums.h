#pragma once

// guess: ASURA_PFX_DEFERRED_COMMAND_ID: read by 202 modules; narrowest common header (204 readers)
// pdbx: 0x932D, 4 bytes
enum ASURA_PFX_DEFERRED_COMMAND_ID {
    ASURA_PFX_DEFERRED_INVALID = -1,
    ASURA_PFX_DEFERRED_CREATE = 0,
    ASURA_PFX_DEFERRED_START = 1,
    ASURA_PFX_DEFERRED_STOP = 2,
    ASURA_PFX_DEFERRED_STOP_IMMEDIATE = 3,
    ASURA_PFX_DEFERRED_DESTROY = 4,
    ASURA_PFX_DEFERRED_INVISIBLE_BY_ATTACHMENT = 5,
    ASURA_PFX_DEFERRED_VISIBLE_BY_ATTACHMENT = 6,
};

// guess: ASURA_PFX_EFFECT_STATE: read by 202 modules; narrowest common header (204 readers)
// pdbx: 0x928B, 4 bytes
enum ASURA_PFX_EFFECT_STATE {
    ASURA_PFX_EFFECT_RUNNING = 0,
    ASURA_PFX_EFFECT_STOPPING = 1,
    ASURA_PFX_EFFECT_STANDBY = 2,
    ASURA_PFX_EFFECT_DESTROYED = 3,
};

// guess: ASURA_PFX_RENDER_TYPE: read by 202 modules; narrowest common header (204 readers)
// pdbx: 0x930B, 4 bytes
enum ASURA_PFX_RENDER_TYPE {
    ASURA_PFX_RENDER_NORMAL = 0,
    ASURA_PFX_RENDER_HUD = 1,
    ASURA_PFX_RENDER_SKYBOX = 2,
    ASURA_PFX_RENDER_PROJECT = 3,
    ASURA_PFX_RENDER_WATER_DISTORTER = 4,
    NUM_ASURA_PFX_RENDER_TYPES = 5,
};







































static const float fASURA_PFX_PHYSICS_FRAMERATE = 30.0f;
static const float fASURA_PFX_PHYSICS_TIMESLICE = 1.0f / fASURA_PFX_PHYSICS_FRAMERATE;
static const char *szPFX_EFFECT_STATS_LOGFILE = "logfiles\\pfx_effect_stats.txt";
static const char *szPFX_SOURCE_STATS_LOGFILE = "logfiles\\pfx_source_stats.txt";
