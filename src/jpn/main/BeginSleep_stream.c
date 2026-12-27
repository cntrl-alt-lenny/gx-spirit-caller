/* BeginSleep_stream: sibling of ForceStopStrm -- if a0's bit1 flag is set,
 * mask/unmask via SND_StopTimer(field_44, 0, 1<<field_40, 0) and run
 * a result/dispatch/consume triple. See ForceStopStrm.legacy_sp3.c
 * for the sibling this shape is drawn from. */

#include <nitro/snd.h>

extern void SND_StopTimer(int channels, int capture, unsigned int alarms, int zero2);

typedef struct {
    unsigned char _pad_00[0x24];
    int flags;
    unsigned char _pad_28[0x18];
    int field_40;
    int field_44;
} Obj_02088070_t;

void BeginSleep_stream(Obj_02088070_t *a0) {
    if ((int)(a0->flags << 30) >> 31) {
        int mask = 1 << a0->field_40;
        int result;
        SND_StopTimer(a0->field_44, 0, mask, 0);
        result = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(result);
    }
}
