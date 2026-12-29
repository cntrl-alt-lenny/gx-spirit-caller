#include "../game/script_objects.h"

extern int Script_ResetSprite(ScriptSprite *sprite, ScriptSpriteData *data);
extern int Script_QueueSpriteLoad(ScriptSprite *sprite);
extern int Script_LoadAnimatedSprite(ScriptSprite *sprite, ScriptAnimationData *data, int source);
extern int Script_TickCellAnimations(ScriptSprite *sprite);
extern int Script_SetCellPlayback(ScriptSprite *sprite, int paused, int playbackFlags, int index,
    int startFrame);
extern int Script_SetAnimationMask(ScriptSprite *sprite, int index, int on);
extern int Script_UploadSpritePalette(ScriptSprite *sprite, void *a, int b, int c);
extern int Script_SetSpritePaletteTransition(ScriptSprite *sprite, int amount, int duration);

int Script_UpdateSprite(ScriptSprite *sprite) {
    long long offset;
    int stop = 0;
    u32 *start = sprite->state.pc;
    while (!stop && !ScriptObject_RunCommand(&sprite->state)) {
        ScriptVec *pos = &sprite->pos;
        u32 cmd;
        u32 *s = sprite->state.pc;

        cmd = *s;
        switch (COMMAND(cmd)) {
            case 0x80: {
                ScriptSpriteData *a = (ScriptSpriteData *)sprite->state.pc[1] + ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);

                Script_ResetSprite(sprite, a);
                sprite->still.source = a;
                sprite->state.pc += 2;
                break;
            }
            case 0x81: {
                int i = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
                int tileDelta = sprite->state.pc[2], paletteDelta = sprite->state.pc[3];
                ScriptSpriteData *a = (ScriptSpriteData *)sprite->state.pc[1] + i;
                ScriptSpriteData copy = *a;

                if (tileDelta != SCRIPT_KEEP) {
                    copy.pictureOffset += tileDelta;
                }
                if (paletteDelta != SCRIPT_KEEP) {
                    copy.paletteOffset += paletteDelta;
                }
                Script_ResetSprite(sprite, &copy);
                sprite->still.source = a;
                sprite->state.pc += 4;
                break;
            }
            case 0x82: {
                int i = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
                ScriptAnimationData *a = (ScriptAnimationData *)sprite->state.pc[1] + i;

                Script_LoadAnimatedSprite(sprite, a, -1);
                sprite->animated.source = a;
                sprite->state.pc += 2;
                break;
            }
            case 0x83: {
                int i = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
                int tileDelta = sprite->state.pc[2], paletteDelta = sprite->state.pc[3];
                ScriptAnimationData *a = (ScriptAnimationData *)sprite->state.pc[1] + i;
                ScriptAnimationData copy = *a;

                if (tileDelta != SCRIPT_KEEP) {
                    copy.pictureOffset += tileDelta;
                }
                if (paletteDelta != SCRIPT_KEEP) {
                    copy.paletteOffset += paletteDelta;
                }
                Script_LoadAnimatedSprite(sprite, &copy, -1);
                sprite->animated.source = a;
                sprite->state.pc += 4;
                break;
            }
            case 0x84: {
                int i = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
                ScriptAnimationData *a = (ScriptAnimationData *)sprite->state.pc[1] + i;

                Script_LoadAnimatedSprite(sprite, a, (short)sprite->state.pc[2]);
                sprite->animated.source = a;
                sprite->state.pc += 3;
                break;
            }
            case 0x85: {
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
            case 0x86: {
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
        case 0x87:
            sprite->screen = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
            sprite->state.pc++;
            break;
        case 0x88:
            sprite->visible = (u16)ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
            sprite->state.pc++;
            break;
        case 0x89:
            pos->x = (short)ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)s[1]) << 4;
            pos->y = (short)ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(sprite->state.pc[0]),
                (u16)(sprite->state.pc[1] >> 16)) << 4;
            sprite->motion.from = *pos;
            sprite->state.pc += 3;
            break;
        case 0x8a:
            if (Script_RunMotionCommand(&sprite->state,
                &sprite->motion, pos)) {
                stop = 1;
            }
            break;
            case 0x8b: {
                int a = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)s[1]);
                int b = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(sprite->state.pc[0]),
                    (u16)(sprite->state.pc[1] >> 16));
                sprite->priority = a;
                sprite->order = b;
                sprite->state.pc += 2;
                break;
            }
        case 0x8c:
            sprite->blend = (u16)ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
            sprite->state.pc++;
            break;
        case 0x8d:
            sprite->hideWhileLoading = (u16)ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
            sprite->state.pc++;
            break;
            case 0x8e: {
                int a = (short)ScriptObject_ReadOperand(&sprite->state, FIRST_MODE(cmd), (u16)s[2]);
                int b = ScriptObject_ReadOperand(&sprite->state, SECOND_MODE(sprite->state.pc[0]), (u16)(sprite->state.pc[2] >>
                    16));
                Script_SetCellPlayback(sprite, (u16)sprite->state.pc[1], (u16)(sprite->state.pc[1] >> 16), a, b);
                sprite->state.pc += 3;
                break;
            }
            case 0x8f: {
                int a = (short)ScriptObject_ReadOperand(&sprite->state, FIRST_MODE(cmd), (u16)cmd);
                int b = ScriptObject_ReadOperand(&sprite->state, SECOND_MODE(sprite->state.pc[0]), (u16)sprite->state.pc[1]);

                Script_SetAnimationMask(sprite, a, b);
                sprite->state.pc += 2;
                break;
            }
        case 0x90:
            sprite->still.frame = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)cmd);
            sprite->state.pc++;
            break;
        case 0x4e:
            switch (SECOND_MODE(cmd)) {
            case 0:
                sprite->still.data.file = (void *)s[1];
                sprite->state.pc += 2;
                break;
                case 1: {
                    int i = ScriptObject_ReadOperand(&sprite->state, FIRST_MODE(cmd), (u16)cmd);

                    sprite->still.data.file = ((void **)sprite->state.pc[1])[i];
                    sprite->state.pc += 2;
                    break;
                }
            case 2:
                sprite->still.data.file = Script_GetSharedHandle(ScriptObject_ReadOperand(&sprite->state, FIRST_MODE(cmd), (u16)cmd));
                sprite->state.pc++;
                break;
            }
            Script_QueueSpriteLoad(sprite);
            break;
        case 0x6b:
            sprite->state.pc = s + 4;
            break;
        case 0x6c:
            if (sprite->loading) {
                stop = 1;
            } else {
                int y = sprite->isStill ? sprite->still.data.paletteOffset : sprite->animated.data.paletteOffset;

                offset = s[1];
                int size = s[2] * 2;
                int a = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(cmd), (u16)s[3]);
                int b = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(sprite->state.pc[0]),
                    (u16)(sprite->state.pc[3] >> 16));
                int c = ScriptObject_ReadOperand(&sprite->state, OPERAND_MODE(sprite->state.pc[0]), (u16)sprite->state.pc[4]);
                void *p = Memory_AllocForGroup(size, 4, 0);

                MIi_CpuClear16((u16)(a | (b << 5) | (c << 10)), p, size);
                Script_UploadSpritePalette(sprite, p, y + (int)offset, size);
                Memory_FreeBlock(p);
                sprite->state.pc += 5;
            }
            break;
            case 0x6d: {
                int a = ScriptObject_ReadOperand(&sprite->state, FIRST_MODE(cmd), (u16)s[1]);
                int b = (short)ScriptObject_ReadOperand(&sprite->state, SECOND_MODE(sprite->state.pc[0]),
                    (u16)(sprite->state.pc[1] >> 16));
                Script_SetSpritePaletteTransition(sprite, a, b);
                sprite->state.pc += 2;
                break;
            }
        case 0x6e:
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
        Script_UpdateMotion(&sprite->state, &sprite->motion,
            &sprite->pos);
    }
    sprite->state.timer++;
    return 1;
}
