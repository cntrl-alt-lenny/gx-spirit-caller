#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern const Ov002AiRule gOv002_AiOpeningPlayRules[67];

extern int Ov002_AiTryActivateCard(int player, const Ov002AiRule *rule);
extern int Ov002_AiShouldSetBackRow(int player, int checkHand);
extern int Ov002_AiTrySetSpellOrTrap(int player);
extern int Ov002_AiTryEffectsAndFlips(int player);
extern int Ov002_AiTrySpecialSummon(int player, int allowTributes);

int Ov002_AiRunOpeningPlays(void) {
    int player = TURN.turnPlayer;
    unsigned int i;
    const Ov002AiRule *rule;

    switch (AI_STATE.substep) {
    case 0:
        rule = gOv002_AiOpeningPlayRules;
        for (i = 0; i < 67; i++) {
            if (Ov002_AiTryActivateCard(player, rule) != 0) {
                return 0;
            }
            rule++;
        }
        (AI_STATE.substep)++;
        /* fallthrough */
    case 1:
        if (Ov002_AiShouldSetBackRow(player, 0) != 0) {
            if (Ov002_AiTrySetSpellOrTrap(player) != 0) {
                return 0;
            }
        }
        (AI_STATE.substep)++;
        /* fallthrough */
    case 2:
        if (Ov002_AiTryEffectsAndFlips(player) != 0) {
            return 0;
        }
        (AI_STATE.substep)++;
        /* fallthrough */
    case 3:
        if (Ov002_AiTrySpecialSummon(player, 0) != 0) {
            return 0;
        }
        (AI_STATE.substep)++;
        /* fallthrough */
    default:
        return 1;
    }
}
