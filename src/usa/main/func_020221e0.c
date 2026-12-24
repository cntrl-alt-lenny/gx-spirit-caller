/* Script_SetSharedValue: u16 store at index — `data[arg] = b; return 1`. */

extern struct {
    char pad0[8];
    unsigned short values[32];
} gScriptShared;
int Script_SetSharedValue(unsigned int idx, unsigned int v) {
    gScriptShared.values[idx] = (unsigned short)v;
    return 1;
}
