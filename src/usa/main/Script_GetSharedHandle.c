extern struct {
    char pad0[0x10b4];
    void *handles[1];
} gScriptShared;

void *Script_GetSharedHandle(int index) {
    return gScriptShared.handles[index];
}
