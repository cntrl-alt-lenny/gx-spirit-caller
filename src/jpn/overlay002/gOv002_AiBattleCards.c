/* gOv002_AiBattleCards: the computer's tests before it uses a card in its own turn
 * (Ov002_AiTryBattleCards, the first of two tables). */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiUsesWildNaturesRelease;
extern CardFunction Ov002_AiOpponentHasDefenseMonster;

const CardFunctionEntry gOv002_AiBattleCards[4] = {
    { 0x16ce, Ov002_AiUsesWildNaturesRelease },
    { 0x15f2, Ov002_AiOpponentHasDefenseMonster },
    { 0x14e3, Ov002_AiOpponentHasDefenseMonster },
    { 0x12bf, Ov002_AiOpponentHasDefenseMonster },
};
