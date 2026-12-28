#include "../game/script_state.h"

/* One constructor per part type, in command order. */
extern ScriptObjectState *Script_CreateSharedObject(const void *script);
struct ScriptCamera;
extern struct ScriptCamera *Script_CreateCamera(const void *value);
struct ScriptLightSet;
extern struct ScriptLightSet *Script_CreateLightSet(const void *value);
struct ScriptModel;
extern struct ScriptModel *Script_CreateModel(const void *commands);
struct ScriptBackground;
extern struct ScriptBackground *Script_CreateBackground(const void *value);
struct ScriptSprite;
extern struct ScriptSprite *Script_CreateSprite(const void *value);
struct ScriptEffect;
extern struct ScriptEffect *Script_CreateEffect(const void *value);

int Script_CreateObjects(Script *script, const u32 *list) {
    int count;
    ScriptEntry *entry;
    const u32 *commands;

    entry = script->entries;
    commands = list;
    commands++;
    for (count = 0; count < SCRIPT_OBJECTS; count++, entry++) {
        u32 word = *commands;
        if ((word >> 24) == (SCRIPT_END >> 24)) {
            break;
        }
        entry->word = word;
        entry->type = commands[1];
        commands += 2;
        switch (entry->type) {
        case 0:
            entry->object = Script_CreateSharedObject(entry->commands);
            break;
        case 1:
            entry->object = Script_CreateCamera(entry->commands);
            break;
        case 2:
            entry->object = Script_CreateLightSet(entry->commands);
            break;
        case 3:
            entry->object = Script_CreateModel(entry->commands);
            break;
        case 4:
            entry->object = Script_CreateBackground(entry->commands);
            break;
        case 5:
            entry->object = Script_CreateSprite(entry->commands);
            break;
        case 6:
            entry->object = Script_CreateEffect(entry->commands);
            break;
        default:
            /* Unknown parts consume two words without taking an entry. */
            count--;
            entry--;
            break;
        }
    }
    return count;
}
