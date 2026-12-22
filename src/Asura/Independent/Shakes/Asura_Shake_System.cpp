#include "Shakes/Asura_Shake_System.h"
#include "Animation/Asura_Animation.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_HashIDs.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Timers.h"
#include "Cutscene/Asura_Cutscene_Actor.h"
#include "Cutscene/Asura_Cutscene_System.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_CPUProfile.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/StaticMessages/CameraShake/Asura_Message_CameraShake.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Player.h"
#include "Rendering/Asura_Render.h"


























// data: 0x01E5CCB4
int Asura_Shake_System::s_iLastShakeIndex = 0;
// data: 0x01E5CCB8
int (__cdecl *Asura_Shake_System::s_pfnGetCameraIndexCallback)(unsigned int) = NULL;
// data: 0x01E5CCBC
bool (__cdecl *Asura_Shake_System::s_pfnCullShakeCallback)(const Asura_Shake &, int) = NULL;
// data: 0x01E5CCC0
bool (__cdecl *Asura_Shake_System::s_pfnNonRenderablePositionCallback)(unsigned int, Asura_Vector_3 &) = NULL;
// data: 0x01E5CCC4
int (__cdecl *Asura_Shake_System::s_pfnPlatformControllerIndexCallback)(int) = NULL;
// data: 0x01E5CCC8
bool (__cdecl *Asura_Shake_System::s_pfnIsLocalPlayerCallback)(unsigned int) = NULL;
// data: 0x01A30EB0
bool Asura_Shake_System::s_bIsRumbleActive = true;
// data: 0x01A30EB1
bool Asura_Shake_System::s_bIsCameraShakeActive = true;







// data: 0x01E5CCDC
Asura_Shake_System::AsuraShakeStore Asura_Shake_System::s_xActiveShakes(16);








// data: 0x01E5CCF0
Asura_Collection_Vector<unsigned int> Asura_Shake_System::s_xCurrentIndices(4);

// data: 0x01E5CD00
Asura_Callback_Wrapper<bool> Asura_Shake_System::s_xShouldCreateShakeCallback;






// match: 0x013C0030
static bool ConsoleCmd_Start(const char *szShake, bool bHelp, bool bInterrogate) {
    if (bHelp || bInterrogate) {

        Asura_CommandConsole::Printf("Usage: Camera.Shake.Start <Shake Blueprint Name>");
        Asura_CommandConsole::Printf("Starts a camera shake with Player 1 as the source");

    } else {

        unsigned int uBlueprint = Asura_GetHashID(szShake);
        Asura_Shake_System::StartShake(uBlueprint, ASURA_GUID_FIRSTPLAYER);
    }

    return true;
}

// match: 0x013C00D0
static bool ConsoleCmd_Stop(bool bHelp) {
    if (bHelp) {

        Asura_CommandConsole::Printf("Usage: Camera.Shake.Stop");
        Asura_CommandConsole::Printf("Stops all camera shakes started by Camera.Shake.Start");

    } else {

        Asura_Shake_System::StopShake(ASURA_GUID_FIRSTPLAYER);
    }

    return true;
}


































// match: 0x013BE7F0
Asura_Shake::Asura_Shake() : m_uBlueprint(0), m_fMaxDistance(10.0f), m_pxDistanceFalloff(NULL), m_pxAmplitudeForCamera(NULL), m_pxAmplitudeForMotor1(NULL), m_pxAmplitudeForMotor2(NULL), m_fDurationForCamera(10.0f), m_fDurationForMotor1(0.0f), m_fDurationForMotor2(0.0f), m_fPlatform_AmplitudeScaleForMotor1(1.0f), m_pxFrequencyForCamera(NULL), m_uFlags(0), m_fMaxDuration(10.0f), m_fTimer(0.0f), m_fScale(1.0f), m_xRandom(Asura_Maths::ZeroVector3), m_uSourceGuid(ASURA_GUID_UNREGISTERED), m_iSourceCamera(0), m_xPosition(Asura_Maths::ZeroVector3), m_bPositionless(false), m_bPaused(false), m_iHandle(-1) {
}











