#include "../game/wifi_session.h"

LinkSendList *SendQueue_GetCurrent(void) {
    return gCurrentSendQueue;
}
