typedef struct {
    unsigned int w[12];
} blob48_02023244_t;

extern struct {
    char pad0[0x3478];
    blob48_02023244_t blob;
} gScriptShared;

int Script_GetBillboardMatrix(blob48_02023244_t *dst) {
    *dst = gScriptShared.blob;
    return 1;
}