// match: 0x013BE990
void Asura_Shake::SetRandomStart() {
    m_xRandom.SetX(1.0f);
    m_xRandom.SetY(1.0f);
    m_xRandom.SetZ(1.0f);
    if (!m_bApplyNoRandomYOffset) {

        m_xRandom.SetY(Asura_Random::GetIntU(0, 1) ? 1.0f : -1.0f);
    }
    if (!m_bApplyNoRandomZOffset) {

        m_xRandom.SetZ(Asura_Random::GetIntU(0, 1) ? 1.0f : -1.0f);
    }
}












// match: 0x013BEAF0
void Asura_Shake::Start(unsigned int uSourceGuid, int iHandle) {
    ASURA_ASSERT(m_fMaxDuration > 0.0f || uSourceGuid != ASURA_GUID_UNREGISTERED, "Shake must attenuate by either time or source distance.");

    m_uSourceGuid = uSourceGuid;
    m_iHandle = iHandle;


    m_iSourceCamera = Asura_Shake_System::GetCameraIndex(uSourceGuid);

    m_bPositionless = false;
    m_xPosition.Zero();
    SetRandomStart();


    Update(true);
}


// match: 0x013BEC10
void Asura_Shake::Start(const Asura_Vector_3 &xSourcePosition, int iHandle) {
    m_uSourceGuid = ASURA_GUID_UNREGISTERED;
    m_iHandle = iHandle;
    m_iSourceCamera = -1;

    m_bPositionless = false;
    m_xPosition = xSourcePosition;
    SetRandomStart();
}


// match: 0x013BECB0
void Asura_Shake::Start(int iHandle) {
    m_uSourceGuid = ASURA_GUID_UNREGISTERED;
    m_iHandle = iHandle;
    m_iSourceCamera = -1;

    m_fMaxDistance = 0.0f;
    m_bPositionless = true;
    m_xPosition.Zero();
    SetRandomStart();
}


// match: 0x013BED50
bool Asura_Shake::IsActiveForCamera(int iCamera) const {
    if (m_bOnlyPlayForSourcePlayer) {





        return m_iSourceCamera == iCamera;
    }

    return true;
}










// match: 0x013BEDB0
void Asura_Shake::Update(bool bIgnoreTime) {


    if (m_bPaused && !bIgnoreTime) { return; }


    if (!m_bPositionless) {

        if (m_uSourceGuid != ASURA_GUID_UNREGISTERED) {











            const Asura_Entity_Renderable *const pxRenderableEntity = Asura_Entity_Renderable::FindEntity(m_uSourceGuid);

            if (pxRenderableEntity != NULL) {

                m_xPosition = pxRenderableEntity->GetCurrentPosition();


            } else {

                Asura_Cutscene_Actor *const pxCutsceneActor = Asura_Cutscene_System::FindCutsceneActor(m_uSourceGuid);
                if (pxCutsceneActor != NULL) {

                    m_xPosition = pxCutsceneActor->Position;

                } else {

                    if (Asura_Shake_System::s_pfnNonRenderablePositionCallback != NULL && Asura_Shake_System::s_pfnNonRenderablePositionCallback(m_uSourceGuid, m_xPosition)) { // RULE-EXCEPTION: R17, an empty then-block in the original too: the jmp over the else has its own line entry (L306)
                        // the callback has written the position


                    } else {

                        if (m_xPosition.MagnitudeSquared() == 0.0f) {

                            ASURA_ASSERT(false, "Could not find shake source entity.");
                            m_fTimer = m_fMaxDuration;

                        } else {



                            m_uSourceGuid = ASURA_GUID_UNREGISTERED;
                        }
                    }
                }
            }
        }
    }




    if (!bIgnoreTime) {

        m_fTimer += m_bUseScaledTime ? Asura_Timers::GetGameTimeSlice() : Asura_Timers::GetFrameTime();
    }

    if (m_bLooping && m_fMaxDuration > 0.0f && m_fTimer > m_fMaxDuration) {

        m_fTimer -= m_fMaxDuration;
    }
}











