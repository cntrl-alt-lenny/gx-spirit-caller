#ifndef GAME_SPRITE_MANAGER_H_
#define GAME_SPRITE_MANAGER_H_

#include "oam_manager.h"

/* Hands out sprite numbers while a frame is being built. */
typedef struct SpriteManager {
    OamManager oam;
    int unk18;
} SpriteManager;                    /* 0x1c bytes */

#endif
