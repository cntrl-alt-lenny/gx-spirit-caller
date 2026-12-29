/* Wireless settings. */
#ifndef GAME_OV004_AOSS_KEY_H_
#define GAME_OV004_AOSS_KEY_H_

#include "game/types.h"

typedef struct {
    u8 size;            /* 1: 5 bytes, 2: 13, 3: 16 */
    u8 index;
} AossWepHeader;

extern AossWepHeader gOv004_AossWepKey;

#endif
