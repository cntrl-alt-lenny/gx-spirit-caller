/* Wireless settings. */
#ifndef GAME_OV004_AOSS_KEY_H_
#define GAME_OV004_AOSS_KEY_H_

#include "game/types.h"

typedef struct {
    u8 size;            /* 1: 5 bytes, 2: 13, 3: 16 */
    u8 index;
    u8 key[16];         /* the longest key */
    u8 unk12[0x3e];     /* cleared; Ov004_JoinAossWcm copies all up to here, 0x50 bytes */
    u8 pad50[0x10];     /* only cleared */
} AossWepKey;           /* 0x60 bytes: Ov004_JoinAossNetwork clears them */

extern AossWepKey gOv004_AossWepKey;

#endif
