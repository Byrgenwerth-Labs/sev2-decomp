#include "GUIMenu/Sniper2_GUIMenu_MessageBox_PlayerProfile.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Interface/Asura_CommandConsole.h"
#include "LoadAndSave/PlayerProfile/Sniper2_PlayerProfileLoadAndSave.h"
#include "Core/Sniper2_Settings.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_LinkedList.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_TextureManagement.h"













// match: 0x017BE900
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Sniper2_GUIMenu_MessageBox_PlayerProfile::Sniper2_GUIMenu_MessageBox_PlayerProfile()
    : Asura_GUIMenu_MessageBox(64u, Asura_GUIMenu_MessageBox::PRIORITY_HIGH, 0u, NULL)
{
}

// match: 0x017BEA40
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_GUIMenu_MessageBox_PlayerProfile::OnPopulate()
{
    const wchar_t *wszLocalText = NULL;
    if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x997D5E2B)) {
        wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0x997D5E2B);
    }












    if (Sniper2_PlayerProfileLoadAndSave::IsCreating()) {

        Asura_CommandConsole::PrintRaw(L"Creating profile...");

    } else if (Sniper2_PlayerProfileLoadAndSave::IsSaving()) {

        Asura_CommandConsole::PrintRaw(L"Saving profile...");

    } else if (Sniper2_PlayerProfileLoadAndSave::IsLoading()) {

        Asura_CommandConsole::PrintRaw(L"Loading profile...");

    } else {

        Asura_CommandConsole::PrintRaw(L"Profile error...");
    }
    return true;
}







// match: 0x017BEBE0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_PlayerProfile::OnUpdate()
{
    return Sniper2_PlayerProfileLoadAndSave::IsInProfileFlow() ? Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING : Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}
// match: 0x017BEC80
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_PlayerProfile::OnClickOK()
{
    return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}
// match: 0x017BECC0
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_PlayerProfile::OnClickCancel()
{
    return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}
// match: 0x017BED00
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
void Sniper2_GUIMenu_MessageBox_PlayerProfile::OnOpen()
{
}
// match: 0x017BED40
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
bool Sniper2_GUIMenu_MessageBox_PlayerProfile::ShouldOpen()
{
    return Sniper2_PlayerProfileLoadAndSave::IsInProfileFlow();
}

// data: 0x01E6AB58
// stop: EXTRA .rtc$IMZ/.rtc$TMZ (target .obj has no .rtc contributions; byte-exact)
Sniper2_GUIMenu_MessageBox_PlayerProfile Sniper2_GUIMenu_MessageBox_PlayerProfile::s_xPlayerProfileMsgBox;
