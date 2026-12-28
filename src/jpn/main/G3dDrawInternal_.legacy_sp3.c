#include "../game/model_callbacks.h"

#include <nitro/mi.h>

/* The start of a model, as far as drawing reads it. */
typedef struct {
    unsigned int unk00;
    unsigned int sbcOffset;      /* 0x04: the commands */
    unsigned int materialOffset; /* 0x08 */
    unsigned int unk0c;
    unsigned char unk10[5];
    unsigned char jointMode;
    unsigned char textureMatrixMode;
    unsigned char unk17[5];
    unsigned int unk1c, unk20;
} ModelHeader;

extern void G3dDrawInternal_Loop_(G3dRenderState *state);

/* Sets up `state` for a model and runs its commands. */
void G3dDrawInternal_(G3dRenderState *state, G3dRenderObj *obj) {
    MIi_CpuClearFast(0, state, sizeof(G3dRenderState));
    state->unkc4 = 1;
    state->flags = G3D_STATE_VISIBLE;
    if (obj->sbc != 0) {
        state->pc = obj->sbc;
    } else {
        state->pc = (unsigned char *)obj->model + ((ModelHeader *)obj->model)->sbcOffset;
    }
    state->renderObj = obj;
    state->unkd4 = (unsigned char *)obj->model + 0x40;
    state->materials = (unsigned char *)obj->model + ((ModelHeader *)obj->model)->materialOffset;
    state->unkdc = (unsigned char *)obj->model + ((ModelHeader *)obj->model)->unk0c;
    state->jointScaleFunc = gG3dJointScaleFuncs[((ModelHeader *)obj->model)->jointMode];
    state->sendJointSrtFunc = gG3dSendJointSrtFuncs[((ModelHeader *)obj->model)->jointMode];
    state->sendTexMtx = gG3dSendTexMtxFuncs[((ModelHeader *)obj->model)->textureMatrixMode];
    state->unke0 = ((ModelHeader *)obj->model)->unk1c;
    state->unke4 = ((ModelHeader *)obj->model)->unk20;
    if (obj->callback != 0 && obj->callbackCommand < 32) {
        state->callback[obj->callbackCommand] = obj->callback;
        state->callbackTiming[obj->callbackCommand] = obj->callbackTiming;
    }
    if (obj->flags & G3D_OBJ_RECORD) {
        state->flags |= G3D_STATE_RECORD;
    }
    if (obj->flags & G3D_OBJ_NO_GE_COMMANDS) {
        state->flags |= G3D_STATE_NO_GE_COMMANDS;
    }
    if (obj->flags & 4) {
        state->flags |= G3D_STATE_SKIP_DRAWING;
    }
    if (obj->flags & 8) {
        state->flags |= 0x400;
    }
    if (obj->initCallback != 0) {
        obj->initCallback(state);
    }
    G3dDrawInternal_Loop_(state);
    obj->flags &= ~G3D_OBJ_RECORD;
}
