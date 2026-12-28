#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);
extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);

/* Meant for a priority target or three opposing monsters in defence position. */
int Ov002_AiUsesObeliskTheTormentor(Ov002Effect *effect) {
    int count = 0;
    int slot;

    /* The game compares the negated count, which is always zero or one, so it stops here. */
    if ((!Ov002_CountMonsters(effect->player)) < 3) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0)) {
        return 1;
    }
    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (SLOT(1 - effect->player, slot).card.id &&
                SLOT(1 - effect->player, slot).battlePosition) {
            count++;
        }
    }
    return count >= 3;
}
