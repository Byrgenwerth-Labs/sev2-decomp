#include "SpecialFX/Asura_Skybox.h"

#include "Camera/Asura_Camera.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_String.h"
#include "Debugging/Asura_CPUProfile_Renderer.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Fog.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_SortedRender.h"
#include "Visibility/Asura_Visibility_System.h"

// data: 0x01BEC778
static bool g_bNeedToDoRenderSetup;
// data: 0x01A30575
static bool g_bShouldRenderSkyboxObjects = true;
// data: 0x01BEC794
float Asura_Skybox::s_fOrientationAroundYAxis;
// data: 0x01BEC790
float Asura_Skybox::s_fRed;
// data: 0x01BEC78C
float Asura_Skybox::s_fGreen;
// data: 0x01BEC788
float Asura_Skybox::s_fBlue;
// data: 0x01BEC784
float Asura_Skybox::s_fObjectRed;
// data: 0x01BEC780
float Asura_Skybox::s_fObjectGreen;
// data: 0x01BEC77C
float Asura_Skybox::s_fObjectBlue;
// data: 0x01BEC798
bool Asura_Skybox::s_bDrawClouds;
// data: 0x01BEC77B
bool Asura_Skybox::s_bUseSecondClouds;

// data: 0x01BEC7D0
Asura_String Asura_Skybox::s_axTextureName[8];
// data: 0x01BEC77A
bool Asura_Skybox::s_bBackTextureIsFrontUpsideDown;
// data: 0x01BEC779
bool Asura_Skybox::s_bRightTextureIsLeftUpsideDown;
// data: 0x01BEC799
bool Asura_Skybox::s_bMirrorBelowHorizon;
// data: 0x01A30524
bool Asura_Skybox::s_bSkyboxVisible = true;
// data: 0x01A30574
bool Asura_Skybox::s_bUseNewSkyboxShader = true;
// data: 0x01BEC79A
bool Asura_Skybox::s_bDisableHaze;
// data: 0x01A30525
bool Asura_Skybox::s_bDisable2Haze = true;
// data: 0x01A30526
bool Asura_Skybox::s_bDisableSun = true;
// data: 0x01A30527
bool Asura_Skybox::s_bDisable2Sun = true;
// data: 0x01BEC79B
bool Asura_Skybox::s_b1MirrorBelowHorizon;
// data: 0x01BEC79C
bool Asura_Skybox::s_b2MirrorBelowHorizon;
// data: 0x01A30528
float Asura_Skybox::s_afSkyboxColour[3] = { 0.0f, 0.0f, 76.5f };
// data: 0x01A30534
float Asura_Skybox::s_afHazeColour1[3] = { 178.5f, 204.0f, 229.5f };
// data: 0x01A30540
float Asura_Skybox::s_fHazeStrength1 = 1.0f;
// data: 0x01A30544
float Asura_Skybox::s_afHazeColour2[3] = { 255.0f, 255.0f, 255.0f };
// data: 0x01A30550
float Asura_Skybox::s_fHazeStrength2 = 1.0f;
// data: 0x01A30554
float Asura_Skybox::s_afSunColour1[3] = { 510.0f, 459.0f, 382.5f };
// data: 0x01A30560
float Asura_Skybox::s_fSunStrength1 = 98.0f;
// data: 0x01A30564
float Asura_Skybox::s_afSunColour2[3] = { 255.0f, 204.0f, 127.5f };
// data: 0x01A30570
float Asura_Skybox::s_fSunStrength2 = 91.0f;
// data: 0x01BEC7A0
float Asura_Skybox::s_afSunDir1[3];
// data: 0x01BEC7BC
Asura_Hashed_List<Asura_ClientEntity_PhysicalObject> Asura_Skybox::s_xSkyboxObjects(2);
// data: 0x01BEC7AC
float Asura_Skybox::s_afSunDir2[3];





// match: 0x011E5490
// Asura_Skybox::Initialise
void Asura_Skybox::Initialise()
{




    SetColours(40.0f, 40.0f, 40.0f);
    SetObjectColours(255.0f, 255.0f, 255.0f);
    SetOrientationAroundYAxis(0.0f);
    s_bDrawClouds = true;
    s_bUseSecondClouds = false;
    s_bBackTextureIsFrontUpsideDown = false;
    s_bRightTextureIsLeftUpsideDown = false;
    s_bSkyboxVisible = true;

    ResetInternal(false);


    Asura_CommandConsole::AddVar(L"Render.Skybox.RenderObjects", &g_bShouldRenderSkyboxObjects);


    Platform_Initialise();
}
// match: 0x011E55A0
void Asura_Skybox::Reset()
{
    ResetInternal(true);
}
// match: 0x011E55F0
void Asura_Skybox::ResetInternal(bool bCallPlatformReset)
{

    for (int i = 0; i < ASURA_SKYBOX_NUM_TEXTURES; i++) {

        s_axTextureName[i].MakeNull();
    }




    if (bCallPlatformReset) Platform_Reset();

    s_xSkyboxObjects.Clear();

    g_bNeedToDoRenderSetup = true;
    s_bSkyboxVisible = true;
}
// match: 0x011E56A0
void Asura_Skybox::Shutdown()
{
    ResetInternal(false);
    Platform_Shutdown();
}

