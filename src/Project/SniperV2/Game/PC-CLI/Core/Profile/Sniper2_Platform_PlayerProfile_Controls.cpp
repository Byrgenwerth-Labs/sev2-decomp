#include "Core/Profile/Sniper2_PlayerProfile_Controls.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"















// match: 0x017D7F20
float Sniper2_ControlsSettings::Platform_GetMaxXSensitivity() const
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xC3E17480);
    if (pxBlueprint) {

        return pxBlueprint->GetParameterAsFloat(0x61CA528B, 1.0f);
    }

    return 1.0f;
}
// match: 0x017D7FB0
float Sniper2_ControlsSettings::Platform_GetMaxYSensitivity() const
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xC3E17480);
    if (pxBlueprint) {

        return pxBlueprint->GetParameterAsFloat(0x697BF7EA, 1.0f);
    }

    return 1.0f;
}
// match: 0x017D8040
float Sniper2_ControlsSettings::Platform_GetMinXSensitivity() const
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xC3E17480);
    if (pxBlueprint) {

        return pxBlueprint->GetParameterAsFloat(0x1F9A5E79, 0.1f);
    }

    return 0.1f;
}
// match: 0x017D80D0
float Sniper2_ControlsSettings::Platform_GetMinYSensitivity() const
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xC3E17480);
    if (pxBlueprint) {

        return pxBlueprint->GetParameterAsFloat(0x274C03D8, 0.1f);
    }

    return 0.1f;
}
// match: 0x017D8160
float Sniper2_ControlsSettings::Platform_GetDefaultXSensitivity() const
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xC3E17480);
    if (pxBlueprint) {

        return pxBlueprint->GetParameterAsFloat(0xAB311FE8, Platform_GetMaxXSensitivity() * 0.5f);
    }

    return Platform_GetMaxXSensitivity() * 0.5f;
}
// match: 0x017D8210
float Sniper2_ControlsSettings::Platform_GetDefaultYSensitivity() const
{
    const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xC53E9AE1, 0xC3E17480);
    if (pxBlueprint) {

        return pxBlueprint->GetParameterAsFloat(0xB2E2C547, Platform_GetMaxYSensitivity() * 0.5f);
    }

    return Platform_GetMaxYSensitivity() * 0.5f;
}
// match: 0x017D82C0
void Sniper2_ControlsSettings::Platform_SetLocalToDefaults()
{
}