// match: 0x013BF060
bool Asura_Shake::CalculateDistanceCurve(Asura_Vector_3 &xCamPos, float &fDistanceCurve) const {
    bool bResult = false;

    if (IsIgnoringDistanceForCamera(Asura_Camera::GetCameraIndex())) {

        fDistanceCurve = 1.0f;
        bResult = true;

    } else {

        float fDistance = (xCamPos - m_xPosition).Magnitude();
        if (m_fMaxDistance >= fDistance && m_fMaxDistance > 0.0f) {

            if (m_pxDistanceFalloff != NULL) {

                fDistanceCurve = m_pxDistanceFalloff->GetValueAtTime(Asura_Maths::ClampToRange<float>(fDistance / m_fMaxDistance, 0.0f, 1.0f));

            } else {

                fDistanceCurve = 1.0f - fDistance / m_fMaxDistance;
            }
            bResult = true;
        }
    }

    return bResult;
}










// match: 0x013BF380
bool Asura_Shake::IsIgnoringDistanceForCamera(int iCamera) const {
    bool bResult = false;
    if (m_bSourceIgnoresDistance) {

        bResult = m_iSourceCamera == iCamera;
    }

    return bResult || m_bPositionless;
}









// match: 0x013BF420
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Shake::Apply(int iCameraIndex, Asura_Matrix_3x3 &xOrientation, float fDistCurve, float &fRumbleMotor1, float &fRumbleMotor2) const {
    if (m_bPaused) { return; }

    if (m_fDurationForCamera > 0.0f && m_pxAmplitudeForCamera != NULL) {

        float fParametricTimeForCamera = Asura_Maths::ClampToRange<float>(m_fTimer / m_fDurationForCamera, 0.0f, 1.0f);

        Asura_Vector_3 xAmplitude;
        xAmplitude = m_pxAmplitudeForCamera->GetValueAtTime(fParametricTimeForCamera);
        xAmplitude.x = xAmplitude.x * fDistCurve * m_fScale;
        xAmplitude.y = xAmplitude.y * fDistCurve * m_fScale;
        xAmplitude.z = xAmplitude.z * fDistCurve * m_fScale;


        Asura_Vector_3 xFrequency = m_pxFrequencyForCamera->GetValueAtTime(fParametricTimeForCamera);
        float fX = Asura_Maths::Sine(xFrequency.x * m_fTimer * Pi * 2.0f) * xAmplitude.x * m_xRandom.x;
        float fY = Asura_Maths::Sine(xFrequency.y * m_fTimer * Pi * 2.0f) * xAmplitude.y * m_xRandom.y;
        float fZ = Asura_Maths::Sine(xFrequency.z * m_fTimer * Pi * 2.0f) * xAmplitude.z * m_xRandom.z;

        Asura_Matrix_3x3 xMatrix;
        Asura_Euler_3(fX, fY, fZ).ToMatrix(xMatrix);

        if (m_fDurationForCamera >= m_fTimer) {

            xOrientation = xOrientation * xMatrix;
        }
    }

    if (m_fDurationForMotor1 > 0.0f && m_pxAmplitudeForMotor1 != NULL) {

        float fParametricTimeForMotor1 = Asura_Maths::ClampToRange<float>(m_fTimer / m_fDurationForMotor1, 0.0f, 1.0f);
        float fMotor1 = m_pxAmplitudeForMotor1->GetValueAtTime(fParametricTimeForMotor1) * fDistCurve * m_fScale;

        if (m_fDurationForMotor1 >= m_fTimer) {

            fRumbleMotor1 += fMotor1;

            fRumbleMotor1 *= m_fPlatform_AmplitudeScaleForMotor1;
            fRumbleMotor1 = Asura_Maths::ClampToRange<float>(fRumbleMotor1, 0.0f, 1.0f);
        }
    }

    if (m_fDurationForMotor2 > 0.0f && m_pxAmplitudeForMotor2 != NULL) {

        float fParametricTimeForMotor2 = Asura_Maths::ClampToRange<float>(m_fTimer / m_fDurationForMotor2, 0.0f, 1.0f);
        Asura_Vector_2 fMotor2 = m_pxAmplitudeForMotor2->GetValueAtTime(fParametricTimeForMotor2) * fDistCurve * m_fScale;

        if (m_fDurationForMotor2 >= m_fTimer) {


            if (!Asura_Shake_System::Platform_BinarySecondMotor(iCameraIndex) || fMotor2.x > fMotor2.y) {

                fRumbleMotor2 += fMotor2.x;
            }

            fRumbleMotor2 = Asura_Maths::ClampToRange<float>(fRumbleMotor2, 0.0f, 1.0f);
        }
    }
}











