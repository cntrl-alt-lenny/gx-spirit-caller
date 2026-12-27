/* func_020673c4: periodic tick/update handler gated on a "now" value
 * from Gs_GetMilliseconds(a). Returns immediately if a->field_0 == -1.
 * Otherwise decides between 3 mutually-exclusive GsReport_SendServerReport(a,mode)
 * calls (mode 3, 1, or 0) based on elapsed-time deltas against
 * a->field_ac (all unsigned/wraparound-safe subtraction, magic
 * thresholds 10000/60000), with a special case: when the mode-3 path
 * has already recurred 4+ times (a->field_b8>=4), it instead resets
 * the counter and invokes a per-instance callback (a->field_9c) with
 * (5, &data_021016b8, a->field_10c) and returns.
 * After the mode dispatch, a final elapsed-time check against
 * a->field_b0 either returns or calls func_020661b0(a).
 *
 * sp3 routing: clean 3-reg push {r4,r5,lr} + explicit sub sp,#4 in
 * the .s (no r3-spill), fused pop{regs,pc} epilogue -- the 1.2/sp3
 * signature, not the default 2.0/sp1p5 tier. Confirmed empirically: the exact
 * same C compiled under 2.0/sp1p5 produces a spurious r3-spill instead of the
 * original's sub sp,#4 pattern; under 1.2/sp3 it reproduces it.
 */

typedef struct {
    int field_0;
    char pad_04[0x98];
    int (*field_9c)(int, void *, int);
    char pad_a0[0x0c];
    int field_ac;
    int field_b0;
    int field_b4;
    int field_b8;
    char pad_bc[0x50];
    int field_10c;
} Obj_02067438_t;

extern int Gs_GetMilliseconds(void);
extern void GsReport_SendServerReport(Obj_02067438_t *a, int mode);
extern void func_020661b0(Obj_02067438_t *a);
extern int data_021016b8;

void func_020673c4(Obj_02067438_t *a) {
    int now = Gs_GetMilliseconds();

    if (a->field_0 == -1) {
        return;
    }

    if (a->field_b8 <= 0) {
        goto L_174;
    }
    if ((unsigned int) (now - a->field_ac) <= 10000) {
        goto L_174;
    }
    if (a->field_b8 < 4) {
        goto L_158;
    }

    a->field_b8 = 0;
    a->field_9c(5, &data_021016b8, a->field_10c);
    return;

L_158:
    GsReport_SendServerReport(a, 3);
    a->field_b8 += 1;
    goto L_1d4;

L_174:
    if (a->field_b4 == 0) {
        goto L_1a4;
    }
    if ((unsigned int) (now - a->field_ac) <= 10000) {
        goto L_1a4;
    }
    GsReport_SendServerReport(a, 1);
    goto L_1d4;

L_1a4:
    if ((unsigned int) (now - a->field_ac) > 60000) {
        goto L_1c8;
    }
    if (a->field_ac == 0) {
        goto L_1c8;
    }
    if ((unsigned int) now >= (unsigned int) a->field_ac) {
        goto L_1d4;
    }

L_1c8:
    GsReport_SendServerReport(a, 0);

L_1d4:
    if ((unsigned int) (now - a->field_b0) <= 20000) {
        return;
    }

    func_020661b0(a);
}
