#include "../game/script_state.h"

/* The index counts only objects of the requested type. */
void *Script_FindObject(Script *script, int type, int index) {
    int i;
    int found = 0;

    i = found;
    while (i < script->count) {
        ScriptEntry *entry = &script->entries[i];

        if (entry->type == type) {
            if (found == index) {
                return entry->object;
            }
            found++;
        }
        i++;
    }
    return 0;
}
