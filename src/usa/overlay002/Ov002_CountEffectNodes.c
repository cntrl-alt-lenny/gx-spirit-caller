#include "../game/ov002_effects.h"

int Ov002_CountEffectNodes(int index, int effectId) {
    int count = 0;

    while (index != 0) {
        Ov002Node *entry = &gOv002_Duel_EffectNodes[index];
        unsigned int kind = entry->kind;
        int next = entry->next;

        if (kind < FIRST_LINK_KIND) {
            unsigned short id = entry->effectId;
            if (id == effectId) {
                count++;
            }
        }
        index = next;
    }
    return count;
}
