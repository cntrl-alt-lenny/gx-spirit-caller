#include "../game/sound_commands.h"
#include "../game/sound_alarms.h"

void SNDi_IncAlarmId(int slot) {
    unsigned char *tag = &gSNDi_AlarmHandlers[slot].tag;

    *tag = (unsigned char)(*tag + 1);
}
