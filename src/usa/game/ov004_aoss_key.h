/* Wireless settings. */
#ifndef GAME_OV004_AOSS_KEY_H_
#define GAME_OV004_AOSS_KEY_H_

#include "game/types.h"

typedef struct {
    u8 size;            /* 1: 5 bytes, 2: 13, 3: 16 */
    u8 index;
    u8 key[0x4e];       /* at most 16 bytes are used; Ov004_JoinAossWcm copies all up to here */
    u8 pad50[0x10];     /* only cleared */
} AossWepKey;           /* 0x60 bytes: Ov004_JoinAossNetwork clears them */

extern AossWepKey gOv004_AossWepKey;

#endif
