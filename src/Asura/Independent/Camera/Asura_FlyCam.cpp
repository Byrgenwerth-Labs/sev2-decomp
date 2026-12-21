#include "Camera/Asura_FlyCam.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_Timers.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Input/Asura_ControlManager.h"
#include "Interface/Asura_CommandConsole.h"
#include "Entity/Intangible/Asura_ClientEntity_AnimPreviewObject.h"
#include <float.h>

// data: 0x01A2C5DC
float dbg_fFlycamDeadZone = 0.266f;
// data: 0x01A4499C
float dbg_fGimbalLimit = Asura_Maths::DegToRad(85.0f);

// data: 0x01A44982
bool g_bCmdLoadActivated = false;
// data: 0x01A44984
int g_iDVSCamStorageIndex = 0;

// data: 0x01A449A0
Asura_ControlMap Asura_FlyCam::s_xControlMap;
// data: 0x01A44980
bool Asura_FlyCam::s_bInvertY = false;
// data: 0x01A44981
bool Asura_FlyCam::s_bUseAccel = false;
// data: 0x01A2C5E0
float Asura_FlyCam::s_fCameraTurnSpeed = 2.0f;
// data: 0x01A2C5E4
float Asura_FlyCam::s_fCameraTurnSpeedSlow = 0.5f;
// data: 0x01A2C5E8
float Asura_FlyCam::s_fCameraTurnAccel = 10.0f;
// data: 0x01A2C5EC
float Asura_FlyCam::s_fCameraMoveSpeedSlow = 0.5f;
// data: 0x01A2C5F0
float Asura_FlyCam::s_fCameraMoveSpeedNormal = 5.0f;
// data: 0x01A2C5F4
float Asura_FlyCam::s_fCameraMoveSpeedFast = 20.0f;
// data: 0x01A2C5F8
float Asura_FlyCam::s_fCameraMoveAccel = 20.0f;
// data: 0x01A449C8
Asura_FlyCam_FileStorage Asura_FlyCam::s_xPosRotStorage;
// data: 0x01A4498C
float Asura_FlyCam::s_fCurrentRollSpeed = 0.0f;
// data: 0x01A44988
float Asura_FlyCam::s_fCurrentPitchSpeed = 0.0f;
// data: 0x01A44990
float Asura_FlyCam::s_fCurrentYawSpeed = 0.0f;
// data: 0x01A449BC
Asura_Vector_3 Asura_FlyCam::s_xCurrentSpeed(0.0f, 0.0f, 0.0f);

// match: 0x00C12730
// stop: byte-exact CRC (wide string literal relocation symbol names)
void Asura_FlyCam::Initialise()
{
    if (!s_xControlMap.GetNumMappings()) {
        s_xControlMap.CreateMappings(MAX_MAPPINGS);
    }

    s_xPosRotStorage.Load("default.cam.txt");

    if (!Asura_CommandConsole::VarExists(L"Camera.FlyCam.CurrentIndex")) {
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.CurrentIndex", &g_iDVSCamStorageIndex, 0, 9);
        Asura_CommandConsole::AddCmd(L"Camera.FlyCam.LoadPosRot", ConsoleCmd_LoadPosRot);
        Asura_CommandConsole::AddCmd(L"Camera.FlyCam.SavePosRot", ConsoleCmd_SavePosRot);

        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.DeadZone", &dbg_fFlycamDeadZone, 0.0f, 0.3f);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.InvertY", &s_bInvertY);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.UseAccel", &s_bUseAccel);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.Turn.Normal", &s_fCameraTurnSpeed, 0.0f, FLT_MAX);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.Turn.Slow", &s_fCameraTurnSpeedSlow, 0.0f, FLT_MAX);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.Turn.Accel", &s_fCameraTurnAccel, 0.0f, FLT_MAX);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.Move.Fast", &s_fCameraMoveSpeedFast, 0.0f, FLT_MAX);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.Move.Normal", &s_fCameraMoveSpeedNormal, 0.0f, FLT_MAX);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.Move.Slow", &s_fCameraMoveSpeedSlow, 0.0f, FLT_MAX);
        Asura_CommandConsole::AddVar(L"Camera.FlyCam.Behaviour.Move.Accel", &s_fCameraMoveAccel, 0.0f, FLT_MAX);
    }

    Platform_Initialise();
}

