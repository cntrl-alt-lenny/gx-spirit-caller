#include "../game/script_objects.h"

enum {
    EFFECT_FADE_BRIGHTNESS = 0xa0,
    EFFECT_OPEN_WINDOW,
    EFFECT_CLOSE_WINDOW,
    EFFECT_SET_WINDOW,
    EFFECT_MOVE_WINDOW_START,
    EFFECT_MOVE_WINDOW_END,
    EFFECT_SET_WINDOW_INSIDE,
    EFFECT_SET_WINDOW_OUTSIDE,
    EFFECT_FADE_BLEND,
    EFFECT_SET_BLEND_PLANES,
    EFFECT_SET_BLEND_TYPE
};

/* The value of an operand, read as the current command says. */
#define OPERAND(half) \
    ScriptObject_ReadOperand(&effect->state, OPERAND_MODE(*effect->state.pc), (u16)(half))

int Script_UpdateEffect(ScriptEffect *effect) {
    u32 *start = effect->state.pc;
    int stop = 0;

    while (!stop && !ScriptObject_RunCommand(&effect->state)) {
        switch (COMMAND(*effect->state.pc)) {
        case EFFECT_FADE_BRIGHTNESS:
            effect->mode = SCRIPT_EFFECT_BRIGHTNESS;
            if (Script_RunMotionCommand(&effect->state, &effect->brightnessMotion,
                &effect->brightness)) {
                stop = 1;
            }
            break;
        case EFFECT_OPEN_WINDOW:
            effect->window = OPERAND(*effect->state.pc);
            Script_EnableWindowEffect(effect);
            effect->state.pc++;
            break;
        case EFFECT_CLOSE_WINDOW:
            Script_DisableWindowEffect(effect);
            effect->state.pc++;
            break;
        case EFFECT_SET_WINDOW: {
            ScriptVec *windowStart = &effect->windowStart;
            ScriptVec *windowEnd = &effect->windowEnd;

            windowStart->x = (short)OPERAND(effect->state.pc[1]) << 4;
            windowStart->y = (short)OPERAND(effect->state.pc[1] >> 16) << 4;
            effect->windowStartMotion.from = *windowStart;
            windowEnd->x = (short)OPERAND(effect->state.pc[2]) << 4;
            windowEnd->y = (short)OPERAND(effect->state.pc[2] >> 16) << 4;
            effect->windowEndMotion.from = *windowEnd;
            effect->state.pc += 3;
            break;
        }
        case EFFECT_MOVE_WINDOW_START:
            if (Script_RunMotionCommand(&effect->state, &effect->windowStartMotion,
                &effect->windowStart)) {
                stop = 1;
            }
            break;
        case EFFECT_MOVE_WINDOW_END:
            if (Script_RunMotionCommand(&effect->state, &effect->windowEndMotion,
                &effect->windowEnd)) {
                stop = 1;
            }
            break;
        case EFFECT_SET_WINDOW_INSIDE:
            effect->windowInside = OPERAND(*effect->state.pc);
            Script_SetWindowMasks(effect);
            effect->state.pc++;
            break;
        case EFFECT_SET_WINDOW_OUTSIDE:
            effect->windowOutside = OPERAND(*effect->state.pc);
            Script_SetWindowMasks(effect);
            effect->state.pc++;
            break;
        case EFFECT_FADE_BLEND:
            effect->mode = SCRIPT_EFFECT_BLEND;
            if (Script_RunMotionCommand(&effect->state, &effect->blendMotion, &effect->blend)) {
                stop = 1;
            }
            break;
        case EFFECT_SET_BLEND_PLANES: {
            int engine, first, second;

            engine = OPERAND(*effect->state.pc);
            first = OPERAND(effect->state.pc[1]);
            second = OPERAND(effect->state.pc[1] >> 16);
            effect->engine = engine;
            effect->blendFirst = first;
            effect->blendSecond = second;
            effect->state.pc += 2;
            break;
        }
        case EFFECT_SET_BLEND_TYPE:
            effect->blendType = OPERAND(*effect->state.pc);
            effect->state.pc++;
            break;
        }
        if (effect->state.pc != start) {
            effect->state.timer = 0;
        }
    }
    if (effect->active) {
        if (effect->brightnessMotion.active) {
            Script_UpdateMotion(&effect->state, &effect->brightnessMotion, &effect->brightness);
        }
        if (effect->windowStartMotion.active) {
            Script_UpdateMotion(&effect->state, &effect->windowStartMotion, &effect->windowStart);
        }
        if (effect->windowEndMotion.active) {
            Script_UpdateMotion(&effect->state, &effect->windowEndMotion, &effect->windowEnd);
        }
        if (effect->blendMotion.active) {
            Script_UpdateMotion(&effect->state, &effect->blendMotion, &effect->blend);
        }
    }
    effect->state.timer++;
    return 1;
}
