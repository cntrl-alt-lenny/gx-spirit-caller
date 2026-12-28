#ifndef GAME_MODEL_PALETTE_H_
#define GAME_MODEL_PALETTE_H_

#include "types.h"

typedef struct ModelPalette {
    u16 *colours;                   /* in the model file */
    u32 size;                       /* bytes */
    u32 address;                    /* in video memory, -1 before it has a place */
} ModelPalette;                     /* 0xc bytes */

#endif
