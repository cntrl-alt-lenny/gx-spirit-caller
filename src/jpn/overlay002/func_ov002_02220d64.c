/* func_ov002_02220d64: gate on Ov002_GoesToGraveByOwnerAndKind(bit0,1). Bail if
 * a0->count (byte at offset+7) is 0. Otherwise call
 * Ov002_GetTargetCopy(a0, count-1), then Ov002_FindCard(void); if
 * that result's high byte (u16-truncated >>8) is 15, call
 * Ov002_QueueMoveCopyRemovedToGrave(lowByte, defResult). Finally decrement
 * a0->count and store it back.
 */
typedef unsigned short u16;

struct SA0 {
    char _pad0[2];
    u16 bit0 : 1;
    u16 _pad2_rest : 15;
    char _pad4[2];
    u16 _pad6_lo : 8;
    u16 count : 8;
};

extern int Ov002_GoesToGraveByOwnerAndKind(int bit0, int k);
extern int Ov002_GetTargetCopy(void *self, int idx);
extern int Ov002_FindCard(unsigned int);
extern void Ov002_QueueMoveCopyRemovedToGrave(int lowByte, int defResult);

int func_ov002_02220d64(struct SA0 *a0) {
    int defResult;
    int callResult;
    int highByte;

    if (Ov002_GoesToGraveByOwnerAndKind(a0->bit0, 1) == 0) {
        return 0;
    }
    if (a0->count == 0) {
        goto return_zero;
    }

    defResult = Ov002_GetTargetCopy(a0, a0->count - 1);
    callResult = Ov002_FindCard(defResult);
    highByte = ((u16)callResult >> 8) & 0xff;
    if (highByte == 15) {
        Ov002_QueueMoveCopyRemovedToGrave(callResult & 0xff, defResult);
    }

    a0->count--;
    return 0x80;

return_zero:
    return 0;
}
