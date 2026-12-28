#include "../game/wifi_session.h"

void SendQueue_FreeBlock(LinkSendList *list, void *block) {
    list->free(block);
}
