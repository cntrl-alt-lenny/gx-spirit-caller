#include "game/script_layers.h"
#include "game/script_views.h"
#include "game/script_state.h"

/* One frame of every open script: for each object, first the events it waits for, then its
 * commands by type; then what the script asked for (close, start, pause). */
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
                                value = (short)ScriptObject_ReadOperand(object, (word >> 16) & 0xff,
                                                                        (u16)event[1]);
                                if (ScriptObject_Compare(object, (word >> 8) & 0xff, word & 0xff,
                                                         value)) {
                                    object->pc = (unsigned int *)event[2];
                                    /* Clears all events; j ends at SCRIPT_EVENTS, so the outer
                                     * loop ends too. */
                                    for (j = 0; j < SCRIPT_EVENTS; j++) {
                                        object->events[j] = 0;
                                    }
                                    object->timer = 0;
                                }
                            }
                        }
                    }
                    switch (entry->type) {
                    case OBJECT_SHARED:
                        previousPc = object->pc;
                        while ((*object->pc >> 24) != (SCRIPT_END >> 24)) {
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
                    case OBJECT_CAMERA:
                        Script_UpdateCamera(entry->object);
                        break;
                    case OBJECT_LIGHTS:
                        Script_UpdateLights(entry->object);
                        break;
                    case OBJECT_3D:
                        Script_UpdateModel(entry->object);
                        break;
                    case OBJECT_BACKGROUND:
                        Script_UpdateBackground(entry->object);
                        break;
                    case OBJECT_SPRITE:
                        Script_UpdateSprite(entry->object);
                        break;
                    case OBJECT_EFFECT:
                        Script_UpdateEffect(entry->object);
                        break;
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
