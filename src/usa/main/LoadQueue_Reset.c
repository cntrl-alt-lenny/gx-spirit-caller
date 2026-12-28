#include "../game/script_state.h"

extern void Task_Invoke(void *block);

/* The original advances the end of the ring, so it only frees data at the front. */
int LoadQueue_Reset(void) {
    ScriptShared *shared = &gScriptShared;
    ScriptLoadRequest *entry;
    short index = gScriptShared.loadStart;

    if (index != gScriptShared.loadEnd) {
        do {
            entry = &shared->loads[index];
            if (entry->data != 0) {
                Task_Invoke(entry->data);
                entry->data = 0;
            }
            shared->loadEnd++;
            if (shared->loadEnd >= SCRIPT_LOADS) {
                shared->loadEnd = 0;
            }
            index = shared->loadStart;
        } while (index != shared->loadEnd);
    }
    return 1;
}
