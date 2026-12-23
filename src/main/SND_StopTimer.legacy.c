#include <nitro/snd.h>

extern void SNDi_IncAlarmId(int index);

void SND_StopTimer(int a, int b, unsigned int mask, int d) {
    int i;
    unsigned int bits = mask;
    for (i = 0; i < 8 && bits != 0; i++, bits >>= 1) {
        if (bits & 1) {
            SNDi_IncAlarmId(i);
        }
    }
    PushCommand_impl(13, a, b, mask, d);
}
