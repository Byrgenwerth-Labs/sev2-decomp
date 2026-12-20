#include "GUIMenu/Sniper2_GUIMenu_MessageBox_Generic.h"
#include "Core/Asura_Callback.h"
#include "Core/Asura_Timers.h"

// data: 0x01E6AA6C
unsigned int Sniper2_GUIMenu_MessageBox_Generic::s_iMessageBoxCount = 0;

// data: 0x01E6AA70
unsigned int Sniper2_GUIMenu_MessageBox_Generic::s_iCloseFrame = 0;






















// match: 0x017BC460
void Sniper2_GUIMenu_MessageBox_Generic::OpenMsgBox(const unsigned int uTextID, const unsigned int uPageID, Asura_GUIMenu_MessageBox::PRIORITY ePriority, Asura_Callback_Base<void> *pxOnOKCallback, Asura_Callback_Base<void> *pxOnCancelCallback, Asura_GUIMenu_MessageBox::FLAGS eFlags, Asura_Callback_Base<void> *pxOnPopulateCallback)
{

    Sniper2_GUIMenu_MessageBox_Generic *pxMsgBox = new(__FILE__, __LINE__, 0) Sniper2_GUIMenu_MessageBox_Generic(uTextID, uPageID, ePriority, pxOnOKCallback, pxOnCancelCallback, eFlags, pxOnPopulateCallback);
    if (pxMsgBox != NULL) {

        pxMsgBox->Open(true);
    }
}

// match: 0x017BC540
bool Sniper2_GUIMenu_MessageBox_Generic::IsMessageBoxOpen()
{
    return Asura_GUIMenu_MessageBox_System::IsAnyMsgBoxOpen() || s_iCloseFrame == Asura_Timers::GetFrameNumber();
}











// match: 0x017BC5C0
Sniper2_GUIMenu_MessageBox_Generic::Sniper2_GUIMenu_MessageBox_Generic(const unsigned int uTextID, const unsigned int uPageID, Asura_GUIMenu_MessageBox::PRIORITY ePriority, Asura_Callback_Base<void> *pxOnOKCallback, Asura_Callback_Base<void> *pxOnCancelCallback, Asura_GUIMenu_MessageBox::FLAGS eFlags, Asura_Callback_Base<void> *pxOnPopulateCallback)
    : Asura_GUIMenu_MessageBox(eFlags, ePriority, uTextID, NULL)
    , m_pxOnOKCallback(pxOnOKCallback)
    , m_pxOnCancelCallback(pxOnCancelCallback)
    , m_pxOnPopulateCallback(pxOnPopulateCallback)
{
    SetDefaultTextPage(uPageID);
    ++s_iMessageBoxCount;
}

// match: 0x017BC740
Sniper2_GUIMenu_MessageBox_Generic::~Sniper2_GUIMenu_MessageBox_Generic()
{
    delete m_pxOnOKCallback;
    delete m_pxOnCancelCallback;

    --s_iMessageBoxCount;
    s_iCloseFrame = Asura_Timers::GetFrameNumber();
}

// match: 0x017BC880
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Generic::OnClickOK()
{
    if (m_pxOnOKCallback != NULL) {

        m_pxOnOKCallback->Execute();
    }

    return Asura_GUIMenu_MessageBox::OnClickOK();
}

// match: 0x017BC900
Asura_GUIMenu_MessageBox::RETURN_VALUE Sniper2_GUIMenu_MessageBox_Generic::OnClickCancel()
{
    if (m_pxOnCancelCallback != NULL) {

        m_pxOnCancelCallback->Execute();
    }

    return Asura_GUIMenu_MessageBox::OnClickCancel();
}

// match: 0x017BC980
bool Sniper2_GUIMenu_MessageBox_Generic::OnPopulate()
{
    if (m_pxOnPopulateCallback != NULL) {

        m_pxOnPopulateCallback->Execute();
        return true;
    } else {

        return Asura_GUIMenu_MessageBox::OnPopulate();
    }
}
