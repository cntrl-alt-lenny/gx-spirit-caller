#include "../game/sound_commands.h"
#include "../game/sound_alarms.h"

void SND_AlarmInit(void) {
    int i = 0;
    AlarmHandler *p = gSNDi_AlarmHandlers;

    for (; i < 8; i++) {
        p->handler = 0;
        p->arg = 0;
        p->tag = 0;
        p++;
    }
}