// match: 0x013BFB70
bool Asura_Shake::HasShakeFinished() const {
    if (m_fTimer > m_fMaxDuration) {

        return true;
    }

    return false;
}











// match: 0x013BFBD0
void Asura_Shake::SetParametersFromBlueprint(Asura_Blueprint *pxBlueprint) {
    if (pxBlueprint != NULL) {
        unsigned int uGraphID;
        m_uBlueprint = pxBlueprint->GetHashID();


        m_fMaxDistance = pxBlueprint->GetParameterAsFloat(uASURA_BP_PARAM_DISTANCE_MAX, 0.0f);

        uGraphID = pxBlueprint->GetParameterAsHash(uASURA_BP_PARAM_DISTANCE_FALLOFF, 0);
        m_pxDistanceFalloff = Asura_Blueprint_System::GetGraph<float>(uASURA_BLUEPRINT_TYPE_SHAKES, uGraphID);


        uGraphID = pxBlueprint->GetParameterAsHash(uASURA_BP_PARAM_AMPLITUDE_CAMERA, 0);
        m_pxAmplitudeForCamera = Asura_Blueprint_System::GetGraph<Asura_Vector_3>(uASURA_BLUEPRINT_TYPE_SHAKES, uGraphID);

        uGraphID = pxBlueprint->GetParameterAsHash(uASURA_BP_PARAM_AMPLITUDE_MOTOR1, 0);
        m_pxAmplitudeForMotor1 = Asura_Blueprint_System::GetGraph<float>(uASURA_BLUEPRINT_TYPE_SHAKES, uGraphID);

        uGraphID = pxBlueprint->GetParameterAsHash(uASURA_BP_PARAM_AMPLITUDE_MOTOR2, 0);
        m_pxAmplitudeForMotor2 = Asura_Blueprint_System::GetGraph<Asura_Vector_2>(uASURA_BLUEPRINT_TYPE_SHAKES, uGraphID);


        m_fDurationForCamera = pxBlueprint->GetParameterAsFloat(uASURA_BP_PARAM_DURATION_CAMERA, 0.0f);
        m_fDurationForMotor1 = pxBlueprint->GetParameterAsFloat(uASURA_BP_PARAM_DURATION_MOTOR1, 0.0f);
        m_fDurationForMotor2 = pxBlueprint->GetParameterAsFloat(uASURA_BP_PARAM_DURATION_MOTOR2, 0.0f);
        m_fMaxDuration = Asura_Maths::Max<float>(m_fDurationForCamera, Asura_Maths::Max<float>(m_fDurationForMotor1, m_fDurationForMotor2));


        uGraphID = pxBlueprint->GetParameterAsHash(uASURA_BP_PARAM_FREQUENCY_CAMERA, 0);
        m_pxFrequencyForCamera = Asura_Blueprint_System::GetGraph<Asura_Vector_3>(uASURA_BLUEPRINT_TYPE_SHAKES, uGraphID);


        m_uFlags = 0;
        if (pxBlueprint->GetParameterAsBool(uASURA_BP_PARAM_FLAG_ONLYPLAYFORSOURCEPLAYER, false)) {

            m_bOnlyPlayForSourcePlayer = 1;
        }
        if (pxBlueprint->GetParameterAsBool(uASURA_BP_PARAM_FLAG_SOURCEIGNORESDISTANCE, false)) {

            m_bSourceIgnoresDistance = 1;
        }
        if (pxBlueprint->GetParameterAsBool(uASURA_BP_PARAM_FLAG_LOOPING, false)) {

            m_bLooping = 1;
        }
        if (pxBlueprint->GetParameterAsBool(uASURA_BP_PARAM_FLAG_NORANDOM_Y, false)) {

            m_bApplyNoRandomYOffset = 1;
        }
        if (pxBlueprint->GetParameterAsBool(uASURA_BP_PARAM_FLAG_NORANDOM_Z, false)) {

            m_bApplyNoRandomZOffset = 1;
        }
        if (pxBlueprint->GetParameterAsBool(uASURA_BP_PARAM_FLAG_USESCALEDTIME, true)) {

            m_bUseScaledTime = 1;
        }

        Platform_SetParametersFromBlueprint(pxBlueprint);
    }
}













