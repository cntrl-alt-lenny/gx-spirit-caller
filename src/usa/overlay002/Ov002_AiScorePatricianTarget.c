#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_stats.h"

/* Scores a monster as the new target of the current attack. A defence position scores at most 2
 * and an attack position twice its ATK margin over the attacker. */
int Ov002_AiScorePatricianTarget(int player, int slotIndex) {
    int stats[AI_STAT_WORDS];
    int attackerAttack = Ov002_GetSlotAttack(BATTLE.player, BATTLE.slot);

    Ov002_AiGetMonsterStats(player, slotIndex, stats);
    if (SLOT(player, slotIndex).battlePosition != 0) {
        int margin = stats[AI_STAT_DEFENCE] + 1 - attackerAttack;
        int notPatrician = SLOT(player, slotIndex).card.id != PATRICIAN_OF_DARKNESS;
        if (margin > 0) {
            margin = 0;
        }
        return notPatrician + (margin + 1);
    }
    return (stats[AI_STAT_ATTACK] - attackerAttack) * 2;
}
