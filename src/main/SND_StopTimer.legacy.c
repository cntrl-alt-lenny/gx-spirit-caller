#include <nitro/snd.h>

extern void SNDi_IncAlarmId(int slot);

void SND_StopTimer(int channels, int capture, unsigned int alarms, int d) {
    int i;
    unsigned int bits = alarms;

    for (i = 0; i < 8 && bits != 0; i++, bits >>= 1) {
        if (bits & 1) {
            SNDi_IncAlarmId(i);
        }
    }
    PushCommand_impl(13, channels, capture, alarms, d);
}