// match: 0x013BFF30
void Asura_Shake_System::Initialise() {
    s_xActiveShakes.Clear();
    s_iLastShakeIndex = 0;
    s_bIsRumbleActive = true;


    InitialiseCmdsAndVars();


    Platform_Initialise();
}












// match: 0x013BFFA0
void Asura_Shake_System::InitialiseCmdsAndVars() {
    if (!Asura_CommandConsole::CmdExists(L"Camera.Shake.Start")) {

        Asura_CommandConsole::AddCmd(L"Camera.Shake.Start", ConsoleCmd_Start);
        Asura_CommandConsole::AddCmd(L"Camera.Shake.Stop", ConsoleCmd_Stop);
    }
}











// match: 0x013C0150
void Asura_Shake_System::Shutdown() {
    InvalidateShouldCreateShakeCallback();
    StopAllShakes();
    Platform_Shutdown();
}











// match: 0x013C0200
void Asura_Shake_System::Reset() {
    StopAllShakes();

    s_xActiveShakes.Clear();

    Platform_Reset();
}










// match: 0x013C0260
void Asura_Shake_System::Update() {
    ASURA_CPU_PROFILE_START(ASURA_CPU_PROFILE__ENGINE_MAUVE, "Shake System");
    AsuraShakeStore::Iterator xIt = s_xActiveShakes.GetBegin();
    while (xIt.IsIterating()) {

        bool bDelete = false;
        Asura_Shake &xShake = xIt.GetData();
        xShake.Update(false);
        if (xShake.HasShakeFinished()) { bDelete = true; }

        if (bDelete) {

            s_xActiveShakes.Erase(xIt);

        } else {

            xIt.Next();
        }
    }


    s_xCurrentIndices.Reserve(Asura_Camera::GetNumberOfCameras());

    Asura_CPUProfile_Renderer::StopProfile(ASURA_CPU_PROFILE__ENGINE_MAUVE);
}