// match: 0x00C129D0
void Asura_FlyCam::Shutdown()
{
    s_xControlMap.DeleteMappings();
    Platform_Shutdown();
}

// match: 0x00C12A30
// stop: VC9 -ZI $T temporary stack slot layout swap (-0x1e8/-0x1d4 vs -0x1dc/-0x1e8)
void Asura_FlyCam::Update()
{
    const bool bAllowUpdate = !Asura_ControlManager::HasOverrideControls();
    if (g_bCmdLoadActivated) {
        Asura_Vector_3 xPosition;
        Asura_Matrix_3x3 xOrientationMat;
        s_xPosRotStorage.GetPosRot(g_iDVSCamStorageIndex, xPosition, xOrientationMat);

        Asura_Quat xOrientationQuat;
        xOrientationQuat.FromMatrix(xOrientationMat);

        Asura_Camera::SetPosition(xPosition, false);
        Asura_Camera::SetOrientation(xOrientationQuat);
    }
    g_bCmdLoadActivated = false;

    if (bAllowUpdate) {
        Asura_ClientEntity_AnimPreviewObject *pxPreviewObject = Asura_ClientEntity_AnimPreviewObject::GetPreviewObjectNearCamera(8.0f);
        if (s_xControlMap.GetValue(ANIM_PREVIEW_MODE) > 0.0f && pxPreviewObject != NULL) {
            if (s_xControlMap.GetValue(ANIM_PREVIEW_NEXT_ANIM) > 0.0f) {
                pxPreviewObject->NextAnim();
            } else if (s_xControlMap.GetValue(ANIM_PREVIEW_PREV_ANIM) > 0.0f) {
                pxPreviewObject->PrevAnim();
            } else if (s_xControlMap.GetValue(ANIM_PREVIEW_PAUSE_ANIM) > 0.0f) {
                pxPreviewObject->TogglePauseAnim();
            }
            s_xControlMap.Update();
            return;
        }

        const float fFrameTime = Asura_Timers::GetFrameTime();
        float fMovementSpeed = s_fCameraMoveSpeedNormal;
        if (s_xControlMap.GetValue(EXTRA_FAST) > 0.0f) {
            fMovementSpeed = Asura_Maths::Lerp(s_fCameraMoveSpeedFast, 2.0f * s_fCameraMoveSpeedFast, s_xControlMap.GetValue(EXTRA_FAST));
        } else if (s_xControlMap.GetValue(FAST) > 0.0f) {
            fMovementSpeed = Asura_Maths::Lerp(s_fCameraMoveSpeedNormal, s_fCameraMoveSpeedFast, s_xControlMap.GetValue(FAST));
        } else if (s_xControlMap.GetValue(SLOW) != 0.0f) {
            fMovementSpeed = Asura_Maths::Lerp(s_fCameraMoveSpeedNormal, s_fCameraMoveSpeedSlow, s_xControlMap.GetValue(SLOW));
        }

        const float fTurnSpeed = Asura_Maths::Lerp(s_fCameraTurnSpeed, s_fCameraTurnSpeedSlow, s_xControlMap.GetValue(SLOW));

        float fRoll = s_xControlMap.GetValue(ROLL);
        float fPitch = s_xControlMap.GetValue(PITCH);
        float fYaw = s_xControlMap.GetValue(YAW);

        Asura_Vector_3 xMovement(s_xControlMap.GetValue(MOVE_LEFT_RIGHT), s_xControlMap.GetValue(MOVE_UP_DOWN), s_xControlMap.GetValue(MOVE_FORWARDS_BACKWARDS));

        Asura_Euler_3 xEuler(*Asura_Camera::GetOriEuler());
        Asura_Vector_3 xPosition(*Asura_Camera::GetPosition());
        Asura_Quat xOrientation(*Asura_Camera::GetOrientation());

        s_xControlMap.Update();

        xMovement *= fMovementSpeed;
        fRoll *= fTurnSpeed;
        fPitch *= fTurnSpeed;
        fYaw *= fTurnSpeed;

        if (s_bUseAccel) {
            ApplyAcceleration(xMovement, fRoll, fPitch, fYaw);
        }

        xMovement *= fFrameTime;
        fRoll *= fFrameTime;
        fPitch *= fFrameTime;
        fYaw *= fFrameTime;

        xMovement = xOrientation.RotateVector(xMovement);
        xPosition += xMovement;

        if (s_bInvertY) {
            xEuler.x -= fPitch;
        } else {
            xEuler.x += fPitch;
        }

        xEuler.x = Asura_Maths::ClampToRange(xEuler.x, -dbg_fGimbalLimit, dbg_fGimbalLimit);
        xEuler.y += fYaw;

        if (s_xControlMap.GetValue(RESET_ROLL) > 0.0f) {
            xEuler.z = 0.0f;
        } else {
            xEuler.z += fRoll;
        }

        xOrientation.FromEuler(xEuler);

        if (s_xControlMap.GetValue(INVERT_Y) > 0.0f) {
            s_bInvertY = !s_bInvertY;
        }

        Asura_Camera::SetPosition(xPosition, false);
        Asura_Camera::SetOrientation(xOrientation);
    }
}

