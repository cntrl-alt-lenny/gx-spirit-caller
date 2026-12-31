#ifndef GAME_OAM_BUFFERS_H_
#define GAME_OAM_BUFFERS_H_

#include "sprite_cell.h"

/* Each bank has a sprite owner table, the sprites and an affine matrix owner table. */
typedef struct {
    unsigned short spriteOwner[128];
    Sprite sprites[128];
    unsigned short affineOwner[32];
} OamBuffers; /* 0x540 bytes */

extern unsigned short gOamManagerNextId;

extern OamBuffers gNNS_G2dOamManagerBuffers[3];

#endif
