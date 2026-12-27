#include <nitro/snd.h>

extern int SNDi_SetAlarmHandler(int slot, void (*handler)(void *), void *c);

void SND_SetupAlarm(int slot, int delay, int interval, void (*a3)(void *), void *a4) {
    int r = SNDi_SetAlarmHandler(slot, a3, a4);
    PushCommand_impl(18, slot, delay, interval, r);
}
