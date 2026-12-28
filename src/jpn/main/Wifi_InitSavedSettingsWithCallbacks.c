extern int Wifi_InitSavedSettings(void *(*alloc)(int a, int b, int _unused, int d), void (*finish)(void *p),
        int c);
extern void *Link_AllocMemory(int a, int b, int _unused, int d);
extern void Task_InvokeLocked(void *block);

int Wifi_InitSavedSettingsWithCallbacks(void) {
    int (*invoke)(void *(*a)(int a, int b, int _unused, int d), void (*b)(void *p), int c) = Wifi_InitSavedSettings;
    return invoke(Link_AllocMemory, Task_InvokeLocked, 0);
}
