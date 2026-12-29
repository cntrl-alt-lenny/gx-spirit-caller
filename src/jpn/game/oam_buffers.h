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
extern unsigned short gNNS_G2dOamManagerBuffer1[128];
extern unsigned short gNNS_G2dOamManagerBuffer2[128];
extern Sprite gNNS_G2dOamManagerBuffers_Oam0[128];
extern unsigned short gNNS_G2dOamManagerBuffers_AffineOwners0[32];
extern Sprite gNNS_G2dOamManagerBuffers_Oam1[128];
extern unsigned short gNNS_G2dOamManagerBuffers_AffineOwners1[32];
extern Sprite gNNS_G2dOamManagerBuffers_Oam2[128];
extern unsigned short gNNS_G2dOamManagerBuffers_AffineOwners2[32];

#endif
