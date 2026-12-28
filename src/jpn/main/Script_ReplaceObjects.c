#include <nitro/mi.h>

#include "../game/script_objects.h"

/* Releases the objects of a script and puts another list of commands into its slot. A null
 * script means the current one. */
int Script_ReplaceObjects(Script *script, u32 *commands) {
    int i;
    ScriptEntry *entry;
    const u32 *command;
    ScriptPlayer *player = &gScriptPlayer;

    if (script == 0) {
        script = &player->slots[player->current];
    }
    for (i = 0; i < script->count; i++) {
        entry = &script->entries[i];
        switch (entry->type) {
        case OBJECT_SHARED:
            Script_ReleaseSharedObject(entry->object);
            break;
        case OBJECT_CAMERA:
            Script_ReleaseCamera(entry->object);
            break;
        case OBJECT_LIGHTS:
            Script_ReleaseLightSet(entry->object);
            break;
        case OBJECT_3D:
            Script_ReleaseModel(entry->object);
            break;
        case OBJECT_BACKGROUND:
            Script_ReleaseBackground(entry->object);
            break;
        case OBJECT_SPRITE:
            Script_ReleaseSprite(entry->object);
            break;
        case OBJECT_EFFECT:
            Script_ReleaseEffect(entry->object);
            break;
        }
    }
    Fill32(0, script, sizeof(Script));
    script->commands = commands;
    command = script->commands;
    for (;; command++) {
        u32 kind = *command >> 24;

        if (kind == 0) {
            return 0;
        }
        if (kind == SCRIPT_BEGIN >> 24) {
            script->count = Script_CreateObjects(script, command);
            break;
        }
    }
    script->requests |= REQUEST_REPLACED;
    return 1;
}
