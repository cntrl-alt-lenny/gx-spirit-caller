/* func_020231f0: 48-byte struct copy from data_0219a7cc into arg0.
 * Reverse direction of func_020231c0 (clone-twin).
 */

typedef struct {
    unsigned int w[12];
} blob48_02023244_t;

extern struct {
    char pad0[0x3478];
    blob48_02023244_t blob;
} data_02197354;

int func_020231f0(blob48_02023244_t *dst) {
    *dst = data_02197354.blob;
    return 1;
}
