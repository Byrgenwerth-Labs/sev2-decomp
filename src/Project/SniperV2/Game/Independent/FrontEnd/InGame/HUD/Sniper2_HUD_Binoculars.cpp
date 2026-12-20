#include "FrontEnd/InGame/HUD/Sniper2_HUD_Binoculars.h"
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

// data: 0x01E66CBC
unsigned int Sniper2_HUD_Binoculars::s_uBinocularsCamFSFX = 0;
// data: 0x01E66CC0
float Sniper2_HUD_Binoculars::s_fBlurTimer = 0.0f;
// data: 0x01E66CC4
float Sniper2_HUD_Binoculars::s_afBinocularsCamFSFXFocusOffsets[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

// data: 0x01A37894
static float dvs_fBinocularsBlurTime = 0.25f;
// data: 0x01E66CD4
static bool dvs_bUseAlternative = false;
// data: 0x01A37898
static unsigned int dvs_uAlternativeBinocs = 0x9634CBA2u;










// match: 0x01672EE0
// Sniper2_HUD_Binoculars::AddCommands
void Sniper2_HUD_Binoculars::AddCommands()
{
    Asura_CommandConsole::AddCmd(L"HUD.Binoculars.OnInit", Sniper2_HUD_Binoculars::Cmd_OnInit);
    Asura_CommandConsole::AddCmd(L"HUD.Binoculars.OnUpdate", Sniper2_HUD_Binoculars::Cmd_OnUpdate);
    Asura_CommandConsole::AddCmd(L"HUD.Binoculars.OnDeInit", Sniper2_HUD_Binoculars::Cmd_OnDeInit);
}
// match: 0x01672F70
// Sniper2_HUD_Binoculars::AddVariables
void Sniper2_HUD_Binoculars::AddVariables()
{
    Asura_CommandConsole::AddVar(L"SE2.HUD.Binoculars.InitialBlurTime", &dvs_fBinocularsBlurTime, 0.0f, 10.0f);
    Asura_CommandConsole::AddVar(L"SE2.HUD.Binoculars.UseAlternative", &dvs_bUseAlternative);
}
// match: 0x01672FF0
// Sniper2_HUD_Binoculars::Cmd_OnInit
bool Sniper2_HUD_Binoculars::Cmd_OnInit(bool bHelp)
{
    if (!bHelp)
    {
        Sniper2_Actor_HUDHandler::SetInBinoculars(true);
        s_fBlurTimer = 0.0f;

        const Asura_Blueprint *pxCameraFSFXBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1u, 0xA440C355u);
        if (pxCameraFSFXBlueprint != NULL)
        {
            s_uBinocularsCamFSFX = pxCameraFSFXBlueprint->GetParameterAsHash(0x7A1617D9u, 0u);

            const unsigned int uPARAM_FSFX_NEAR_OUT_OF_FOCUS_OFFSET = 0x9A29F9ADu;
            const unsigned int uPARAM_FSFX_NEAR_IN_FOCUS_OFFSET = 0x2969797Fu;
            const unsigned int uPARAM_FSFX_FAR_IN_FOCUS_OFFSET = 0x08D95FCEu;
            const unsigned int uPARAM_FSFX_FAR_OUT_OF_FOCUS_OFFSET = 0x390C3CFEu;

            s_afBinocularsCamFSFXFocusOffsets[0] = pxCameraFSFXBlueprint->GetParameterAsFloat(uPARAM_FSFX_NEAR_OUT_OF_FOCUS_OFFSET, -9999.9f);
            s_afBinocularsCamFSFXFocusOffsets[1] = pxCameraFSFXBlueprint->GetParameterAsFloat(uPARAM_FSFX_NEAR_IN_FOCUS_OFFSET, -10.0f);
            s_afBinocularsCamFSFXFocusOffsets[2] = pxCameraFSFXBlueprint->GetParameterAsFloat(uPARAM_FSFX_FAR_IN_FOCUS_OFFSET, 20.0f);
            s_afBinocularsCamFSFXFocusOffsets[3] = pxCameraFSFXBlueprint->GetParameterAsFloat(uPARAM_FSFX_FAR_OUT_OF_FOCUS_OFFSET, 50.0f);
        }
    }
    return true;
}

