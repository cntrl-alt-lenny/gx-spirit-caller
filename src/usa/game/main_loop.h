#ifndef GAME_MAIN_LOOP_H_
#define GAME_MAIN_LOOP_H_

#include "../game/keys.h"
#include "scene.h"

/* Main_Init stores the thread that VBlank_HandleInterrupt wakes each frame.
 * Some functions address gSharedState through this earlier label. */
typedef struct {
    void *thread;
    char pad04[0x304];
    SharedState shared;
} MainLoop;
extern MainLoop gMainThread[];

#define REG_SCANLINE (*(volatile u16 *)0x04000006)
#define RESET_KEYS (KEY_START | KEY_SELECT | KEY_L | KEY_R)

/* This label is eight bytes before gKeys. The reset test reads held at 0x5a. */
typedef struct {
    char pad00[8];
    Keys keys;
} MainLoopKeys;
extern MainLoopKeys data_02104ac4;

#endif /* GAME_MAIN_LOOP_H_ */
