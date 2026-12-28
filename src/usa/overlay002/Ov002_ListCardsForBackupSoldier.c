#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsEffectMonster(int id);

/* Monsters without an effect and with at most 1500 ATK in the player's graveyard. */
void Ov002_ListCardsForBackupSoldier(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        int id = DUEL.players[player & 1].grave[i].id;

        if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 1500 &&
                Card_IsEffectMonster(id) == 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
