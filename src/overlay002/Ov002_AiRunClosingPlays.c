#include "game/ov002_card_tables.h"
#include "game/ov002_ai.h"
#include "game/ov002_turn.h"
#include "game/ov002_field_counts.h"
#include "game/ov002_summon_rules.h"

int Ov002_AiRunClosingPlays(void) {
    int player = TURN.turnPlayer;
    unsigned int i;

    switch (AI_STATE.substep) {
    case 0:
        for (i = 0; i < AI_CLOSING_PLAY_CARDS; i++) {
            if (Ov002_AiTryActivateCard(player, (const Ov002AiRule *)&gOv002_AiClosingPlayCards[i]) != 0) {
                return 0;
            }
        }
        AI_STATE.substep++;
    case 1:
        if (Ov002_CountFreeSpellZones(player) >= 2 && Ov002_CanSetSpellOrTrap(player) != 0 &&
                Ov002_AiShouldUseHandCard(player) != 0 && Ov002_AiShouldSetBackRow(player,
                1) != 0) {
            if (Ov002_AiTrySetSpellOrTrap(player) != 0) {
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
