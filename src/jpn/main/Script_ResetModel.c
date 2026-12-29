#include <nitro/mi.h>

#include "../game/script_objects.h"

/* Makes the model a mesh: keeps the script state, clears the rest and queues what the mesh has to
 * load: texture, palette, both or nothing. */
int Script_ResetModel(ScriptModel *model, const ScriptMeshData *mesh) {
    ScriptObjectState saved;
    int i;

    saved = model->state;
    Fill32(0, model, sizeof(ScriptModel));
    model->state = saved;
    model->mesh = *mesh;
    model->pos = mesh->pos;
    model->rot.x = 0;
    model->rot.y = 0;
    model->rot.z = 0;
    model->scale.x = 0x1000;
    model->scale.y = 0x1000;
    model->scale.z = 0x1000;
    model->alpha.x = 31 << 4;
    model->alpha.y = 0;
    model->alpha.z = 0;
    model->idMode = MODEL_ID_OFFSET;
    model->idOffset = 0;
    model->visible = 1;
    model->isMesh = 1;
    model->active = 1;
    model->whiteDiffuse = 0;
    model->lightMask = 15;
    for (i = 0; i < SCRIPT_MODEL_MOTIONS; i++) {
        model->motions[i].slot = -1;
        model->motions[i].active = 0;
    }
    Script_QueueModelLoad(model);
    return 1;
}
