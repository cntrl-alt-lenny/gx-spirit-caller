#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersWithFilters(int side, int x, int y);
extern int Ov002_CountMonsters(int player);
extern int Ov002_IsBattlePhaseAllowed(int player);
extern int Ov002_AiIsBattleResistantMonster(int cardId);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);
extern int Ov002_GetSlotAttack(int player, int slot);

/* Whether the opponent has at least as many face-up monsters in Attack Position as the player has
 * monsters, and a monster in Attack Position whose attack alone could take the player's last life
 * points. Never with a battle-resistant monster on the player's side. */
int Ov002_AiAtRiskOfLethalAttack(int player) {
    int unblocked;
    int slot;

    unblocked = Ov002_CountMonstersWithFilters(1 - player, 1, 1);
    unblocked = unblocked + 1 - Ov002_CountMonsters(player);
    if (Ov002_IsBattlePhaseAllowed(1 - player) == 0) {
        return 0;
    }
    if (unblocked <= 0) {
        return 0;
    }
    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (Ov002_AiIsBattleResistantMonster(SLOT(player, slot).card.id) != 0) {
            return 0;
        }
    }
    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (SLOT(1 - player, slot).card.id != 0 && SLOT(1 - player, slot).battlePosition == 0) {
            if (Ov002_PassesAttackRestrictions(1 - player, slot, 1) != 0) {
                if (DUEL.players[player & 1].lifePoints <= Ov002_GetSlotAttack(1 - player, slot)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
