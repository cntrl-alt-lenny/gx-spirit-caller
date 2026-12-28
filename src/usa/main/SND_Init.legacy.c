#include "../game/sound_mutexes.h"

#include <nitro/os_sync.h>

extern int gSndInitDone;
extern void SND_CommandInit(void);
extern void SND_AlarmInit(void);

void SND_Init(void) {
    if (gSndInitDone != 0) {
        return;
    }
    gSndInitDone = 1;
    OS_InitMutex(&gSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}
