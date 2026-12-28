/* Dwc_StartLogin: log in with this player name, of which 25 characters count. First comes the
 * question whether the server is there; Dwc_UpdateSession goes on from it. */
#include "../game/dwc_session.h"
#include <nitro/mi.h>

enum { DETAIL_NOT_CONNECTED = -60010 };

extern int Dwc_UpdateConnectionStatus(void);
extern int Dwc_CountWideChars(unsigned short *text);
extern void DwcLogin_FailLogin(int error, int detail);
extern void Gs_StartAvailabilityCheck(char *gameName);

int Dwc_StartLogin(unsigned short *playerName, int unused, DwcLoginCallback callback, int arg) {
    unsigned int length;

    if (playerName == 0) {
        return 0;
    }
    if (Dwc_HasError() != 0 || gDwcControl->state != DWC_SESSION_IDLE) {
        return 0;
    }
    gDwcControl->loginCallback = callback;
    gDwcControl->loginArg = arg;
    if (playerName == 0 || *playerName == 0) {
        length = 0;
    } else {
        MIi_CpuClear16(0, gDwcControl->playerName, sizeof(gDwcControl->playerName));
        if ((unsigned int)Dwc_CountWideChars(playerName) > DWC_PLAYER_NAME_SIZE - 1) {
            length = DWC_PLAYER_NAME_SIZE - 1;
        } else {
            length = Dwc_CountWideChars(playerName);
        }
        MIi_CpuCopy16(playerName, gDwcControl->playerName, length * sizeof(*playerName));
    }
    gDwcControl->playerName[length] = 0;
    if (Dwc_UpdateConnectionStatus() != DWC_LINK_CONNECTED) {
        DwcLogin_FailLogin(DWC_ERROR_LOGIN, DETAIL_NOT_CONNECTED);
        return 1;
    }
    Dwc_SetSessionState(DWC_SESSION_CHECKING_SERVER);
    Gs_StartAvailabilityCheck(gDwcControl->gameName);
    return 1;
}
