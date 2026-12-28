#include <nitro/mi.h>
#include <runtime/string.h>

#include "../game/script_objects.h"

/* Queues the texture and the palette of a mesh, without those that stay as they are. */
int Script_QueueModelLoad(ScriptModel *model) {
    ScriptLoadRequest request;
    int keep;
    int address;

    if (model->mesh.texture != 0) {
        Fill32(0, &request, sizeof(request));
        request.type = LOAD_TEXTURE;
        strcpy((char *)request.name, model->mesh.texture);
        address = model->mesh.textureAddress;
        keep = 1;
        if (address >= 0) {
            if (!(model->mesh.flags & MESH_KEEP_TEXTURE)) {
                keep = 0;
            }
        }
        if (keep) {
            address = -1;
        }
        request.texture = address;
        address = model->mesh.paletteAddress;
        keep = 1;
        if (address >= 0) {
            if (!(model->mesh.flags & MESH_KEEP_PALETTE)) {
                keep = 0;
            }
        }
        if (keep) {
            address = -1;
        }
        request.palette = address;
        request.callback = Script_FinishModelLoad;
        request.arg = model;
        if (!(request.texture < 0 && request.palette < 0)) {
            LoadQueue_AddOrReplace(&request);
            model->loading = 1;
        }
    }
    return 1;
}
