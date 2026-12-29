#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* The online library's release function: gives a block back through the session. */
void Wifi_FreeSessionMemory(int kind, void *block, int size) {
    Wifi_FreeBlock(Wifi_GetSession(), block);
}
