#include "../game/wifi_settings.h"

extern void *Link_AllocMemory(int size, int alignment);
extern void Task_InvokeLocked(void *block);

int Wifi_InitSavedSettingsWithCallbacks(void) {
    return Wifi_InitSavedSettings(Link_AllocMemory, Task_InvokeLocked, 0);
}
