/* func_0206d8f8: validates `a` against several bitfield/state checks
 * (each failing with a distinct negative error code), then dispatches
 * to func_020925a4 or func_020926d0 (both on a->field_68+0xe0)
 * depending on a mix of the 6th argument's bit 2 and a->field_72,
 * before finally calling func_0206d7e0(a,b,c,d,e,dispatch_flag) and
 * returning its result -- with a trailing, result-discarded call to
 * func_02092660(a->field_68+0xe0) squeezed in before the return.
 *
 * legacy (sp2p3) routing: every exit in the .s is a SEPARATE
 * pop{regs} + bx lr (2-step, Style A), not a fused pop{regs,pc}.
 */

typedef struct {
    char pad_00[0x68];
    char *field_68;
    char pad_6c[0x04];
    short field_70;
    signed char field_72;
    signed char field_73;
} Obj_0206d96c_t;

extern int func_0206e430(void);
extern int func_020925a4(void *p);
extern int func_020926d0(void *p);
extern int func_02092660(void *p);
extern int func_0206d7e0(Obj_0206d96c_t *a, char *b, int c, unsigned short d, int e, int flag);

int func_0206d8f8(Obj_0206d96c_t *a, char *b, int c, unsigned short d, int e, int f) {
    int ok;
    int result;
    void *p;
    int flag;
    char *base68;

    if (func_0206e430() != 0) {
        return -0x1c;
    }

    ok = 0;
    if (a != 0) {
        ok = (a->field_70 & 1) != 0;
    }
    if (!ok) {
        return -0x27;
    }

    ok = 1;
    if (a->field_73 == 0) {
        /* ok stays 1 */
    } else if (a->field_73 != 4) {
        ok = 0;
    }
    if (!ok) {
        goto L_250;
    }

    if (!(*(volatile short *) &a->field_70 & 4)) {
        goto L_240;
    }
    if (!(*(volatile short *) &a->field_70 & 8)) {
        goto L_250;
    }

L_240:
    return -0x38;

L_250:
    base68 = a->field_68;

    if (f & 4) {
        goto L_26c;
    }
    if (a->field_72 != 0) {
        goto L_290;
    }

L_26c:
    p = base68 + 0xe0;
    result = func_020925a4(p);
    if (result == 0) {
        return -0x6;
    }
    flag = 0;
    goto L_29c;

L_290:
    p = base68 + 0xe0;
    result = func_020926d0(p);
    flag = 1;

L_29c:
    result = func_0206d7e0(a, b, c, d, e, flag);
    p = base68 + 0xe0;
    func_02092660(p);
    return result;
}
