#include "../game/ov002_battle.h"

extern int Ov002_CanAttackMonster(int player, int slot, int targetPlayer, int targetSlot,
        int checkRestrictions);

/* A replay depends on the whole choice of targets, including the empty slots. */
void Ov002_SaveAttackChoices(AttackSnapshot *snapshot) {
    int slot;
    u32 copy;
    Ov002CardWord *card;

    card = &DUEL.players[BATTLE.player & 1].slots[BATTLE.slot].card;
    copy = COPY_AT(card);
    snapshot->attackerCopy = copy;
    snapshot->attackerCount = DUEL.records[copy].count;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        card = &DUEL.players[BATTLE.other & 1].slots[slot].card;
        copy = COPY_AT(card);
        snapshot->targetCopy[slot] = copy;
        snapshot->targetCount[slot] = DUEL.records[copy].count;
        snapshot->canAttack[slot] =
            Ov002_CanAttackMonster(BATTLE.player, BATTLE.slot, BATTLE.other, slot, 0);
    }
}
