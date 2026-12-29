#include "../game/sound_commands.h"
#include "../game/sound_alarms.h"

int SNDi_SetAlarmHandler(int slot, void (*handler)(void *), void *arg) {
    AlarmHandler *entry = &gSNDi_AlarmHandlers[slot];
    entry->handler = handler;
    entry->arg = arg;
    entry->tag++;
    return entry->tag;
}
