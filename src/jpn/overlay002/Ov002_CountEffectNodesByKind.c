#include "../game/ov002_effects.h"

int Ov002_CountEffectNodesByKind(int index, int effectId, int wantedKind) {
    int count = 0;

    while (index != 0) {
        Ov002Node *entry = &data_ov002_022d0570[index];
        unsigned int kind = entry->kind;
        int next = entry->next;

        if (kind < FIRST_LINK_KIND) {
            unsigned short id = entry->effectId;
            if (id == effectId && kind == wantedKind) {
                count++;
            }
        }
        index = next;
    }
    return count;
}