// match: 0x011E5700
void Asura_Skybox::Render()
{
    if (!Asura_Render::IsSystemEnabled(ASURA_RENDER_SYSTEM_SKYBOX) || Asura_Render::GetWireframe()) {

        return;
    }









    if (Asura_Visibility_System::ShouldRenderInXRayMode()) return;


    Asura_CPUProfile_Renderer::SetName(27, "World Render"); Asura_CPUProfile_Renderer::StartProfile(27);


    if (g_bNeedToDoRenderSetup) {

        Platform_DoRenderSetup();
        g_bNeedToDoRenderSetup = false;
    }

    Platform_Render();

    if (g_bShouldRenderSkyboxObjects) {

        const bool bModifyFog = Platform_ShouldModifyFogForSkyboxObjects();


        const bool bOldFogEnabled = Asura_Fog::IsFogEnabled(), bOldGraphFog = Asura_Fog::IsGraphFogEnabled();
        const float fOldFarPlane = Asura_Fog::GetFogFarPlane();
        const float fOldFarPlaneValue = Asura_Fog::GetFogValueAtFarPlane();

        if (bModifyFog) {

            if (bOldFogEnabled) {

                Asura_Fog::EnableFog(true);
                Asura_Fog::EnableGraphFog(false);
                Asura_Fog::SetFogFarPlane(0.0f);
                Asura_Fog::SetFogValueAtFarPlane(Asura_Fog::GetSkyboxFogBlendFactor());
            }
        }
        Asura_Render::BeginSkyboxRendering();







        bool bUpdateTimer = false;



        for (int iCam = 0; iCam < Asura_Camera::GetNumberOfCameras(); iCam++) {

            if (!Asura_Camera::IsCameraActive(iCam)) continue;



            Asura_Camera::SetCameraIndex(iCam);


            for (int iPass = 0; iPass < 2; iPass++) {

                Asura_SortedRender::SetTransparentPass(iPass == 1);
                {
                    Asura_Hashed_List_It<Asura_ClientEntity_PhysicalObject> xIt(&s_xSkyboxObjects, true); for (; !xIt.Done(); xIt.Next()) {

                        Asura_ClientEntity_PhysicalObject *pxClientEntity = xIt.GetCurrent();













                        pxClientEntity->RenderInSkybox(*Asura_Camera::GetPosition(), s_fObjectRed, s_fObjectGreen, s_fObjectBlue, bUpdateTimer); }
                }
            }
            bUpdateTimer = false;
        }
        Asura_SortedRender::SetTransparentPass(false);
        Asura_Render::EndSkyboxRendering();


        if (bModifyFog) {


            Asura_Fog::SetFogFarPlane(fOldFarPlane);
            Asura_Fog::SetFogValueAtFarPlane(fOldFarPlaneValue);
            Asura_Fog::EnableFog(bOldFogEnabled);
            Asura_Fog::EnableGraphFog(bOldGraphFog);
        }
    }

    Asura_CPUProfile_Renderer::StopProfile(27);
}
// match: 0x011E5D00
void Asura_Skybox::SetTexture(const char *szName, int iFace)
{
    s_axTextureName[iFace] = szName;
    g_bNeedToDoRenderSetup = true;
}
// match: 0x011E5D70
void Asura_Skybox::SetOrientationAroundYAxis(float fAngle)
{
    s_fOrientationAroundYAxis = fAngle;
    g_bNeedToDoRenderSetup = true;
}

// match: 0x011E5DC0
void Asura_Skybox::SetColours(float fRed, float fGreen, float fBlue)
{
    s_fRed = fRed;
    s_fGreen = fGreen;
    s_fBlue = fBlue;
    g_bNeedToDoRenderSetup = true;
}
// match: 0x011E5E30
void Asura_Skybox::SetObjectColours(float fRed, float fGreen, float fBlue)
{
    s_fObjectRed = fRed;
    s_fObjectGreen = fGreen;
    s_fObjectBlue = fBlue;













}

// match: 0x011E5E90
void Asura_Skybox::SetBackTextureIsFrontUpsideDown(bool bBackIsFront)
{
    s_bBackTextureIsFrontUpsideDown = bBackIsFront;
    g_bNeedToDoRenderSetup = true;
}
// match: 0x011E5EE0
void Asura_Skybox::SetRightTextureIsLeftUpsideDown(bool bRightIsLeft)
{
    s_bRightTextureIsLeftUpsideDown = bRightIsLeft;
    g_bNeedToDoRenderSetup = true;
}
// match: 0x011E5F30
void Asura_Skybox::SetMirrorBelowHorizon(bool bMirror)
{
    s_bMirrorBelowHorizon = bMirror;
    g_bNeedToDoRenderSetup = true;
}
// match: 0x011E5F80
void Asura_Skybox::GetColours(float &fRed, float &fGreen, float &fBlue)
{
    fRed = s_fRed;
    fGreen = s_fGreen;
    fBlue = s_fBlue;
}
// match: 0x011E5FF0
void Asura_Skybox::GetObjectColours(float &fRed, float &fGreen, float &fBlue)
{
    fRed = s_fObjectRed;
    fGreen = s_fObjectGreen;
    fBlue = s_fObjectBlue;
}
// match: 0x011E6060
unsigned int Asura_Skybox::GetNumSkyboxTextures()
{
    return ASURA_SKYBOX_NUM_TEXTURES;
}
// match: 0x011E60A0
void Asura_Skybox::AddSkyboxObject(Asura_ClientEntity_PhysicalObject *pxEntity)
{
    s_xSkyboxObjects.AddToList(pxEntity, true);
}
// match: 0x011E6100
void Asura_Skybox::RemoveSkyboxObject(Asura_ClientEntity_PhysicalObject *pxEntity)
{
    s_xSkyboxObjects.RemoveFromList(pxEntity);
}
// match: 0x011E6150
void Asura_Skybox::RequestRenderSetup()
{
    g_bNeedToDoRenderSetup = true;
}
