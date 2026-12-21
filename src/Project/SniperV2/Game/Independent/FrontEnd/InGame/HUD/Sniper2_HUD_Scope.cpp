#include "FrontEnd/InGame/HUD/Sniper2_HUD_Scope.h"
#include "Actor/Sniper2_Actor_AwarenessMeter.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Sniper2_Actor_Camera.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Core.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "FSFX/Asura_FSFX_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
// data: 0x01E66CE8
unsigned int Sniper2_HUD_Scope::s_uScopeCamFSFX = 0;
// data: 0x01E66CEC
unsigned int Sniper2_HUD_Scope::s_uZoomClickFSFX = 0;
// data: 0x01E66CF0
Asura_Graph<float> *Sniper2_HUD_Scope::s_pxZoomClickCurve = NULL;
// data: 0x01E66CF4
float Sniper2_HUD_Scope::s_fZoomClickTime = 0.0f;
// data: 0x01E66CF8
float Sniper2_HUD_Scope::s_fZoomClickTimer = 0.0f;
// data: 0x01E66CFC
float Sniper2_HUD_Scope::s_fBlurTimer = 0.0f;
// data: 0x01E66D00
float Sniper2_HUD_Scope::s_afScopeCamFSFXFocusOffsets[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
// data: 0x01E66D10
float Sniper2_HUD_Scope::s_fAmmoDisplayTimer = 0.0f;
// data: 0x01E66D14
float Sniper2_HUD_Scope::s_fStanceDisplayTimer = 0.0f;
// data: 0x01E66D18
float Sniper2_HUD_Scope::s_fHUDDisplayTime = 0.0f;
// data: 0x01E66D1C
bool Sniper2_HUD_Scope::s_bDisplayAmmo = false;
// data: 0x01E66D1D
bool Sniper2_HUD_Scope::s_bDisplayStanceIcons = false;
// data: 0x01A37900
bool Sniper2_HUD_Scope::s_bDisplayHeartBeat = true;
// data: 0x01A37904
static float dvs_fScopeBlurTime = 0.25f;
// match: 0x01673980
// Sniper2_HUD_Scope::AddCommands
void Sniper2_HUD_Scope::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"HUD.Scope.OnInit", Sniper2_HUD_Scope::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"HUD.Scope.OnUpdate", Sniper2_HUD_Scope::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"HUD.Scope.OnDeInit", Sniper2_HUD_Scope::Cmd_OnDeInit);

    Asura_CommandConsole::AddCmd(L"HUD.Scope.RenderAwarenessMeter2D", Sniper2_HUD_Scope::Cmd_RenderAwarenessMeter2D);
}
// match: 0x01673A20
void Sniper2_HUD_Scope::AddVariables()
{

    Asura_CommandConsole::AddVar(L"SE2.HUD.ScopeInitialBlurTime", &dvs_fScopeBlurTime, 0.0f, 10.0f);


    Asura_CommandConsole::AddVar(L"SE2.HUD.Scope.DisplayAmmo", &s_bDisplayAmmo);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Scope.DisplayStanceIcons", &s_bDisplayStanceIcons);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Scope.DisplayHeartBeat", &s_bDisplayHeartBeat);
}
// match: 0x01673AD0
void Sniper2_HUD_Scope::DisplayAmmo(bool bLowAmmo)
{
    s_bDisplayAmmo = true;
    s_fAmmoDisplayTimer = s_fHUDDisplayTime;

    if (!bLowAmmo && s_bDisplayStanceIcons)
    {
        s_fStanceDisplayTimer = s_fHUDDisplayTime;
    }
}
// match: 0x01673B50
void Sniper2_HUD_Scope::DisplayStanceIcons()
{
    s_bDisplayStanceIcons = true;
    s_fStanceDisplayTimer = s_fHUDDisplayTime;

    if (s_bDisplayAmmo)
    {
        s_fAmmoDisplayTimer = s_fHUDDisplayTime;
    }
}
// match: 0x01673BC0
void Sniper2_HUD_Scope::ResetDisplayConditions()
{
    s_bDisplayAmmo = false;
    s_bDisplayStanceIcons = false;
    s_fAmmoDisplayTimer = 0.0f;
    s_fStanceDisplayTimer = 0.0f;
}
// match: 0x01673C30
bool Sniper2_HUD_Scope::Cmd_OnInit(bool bHelp)
{
    if (!bHelp)
    {
        Sniper2_Actor_HUDHandler::SetInScope(true);

        s_fBlurTimer = 0.0f;

        const Asura_Blueprint *pxCameraFSFXBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1u, 0xA4A1F279u);
        if (pxCameraFSFXBlueprint != NULL)
        {
            s_uScopeCamFSFX = pxCameraFSFXBlueprint->GetParameterAsHash(0x7A1617D9u, 0u);
            s_uZoomClickFSFX = pxCameraFSFXBlueprint->GetParameterAsHash(0x85B7E2A2u, 0u);
            s_fZoomClickTime = pxCameraFSFXBlueprint->GetParameterAsFloat(0xF9583C57u, 1.0f);
            s_fZoomClickTimer = s_fZoomClickTime;

            unsigned int uGraphHash = pxCameraFSFXBlueprint->GetParameterAsHash(0xA37EC9C0u, 0u);
            s_pxZoomClickCurve = Asura_Blueprint_System::GetGraph<float>(0xC53E9AE1u, uGraphHash);

            const unsigned int uPARAM_FSFX_NEAR_OUT_OF_FOCUS_OFFSET = 0x9A29F9ADu;
            const unsigned int uPARAM_FSFX_NEAR_IN_FOCUS_OFFSET = 0x2969797Fu;
            const unsigned int uPARAM_FSFX_FAR_IN_FOCUS_OFFSET = 0x08D95FCEu;
            const unsigned int uPARAM_FSFX_FAR_OUT_OF_FOCUS_OFFSET = 0x390C3CFEu;

            s_afScopeCamFSFXFocusOffsets[0] = pxCameraFSFXBlueprint->GetParameterAsFloat(uPARAM_FSFX_NEAR_OUT_OF_FOCUS_OFFSET, -9999.9f);
            s_afScopeCamFSFXFocusOffsets[1] = pxCameraFSFXBlueprint->GetParameterAsFloat(uPARAM_FSFX_NEAR_IN_FOCUS_OFFSET, -10.0f);
            s_afScopeCamFSFXFocusOffsets[2] = pxCameraFSFXBlueprint->GetParameterAsFloat(uPARAM_FSFX_FAR_IN_FOCUS_OFFSET, 20.0f);
            s_afScopeCamFSFXFocusOffsets[3] = pxCameraFSFXBlueprint->GetParameterAsFloat(uPARAM_FSFX_FAR_OUT_OF_FOCUS_OFFSET, 50.0f);
        }

        const Asura_Blueprint *pxHUDBP = Asura_Blueprint_System::GetBlueprintByHashID(0x000194F7u, 0x94FD5E8Fu);
        if (pxHUDBP != NULL)
        {
            s_fHUDDisplayTime = pxHUDBP->GetParameterAsFloat(0x059B10FDu, 3.0f);
        }
    }

    return true;
}
// match: 0x01673E60
bool Sniper2_HUD_Scope::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp)
    {
        const Sniper2_ClientEntity_Actor *pxOwner = Sniper2_Game_Core::GetPlayerActor();
        if (pxOwner != NULL)
        {
            float fScopeCamFSFXIntensity = 1.0f;
            float fNearRange = pxOwner->GetCurrentNearFocusDistance();
            float fFarRage = pxOwner->GetCurrentFarFocusDistance();
            float afFSFXFocusDistances[4];

            const Sniper2_Actor_Camera *pxCamera = pxOwner->GetActorCamera();
            if (pxCamera != NULL && !pxCamera->IsInTransition())
            {
                s_fBlurTimer += Asura_Timers::GetGameTimeSlice();
            }

            if (s_fBlurTimer <= dvs_fScopeBlurTime)
            {

                afFSFXFocusDistances[0] = Asura_Maths::Lerp(0.0f, fNearRange + s_afScopeCamFSFXFocusOffsets[0], s_fBlurTimer / dvs_fScopeBlurTime);
                afFSFXFocusDistances[1] = Asura_Maths::Lerp(0.0f, fNearRange + s_afScopeCamFSFXFocusOffsets[1], s_fBlurTimer / dvs_fScopeBlurTime);

                afFSFXFocusDistances[2] = Asura_Maths::Lerp(0.0f, fFarRage + s_afScopeCamFSFXFocusOffsets[2], s_fBlurTimer / dvs_fScopeBlurTime);
                afFSFXFocusDistances[3] = Asura_Maths::Lerp(0.0f, fFarRage + s_afScopeCamFSFXFocusOffsets[3], s_fBlurTimer / dvs_fScopeBlurTime);
            }
            else
            {
                afFSFXFocusDistances[0] = fNearRange + s_afScopeCamFSFXFocusOffsets[0];
                afFSFXFocusDistances[1] = fNearRange + s_afScopeCamFSFXFocusOffsets[1];

                afFSFXFocusDistances[2] = fFarRage + s_afScopeCamFSFXFocusOffsets[2];
                afFSFXFocusDistances[3] = fFarRage + s_afScopeCamFSFXFocusOffsets[3];
            }




            float fNearCutOff = -10000.0f;

            Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1u, 0xA4A1F279u);
            if (pxBP != NULL)
            {
                fNearCutOff = pxBP->GetParameterAsFloat(0x07E48D9Du, -10000.0f);
            }


            if (afFSFXFocusDistances[1] < fNearCutOff)
            {
                float fMod = fNearCutOff - afFSFXFocusDistances[1];

                for (unsigned int u = 0; u < 4; ++u)
                {
                    afFSFXFocusDistances[u] = Asura_Maths::Max(afFSFXFocusDistances[u] + fMod, 0.0f);
                }
            }
            Sniper2_Core::SetDoFFSFXFocusDistances(s_uScopeCamFSFX, afFSFXFocusDistances);
            Sniper2_Core::SetFSFXValue(s_uScopeCamFSFX, fScopeCamFSFXIntensity, 0.0f);


            if (s_uZoomClickFSFX != 0)
            {
                if (s_fZoomClickTimer < s_fZoomClickTime)
                {
                    s_fZoomClickTimer += Asura_Timers::GetGameTimeSlice();

                    const Asura_Graph<float> *pxIntensityCurve = s_pxZoomClickCurve;
                    if (pxIntensityCurve != NULL)
                    {
                        const float fTime = s_fZoomClickTimer / s_fZoomClickTime;
                        const float fIntensity = pxIntensityCurve->GetValueAtTime(fTime);

                        Sniper2_Core::SetFSFXValue(s_uZoomClickFSFX, fIntensity, 0.0f);
                    }
                }
                else
                {
                    Sniper2_Core::SetFSFXValue(s_uZoomClickFSFX, 0.0f, 0.0f);
                }
            }
        }

        if (s_fAmmoDisplayTimer >= 0.0f)
        {
            s_fAmmoDisplayTimer -= Asura_Timers::GetGameTimeSlice();

            if (s_fAmmoDisplayTimer < 0.0f)
            {
                s_bDisplayAmmo = false;
            }
        }

        if (s_fStanceDisplayTimer >= 0.0f)
        {
            s_fStanceDisplayTimer -= Asura_Timers::GetGameTimeSlice();

            if (s_fStanceDisplayTimer < 0.0f)
            {
                s_bDisplayStanceIcons = false;
            }
        }
    }

    return true;
}
// match: 0x016745D0
bool Sniper2_HUD_Scope::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp)
    {
        Sniper2_Actor_HUDHandler::SetInScope(false);


        if (Sniper2_Core::GetFSFXHandler())
        {
            Sniper2_Core::SetFSFXValue(s_uScopeCamFSFX, 0.0f, 0.0f);
            Sniper2_Core::SetFSFXValue(s_uZoomClickFSFX, 0.0f, 0.0f);
            Sniper2_Core::GetFSFXHandler()->Update();
        }
    }

    return true;
}
// match: 0x01674690
bool Sniper2_HUD_Scope::Cmd_RenderAwarenessMeter2D(bool bHelp)
{
    if (!bHelp && Sniper2_Actor_HUDHandler::ShouldDisplayAwarenessMeter())
    {
        Sniper2_Actor_AwarenessMeter::Render2D();
    }

    return true;
}
