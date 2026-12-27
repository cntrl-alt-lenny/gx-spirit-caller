#ifndef GAME_TOUCH_H_
#define GAME_TOUCH_H_

#include "game/types.h"

/* Each sample shifts the press history left. A set bit records the start of a touch. */
typedef struct {
    int x, y, previousX, previousY;
    int startX, startY, releaseX, releaseY;
    u32 history;
    int rawHeld;
    u32 held : 1, pressed : 1, released : 1, pending : 1, : 28;
} TouchState;                       /* 0x2c bytes */
extern TouchState data_02103c94;

#define RECENT_PRESSES 0x3fffffff   /* last 30 samples */
extern u32 Bits_Count(u32 value);

#endif /* GAME_TOUCH_H_ */
