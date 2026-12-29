#include "../game/wifi_settings.h"

extern void *Link_AllocMemory(int size, int alignment);
extern void Memory_FreeBlock(void *block);

int Wifi_InitSavedSettingsWithCallbacks(void) {
    return Wifi_InitSavedSettings(Link_AllocMemory, Memory_FreeBlock, 0);
}