// match: 0x013C03A0
void Asura_Shake_System::ApplyShakes() {
    ASURA_CPU_PROFILE_START(ASURA_CPU_PROFILE__ENGINE_MAUVE, "Shake System");
    for (int iCameraIndex = 0; iCameraIndex < Asura_Camera::GetNumberOfCameras(); iCameraIndex++) {

        Asura_Camera::SetCameraIndex(iCameraIndex);

        float fRumbleMotor1 = 0.0f;
        float fRumbleMotor2 = 0.0f;

        if (!Asura_Render::GetCutsceneHasCameraControl() && Asura_Timers::GetGameTimeScale() > 0.0f) {

            Asura_Matrix_3x3 xOrientation(*Asura_Camera::GetOrientation());
            Asura_Vector_3 xPosition(*Asura_Camera::GetPosition());

            AsuraShakeStore::Iterator xIt = s_xActiveShakes.GetBegin();
            while (xIt.IsIterating()) {

                const Asura_Shake &xCurrentShake = xIt.GetData();
                if (xCurrentShake.IsActiveForCamera(Asura_Camera::GetCameraIndex())) {

                    if (s_pfnCullShakeCallback == NULL || !s_pfnCullShakeCallback(xCurrentShake, Asura_Camera::GetCameraIndex())) {

                        float fDistCurve = 0.0f;
                        if (xCurrentShake.CalculateDistanceCurve(xPosition, fDistCurve)) {

                            xCurrentShake.Apply(iCameraIndex, xOrientation, fDistCurve, fRumbleMotor1, fRumbleMotor2);
                        }
                    }
                }
                xIt.Next();
            }

            if (s_bIsCameraShakeActive) {

                Asura_Camera::SetOrientation(xOrientation, false);
            }
        }



        if (iCameraIndex >= static_cast<int>(s_xCurrentIndices.GetSize())) {

            s_xCurrentIndices.PushBack(iCameraIndex);
            Platform_SetControllerIndex(iCameraIndex);

        } else {



            unsigned int uPreviousCtrlIndex = s_xCurrentIndices[iCameraIndex];
            Platform_SetControllerIndex(iCameraIndex);

            if (s_bIsRumbleActive) {


                if (s_xCurrentIndices[iCameraIndex] != uPreviousCtrlIndex) {

                    Platform_SetRumble(uPreviousCtrlIndex, 0.0f, 0.0f);

                } else {

                    Platform_SetRumble(s_xCurrentIndices[iCameraIndex], fRumbleMotor1, fRumbleMotor2);
                }

            } else {

                Platform_SetRumble(s_xCurrentIndices[iCameraIndex], 0.0f, 0.0f);
            }
        }
    }
    Asura_CPUProfile_Renderer::StopProfile(ASURA_CPU_PROFILE__ENGINE_MAUVE);
}











// match: 0x013C07C0
bool Asura_Shake_System::ShouldCreateShake(Asura_Shake &xShake, unsigned int uSourceGuid, const Asura_Vector_3 *const pxPosition) {

    if (s_xShouldCreateShakeCallback.IsValid()) {

        if (!s_xShouldCreateShakeCallback.Execute()) {

            return false;
        }
    }

    if (pxPosition == NULL && uSourceGuid == ASURA_GUID_UNREGISTERED) {


        return true;

    } else if (xShake.IsLooping() || 0.0f >= xShake.GetMaxDuration()) {

        return true;

    } else {


        if (xShake.GetOnlyPlayForSourcePlayer() || xShake.GetSourceIgnoresDistance()) {

            bool bIsSourceLocalPlayer = IsSourceLocalPlayer(uSourceGuid);

            if (xShake.GetOnlyPlayForSourcePlayer() && !bIsSourceLocalPlayer) {


                return false;
            }

            if (xShake.GetSourceIgnoresDistance() && bIsSourceLocalPlayer) {


                return true;
            }
        }


        Asura_Vector_3 xShakePosition;
        if (pxPosition != NULL) {

            xShakePosition = *pxPosition;

        } else {











            const Asura_Entity_Renderable *const pxRenderableEntity = Asura_Entity_Renderable::FindEntity(uSourceGuid);
            if (pxRenderableEntity != NULL) {

                xShakePosition = pxRenderableEntity->GetCurrentPosition();


            } else {

                const Asura_Cutscene_Actor *const pxCutsceneActor = Asura_Cutscene_System::FindCutsceneActor(uSourceGuid);
                if (pxCutsceneActor != NULL) {

                    xShakePosition = pxCutsceneActor->Position;

                } else {

                    if (s_pfnNonRenderablePositionCallback != NULL && s_pfnNonRenderablePositionCallback(uSourceGuid, xShakePosition)) { // RULE-EXCEPTION: R17, an empty then-block in the original too: the jmp over the else has its own line entry (L851)
                        // the callback has written the position


                    } else {

                        ASURA_ASSERT(false, "No way to get Camera Shake position, using the origin");
                        xShakePosition = Asura_Maths::ZeroVector3;
                    }
                }
            }
        }





        for (int iCameraIndex = 0; iCameraIndex < Asura_Camera::GetNumberOfCameras(); iCameraIndex++) {

            Asura_Camera::SetCameraIndex(iCameraIndex);
            const Asura_Vector_3 *pxCameraPosition = Asura_Camera::GetPosition();

            if ((xShakePosition - *pxCameraPosition).Magnitude() < xShake.GetMaxDistance()) {


                return true;
            }
        }
    }

    return false;
}












