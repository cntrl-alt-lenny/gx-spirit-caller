/* func_0203eefc: acquire a handle + poll a state value; if the state is
 * inactive bail out early; otherwise conditionally refresh a cached
 * field, tick a global, and on a specific state value flag a slot in a
 * side table before returning a state-derived status code. */

extern void *DwcAp_GetWorkBlock(int sel);
extern int DwcNetCheck_GetStatus(void);
extern int func_0203c814(int a0);
extern int func_020431f4(void);
extern void DwcNetCheck_FreeResources(void);

struct S0203eefc_A0 {
    unsigned char _pad_00[0xd0d];
    unsigned char f_d0d;   /* +0xd0d */
    unsigned char _pad_d0e[0xd13 - 0xd0e];
    unsigned char f_d13;   /* +0xd13 */
};

struct S0203eefc_Handle {
    unsigned char _pad_00[0x10];
    int f_10;             /* +0x10 */
    unsigned char _pad_14[0x15 - 0x14];
    unsigned char f_15;   /* +0x15 */
};

int func_0203eefc(struct S0203eefc_A0 *a0) {
    struct S0203eefc_Handle *handle;
    int state;

    handle = (struct S0203eefc_Handle *)DwcAp_GetWorkBlock(1);
    state = DwcNetCheck_GetStatus();
    if (state != 0) {
        if (handle->f_15 == func_0203c814(a0->f_d0d)) {
            handle->f_10 = func_020431f4();
        }

        DwcNetCheck_FreeResources();
        if (state == 0xb) {
            return 0xf;
        }

        *((unsigned char *)a0 + (a0->f_d13 << 2) + 0x444) = 1;
        return 0xb;
    }
    return 0xe;
}
