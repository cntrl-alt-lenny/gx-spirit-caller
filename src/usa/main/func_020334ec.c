#include "../game/wifi_session.h"

int Wifi_GetError(WifiSession *session) {
    return session->error;
}
