#include "game/script_layers.h"
#include "game/script_objects.h"

/* The value of an operand: word & 0xffff, or a half of a later word, read as mode says. */
#define OPERAND(mode, half) ScriptObject_ReadOperand(&background->state, mode, (u16)(half))

enum {
    BACKGROUND_SET = 0x70,
    BACKGROUND_SET_AT,          /* with its tile and palette addresses moved */
    BACKGROUND_SET_OFFSETS,
    BACKGROUND_UNLOAD,
    BACKGROUND_SET_LAYER,
    BACKGROUND_SHOW,
    BACKGROUND_SET_POSITION,
    BACKGROUND_MOVE,
    BACKGROUND_SET_PRIORITY,
    BACKGROUND_SET_FILE = 0x4e,
    BACKGROUND_SKIP_FOUR_WORDS = 0x6b,
    BACKGROUND_FILL_PALETTE,
    BACKGROUND_FADE_PALETTE,
    BACKGROUND_WAIT_LOAD
};

/* One frame of a background: runs its commands until one has to wait, then steps its move. */
int Script_UpdateBackground(ScriptBackground *background) {
    int offset, paletteOffset;
    u32 *start;
    ScriptBackgroundData *source;
    ScriptMotion *motion;
    int stop;

    start = background->state.pc;
    stop = 0;
    while (!stop && !ScriptObject_RunCommand(&background->state)) {
        ScriptVec *pos;
        u32 cmd;
        int idx;

        motion = &background->motion;
        pos = &background->pos;
        cmd = *background->state.pc;
        switch (COMMAND(cmd)) {
        case BACKGROUND_SET: {
            idx = OPERAND(OPERAND_MODE(cmd), cmd);
            source = (ScriptBackgroundData *)background->state.pc[1] + idx;
            Script_ResetBackground(background, source);
            background->source = source;
            background->state.pc += 2;
            break;
        }
        case BACKGROUND_SET_AT: {
            ScriptBackgroundData copy;
            int tileDelta, paletteDelta;

            idx = OPERAND(OPERAND_MODE(cmd), cmd);
            tileDelta = background->state.pc[2];
            paletteDelta = background->state.pc[3];
            source = (ScriptBackgroundData *)background->state.pc[1] + idx;
            copy = *source;
            if (tileDelta != SCRIPT_KEEP) {
                copy.tileOffset += tileDelta;
            }
            if (paletteDelta != SCRIPT_KEEP) {
                copy.paletteOffset += paletteDelta;
            }
            Script_ResetBackground(background, &copy);
            background->source = source;
            background->state.pc += 4;
            break;
        }
        case BACKGROUND_SET_OFFSETS: {
            int tileDelta = background->state.pc[1], paletteDelta = background->state.pc[2];

            if (tileDelta != SCRIPT_KEEP) {
                background->data.tileOffset = background->source->tileOffset + tileDelta;
            }
            if (paletteDelta != SCRIPT_KEEP) {
                background->data.paletteOffset =
                    background->source->paletteOffset + paletteDelta;
            }
            background->state.pc += 3;
            break;
        }
        case BACKGROUND_UNLOAD:
            if (background->loading) {
                ScriptLoadCancel cancel;

                cancel.match = 0;
                cancel.owner = background;
                cancel.parts = CANCEL_ALL;
                LoadQueue_CancelParts(&cancel);
            }
            Script_UnloadBackground(background);
            background->state.pc++;
            break;
        case BACKGROUND_SET_LAYER:
            background->layer = OPERAND(OPERAND_MODE(cmd), cmd);
            background->state.pc++;
            break;
        case BACKGROUND_SHOW:
            background->visible = (u16)OPERAND(OPERAND_MODE(cmd), cmd);
            Script_UpdateBackgroundPlanes(background);
            background->state.pc++;
            break;
        case BACKGROUND_SET_POSITION:
            pos->x = (short)OPERAND(OPERAND_MODE(cmd), background->state.pc[1]) << 4;
            pos->y = (short)OPERAND(OPERAND_MODE(background->state.pc[0]),
                                    background->state.pc[1] >> 16) << 4;
            motion->from = *pos;
            background->state.pc += 3;
            break;
        case BACKGROUND_MOVE:
            if (Script_RunMotionCommand(&background->state, motion, pos)) {
                stop = 1;
            }
            break;
        case BACKGROUND_SET_PRIORITY:
            background->priority = OPERAND(OPERAND_MODE(cmd), cmd);
            Script_SetBackgroundPriority(background);
            background->state.pc++;
            break;
        case BACKGROUND_SET_FILE:
            switch (SECOND_MODE(cmd)) {
            case NAME_IN_COMMAND:
                background->data.file = (void *)background->state.pc[1];
                background->state.pc += 2;
                break;
            case NAME_FROM_LIST:
                idx = OPERAND(FIRST_MODE(cmd), cmd);
                background->data.file = ((void **)background->state.pc[1])[idx];
                background->state.pc += 2;
                break;
            case NAME_FROM_PATHS:
                idx = OPERAND(FIRST_MODE(cmd), cmd);
                background->data.file = Script_GetPath(idx);
                background->state.pc++;
                break;
            }
            Script_QueueBackgroundLoad(background);
            break;
        case BACKGROUND_SKIP_FOUR_WORDS:
            background->state.pc += 4;
            break;
        case BACKGROUND_FILL_PALETTE:
            if (background->loading) {
                stop = 1;
            } else {
                int red, green, blue;
                void *buf;
                int size;

                paletteOffset = background->data.paletteOffset;
                offset = background->state.pc[1];
                size = *(int *)&background->state.pc[2];
                red = OPERAND(OPERAND_MODE(cmd), background->state.pc[3]);
                green = OPERAND(OPERAND_MODE(background->state.pc[0]),
                                background->state.pc[3] >> 16);
                blue = OPERAND(OPERAND_MODE(background->state.pc[0]), background->state.pc[4]);
                buf = Memory_AllocForGroup(size, 4, 0);
                MIi_CpuClear16((u16)(red | green << 5 | blue << 10), buf, size);
                Script_UploadBackgroundPalette(background, buf, paletteOffset + offset, size);
                Memory_FreeBlock(buf);
                background->state.pc += 5;
            }
            break;
        case BACKGROUND_FADE_PALETTE: {
            int amount = OPERAND(FIRST_MODE(cmd), background->state.pc[1]);

            /* idx: here the frames of the transition */
            idx = OPERAND(SECOND_MODE(background->state.pc[0]), background->state.pc[1] >> 16);
            Script_SetBackgroundPaletteTransition(background, amount, (short)idx);
            background->state.pc += 2;
            break;
        }
        case BACKGROUND_WAIT_LOAD:
            if (background->loading) {
                stop = 1;
            } else {
                background->state.pc++;
            }
            break;
        }
        if (background->state.pc != start) {
            background->state.timer = 0;
        }
    }
    if (background->active && background->motion.active) {
        Script_UpdateMotion(&background->state, &background->motion, &background->pos);
    }
    background->state.timer++;
    return 1;
}
