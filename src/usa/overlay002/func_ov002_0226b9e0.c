/* func_ov002_0226b9e0: guarded constant-return. Combined-AND form lets
 * mwcc use a single branchy first cmp + share the trailing `mov #0; bx lr`
 * with the fall-through.
 */

typedef struct {
    char         _pad0[0xd94];
    int          f_d94;
} state_ov002_0226bad0_t;

extern state_ov002_0226bad0_t data_ov002_022d008c;

int func_ov002_0226b9e0(int a, int b) {
    if (a != data_ov002_022d008c.f_d94 && b == 0xb) return 0x800;
    return 0;
}
