typedef struct ScriptBillboardMatrix {
    int w[12];   /* 48 bytes */
} ScriptBillboardMatrix;

extern struct {
    char pad0[0x3478];
    ScriptBillboardMatrix blob;
} gScriptShared;

int Script_SetBillboardMatrix(const ScriptBillboardMatrix *src) {
    gScriptShared.blob = *src;
    return 1;
}
