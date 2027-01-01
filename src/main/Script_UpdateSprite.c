#include "game/script_layers.h"
#include "game/script_objects.h"

/* The value of an operand: word & 0xffff, or a half of a later word, read as mode says. */
#define OPERAND(mode, half) ScriptObject_ReadOperand(&sprite->state, mode, (u16)(half))

/* ..._AT: with its picture and palette addresses moved. */
enum {
    SPRITE_SET = 0x80,
    SPRITE_SET_AT,
    SPRITE_SET_ANIMATED,
    SPRITE_SET_ANIMATED_AT,
    SPRITE_SET_SHARED_ANIMATION,        /* with another sprite's files */
    SPRITE_SET_OFFSETS,
    SPRITE_UNLOAD,
    SPRITE_SET_SCREEN,
    SPRITE_SHOW,
    SPRITE_SET_POSITION,
    SPRITE_MOVE,
    SPRITE_SET_ORDER,
    SPRITE_SET_BLEND,
    SPRITE_SET_HIDE_WHILE_LOADING,
    SPRITE_SET_CELL_PLAYBACK,
    SPRITE_SET_ANIMATION_MASK,
    SPRITE_SET_FRAME,
    SPRITE_SET_FILE = 0x4e,
    SPRITE_SKIP_FOUR_WORDS = 0x6b,
    SPRITE_FILL_PALETTE,
    SPRITE_FADE_PALETTE,
    SPRITE_WAIT_LOAD
};

/* One frame of a sprite: runs its commands until one has to wait, then steps its animations and
 * its move. */
