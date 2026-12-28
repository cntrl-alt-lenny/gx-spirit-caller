typedef void *(*alloc_02033054_t)(int size, int align);
typedef void (*finish_02033054_t)(void *p);

extern int Dwc_InitLibrary(void *self);
extern int gWifiUserInfoStatus;

int Wifi_InitSavedSettings(alloc_02033054_t alloc, finish_02033054_t finish, int unused2) {
    void *p = alloc(0x700, 0x20);
    int x;
    if (p == 0) return -1;
    x = Dwc_InitLibrary(p);
    gWifiUserInfoStatus = x;
    finish(p);
    return x;
}
