#include "../game/wifi_session.h"

extern LinkSendList *gCurrentSendQueue;

LinkSendList *SendQueue_GetCurrent(void) {
    return gCurrentSendQueue;
}
