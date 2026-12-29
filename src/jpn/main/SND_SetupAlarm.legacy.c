#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SND_SetupAlarm(int slot, int delay, int interval, void (*handler)(void *), void *arg) {
    int generation = SNDi_SetAlarmHandler(slot, handler, arg);
    PushCommand_impl(18, slot, delay, interval, generation);
}
