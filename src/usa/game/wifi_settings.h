#ifndef GAME_WIFI_SETTINGS_H_
#define GAME_WIFI_SETTINGS_H_

typedef void *(*WifiSettingsAlloc)(int size, int alignment);
typedef void (*WifiSettingsFree)(void *block);

int Wifi_InitSavedSettings(WifiSettingsAlloc alloc, WifiSettingsFree finish, int unused2);

#endif
