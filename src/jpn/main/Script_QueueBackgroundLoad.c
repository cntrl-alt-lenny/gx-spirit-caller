#include <nitro/mi.h>
#include <runtime/string.h>

#include "../game/script_load_request.h"

typedef struct {
    char pad0[0x68];
    char *w68;
    char pad6c[0x8c - 0x6c];
    GraphicsLoadRequest sub;
    char pad_a[0xde - 0x8c - sizeof(GraphicsLoadRequest)];
    unsigned short hde;
} Obj;

extern void Script_FinishBackgroundLoad(void *arg);

int Script_QueueBackgroundLoad(Obj *object) {
    ScriptLoadRequest r;
    GraphicsLoadRequest *s = &object->sub;
    if (object->w68 != 0) {
        Fill32(0, &r, 0x3c);
        r.type = 1;
        strcpy(r.name, object->w68);
        r.out = s;
        r.texture = s->tileOffset;
        r.palette = s->paletteOffset;
        r.callback = Script_FinishBackgroundLoad;
        r.arg = object;
        if (!(r.texture < 0 && r.palette < 0)) {
            LoadQueue_AddOrReplace(&r);
            object->hde |= 0x10;
        }
    }
    return 1;
}
