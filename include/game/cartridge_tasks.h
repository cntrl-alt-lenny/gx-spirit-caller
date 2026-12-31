#ifndef GAME_CARTRIDGE_TASKS_H_
#define GAME_CARTRIDGE_TASKS_H_

#include <nitro/os_thread.h>

typedef struct CartridgeTask {
    int (*run)(struct CartridgeTask *);
    void (*done)(struct CartridgeTask *);
    int result;
    char pad0c[0x16];
    char unk22, pad23;
} CartridgeTask;     /* InitTaskInfo clears 0x24 bytes */

typedef struct CartridgeTaskThread {
    OSThread thread;
    CartridgeTask *volatile task; /* 0xc0 */
    CartridgeTask lastTask;
} CartridgeTaskThread;

extern CartridgeTaskThread *gCtrdgTaskThread;   /* 0 until the thread exists */
extern CartridgeTask gCtrdgTaskInfo;    /* a task; the thread's stack comes after it */

#endif /* GAME_CARTRIDGE_TASKS_H_ */