int Script_UpdateSprite(ScriptSprite *sprite) {
    long long offset;                   /* an int here gives other code */
    int stop = 0;
    u32 *start = sprite->state.pc;

    while (!stop && !ScriptObject_RunCommand(&sprite->state)) {
        ScriptVec *pos = &sprite->pos;
        u32 cmd;
        u32 *s = sprite->state.pc;

        cmd = *s;
        switch (COMMAND(cmd)) {
        case SPRITE_SET: {
            ScriptSpriteData *source =
                (ScriptSpriteData *)sprite->state.pc[1] + OPERAND(OPERAND_MODE(cmd), cmd);

            Script_ResetSprite(sprite, source);
            sprite->still.source = source;
            sprite->state.pc += 2;
            break;
        }
        case SPRITE_SET_AT: {
            int i = OPERAND(OPERAND_MODE(cmd), cmd);
            int tileDelta = sprite->state.pc[2], paletteDelta = sprite->state.pc[3];
            ScriptSpriteData *source = (ScriptSpriteData *)sprite->state.pc[1] + i;
            ScriptSpriteData copy = *source;

            if (tileDelta != SCRIPT_KEEP) {
                copy.pictureOffset += tileDelta;
            }
            if (paletteDelta != SCRIPT_KEEP) {
                copy.paletteOffset += paletteDelta;
            }
            Script_ResetSprite(sprite, &copy);
            sprite->still.source = source;
            sprite->state.pc += 4;
            break;
        }
        case SPRITE_SET_ANIMATED: {
            int i = OPERAND(OPERAND_MODE(cmd), cmd);
            ScriptAnimationData *source = (ScriptAnimationData *)sprite->state.pc[1] + i;

            Script_LoadAnimatedSprite(sprite, source, -1);
            sprite->animated.source = source;
            sprite->state.pc += 2;
            break;
        }
        case SPRITE_SET_ANIMATED_AT: {
            int i = OPERAND(OPERAND_MODE(cmd), cmd);
            int tileDelta = sprite->state.pc[2], paletteDelta = sprite->state.pc[3];
            ScriptAnimationData *source = (ScriptAnimationData *)sprite->state.pc[1] + i;
            ScriptAnimationData copy = *source;

            if (tileDelta != SCRIPT_KEEP) {
                copy.pictureOffset += tileDelta;
            }
            if (paletteDelta != SCRIPT_KEEP) {
                copy.paletteOffset += paletteDelta;
            }
            Script_LoadAnimatedSprite(sprite, &copy, -1);
            sprite->animated.source = source;
            sprite->state.pc += 4;
            break;
        }
        case SPRITE_SET_SHARED_ANIMATION: {
            int i = OPERAND(OPERAND_MODE(cmd), cmd);
            ScriptAnimationData *source = (ScriptAnimationData *)sprite->state.pc[1] + i;

            Script_LoadAnimatedSprite(sprite, source, (short)sprite->state.pc[2]);
            sprite->animated.source = source;
            sprite->state.pc += 3;
            break;
        }
        case SPRITE_SET_OFFSETS: {
            int tileDelta = s[1], paletteDelta = s[2];

            if (sprite->isStill) {
                if (tileDelta != SCRIPT_KEEP) {
                    sprite->still.data.pictureOffset =
                        sprite->still.source->pictureOffset + tileDelta;
                }
                if (paletteDelta != SCRIPT_KEEP) {
                    sprite->still.data.paletteOffset =
                        sprite->still.source->paletteOffset + paletteDelta;
                }
            } else {
                if (tileDelta != SCRIPT_KEEP) {
                    sprite->animated.data.pictureOffset =
                        sprite->animated.source->pictureOffset + tileDelta;
                }
                if (paletteDelta != SCRIPT_KEEP) {
                    sprite->animated.data.paletteOffset =
                        sprite->animated.source->paletteOffset + paletteDelta;
                }
            }
            sprite->state.pc += 3;
            break;
        }
        case SPRITE_UNLOAD: {
            if (sprite->loading) {
                ScriptLoadCancel cancel;

                cancel.match = 0;
                cancel.owner = sprite;
                cancel.parts = CANCEL_ALL;
                LoadQueue_CancelParts(&cancel);
            }
            if (sprite->isStill) {
                Script_UnloadSprite(sprite);
            } else {
                Script_UnloadAnimatedSprite(sprite);
            }
            sprite->state.pc++;
            break;
        }
        case SPRITE_SET_SCREEN:
            sprite->screen = OPERAND(OPERAND_MODE(cmd), cmd);
            sprite->state.pc++;
            break;
        case SPRITE_SHOW:
            sprite->visible = (u16)OPERAND(OPERAND_MODE(cmd), cmd);
            sprite->state.pc++;
            break;
        case SPRITE_SET_POSITION:
            pos->x = (short)OPERAND(OPERAND_MODE(cmd), s[1]) << 4;
            pos->y = (short)OPERAND(OPERAND_MODE(sprite->state.pc[0]), sprite->state.pc[1] >> 16)
                     << 4;
            sprite->motion.from = *pos;
            sprite->state.pc += 3;
            break;
        case SPRITE_MOVE:
            if (Script_RunMotionCommand(&sprite->state, &sprite->motion, pos)) {
                stop = 1;
            }
            break;
        case SPRITE_SET_ORDER: {
            int priority = OPERAND(OPERAND_MODE(cmd), s[1]);
            int order = OPERAND(OPERAND_MODE(sprite->state.pc[0]), sprite->state.pc[1] >> 16);

            sprite->priority = priority;
            sprite->order = order;
            sprite->state.pc += 2;
            break;
        }
        case SPRITE_SET_BLEND:
            sprite->blend = (u16)OPERAND(OPERAND_MODE(cmd), cmd);
            sprite->state.pc++;
            break;
        case SPRITE_SET_HIDE_WHILE_LOADING:
            sprite->hideWhileLoading = (u16)OPERAND(OPERAND_MODE(cmd), cmd);
            sprite->state.pc++;
            break;
        case SPRITE_SET_CELL_PLAYBACK: {
            int index = (short)OPERAND(FIRST_MODE(cmd), s[2]);
            int frame = OPERAND(SECOND_MODE(sprite->state.pc[0]), sprite->state.pc[2] >> 16);

            /* the first word after the command: the hold value and the flags */
            Script_SetCellPlayback(sprite, (u16)sprite->state.pc[1],
                (u16)(sprite->state.pc[1] >> 16), index, frame);
            sprite->state.pc += 3;
            break;
        }
        case SPRITE_SET_ANIMATION_MASK: {
            int index = (short)OPERAND(FIRST_MODE(cmd), cmd);
            int on = OPERAND(SECOND_MODE(sprite->state.pc[0]), sprite->state.pc[1]);

            Script_SetAnimationMask(sprite, index, on);
            sprite->state.pc += 2;
            break;
        }
        case SPRITE_SET_FRAME:
            sprite->still.frame = OPERAND(OPERAND_MODE(cmd), cmd);
            sprite->state.pc++;
            break;
        case SPRITE_SET_FILE:
            switch (SECOND_MODE(cmd)) {
            case NAME_IN_COMMAND:
                sprite->still.data.file = (void *)s[1];
                sprite->state.pc += 2;
                break;
            case NAME_FROM_LIST: {
                int i = OPERAND(FIRST_MODE(cmd), cmd);

                sprite->still.data.file = ((void **)sprite->state.pc[1])[i];
                sprite->state.pc += 2;
                break;
            }
            case NAME_FROM_PATHS:
                sprite->still.data.file = Script_GetPath(OPERAND(FIRST_MODE(cmd), cmd));
                sprite->state.pc++;
                break;
            }
            Script_QueueSpriteLoad(sprite);
            break;
        case SPRITE_SKIP_FOUR_WORDS:
            sprite->state.pc = s + 4;
            break;
        case SPRITE_FILL_PALETTE:
            if (sprite->loading) {
                stop = 1;
            } else {
                int paletteOffset = sprite->isStill ? sprite->still.data.paletteOffset
                                                    : sprite->animated.data.paletteOffset;
                int size, red, green, blue;
                void *colours;

                offset = s[1];
                size = s[2] * 2;
                red = OPERAND(OPERAND_MODE(cmd), s[3]);
                green = OPERAND(OPERAND_MODE(sprite->state.pc[0]), sprite->state.pc[3] >> 16);
                blue = OPERAND(OPERAND_MODE(sprite->state.pc[0]), sprite->state.pc[4]);
                colours = Memory_AllocForGroup(size, 4, 0);
                MIi_CpuClear16((u16)(red | (green << 5) | (blue << 10)), colours, size);
                Script_UploadSpritePalette(sprite, colours, paletteOffset + (int)offset, size);
                Memory_FreeBlock(colours);
                sprite->state.pc += 5;
            }
            break;
        case SPRITE_FADE_PALETTE: {
            int amount = OPERAND(FIRST_MODE(cmd), s[1]);
            int frames =
                (short)OPERAND(SECOND_MODE(sprite->state.pc[0]), sprite->state.pc[1] >> 16);

            Script_SetSpritePaletteTransition(sprite, amount, frames);
            sprite->state.pc += 2;
            break;
        }
        case SPRITE_WAIT_LOAD:
            if (sprite->loading) {
                stop = 1;
            } else {
                sprite->state.pc = s + 1;
            }
            break;
        }
        if (sprite->state.pc != start) {
            sprite->state.timer = 0;
        }
    }
    if (sprite->active && !sprite->isStill) {
        Script_TickCellAnimations(sprite);
    }
    if (sprite->active && sprite->motion.active) {
        Script_UpdateMotion(&sprite->state, &sprite->motion, &sprite->pos);
    }
    sprite->state.timer++;
    return 1;
}
