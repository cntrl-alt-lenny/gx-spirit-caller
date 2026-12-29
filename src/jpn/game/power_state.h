#ifndef GAME_POWER_STATE_H_
#define GAME_POWER_STATE_H_

#include <nitro/os_thread.h>

struct PmCallback;

extern int gPmLcdOffFrame;
extern struct PmCallback *gPmWakeCallbackList;
extern unsigned short gPmInitialised;
extern OSMutex gPmiMutex;
extern struct PmCallback *gPmSleepCallbackList;

#endif /* GAME_POWER_STATE_H_ */
