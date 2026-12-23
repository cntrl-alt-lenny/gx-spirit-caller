/* ForceStopStrm: if a0's bit1 flag is set, run a small teardown sequence
 * (unmask/mask helper, two address-of calls, clear bit1, then a
 * result/dispatch/consume triple) before unconditionally calling
 * ShutdownStrm(a0). */

#include <nitro/snd.h>

extern void SND_StopTimer(void *field44, int zero1, int mask, int zero2);
extern void func_0209a718(void *p);
extern void func_0209a700(void *p);
extern void ShutdownStrm(void *a0);

typedef struct {
    unsigned char _pad_00[0x24];
    int flags;
    unsigned char _pad_28[0x18];
    int field_40;
    void *field_44;
} Obj_020881b0_t;

void ForceStopStrm(Obj_020881b0_t *a0) {
    if ((int)(a0->flags << 30) >> 31) {
        int mask = 1 << a0->field_40;
        int result;
        SND_StopTimer(a0->field_44, 0, mask, 0);
        func_0209a718((char *)a0 + 0x8);
        func_0209a700((char *)a0 + 0x14);
        a0->flags &= ~2;
        result = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(result);
    }
    ShutdownStrm(a0);
}
