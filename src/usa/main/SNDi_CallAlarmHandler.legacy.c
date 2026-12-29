#include "../game/sound_commands.h"
#include "../game/sound_alarms.h"

void SNDi_CallAlarmHandler(int code) {
    AlarmHandler *e = &gSNDi_AlarmHandlers[code & 0xff];

    if (((code >> 8) & 0xff) != e->tag) {
        return;
    }
    if (e->handler == 0) {
        return;
    }
    e->handler(e->arg);
}
