#include "../game/script_objects.h"

int LoadQueue_CancelParts(ScriptLoadCancel *cancel) {
    ScriptShared *shared = &gScriptShared;
    int i;
    ScriptLoadRequest *entry;
    int kind;
    int end;
    int found;

    if (gScriptShared.loadStart != gScriptShared.loadEnd) {
        i = shared->loadStart;
        end = shared->loadEnd;
        if (i != end) {
            kind = cancel->match;
            do {
                entry = &shared->loads[i];
                found = 0;
                switch (kind) {
                case 0:
                    if (entry->arg == cancel->owner) {
                        found = 1;
                    }
                    break;
                }
                if (found) {
                    switch (entry->type) {
                    case LOAD_TEXTURE:
                        switch (cancel->parts) {
                        case CANCEL_ALL:
                            entry->texture = -1;
                            entry->palette = -1;
                            entry->callback = 0;
                            entry->arg = 0;
                            break;
                        case CANCEL_TEXTURE:
                            entry->texture = -1;
                            break;
                        case CANCEL_PALETTE:
                            entry->palette = -1;
                            break;
                        case CANCEL_CALLBACK:
                            entry->callback = 0;
                            entry->arg = 0;
                            break;
                        }
                        break;
                    case LOAD_BACKGROUND:
                    case LOAD_SPRITE:
                        switch (cancel->parts) {
                        case CANCEL_ALL:
                            entry->out->tileOffset = -1;
                            entry->out->paletteOffset = -1;
                            entry->callback = 0;
                            entry->arg = 0;
                            break;
                        case CANCEL_TEXTURE:
                            entry->out->tileOffset = -1;
                            break;
                        case CANCEL_PALETTE:
                            entry->out->paletteOffset = -1;
                            break;
                        case CANCEL_CALLBACK:
                            entry->callback = 0;
                            entry->arg = 0;
                            break;
                        }
                        break;
                    }
                    return 1;
                }
                i++;
                if (i >= SCRIPT_LOADS) {
                    i = 0;
                }
            } while (i != end);
        }
    }
    return 0;
}