// match: 0x00C13640
void Asura_FlyCam::ApplyAcceleration(Asura_Vector_3 &xMovement, float &fRoll, float &fPitch, float &fYaw)
{
    const float fFrameTime = Asura_Timers::GetFrameTime();
    if (s_fCameraMoveAccel > 0.0f) {
        float fSpeedDelta = s_fCameraMoveAccel * fFrameTime;
        s_xCurrentSpeed.x = ApplyAccelerationToValue(s_xCurrentSpeed.x, xMovement.x, fSpeedDelta);
        s_xCurrentSpeed.y = ApplyAccelerationToValue(s_xCurrentSpeed.y, xMovement.y, fSpeedDelta);
        s_xCurrentSpeed.z = ApplyAccelerationToValue(s_xCurrentSpeed.z, xMovement.z, fSpeedDelta);
        xMovement = s_xCurrentSpeed;
    }

    if (s_fCameraTurnAccel > 0.0f) {
        float fSpeedDelta = s_fCameraTurnAccel * fFrameTime;
        s_fCurrentRollSpeed = ApplyAccelerationToValue(s_fCurrentRollSpeed, fRoll, fSpeedDelta);
        s_fCurrentPitchSpeed = ApplyAccelerationToValue(s_fCurrentPitchSpeed, fPitch, fSpeedDelta);
        s_fCurrentYawSpeed = ApplyAccelerationToValue(s_fCurrentYawSpeed, fYaw, fSpeedDelta);
        fRoll = s_fCurrentRollSpeed;
        fPitch = s_fCurrentPitchSpeed;
        fYaw = s_fCurrentYawSpeed;
    }
}

// match: 0x00C13870
float Asura_FlyCam::ApplyAccelerationToValue(float fCurrent, float fTarget, float fSpeedDelta)
{
    float fNewSpeed = fCurrent;
    if (fNewSpeed < fTarget) {
        fNewSpeed += fSpeedDelta;
        if (fNewSpeed > fTarget) {
            fNewSpeed = fTarget;
        }
    } else if (fNewSpeed > fTarget) {
        fNewSpeed -= fSpeedDelta;
        if (fNewSpeed < fTarget) {
            fNewSpeed = fTarget;
        }
    }
    return fNewSpeed;
}

// match: 0x00C13930
void Asura_FlyCam::ResetControlMap()
{
    s_xControlMap.DeleteMappings();
    s_xControlMap.CreateMappings(MAX_MAPPINGS);
}

// match: 0x00C13990
// stop: byte-exact CRC (wide string literal relocation symbol name)
bool Asura_FlyCam::ConsoleCmd_LoadPosRot(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Load camera pos&rot from CurrentIndex slot");
    } else {
        g_bCmdLoadActivated = true;
    }
    return true;
}

// match: 0x00C13A00
// stop: byte-exact CRC (wide string literal relocation symbol name)
bool Asura_FlyCam::ConsoleCmd_SavePosRot(bool bHelp)
{
    if (bHelp) {
        Asura_CommandConsole::Printf(L"Save camera pos&rot to CurrentIndex slot");
    } else {
        Asura_Vector_3 xPosition(*Asura_Camera::GetPosition());
        Asura_Quat xOrientationQuat(*Asura_Camera::GetOrientation());

        Asura_Matrix_3x3 xOrientationMat;
        xOrientationQuat.ToMatrix(xOrientationMat);

        GetFlyCamFileStorage().SetPosRot(g_iDVSCamStorageIndex, xPosition, xOrientationMat);
        Platform_SaveFlyCamFile("default.cam.txt");
    }
    return true;
}

