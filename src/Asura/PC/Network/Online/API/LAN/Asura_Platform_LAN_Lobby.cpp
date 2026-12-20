#include "Network/Online/API/LAN/Asura_LAN_Lobby.h"
#include "Core/Asura_Windows.h"
#include "Debugging/Asura_Logfile.h"
#include "Core/Asura_String.h"
#include <string.h>
#include <stdlib.h>




















// match: 0x013F9FC0
void Asura_LAN_Lobby_System::Platform_GetDefaultLocalPlayerName(wchar_t *wszBuffer, unsigned int uBufferLength)
{
    char acBuffer[256];
    if (Asura_Windows::GetUserNameFromPC(acBuffer, sizeof(acBuffer))) {



        int iIndex = -1;

        char acFilename[MAX_PATH];
        __Asura_Logfile_FixupFilename("logfiles\\z", acFilename, sizeof(acFilename));

        char *szNumber = acFilename + strlen("logfiles");
        if (*szNumber >= '0' && *szNumber <= '9') {

            char *szBackslash = strchr(szNumber, '\\');
            if (szBackslash != NULL) {

                *szBackslash = '\0';
            }

            iIndex = atoi(szNumber);
        }



        if (iIndex == -1) {

            Asura_PrintfToBfr(wszBuffer, L"%S", uBufferLength, true, acBuffer);
        } else {

            Asura_PrintfToBfr(wszBuffer, L"%S(%d)", uBufferLength, true, acBuffer, iIndex);
        }
    }
}
