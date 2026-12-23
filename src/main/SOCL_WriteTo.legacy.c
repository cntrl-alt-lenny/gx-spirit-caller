/* SOCL_WriteTo: validates `a` against several bitfield/state checks
 * (each failing with a distinct negative error code), then dispatches
 * to OS_TryLockMutex or OS_LockMutex (both on a->field_68+0xe0)
 * depending on a mix of the 6th argument's bit 2 and a->field_72,
 * before finally calling SOCLi_WriteBuffer(a,b,c,d,e,dispatch_flag) and
 * returning its result -- with a trailing, result-discarded call to
 * OS_UnlockMutex(a->field_68+0xe0) squeezed in before the return.
 *
 * legacy (sp2p3) routing: every exit in the .s is a SEPARATE
 * pop{regs} + bx lr (2-step, Style A), not a fused pop{regs,pc}.
 *
 * .L_240 and .L_250/.L_26c are each reached from two independent
 * origins in the disassembly -- transcribed with goto (C-55)
 * mirroring the CFG directly rather than reconstructed nesting.
 * The f&4 / field_72 dispatch also needed exact branch-polarity
 * matching (C-55): the fallthrough block is OS_TryLockMutex, not
 * OS_LockMutex -- a combined `(f&4)||(field_72==0)` if/goto produces
 * the opposite layout. field_70 is read twice in two adjacent ifs
 * (C-51 style, `&4` then `&8`); mwcc CSEs a plain double read into one
 * load, so the volatile cast forces the original's two separate
 * ldrsh instructions. a->field_68+0xe0 is likewise recomputed at
 * each of its 3 use sites rather than cached in one `p`.
 */

typedef struct {
    char pad_00[0x68];
    char *field_68;
    char pad_6c[0x04];
    short field_70;
    signed char field_72;
    signed char field_73;
} Obj_0206d96c_t;

extern int SOCL_SocketIsInvalid(void);
extern int OS_TryLockMutex(void *p);
extern int OS_LockMutex(void *p);
extern int OS_UnlockMutex(void *p);
extern int SOCLi_WriteBuffer(Obj_0206d96c_t *a, char *b, int c, unsigned short d, int e, int flag);

int SOCL_WriteTo(Obj_0206d96c_t *a, char *b, int c, unsigned short d, int e, int f) {
    int ok;
    int result;
    void *p;
    int flag;
    char *base68;

    if (SOCL_SocketIsInvalid() != 0) {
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
    result = OS_TryLockMutex(p);
    if (result == 0) {
        return -0x6;
    }
    flag = 0;
    goto L_29c;

L_290:
    p = base68 + 0xe0;
    result = OS_LockMutex(p);
    flag = 1;

L_29c:
    result = SOCLi_WriteBuffer(a, b, c, d, e, flag);
    p = base68 + 0xe0;
    OS_UnlockMutex(p);
    return result;
}
