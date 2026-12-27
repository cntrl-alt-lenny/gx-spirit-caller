#include "../game/ov002_effects.h"

extern void Ov002_ClearDuelBytes(void *dst, int size);

/* Redirect every head and predecessor, including the two saved battle slots. */
void Ov002_DeleteEffectNode(int index) {
    unsigned int next;
    int side, slot, copy, other;
    char *saved;

    next = DUEL.nodes[index].next;
    Ov002_ClearDuelBytes(&DUEL.nodes[index], sizeof(Ov002Node));
    saved = (char *)&BATTLE;
    side = 0;
    do {
        slot = 0;
        do {
            if (index == SLOT(side, slot).chain) {
                SLOT(side, slot).chain = (u16)next;
            }
            slot++;
        } while (slot <= PLAYER_EFFECTS);
        if (index == ((Ov002Battle *)saved)->savedSlots[0].chain) {
            ((Ov002Battle *)saved)->savedSlots[0].chain = (u16)next;
        }
        side++;
        saved += sizeof(Ov002Slot);
    } while (side < 2);
    for (copy = 1; copy < OV002_COPY_COUNT; copy++) {
        if (index == DUEL.records[copy].chain) {
            DUEL.records[copy].chain = (u16)next;
        }
    }
    for (other = 1; other < OV002_NODE_COUNT; other++) {
        if (index == DUEL.nodes[other].next) {
            DUEL.nodes[other].next = (u16)next;
        }
    }
}
