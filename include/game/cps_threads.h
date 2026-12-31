#ifndef GAME_CPS_THREADS_H_
#define GAME_CPS_THREADS_H_
#include <nitro/types.h>

#include <nitro/os_thread_queue.h>

extern OSThread gCpsTcpipThread;
extern OSThread gCpsMaintenanceThread;
extern u32 gCpsTcpipThreadStack[0x800 / sizeof(u32)];
extern unsigned char gCpsSslRandomSeeded;

/* The original loads the linker labels at the upper ends of the descending stacks. */
#define CPS_MAINTENANCE_STACK_TOP gCpsTcpipThreadStack
#define CPS_TCPIP_STACK_TOP (&gCpsSslRandomSeeded)

#endif
