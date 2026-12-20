#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Leaderboards.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Online/Asura_Leaderboards.h"



















// match: 0x017BCA10
Sniper2_GUIMenu_MessageBox_Leaderboards::Sniper2_GUIMenu_MessageBox_Leaderboards()
    : Asura_GUIMenu_MessageBox(64u, Asura_GUIMenu_MessageBox::PRIORITY_HIGH, 0u, NULL)
{
}
// match: 0x017BCB50
bool Sniper2_GUIMenu_MessageBox_Leaderboards::OnPopulate()
{
    const wchar_t *wszLocalText;
    wszLocalText = NULL;
    if (Asura_HashedLocalisedText::IsValidString(0x33155F, 0x22755CC)) {
        wszLocalText = Asura_HashedLocalisedText::GetString(0x33155F, 0x22755CC);
    }




    ASURA_ASSERT(wszLocalText, "Couldn't find leaderboard status text");
    if (wszLocalText == NULL) {

        Asura_CommandConsole::PrintRaw(L"Fetching data");

    } else {

        Asura_CommandConsole::PrintRaw(wszLocalText);
    }

    return true;
}

// match: 0x017BCC60
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Leaderboards::OnUpdate()
{
    const Asura_Leaderboard *pxLeaderboard = Asura_Leaderboard_System::GetCurrentLeaderboard();
    if (pxLeaderboard != NULL) {
        if (pxLeaderboard->IsCurrentPagePending()) {
            return Asura_GUIMenu_MessageBox::RETV_CONTINUE_UPDATING;
        }
    }
    return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}
// match: 0x017BCD20
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Leaderboards::OnClickOK()
{
    Asura_Leaderboard *pxLeaderboard = Asura_Leaderboard_System::GetCurrentLeaderboard();
    if (pxLeaderboard != NULL) {
        pxLeaderboard->ResetErrorFlag();
    }
    return Asura_GUIMenu_MessageBox::RETV_JUST_CLOSE_MSGBOX;
}
// match: 0x017BCD90
void Sniper2_GUIMenu_MessageBox_Leaderboards::OnOpen()
{
}
// match: 0x017BCDD0
bool Sniper2_GUIMenu_MessageBox_Leaderboards::ShouldOpen()
{
    const Asura_Leaderboard *pxLeaderboard = Asura_Leaderboard_System::GetCurrentLeaderboard();
    return (pxLeaderboard != NULL) ? pxLeaderboard->IsCurrentPagePending() : false;
}
