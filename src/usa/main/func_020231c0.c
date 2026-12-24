/* func_020231c0: 48-byte struct copy from src (arg0) into global. Uses
 * 3 ldmia!/stmia! pairs of 4 words each. Returns 1.
 */

typedef struct {
    unsigned int w[12];   /* 48 bytes */
} blob48_02023214_t;

extern struct {
    char pad0[0x3478];
    blob48_02023214_t blob;
} gScriptShared;

int func_020231c0(const blob48_02023214_t *src) {
    gScriptShared.blob = *src;
    return 1;
}
