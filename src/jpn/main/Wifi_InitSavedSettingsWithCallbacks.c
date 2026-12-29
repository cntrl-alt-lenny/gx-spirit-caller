#include "../game/memory.h"
#include "../game/wifi_link.h"
#include "../game/wifi_settings.h"

int Wifi_InitSavedSettingsWithCallbacks(void) {
    return Wifi_InitSavedSettings(Link_AllocMemory, Memory_FreeBlock, 0);
}
