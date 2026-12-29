/* gOv002_AiBattleCards: the computer's tests before it uses a card in its own turn
 * (Ov002_AiTryBattleCards, the first of two tables). */
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiUsesWildNaturesRelease;
extern CardFunction Ov002_AiOpponentHasDefenseMonster;

const CardFunctionEntry gOv002_AiBattleCards[4] = {
    { WILD_NATURE_S_RELEASE, Ov002_AiUsesWildNaturesRelease },
    { METEORAIN, Ov002_AiOpponentHasDefenseMonster },
    { DRAGONS_RAGE, Ov002_AiOpponentHasDefenseMonster },
    { GORGON_S_EYE, Ov002_AiOpponentHasDefenseMonster },
};
