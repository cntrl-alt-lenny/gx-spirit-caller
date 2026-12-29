#include "../game/script_layers.h"
#include "../game/script_objects.h"

int Script_ClearSharedObjects(void) {
    ScriptShared *shared = &gScriptShared;
    int i = 0;
    ScriptObjectState *object;

    if (gScriptShared.limit > 0) {
        object = shared->objects;
        do {
            if (object->pc != 0) {
                Script_ReleaseSharedObject(object);
            }
            i++;
            object++;
        } while (i < shared->limit);
    }
    return 1;
}
