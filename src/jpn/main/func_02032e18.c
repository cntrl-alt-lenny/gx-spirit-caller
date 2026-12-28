#include "../game/wifi_session.h"

void Wifi_FreeBlock(WifiSession *session, void *block) {
    session->free(block);
}
