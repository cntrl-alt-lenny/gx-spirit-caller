#include "../game/script_state.h"

extern int ScriptPlayer_PauseUpdates(Script *slot);     /* pause */
extern int ScriptObject_RunCommand(ScriptObjectState *object);
extern int ScriptObject_Compare(ScriptObjectState *object, u32 flags, int index, int right);

/* Per-frame updates for object types 1 to 6. */
struct ScriptCamera;
extern int Script_UpdateCamera(struct ScriptCamera *camera);
struct ScriptLightSet;
extern int Script_UpdateLights(struct ScriptLightSet *object);
struct ScriptModel;
extern int Script_UpdateModel(struct ScriptModel *model);
struct ScriptBackground;
extern int Script_UpdateBackground(struct ScriptBackground *background);
struct ScriptSprite;
extern int Script_UpdateSprite(struct ScriptSprite *sprite);
struct ScriptEffect;
extern int Script_UpdateEffect(struct ScriptEffect *effect);

int Script_UpdateAll(ScriptPlayer *player) {
    ScriptObjectState *object;
    int j;
    ScriptEntry *entry;
    unsigned *event;
    unsigned word;
    Script *script;
    int i;
    unsigned *previousPc;
    int value;

    for (player->current = 0; player->current < SCRIPT_SLOTS; ++player->current) {
        script = &player->slots[player->current];
        if (script->commands != 0 && script->paused == 0) {
            i = 0;
            if (script->count > 0) {
                entry = script->entries;
                do {
                    object = entry->object;
                    if (script->checkEvents) {
                        for (j = 0; j < SCRIPT_EVENTS; j++) {
                            event = object->events[j];
                            if (event != 0) {
                                word = event[0];
                                value = (short)ScriptObject_ReadOperand(object,
                                    (word >> 16) & 0xff, (u16)event[1]);
                                if (ScriptObject_Compare(object, (word >> 8) & 0xff,
                                    word & 0xff, value)) {
                                    object->pc = (unsigned int *)event[2];
                                    for (j = 0; j < SCRIPT_EVENTS; j++) {
                                        object->events[j] = 0;
                                    }
                                    object->timer = 0;
                                }
                            }
                        }
                    }
                    switch (entry->type) {
                    case 0:
                        previousPc = object->pc;
                        while ((*object->pc >> 24) != 0xf0) {
                            if (ScriptObject_RunCommand(object)) {
                                break;
                            }
                        }
                        if (object->pc != previousPc) {
                            object->timer = 0;
                        } else {
                            ++object->timer;
                        }
                        break;
                    case 1: Script_UpdateCamera(entry->object); break;
                    case 2: Script_UpdateLights(entry->object); break;
                    case 3: Script_UpdateModel(entry->object); break;
                    case 4: Script_UpdateBackground(entry->object); break;
                    case 5: Script_UpdateSprite(entry->object); break;
                    case 6: Script_UpdateEffect(entry->object); break;
                    }
                    if (script->requests & REQUEST_REPLACED) {
                        break;
                    }
                    ++i;
                    ++entry;
                } while (i < script->count);
            }
            if (script->requests & REQUEST_CLOSE) {
                Script_Close(script);
            } else if (script->requests & REQUEST_START) {
                Script_Start(script);
            } else if (script->requests & REQUEST_PAUSE) {
                ScriptPlayer_PauseUpdates(script);
            }
            script->requests = 0;
        }
    }
    Script_CountFrame();
    return 1;
}
