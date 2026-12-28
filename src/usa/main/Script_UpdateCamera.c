#include <nitro/gx.h>
#include <nitro/mi.h>

#include "../game/script_objects.h"

extern int GX_DisableBankForLCDC(void);

enum {
    CAMERA_SET_UP_DISPLAY = 0x20,
    CAMERA_DEFAULT_VIEW,
    CAMERA_SET_EYE,
    CAMERA_MOVE_EYE,
    CAMERA_SET_TARGET,
    CAMERA_MOVE_TARGET,
    CAMERA_SHAKE,
    CAMERA_SET_PLANES,          /* 1, camera active: turn BG0 on; else turn off all planes but BG0 */
    CAMERA_SET_PRIORITY,
    CAMERA_SET_CLEAR_COLOUR
};

/* The value of an operand, read as the current command says. */
#define OPERAND(half) \
    ScriptObject_ReadOperand(&camera->state, OPERAND_MODE(*camera->state.pc), (u16)(half))

int Script_UpdateCamera(ScriptCamera *camera) {
    u32 *start = camera->state.pc;
    int stop = 0;

    while (!stop && !ScriptObject_RunCommand(&camera->state)) {
        switch (COMMAND(*camera->state.pc)) {
        case CAMERA_SET_UP_DISPLAY:
            Screen_Reset();
            GX_SetBankForLCDC(VRAM_ALL_BANKS);
            MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
            GX_DisableBankForLCDC();
            GX_SetBankForBG(VRAM_F | VRAM_G);
            GX_SetBankForTex(VRAM_A | VRAM_B);
            GX_SetBankForTexPltt(VRAM_E);
            GX_SetBankForSubBG(VRAM_C);
            GX_SetBankForSubOBJ(VRAM_D);
            GX_SetBankForSubBGExtPltt(VRAM_H);
            GX_SetBankForSubOBJExtPltt(VRAM_I);
            GX_SetGraphicsMode(1, 0, 1);
            GXS_SetGraphicsMode(0);
            camera->state.pc++;
            break;
        case CAMERA_DEFAULT_VIEW:
            camera->eye.x = 0;
            camera->eye.y = 0x1000;
            camera->eye.z = 0x1000;
            camera->target.x = 0;
            camera->target.y = 0;
            camera->target.z = 0;
            camera->up.x = 0;
            camera->up.y = 0x1000;
            camera->up.z = 0;
            camera->state.pc++;
            break;
        case CAMERA_SET_EYE: {
            ScriptVec *eye = &camera->eye;

            eye->x = (short)OPERAND(camera->state.pc[1]) << 4;
            eye->y = (short)OPERAND(camera->state.pc[1] >> 16) << 4;
            eye->z = (short)OPERAND(camera->state.pc[2]) << 4;
            camera->eyeMotion.from = *eye;
            camera->state.pc += 3;
            break;
        }
        case CAMERA_MOVE_EYE:
            if (Script_RunMotionCommand(&camera->state, &camera->eyeMotion, &camera->eye)) {
                stop = 1;
            }
            break;
        case CAMERA_SET_TARGET: {
            ScriptVec *target = &camera->target;

            target->x = (short)OPERAND(camera->state.pc[1]) << 4;
            target->y = (short)OPERAND(camera->state.pc[1] >> 16) << 4;
            target->z = (short)OPERAND(camera->state.pc[2]) << 4;
            camera->targetMotion.from = *target;
            camera->state.pc += 3;
            break;
        }
        case CAMERA_MOVE_TARGET:
            if (Script_RunMotionCommand(&camera->state, &camera->targetMotion, &camera->target)) {
                stop = 1;
            }
            break;
        case CAMERA_SHAKE:
            camera->shakeMotion.kind = MOTION_SHAKE;
            if (Script_RunMotionCommand(&camera->state, &camera->shakeMotion, &camera->shake)) {
                stop = 1;
            }
            break;
        case CAMERA_SET_PLANES:
            camera->visible = (u16)OPERAND(*camera->state.pc);
            Script_UpdateCameraPlanes(camera);
            camera->state.pc++;
            break;
        case CAMERA_SET_PRIORITY:
            camera->priority = OPERAND(*camera->state.pc);
            Script_SetCameraLayerPriority(camera);
            camera->state.pc++;
            break;
        case CAMERA_SET_CLEAR_COLOUR: {
            int alpha, red, green, blue;

            alpha = OPERAND(camera->state.pc[1]);
            red = OPERAND(camera->state.pc[1] >> 16);
            green = OPERAND(camera->state.pc[2]);
            blue = OPERAND(camera->state.pc[2] >> 16);
            camera->clearAlpha = alpha;
            camera->clearColour = red | (green << 5) | (blue << 10);
            Script_SetClearColour(camera);
            camera->state.pc += 3;
            break;
        }
        }
        if (camera->state.pc != start) {
            camera->state.timer = 0;
        }
    }
    if (camera->active) {
        if (camera->eyeMotion.active) {
            Script_UpdateMotion(&camera->state, &camera->eyeMotion, &camera->eye);
        }
        if (camera->targetMotion.active) {
            Script_UpdateMotion(&camera->state, &camera->targetMotion, &camera->target);
        }
        if (camera->shakeMotion.active) {
            Script_UpdateMotion(&camera->state, &camera->shakeMotion, &camera->shake);
        }
    }
    camera->state.timer++;
    return 1;
}
