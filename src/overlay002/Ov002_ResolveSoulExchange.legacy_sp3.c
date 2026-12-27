/* Ov002_ResolveSoulExchange: post via Ov002_AddPlayerEffect(bit0,val0,1,0); bail
 * if a0's bit2 (at offset+4) is set. Bail if Ov002_IsTargetStillThere(a0,0,0)
 * is 0. Otherwise call Ov002_GetTargetSlot(a0,0), split its low/high
 * bytes (low from the raw value, high from the u16-truncated value >>8)
 * and post via func_ov002_021d5a08(a0, lo, hi, val0, 1, bit0).
 */
typedef unsigned short u16;

struct Ov002Self {
    u16 val0;
    u16 bit0 : 1;
    u16 _pad2 : 15;
    u16 _pad4_01 : 2;
    u16 bit2 : 1;
};

extern void Ov002_AddPlayerEffect(int player, u16 val0, int one, int zero);
extern int Ov002_IsTargetStillThere(void *self, int idx, int out);
extern unsigned short Ov002_GetTargetSlot(void *node, int idx);
extern int func_ov002_021d5a08(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);

int Ov002_ResolveSoulExchange(struct Ov002Self *a0) {
    int nodeResult;

    Ov002_AddPlayerEffect(a0->bit0, a0->val0, 1, 0);

    if (a0->bit2) {
        return 0;
    }

    if (Ov002_IsTargetStillThere(a0, 0, 0) == 0) {
        goto return_zero;
    }

    nodeResult = Ov002_GetTargetSlot(a0, 0);
    func_ov002_021d5a08(a0, nodeResult & 0xff, ((u16)nodeResult >> 8) & 0xff,
        a0->val0, 1, a0->bit0);

return_zero:
    return 0;
}
