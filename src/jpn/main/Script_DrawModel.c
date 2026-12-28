#include "../game/script_objects.h"

extern int Script_DrawModelVertices(ScriptModel *model);
extern int Script_ApplyModelTransform(ScriptModel *model);

int Script_DrawModel(ScriptModel *model) {
    int draw;
    int index;

    if (model->active) {
        REG_MTX_MODE = MTX_MODE_POSITION_VECTOR;
        if (!model->unscaled) {
            model->pos.x <<= 4;
            model->pos.y <<= 4;
            model->pos.z <<= 4;
            model->shake.x <<= 4;
            model->shake.y <<= 4;
            model->shake.z <<= 4;
            model->scale.x <<= 4;
            model->scale.y <<= 4;
            model->scale.z <<= 4;
        }
        if (model->isMesh) {
            if (model->visible && model->alpha.x != 0) {
                draw = 1;
                if (model->hideWhileBusy) {
                    index = model->hiddenBy;
                    if (index < 0) {
                        draw = Script_IsModelBusy(model) == 0;
                    } else {
                        draw = Script_IsModelBusy(Script_FindObject(
                            Script_GetCurrent(), OBJECT_3D, index)) == 0;
                    }
                }
                if (draw) {
                    Script_DrawModelVertices(model);
                }
            }
        } else {
            Script_ApplyModelTransform(model);
        }
        if (!model->unscaled) {
            model->pos.x >>= 4;
            model->pos.y >>= 4;
            model->pos.z >>= 4;
            model->shake.x >>= 4;
            model->shake.y >>= 4;
            model->shake.z >>= 4;
            model->scale.x >>= 4;
            model->scale.y >>= 4;
            model->scale.z >>= 4;
        }
    }
    return 1;
}