// match: 0x00C13B90
Asura_FlyCam_FileStorage::Asura_FlyCam_FileStorage()
{
    for (int i = 0; i < c_iStorageCount; i++) {
        m_xSavedPosition[i] = Asura_Vector_3(0.0f, 0.0f, 0.0f);
        m_xSavedOrientation[i].Identity();
    }
}







































































































































































































































































































































































































































































































// match: 0x00C13C80
void Asura_FlyCam_FileStorage::GetPosRot(int index, Asura_Vector_3 &xPos, Asura_Matrix_3x3 &xRot) const
{

    if (index < 0 || index >= c_iStorageCount) {
        ASURA_ASSERT(false, "Asura_FlyCam_FileStorage::GetPosRot - Invalid index");
        return;
    }
    xPos = m_xSavedPosition[index];
    xRot = m_xSavedOrientation[index];
}

// match: 0x00C13D70
void Asura_FlyCam_FileStorage::SetPosRot(int index, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xRot)
{

    if (index < 0 || index >= c_iStorageCount) {
        ASURA_ASSERT(false, "Asura_FlyCam_FileStorage::SetPosRot - Invalid index");
        return;
    }
    m_xSavedPosition[index] = xPos;
    m_xSavedOrientation[index] = xRot;
}
// match: 0x00C13E60
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_FlyCam_FileStorage::Load(const char *szName)
{
    if (!Asura_FileAccess::FileExists(szName)) {
        return;
    }
    int iHandle = Asura_FileAccess::Open(szName, false, true);
    if (iHandle == -1) {
        return;
    }
    char szLine[1024];
    while (Asura_FileAccess::ReadLine(iHandle, szLine, sizeof(szLine) - 1) > 0) {
        unsigned int uFrom, uLen;
        if (!Asura_StringUtil::FindStringPartByIndex(szLine, ' ', 0u, uFrom, uLen)) {
            continue;
        }
        Asura_String xSubStr(&szLine[uFrom], uLen);
        int iIndex;
        if (!Asura_StringUtil::GetIntValue(xSubStr.GetString(), &iIndex, false)) {
            continue;
        }
        if (iIndex < 0 || iIndex >= c_iStorageCount) {
            continue;
        }
        Asura_Vector_3 xPos;
        Asura_Matrix_3x3 xRot;
        if (!Asura_StringUtil::FindStringPartByIndex(szLine, ' ', 1u, uFrom, uLen)) {
            continue;
        }
        xSubStr = Asura_String(&szLine[uFrom], uLen);
        if (!Asura_StringUtil::GetFloatValue(xSubStr.GetString(), &xPos.x)) {
            continue;
        }
        if (!Asura_StringUtil::FindStringPartByIndex(szLine, ' ', 2u, uFrom, uLen)) {
            continue;
        }
        xSubStr = Asura_String(&szLine[uFrom], uLen);
        if (!Asura_StringUtil::GetFloatValue(xSubStr.GetString(), &xPos.y)) {
            continue;
        }
        if (!Asura_StringUtil::FindStringPartByIndex(szLine, ' ', 3u, uFrom, uLen)) {
            continue;
        }
        xSubStr = Asura_String(&szLine[uFrom], uLen);
        if (!Asura_StringUtil::GetFloatValue(xSubStr.GetString(), &xPos.z)) {
            continue;
        }
        for (int j = 0; j < 9; j++) {
            if (!Asura_StringUtil::FindStringPartByIndex(szLine, ' ', j + 4, uFrom, uLen)) {
                continue;
            }
            xSubStr = Asura_String(&szLine[uFrom], uLen);
            if (!Asura_StringUtil::GetFloatValue(xSubStr.GetString(), &xRot.Element[j / 3][j % 3])) {
                continue;
            }
        }
        m_xSavedPosition[iIndex] = xPos;
        m_xSavedOrientation[iIndex] = xRot;
    }
    Asura_FileAccess::Close(iHandle, NULL, false);
}
