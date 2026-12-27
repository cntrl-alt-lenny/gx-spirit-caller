#include "../game/ov002_effects.h"

Ov002Node *Ov002_FindEffectNodeByKind(int index, int effectId, int kind) {
    Ov002Node *entry;

    if (index == 0) {
        goto notfound;
    }
    do {
        entry = &data_ov002_022d0570[index];
        index = entry->next;
        if (entry->kind < FIRST_LINK_KIND && entry->effectId == effectId && entry->kind == kind) {
            return entry;
        }
    } while (index != 0);
notfound:
    return 0;
}
