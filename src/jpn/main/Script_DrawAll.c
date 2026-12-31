#include "../game/model_resources.h"
#include "../game/script_layers.h"
#include "../game/script_views.h"
#include "../game/script_objects.h"

struct ScriptEffect;

int Script_DrawAll(ScriptPlayer *player) {
    Script *script;
    int i;
    ScriptEntry *entry;

    G3d_ResetDrawingState();
    Script_ResetModelDrawCounter();
    for (player->current = 0; player->current < SCRIPT_SLOTS; player->current++) {
        script = &player->slots[player->current];
        if (script->commands != 0 && !script->paused) {
            i = 0;
            if (script->count > 0) {
                entry = script->entries;
                do {
                    switch (entry->type) {
                    case 1:
                        Script_ApplyCamera(entry->object);
                        break;
                    case 2:
                        Script_ApplyLights(entry->object);
                        break;
                    case 3:
                        Script_DrawModel(entry->object);
                        break;
                    case 4:
                        Script_DrawBackground(entry->object);
                        break;
                    case 5:
                        Script_DrawSprite(entry->object);
                        break;
                    case 6:
                        Script_ApplyEffect(entry->object);
                        break;
                    }
                    i++;
                    entry++;
                } while (i < script->count);
            }
        }
    }
    Script_SendSpriteLists();
    Script_ReturnOneStub();
    return 1;
}
