#include "../game/script_layers.h"
#include <nitro/mi.h>
#include <runtime/string.h>

#include "../game/script_objects.h"

int Script_QueueSpriteLoad(ScriptSprite *sprite) {
    ScriptLoadRequest request;
    GraphicsLoadRequest *load = &sprite->still.load;

    if (sprite->still.data.file != 0) {
        Fill32(0, &request, sizeof(request));
        request.type = LOAD_SPRITE;
        strcpy(request.name, sprite->still.data.file);
        request.out = load;
        request.texture = load->tileOffset;
        request.palette = load->paletteOffset;
        request.callback = Script_FinishSpriteLoad;
        request.arg = sprite;
        if (!(request.texture < 0 && request.palette < 0)) {
            LoadQueue_AddOrReplace(&request);
            sprite->loading = 1;
        }
    }
    return 1;
}
