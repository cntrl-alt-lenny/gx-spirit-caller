typedef struct {
    unsigned int w[12];   /* 48 bytes */
} blob48_02023214_t;

extern struct {
    char pad0[0x3478];
    blob48_02023214_t blob;
} gScriptShared;

int Script_SetBillboardMatrix(const blob48_02023214_t *src) {
    gScriptShared.blob = *src;
    return 1;
}
