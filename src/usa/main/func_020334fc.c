#include "../game/wifi_session.h"

int Wifi_GetErrorType(WifiSession *session) {
    return session->errorType;
}