// match: 0x013C0C80
int Asura_Shake_System::StartShake(unsigned int uBlueprint, unsigned int uSourceGuid) {
    if (uBlueprint != 0) {


        Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uASURA_BLUEPRINT_TYPE_SHAKES, uBlueprint);
        ASURA_ASSERTF(pxBlueprint, "Couldn't find blueprint 0x%08x for camera shake", uBlueprint);
        if (pxBlueprint != NULL) {

            Asura_Shake xShake;
            xShake.SetParametersFromBlueprint(pxBlueprint);

            if (uSourceGuid != ASURA_GUID_UNREGISTERED) {

                return StartShake(xShake, uSourceGuid);

            } else {

                return StartShake(xShake);
            }
        }
    }

    return -1;
}

// match: 0x013C0DF0
int Asura_Shake_System::StartShake(unsigned int uBlueprint, const Asura_Vector_3 &xSourcePosition) {
    if (uBlueprint != 0) {


        Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(uASURA_BLUEPRINT_TYPE_SHAKES, uBlueprint);
        ASURA_ASSERTF(pxBlueprint, "Couldn't find blueprint 0x%08x for camera shake", uBlueprint);
        if (pxBlueprint != NULL) {

            Asura_Shake xShake;
            xShake.SetParametersFromBlueprint(pxBlueprint);
            return StartShake(xShake, xSourcePosition);
        }
    }

    return -1;
}

// match: 0x013C0F50
int Asura_Shake_System::StartShake(Asura_Shake &xShake, unsigned int uSourceGuid) {
    if (ShouldCreateShake(xShake, uSourceGuid, NULL)) {

        xShake.Start(uSourceGuid, s_iLastShakeIndex);
        if (s_xActiveShakes.Insert(s_iLastShakeIndex++, xShake)) {

            return s_iLastShakeIndex - 1;
        }
    }

    return -1;
}

// match: 0x013C1020
int Asura_Shake_System::StartShake(Asura_Shake &xShake, const Asura_Vector_3 &xSourcePosition) {
    if (ShouldCreateShake(xShake, ASURA_GUID_UNREGISTERED, &xSourcePosition)) {

        xShake.Start(xSourcePosition, s_iLastShakeIndex);
        if (s_xActiveShakes.Insert(s_iLastShakeIndex++, xShake)) {

            return s_iLastShakeIndex - 1;
        }
    }

    return -1;
}

// match: 0x013C10F0
int Asura_Shake_System::StartShake(Asura_Shake &xShake) {
    if (ShouldCreateShake(xShake, ASURA_GUID_UNREGISTERED, NULL)) {

        xShake.Start(s_iLastShakeIndex);
        if (s_xActiveShakes.Insert(s_iLastShakeIndex++, xShake)) {

            return s_iLastShakeIndex - 1;
        }
    }

    return -1;
}













// match: 0x013C11C0
void Asura_Shake_System::StopShake(unsigned int uSourceGuid) {
    AsuraShakeStore::Iterator xIt = s_xActiveShakes.GetBegin();

    while (xIt.IsIterating()) {

        const Asura_Shake &xCurrent = xIt.GetData();
        if (xCurrent.GetSourceGuid() == uSourceGuid) {

            s_xActiveShakes.Erase(xIt);

        } else {

            xIt.Next();
        }
    }
}


// match: 0x013C12E0
void Asura_Shake_System::StopShakeByID(int iShakeID) {
    AsuraShakeStore::Iterator xIt = s_xActiveShakes.FindIterator(iShakeID);
    if (xIt.IsValid()) {

        s_xActiveShakes.Erase(xIt);
    }
}