// match: 0x01673160
// Sniper2_HUD_Binoculars::Cmd_OnUpdate
bool Sniper2_HUD_Binoculars::Cmd_OnUpdate(bool bHelp)
{
    if (!bHelp)
    {
        const Sniper2_ClientEntity_Actor *pxOwner = Sniper2_Game_Core::GetPlayerActor();
        if (pxOwner != NULL)
        {
            float fBinocularsCamFSFXIntensity = 1.0f;
            float fNearRange = pxOwner->GetCurrentNearFocusDistance();
            float fFarRage = pxOwner->GetCurrentFarFocusDistance();
            float afFSFXFocusDistances[4];

            const Sniper2_Actor_Camera *pxCamera = pxOwner->GetActorCamera();
            if (pxCamera != NULL && !pxCamera->IsInTransition())
            {
                s_fBlurTimer += Asura_Timers::GetGameTimeSlice();
            }

            if (s_fBlurTimer <= dvs_fBinocularsBlurTime)
            {
                afFSFXFocusDistances[0] = Asura_Maths::Lerp(0.0f, fNearRange + s_afBinocularsCamFSFXFocusOffsets[0], s_fBlurTimer / dvs_fBinocularsBlurTime);
                afFSFXFocusDistances[1] = Asura_Maths::Lerp(0.0f, fNearRange + s_afBinocularsCamFSFXFocusOffsets[1], s_fBlurTimer / dvs_fBinocularsBlurTime);
                afFSFXFocusDistances[2] = Asura_Maths::Lerp(0.0f, fFarRage + s_afBinocularsCamFSFXFocusOffsets[2], s_fBlurTimer / dvs_fBinocularsBlurTime);
                afFSFXFocusDistances[3] = Asura_Maths::Lerp(0.0f, fFarRage + s_afBinocularsCamFSFXFocusOffsets[3], s_fBlurTimer / dvs_fBinocularsBlurTime);
            }
            else
            {
                afFSFXFocusDistances[0] = fNearRange + s_afBinocularsCamFSFXFocusOffsets[0];
                afFSFXFocusDistances[1] = fNearRange + s_afBinocularsCamFSFXFocusOffsets[1];
                afFSFXFocusDistances[2] = fFarRage + s_afBinocularsCamFSFXFocusOffsets[2];
                afFSFXFocusDistances[3] = fFarRage + s_afBinocularsCamFSFXFocusOffsets[3];
            }

            float fNearCutOff = -10000.0f;
            Asura_Blueprint *pxBP = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1u, 0xA440C355u);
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

            if (dvs_bUseAlternative)
            {
                Sniper2_Core::SetDoFFSFXFocusDistances(dvs_uAlternativeBinocs, afFSFXFocusDistances);
                Sniper2_Core::SetFSFXValue(dvs_uAlternativeBinocs, fBinocularsCamFSFXIntensity, 0.0f);
            }
            else
            {
                Sniper2_Core::SetDoFFSFXFocusDistances(s_uBinocularsCamFSFX, afFSFXFocusDistances);
                Sniper2_Core::SetFSFXValue(s_uBinocularsCamFSFX, fBinocularsCamFSFXIntensity, 0.0f);
            }
        }
    }

    return true;
}








// match: 0x01673870
// Sniper2_HUD_Binoculars::Cmd_OnDeInit
bool Sniper2_HUD_Binoculars::Cmd_OnDeInit(bool bHelp)
{
    if (!bHelp)
    {
        Sniper2_Actor_HUDHandler::SetInBinoculars(false);

        if (Sniper2_Core::GetFSFXHandler())
        {
            if (dvs_bUseAlternative)
            {
                Sniper2_Core::SetFSFXValue(dvs_uAlternativeBinocs, 0.0f, 0.0f);
            }
            else
            {
                Sniper2_Core::SetFSFXValue(s_uBinocularsCamFSFX, 0.0f, 0.0f);
                Sniper2_Core::GetFSFXHandler()->Update();
            }
        }
    }

    return true;
}
