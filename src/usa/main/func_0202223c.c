/* func_0202223c: indexed-read data_02198408[i]. */

extern struct {
    char pad0[0x10b4];
    void *handles[1];
} gScriptShared;

void *func_0202223c(int i) {
    return gScriptShared.handles[i];
}
