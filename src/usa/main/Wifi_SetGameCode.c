#include "../game/wifi_session.h"

int Wifi_SetGameCode(WifiSession *session, int gameCode) {
    session->gameCode = gameCode;
    return 0;
}
