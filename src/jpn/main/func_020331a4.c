#include "../game/wifi_session.h"

extern int DWC_CheckValidConsole(DwcUserData *userData);

int Wifi_CheckConsole(WifiSession *session) {
    return DWC_CheckValidConsole(&session->player.userData);
}
