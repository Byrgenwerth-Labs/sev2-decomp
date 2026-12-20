#pragma once

#include "Input/Asura_ControlMap.h"
#include "Input/Asura_ControlMapping_Axis.h"
#include "Input/Asura_ControlMapping_Combination.h"
#include "Input/Asura_ControlMapping_CursorSwipe.h"
#include "Input/Asura_ControlMapping_HoldKey.h"
#include "Input/Asura_ControlMapping_Key.h"
#include "Interface/Asura_Cursor.h"

class Asura_FlyCam_FileStorage {
    static const int c_iStorageCount = 10;
    Asura_Vector_3 m_xSavedPosition[c_iStorageCount];
    Asura_Matrix_3x3 m_xSavedOrientation[c_iStorageCount];

public:
    Asura_FlyCam_FileStorage();
    void GetPosRot(int, Asura_Vector_3 &, Asura_Matrix_3x3 &) const;
    void SetPosRot(int, const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    void Load(const char *);
};

class Asura_FlyCam {
public:
    enum Mappings {
        MOVE_FORWARDS_BACKWARDS,
        MOVE_LEFT_RIGHT,
        MOVE_UP_DOWN,
        ROLL,
        PITCH,
        YAW,
        FAST,
        EXTRA_FAST,
        SLOW,
        RESET_ROLL,
        INVERT_Y,
        ANIM_PREVIEW_MODE,
        ANIM_PREVIEW_NEXT_ANIM,
        ANIM_PREVIEW_PREV_ANIM,
        ANIM_PREVIEW_PAUSE_ANIM,
        MAX_MAPPINGS
    };

    static void Initialise();
    static void Shutdown();
    static void Update();
    static void ResetControlMap();
    static void SetInvertY(const bool);
    // match: 0x00C13B50
    static Asura_FlyCam_FileStorage &GetFlyCamFileStorage() { return s_xPosRotStorage; }

private:
    static void ApplyAcceleration(Asura_Vector_3 &, float &, float &, float &);
    static float ApplyAccelerationToValue(float, float, float);
    static Asura_ControlMap s_xControlMap;
    static bool s_bInvertY;
    static bool s_bUseAccel;
    static float s_fCameraTurnSpeed;
    static float s_fCameraTurnSpeedSlow;
    static float s_fCameraTurnAccel;
    static float s_fCameraMoveSpeedSlow;
    static float s_fCameraMoveSpeedNormal;
    static float s_fCameraMoveSpeedFast;
    static float s_fCameraMoveAccel;
    static Asura_FlyCam_FileStorage s_xPosRotStorage;
    static float s_fCurrentRollSpeed;
    static float s_fCurrentPitchSpeed;
    static float s_fCurrentYawSpeed;
    static Asura_Vector_3 s_xCurrentSpeed;
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static bool ConsoleCmd_SavePosRot(bool);
    static bool ConsoleCmd_LoadPosRot(bool);
    static void Platform_SaveFlyCamFile(const char *szPath);
};
