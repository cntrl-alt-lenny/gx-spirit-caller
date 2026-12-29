#include "../game/sound_player_data.h"
#include "../game/sound_commands.h"
#include "../game/sound_mutexes.h"

#include <nitro/os_sync.h>

void SND_Init(void) {
    if (gSndInitDone != 0) {
        return;
    }
    gSndInitDone = 1;
    OS_InitMutex(&gSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}
