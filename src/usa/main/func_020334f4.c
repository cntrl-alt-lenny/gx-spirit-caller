#include "../game/wifi_session.h"

int Wifi_GetErrorCode(WifiSession *session) {
    return session->errorCode;
}
