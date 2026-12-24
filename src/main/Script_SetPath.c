/* Script_SetPath: data[arg] = b; return 1; */

extern struct {
    char pad0[0x10b4];
    int handles[1];
} gScriptShared;
int Script_SetPath(int idx, int b) {
    gScriptShared.handles[idx] = b;
    return 1;
}
