#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int);
extern int Ov002_AiCountPriorityMonsterTargets(int effect, int player, ...);

int Ov002_AiUsesObeliskTheTormentor(Ov002Effect *effect) {
    int count = 0;
    int i;

    Ov002Slot *slot;
    int offset;
    char *row;
    /* The game compares the negated count, which is always zero or one. */
    if ((!Ov002_CountMonsters(effect->player)) < 3) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets((int)effect, 1 - effect->player, 0)) {
        return 1;
    }
    row = (char *)&DUEL + ((1 - effect->player) & 1) * (int)sizeof(Ov002Player);
    slot = (Ov002Slot *)(row + 0x30);
    for (i = 0, offset = 0; i < MONSTER_SLOTS; i++, offset += sizeof(Ov002Slot)) {
        if (slot->card.id && *(u16 *)(row + offset + 0x36)) {
            count++;
        }
        slot++;
    }
    return count >= 3;
}
