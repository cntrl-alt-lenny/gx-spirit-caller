/* Script_GetSharedValue: signed s16 lookup table[arg]. */

extern struct {
    char pad0[8];
    short values[32];
} gScriptShared;
int Script_GetSharedValue(int idx) {
    return gScriptShared.values[idx];
}
