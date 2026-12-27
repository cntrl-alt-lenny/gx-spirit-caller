typedef void (*Callback)(void *, void *, int);
extern char *data_0219d910;
extern void *data_0219d91c;
extern char data_020feaa0[], data_020fe978[], data_020fea2c[], data_020feab0[];
extern void DwcHttp_CleanupRequest(void *self);
extern void DwcAuth_FreeResources(void);

void DwcNetCheck_FreeResources(void) {
    Callback cb = *(Callback *)(data_0219d910 + 0x110c);
    if (data_0219d91c != 0) {
        DwcHttp_CleanupRequest(data_0219d91c);
        cb(data_020feaa0, data_0219d91c, 0);
        data_0219d91c = 0;
    }
    DwcAuth_FreeResources();
    if (data_0219d910 == 0) return;
    if (*(void **)(data_0219d910 + 0x1114) != 0) {
        cb(data_020fe978, *(void **)(data_0219d910 + 0x1114), 0);
        *(void **)(data_0219d910 + 0x1114) = 0;
    }
    if (*(void **)(data_0219d910 + 0x1118) != 0) {
        cb(data_020fea2c, *(void **)(data_0219d910 + 0x1118), 0);
        *(void **)(data_0219d910 + 0x1118) = 0;
    }
    cb(data_020feab0, data_0219d910, 0);
    data_0219d910 = 0;
}
