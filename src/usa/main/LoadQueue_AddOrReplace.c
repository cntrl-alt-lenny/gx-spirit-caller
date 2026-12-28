#include "../game/script_objects.h"

extern void Task_Invoke(void *block);

/* Queues a load. One already queued for the same place is replaced. */
int LoadQueue_AddOrReplace(ScriptLoadRequest *request) {
    ScriptShared *shared = &gScriptShared;
    ScriptLoadRequest *entry;
    int i, found;

    if (!request->name[0]) {
        return 0;
    }
    if (shared->loadStart != shared->loadEnd) {
        i = shared->loadStart;
        found = 0;
        while (i != shared->loadEnd) {
            entry = &shared->loads[i];
            switch (entry->type) {
            case LOAD_TEXTURE:
                found = entry->type == request->type && entry->texture == request->texture &&
                    entry->palette == request->palette;
                break;
            case LOAD_BACKGROUND:
            case LOAD_SPRITE:
                found = entry->type == request->type && entry->out->layer == request->out->layer &&
                    entry->out->tileOffset == request->out->tileOffset &&
                    entry->out->paletteOffset == request->out->paletteOffset &&
                    entry->out->useExtendedPalette == request->out->useExtendedPalette;
                break;
            }
            if (found) {
                if (entry->data) {
                    Task_Invoke(entry->data);
                }
                *entry = *request;
                return 1;
            }
            i++;
            if (i >= SCRIPT_LOADS) {
                i = 0;
            }
        }
    }
    if (shared->loadEnd == shared->loadStart - 1 ||
        (shared->loadEnd == SCRIPT_LOADS - 1 && shared->loadStart == 0)) {
        return 0;
    }
    entry = &shared->loads[shared->loadEnd];
    *entry = *request;
    shared->loadEnd++;
    if (shared->loadEnd >= SCRIPT_LOADS) {
        shared->loadEnd = 0;
    }
    return 1;
}
