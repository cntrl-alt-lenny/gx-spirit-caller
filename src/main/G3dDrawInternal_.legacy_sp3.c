#include "game/model_commands.h"
#include "game/model_callbacks.h"

#include <nitro/mi.h>

/* Sets up `state` for a model and runs its commands. */
void G3dDrawInternal_(G3dRenderState *state, G3dRenderObj *obj) {
    MIi_CpuClearFast(0, state, sizeof(G3dRenderState));
    state->unitScale[0] = 1;
    state->flags = G3D_STATE_VISIBLE;
    if (obj->sbc != 0) {
        state->pc = obj->sbc;
    } else {
        state->pc = (unsigned char *)obj->model + obj->model->sbcOffset;
    }
    state->renderObj = obj;
    state->nodeDictionary = (unsigned char *)obj->model + 0x40;
    state->materials = (unsigned char *)obj->model + obj->model->materialOffset;
    state->shapeDictionary = (unsigned char *)obj->model + obj->model->shapeOffset;
    state->jointScaleFunc = gG3dJointScaleFuncs[obj->model->jointMode];
    state->sendJointSrtFunc = gG3dSendJointSrtFuncs[obj->model->jointMode];
    state->sendTexMtx = gG3dSendTexMtxFuncs[obj->model->textureMatrixMode];
    state->positionScale = obj->model->positionScale;
    state->alternatePositionScale = obj->model->alternatePositionScale;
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
    if (obj->flags & G3D_OBJ_SKIP_DRAWING) {
        state->flags |= G3D_STATE_SKIP_DRAWING;
    }
    if (obj->flags & G3D_OBJ_SKIP_TRANSFORM) {
        state->flags |= G3D_STATE_SKIP_TRANSFORM;
    }
    if (obj->initCallback != 0) {
        obj->initCallback(state);
    }
    G3dDrawInternal_Loop_(state);
    obj->flags &= ~G3D_OBJ_RECORD;
}
