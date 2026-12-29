#ifndef GAME_OV002_SPRITE_EFFECT_H_
#define GAME_OV002_SPRITE_EFFECT_H_

#include "game/types.h"

typedef struct {
    const u32 *resource;          /* script passed to Script_Open */
    int count;                    /* initialise the first count model objects */
} SpriteEffectDefinition;

extern SpriteEffectDefinition gOv002_SpriteEffectDefinitions[];

#endif
