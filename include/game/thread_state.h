#ifndef GAME_THREAD_STATE_H_
#define GAME_THREAD_STATE_H_

#include <nitro/os_thread.h>     /* also declares gOsThreadInfo */

extern OSThread **gOsCurrentThreadPtr;
extern void (*gOsSwitchThreadCallback)(OSThread *, OSThread *);
extern OSThread gOsIdleThread;

#endif /* GAME_THREAD_STATE_H_ */
