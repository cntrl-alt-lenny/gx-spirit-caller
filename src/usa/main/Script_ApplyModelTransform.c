#include "../game/script_player.h"
#include "../game/script_objects.h"

extern Script *Script_GetCurrent(void);
extern int Script_IsModelBusy(ScriptModel *model);
extern int Object3d_AdjustPaletteBrightness(Object3d *object, int index, int amount);
extern unsigned int Script_GetFrame(void);

int Script_ApplyModelTransform(ScriptModel *model) {
    int x = model->pos.x + model->shake.x;
    int z = model->pos.z + model->shake.z;
    int y = model->pos.y + model->shake.y;
    DrawState *state;
    int polygonId;
    int alpha;
    int index;
    unsigned int frame;
    int brightness;

    {
        Object3d *object = model->resources.object;

        object->x = x;
        object->y = y;
        object->z = z;
    }
    {
        u16 rx = (model->rot.x & 0xfff) << 4;
        u16 ry = (model->rot.y & 0xfff) << 4;
        u16 rz = (model->rot.z & 0xfff) << 4;
        Object3d *object = model->resources.object;

        object->rotationX = rx;
        object->rotationY = ry;
        object->rotationZ = rz;
    }
    model->resources.object->scaleX = model->scale.x;
    model->resources.object->scaleY = model->scale.y;
    model->resources.object->scaleZ = model->scale.z;
    state = (DrawState *)gScriptModelPool;
    polygonId = 0;
    model->resources.object->billboard = model->billboard;
    switch (model->idMode) {
    case MODEL_ID_AUTO:
        break;
    case MODEL_ID_CYCLE:
        polygonId = state->first + state->drawCounter;
        state->drawCounter++;
        if (state->drawCounter >= state->count) {
            state->drawCounter = 0;
        }
        break;
    case MODEL_ID_OFFSET:
        polygonId = state->offsetBase + model->idOffset;
        break;
    }
    model->resources.object->polygonId = polygonId;
    model->resources.object->autoPolygonId = model->idMode == MODEL_ID_AUTO;
    alpha = model->alpha.x >> 4;
    if (!model->visible) {
        alpha = 0;
    }
    if (model->hideWhileBusy) {
        index = model->hiddenBy;
        if (index < 0) {
            if (Script_IsModelBusy(model)) {
                alpha = 0;
            }
        } else if (Script_IsModelBusy(Script_FindObject(Script_GetCurrent(), OBJECT_3D, index))) {
            alpha = 0;
        }
    }
    if (alpha != 31) {
        model->resources.object->alpha = alpha;
        model->resources.object->scaleAlpha = 1;
    } else {
        model->resources.object->scaleAlpha = 0;
    }
    frame = Script_GetFrame();
    brightness = model->brightness.x >> 4;
    if (brightness != model->paletteBrightness) {
        Object3d_AdjustPaletteBrightness(model->resources.object, 0, brightness);
        model->paletteBrightness = brightness;
    }
    model->drawnFrame = frame;
    if (model->unkFlag5) {
        model->resources.object->ownColours[0] = 0x7fff;
        model->resources.object->ownDiffuse = 1;
    } else {
        model->resources.object->ownDiffuse = 0;
    }
    model->resources.object->useAmbientInLists = model->unkFlag6;
    model->resources.object->unk60_8 = model->depthUpdate || model->unscaled;
    model->resources.object->useNodeMask = model->unkFlag9;
    model->resources.object->lightMask = model->lightMask;
    model->resources.object->useLightMask = 1;
    model->resources.object->view = model->unscaled ? VIEW_FLAT : VIEW_CAMERA;
    return 1;
}
