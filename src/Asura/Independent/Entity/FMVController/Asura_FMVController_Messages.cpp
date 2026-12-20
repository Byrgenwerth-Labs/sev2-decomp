#include "Entity/FMVController/Asura_FMVController_Messages.h"
#include "Entity/FMVController/Asura_ServerEntity_FMVController.h"














// match: 0x00F37FB0
// Asura_Message_FMVController_ClientCreate::FillFMVController
void Asura_Message_FMVController_ClientCreate::FillFMVController(Asura_ServerEntity_FMVController *pxServer)
{
    unsigned int uStrLen;
    uStrLen = pxServer->m_xFMVName.GetLength();
    ASURA_ASSERTF(uStrLen < s_FMVNameLength, "Asura_Message_FMVController_ClientCreate FMVName too long [%d chars]", uStrLen);
    strncpy(m_szFMVName, pxServer->m_xFMVName.GetString(), s_FMVNameLength);
    m_uFlags = pxServer->m_uFlags;
    m_fPlayedTime = pxServer->m_fPlayedTime;
}
