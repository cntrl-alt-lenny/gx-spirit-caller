/* func_ov002_022632b8: for i=0,1, id=player^i; if Ov002_GetSlotEffectValue(id,11,
 * arg1) > 0, arg-pack (bit31=id&1, |0x4e0000|0xa000000|u16(arg1)) to
 * func_ov002_021e2fc4 with u16(result), then Ov002_QueueRemoveSlotEffect(id,11,
 * arg1,0), return 0. If neither i matches, return 1. */
extern int Ov002_GetSlotEffectValue(int arg0, int arg1, int arg2);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);

int func_ov002_022632b8(int player, int arg1) {
    int i;

    for (i = 0; i < 2; i++) {
        int id = player ^ i;
        int result = Ov002_GetSlotEffectValue(id, 11, arg1);
        if (result > 0) {
            unsigned int packed = ((unsigned)(id << 31) & 0x80000000u) | 0x4e0000 | 0xa000000 | (unsigned short)arg1;
            func_ov002_021e2fc4(packed, (unsigned short)result, 0);
            Ov002_QueueRemoveSlotEffect(id, 11, arg1, 0);
            return 0;
        }
    }
    return 1;
}
