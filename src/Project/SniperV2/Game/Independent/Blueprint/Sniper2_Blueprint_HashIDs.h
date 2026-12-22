#pragma once

static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL = "Camera.Angle.Initial";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL = "Camera.Angle.Final";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL = "Camera.Offset.Initial";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL = "Camera.Offset.Final";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL = "Camera.FieldOfView.Initial";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL = "Camera.FieldOfView.Final";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET = "Camera.LookAtBullet";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET = "Camera.TrackBullet";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT = "TimeScale.PreHit";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL = "TimeScale.Internal";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT = "TimeScale.PostExit";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION = "Duration";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME = "Duration.ImpactTime";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME = "Duration.ExitTime";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA = "InheritCamera";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE = "InheritTimeScale";
static const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION = "InheritDuration";
static const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE = ".MaxScore";
static const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE = ".MinScore";
static const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT = ".Weight";
// guess: auSNIPER2_BLUEPRINT_PARAM_LOADOUT_WEAPON in this header: both modules holding a copy (Sniper2_Actor_PlayerLoadoutSelector, Sniper2_ServerEntity_Actor) read sniper2_blueprint_hashids.h
const unsigned int auSNIPER2_BLUEPRINT_PARAM_LOADOUT_WEAPON[4] = { 0x73A104C6, 0x163EC7F5, 0x8C12610E, 0x38E1084A };
// guess: auSNIPER2_BLUEPRINT_PARAM_LOADOUT_AMMO in this header: next to auSNIPER2_BLUEPRINT_PARAM_LOADOUT_WEAPON in Sniper2_ServerEntity_Actor.obj
const unsigned int auSNIPER2_BLUEPRINT_PARAM_LOADOUT_AMMO[4] = { 0x7398D996, 0x16369CC5, 0x8C0A35DE, 0 };
