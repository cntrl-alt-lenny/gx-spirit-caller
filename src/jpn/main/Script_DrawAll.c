#include "../game/script_state.h"

typedef struct Camera Camera;
typedef struct Obj Obj;
typedef struct Obj02025880 Obj02025880;
extern void func_0208e7a8(void);
extern int Script_ResetModelDrawCounter(void);
extern int Script_ApplyCamera(Camera *p);
extern int Script_ApplyLights(Obj *o);
extern int Script_DrawModel(Obj02025880 *o);
extern int Script_DrawBackground(void *o);
extern int Script_DrawSprite(Obj *object);
extern int Script_ApplyEffect(Obj *o);
extern int Script_SendSpriteLists(void);
extern int func_02021bd4(void);

int Script_DrawAll(ScriptPlayer *player) {
    Script *script;
    int i;
    ScriptEntry *entry;

    func_0208e7a8();
    Script_ResetModelDrawCounter();
    for (player->current = 0; player->current < SCRIPT_SLOTS; player->current++) {
        script = &player->slots[player->current];
        if (script->commands != 0 && !script->paused) {
            i = 0;
            if (script->count > 0) {
                entry = script->entries;
                do {
                    switch (entry->type) {
                    case 1: Script_ApplyCamera(entry->object); break;
                    case 2: Script_ApplyLights(entry->object); break;
                    case 3: Script_DrawModel(entry->object); break;
                    case 4: Script_DrawBackground(entry->object); break;
                    case 5: Script_DrawSprite(entry->object); break;
                    case 6: Script_ApplyEffect(entry->object); break;
                    }
                    i++;
                    entry++;
                } while (i < script->count);
            }
        }
    }
    Script_SendSpriteLists();
    func_02021bd4();
    return 1;
}
