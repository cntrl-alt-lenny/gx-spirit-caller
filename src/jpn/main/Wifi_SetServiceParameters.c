#include "../game/wifi_session.h"

/* What the online service knows the game by; used at login. */
void Wifi_SetServiceParameters(WifiSession *session, int productId, const char *gameName,
                               const char *secretKey) {
    session->productId = productId;
    session->gameName = gameName;
    session->secretKey = secretKey;
}