// match: 0x013C1390
void Asura_Shake_System::ScaleShake(unsigned int uSourceGuid, float fScale) {
    ASURA_ASSERT(0.0f <= fScale, "Scale should not be negative");

    if (fScale >= 0.0f) {

        AsuraShakeStore::Iterator xIt = s_xActiveShakes.GetBegin();
        while (xIt.IsIterating()) {

            Asura_Shake &xCurrent = xIt.GetData();
            if (xCurrent.GetSourceGuid() == uSourceGuid) {

                xCurrent.SetScale(fScale);
            }

            xIt.Next();
        }
    }
}

// match: 0x013C1530
void Asura_Shake_System::ScaleShakeByID(int iShakeID, float fScale) {
    ASURA_ASSERT(0.0f <= fScale, "Scale should not be negative");

    if (fScale >= 0.0f) {

        AsuraShakeStore::Iterator xIt = s_xActiveShakes.FindIterator(iShakeID);
        if (xIt.IsValid()) {

            xIt.GetData().SetScale(fScale);
        }
    }
}











// match: 0x013C1670
void Asura_Shake_System::StopAllShakes() {
    s_xActiveShakes.Clear();
}



// match: 0x013C16C0
void Asura_Shake_System::PauseShake(unsigned int uSourceGuid, bool bPaused) {
    AsuraShakeStore::Iterator xIt = s_xActiveShakes.GetBegin();
    while (xIt.IsIterating()) {

        Asura_Shake &xCurrent = xIt.GetData();
        if (xCurrent.GetSourceGuid() == uSourceGuid) {

            xCurrent.SetPaused(bPaused);
        }

        xIt.Next();
    }
}

// match: 0x013C17F0
void Asura_Shake_System::PauseShakeByID(int iShakeID, bool bPaused) {
    AsuraShakeStore::Iterator xIt = s_xActiveShakes.FindIterator(iShakeID);
    if (xIt.IsValid()) {

        xIt.GetData().SetPaused(bPaused);
    }
}

// match: 0x013C18B0
void Asura_Shake_System::PauseAllShakes(bool bPaused) {
    AsuraShakeStore::Iterator xIt = s_xActiveShakes.GetBegin();
    while (xIt.IsIterating()) {

        xIt.GetData().SetPaused(bPaused);
        xIt.Next();
    }
}












// match: 0x013C1970
int Asura_Shake_System::GetCameraIndex(unsigned int uSourceEntity) {
    if (s_pfnGetCameraIndexCallback != NULL) {

        return s_pfnGetCameraIndexCallback(uSourceEntity);
    }

    return -1;
}










// match: 0x013C19E0
bool Asura_Shake_System::HandleMessage(const Asura_Message *pxMsg) {
    ASURA_ASSERT(pxMsg, "Calling handle message with no message!\n");
    if (pxMsg == NULL) { return false; }

    switch (pxMsg->GetMsgID()) {

    case ASURA_MSG_START_SHAKE_EVENT: {

        const Asura_Message_CameraShake *pxData = static_cast<const Asura_Message_CameraShake *>(pxMsg->GetData());
        if (pxData != NULL) {

            StartShake(pxData->GetShakeHash(), pxData->GetSourceGuid());
        }

        return true;
    }

    case ASURA_MSG_STOP_SHAKE_EVENT: {

        const Asura_Message_CameraShake *pxData = static_cast<const Asura_Message_CameraShake *>(pxMsg->GetData());
        if (pxData != NULL) {

            StopShake(pxData->GetSourceGuid());
        }

        return true;
    }
    }





    return false;
}










// match: 0x013C1BB0
bool Asura_Shake_System::IsSourceLocalPlayer(unsigned int uSourceGuid) {
    if (s_pfnIsLocalPlayerCallback != NULL) {

        return s_pfnIsLocalPlayerCallback(uSourceGuid);
    }

    if (Asura_Entity_Player::FindEntity(uSourceGuid) != NULL) {

        return true;
    }
    return false;
}










// match: 0x013C1C40
bool Asura_Shake_System::IsShakeLooping(int iShakeHandle) {
    AsuraShakeStore::ConstIterator xConstIt(s_xActiveShakes.FindIterator(iShakeHandle));
    if (xConstIt.IsValid()) {

        return xConstIt.GetData().IsLooping();
    }

    return false;
}
