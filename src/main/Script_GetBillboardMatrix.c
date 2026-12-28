typedef struct ScriptBillboardMatrix {
    int w[12];
} ScriptBillboardMatrix;

extern struct {
    char pad0[0x3478];
    ScriptBillboardMatrix blob;
} gScriptShared;

int Script_GetBillboardMatrix(ScriptBillboardMatrix *dst) {
    *dst = gScriptShared.blob;
    return 1;
}
