/* game/ov023_core.h: overlay 23, which asks for the player's name.
 *
 * The Wi-Fi scene of overlay 4 starts it, and it returns there. The screen itself is the keyboard
 * of overlay 5, which is loaded at the same time. */
#ifndef GAME_OV023_CORE_H_
#define GAME_OV023_CORE_H_

#include "../game/card_files.h"
#include "scene2d.h"

/* The scene: which step runs. */
typedef struct {
    int step;
    int unk4;                       /* cleared after each step, not used */
} NameEntry;
typedef int (*Ov023Step)(void);     /* returns 1 when the step is finished */

typedef struct {
    Ov023Step steps[4];    /* Three callbacks and a null terminator. */
    u32 pad[4];
} NameEntrySteps;
extern NameEntrySteps gOv023_NameEntrySteps;
extern NameEntry gOv023_NameEntry;
extern CardFiles gOv023_GameText;       /* the loaded texts of the game */

#endif /* GAME_OV023_CORE_H_ */
