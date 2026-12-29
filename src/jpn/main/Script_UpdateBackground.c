#include "../game/script_objects.h"

extern int Script_ResetBackground(ScriptBackground *background, ScriptBackgroundData *data);
extern int Script_QueueBackgroundLoad(ScriptBackground *background);
extern int Script_UpdateBackgroundPlanes(ScriptBackground *background);
extern int Script_SetBackgroundPriority(ScriptBackground *o);
extern int Script_UploadBackgroundPalette(ScriptBackground *background, void *colours, int offset,
    int size);
extern int Script_SetBackgroundPaletteTransition(ScriptBackground *background, int amount, int duration);

int Script_UpdateBackground(ScriptBackground *background) {
    int offset, y;
    u32 *initial;
    ScriptBackgroundData *saved;
    ScriptMotion *state;
    int stop;

    initial = background->state.pc;
    stop = 0;
    while (!stop && !ScriptObject_RunCommand(&background->state)) {
        state = &background->motion;
        ScriptVec *pos = &background->pos;
        u32 cmd = *background->state.pc;
        int idx;

        switch (COMMAND(cmd)) {
            case 0x70: {
                ScriptBackgroundData *r;

                idx = ScriptObject_ReadOperand(&background->state, OPERAND_MODE(cmd), (u16)cmd);
                r = (ScriptBackgroundData *)background->state.pc[1] + idx;
                Script_ResetBackground(background, r);
                background->source = r;
                background->state.pc += 2;
                break;
            }
            case 0x71: {
                ScriptBackgroundData copy;
                int tileDelta, paletteDelta;

                idx = ScriptObject_ReadOperand(&background->state, OPERAND_MODE(cmd), (u16)cmd);
                tileDelta = background->state.pc[2];
                paletteDelta = background->state.pc[3];
                saved = (ScriptBackgroundData *)background->state.pc[1] + idx;
                copy = *saved;
                if (tileDelta != SCRIPT_KEEP) {
                    copy.tileOffset += tileDelta;
                }
                if (paletteDelta != SCRIPT_KEEP) {
                    copy.paletteOffset += paletteDelta;
                }
                Script_ResetBackground(background, &copy);
                background->source = saved;
                background->state.pc += 4;
                break;
            }
            case 0x72: {
                int tileDelta = background->state.pc[1], paletteDelta = background->state.pc[2];

                if (tileDelta != SCRIPT_KEEP) {
                    background->data.tileOffset = background->source->tileOffset + tileDelta;
                }
                if (paletteDelta != SCRIPT_KEEP) {
                    background->data.paletteOffset = background->source->paletteOffset + paletteDelta;
                }
                background->state.pc += 3;
                break;
            }
        case 0x73:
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
        case 0x74:
            background->layer = ScriptObject_ReadOperand(&background->state, OPERAND_MODE(cmd), (u16)cmd);
            background->state.pc++;
            break;
        case 0x75:
            background->visible = (u16)ScriptObject_ReadOperand(&background->state, OPERAND_MODE(cmd), (u16)cmd);
            Script_UpdateBackgroundPlanes(background);
            background->state.pc++;
            break;
        case 0x76:
            pos->x = (short)ScriptObject_ReadOperand(&background->state, OPERAND_MODE(cmd), (u16)background->state.pc[1]) << 4;
            pos->y = (short)ScriptObject_ReadOperand(&background->state, OPERAND_MODE(background->state.pc[0]),
                (u16)(background->state.pc[1] >> 16)) << 4;
            state->from = *pos;
            background->state.pc += 3;
            break;
        case 0x77:
            if (Script_RunMotionCommand(&background->state,
                state, pos)) {
                stop = 1;
            }
            break;
        case 0x78:
            background->priority = ScriptObject_ReadOperand(&background->state, OPERAND_MODE(cmd), (u16)cmd);
            Script_SetBackgroundPriority(background);
            background->state.pc++;
            break;
        case 0x4e:
            switch (SECOND_MODE(cmd)) {
            case 0:
                background->data.file = (void *)background->state.pc[1];
                background->state.pc += 2;
                break;
            case 1:
                idx = ScriptObject_ReadOperand(&background->state, FIRST_MODE(cmd), (u16)cmd);
                background->data.file = ((void **)background->state.pc[1])[idx];
                background->state.pc += 2;
                break;
            case 2:
                idx = ScriptObject_ReadOperand(&background->state, FIRST_MODE(cmd), (u16)cmd);
                background->data.file = Script_GetSharedHandle(idx);
                background->state.pc++;
                break;
            }
            Script_QueueBackgroundLoad(background);
            break;
        case 0x6b:
            background->state.pc += 4;
            break;
        case 0x6c:
            if (background->loading) {
                stop = 1;
            } else {
                int a, b, c;
                void *buf;

                y = background->data.paletteOffset;
                offset = background->state.pc[1];
                int size = *(int *)&background->state.pc[2];

                a = ScriptObject_ReadOperand(&background->state, OPERAND_MODE(cmd), (u16)background->state.pc[3]);
                b = ScriptObject_ReadOperand(&background->state, OPERAND_MODE(background->state.pc[0]), (u16)(background->state.pc[3] >>
                    16));
                c = ScriptObject_ReadOperand(&background->state, OPERAND_MODE(background->state.pc[0]), (u16)background->state.pc[4]);
                buf = Memory_AllocForGroup(size, 4, 0);
                MIi_CpuClear16((u16)(a | b << 5 | c << 10), buf, size);
                Script_UploadBackgroundPalette(background, buf, y + offset, size);
                Memory_FreeBlock(buf);
                background->state.pc += 5;
            }
            break;
            case 0x6d: {
                int a = ScriptObject_ReadOperand(&background->state, FIRST_MODE(cmd), (u16)background->state.pc[1]);

                idx = ScriptObject_ReadOperand(&background->state, SECOND_MODE(background->state.pc[0]), (u16)(background->state.pc[1] >>
                    16));
                Script_SetBackgroundPaletteTransition(background, a, (short)idx);
                background->state.pc += 2;
                break;
            }
        case 0x6e:
            if (background->loading) {
                stop = 1;
            } else {
                background->state.pc++;
            }
            break;
        }
        if (background->state.pc != initial) {
            background->state.timer = 0;
        }
    }
    if (background->active && background->motion.active) {
        Script_UpdateMotion(&background->state, &background->motion,
            &background->pos);
    }
    background->state.timer++;
    return 1;
}
