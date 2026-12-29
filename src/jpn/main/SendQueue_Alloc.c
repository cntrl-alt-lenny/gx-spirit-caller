#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

void *SendQueue_Alloc(LinkSendList *list, int size) {
    return list->alloc(size, 4);
}
