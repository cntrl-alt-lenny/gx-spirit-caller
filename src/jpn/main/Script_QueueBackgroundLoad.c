#include "../game/script_layers.h"
#include <nitro/mi.h>
#include <runtime/string.h>

#include "../game/script_objects.h"

int Script_QueueBackgroundLoad(ScriptBackground *background) {
    ScriptLoadRequest request;
    GraphicsLoadRequest *load = &background->load;

    if (background->data.file != 0) {
        Fill32(0, &request, sizeof(request));
        request.type = LOAD_BACKGROUND;
        strcpy(request.name, background->data.file);
        request.out = load;
        request.texture = load->tileOffset;
        request.palette = load->paletteOffset;
        request.callback = Script_FinishBackgroundLoad;
        request.arg = background;
        if (!(request.texture < 0 && request.palette < 0)) {
            LoadQueue_AddOrReplace(&request);
            background->loading = 1;
        }
    }
    return 1;
}
