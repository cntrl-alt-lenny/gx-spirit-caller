#include "../game/script_layers.h"
#include <nitro/mi.h>

#include "../game/script_state.h"
ScriptObjectState *Script_CreateSharedObject(const void *script) {
    ScriptShared *base;
    ScriptObjectState *entries;
    ScriptObjectState *entry;
    int i;

    base = &gScriptShared;
    for (i = 0; i < base->limit; i++) {
        if (base->objects[i].commands == 0) {
            break;
        }
    }
    if (i >= base->limit) {
        return 0;
    }
    entries = base->objects;
    entry = &entries[i];
    Fill32(0, entry, sizeof(ScriptObjectState));
    entries[i].commands = script;
    entry->timer = 0;
    return entry;
}
