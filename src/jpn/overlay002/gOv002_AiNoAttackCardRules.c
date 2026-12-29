/* gOv002_AiNoAttackCardRules: the computer's tests before it uses a card in its own turn
 * (Ov002_AiTryBattleCards, the second of two tables). */
#include "game/ov002_ai_cards.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai.h"

extern CardFunction Ov002_AiUsesBeastSoulSwap;
extern CardFunction Ov002_AiUsesSpiritualEarthArtKurogane;
extern CardFunction Ov002_AiUsesDeFusion;

const CardFunctionEntry gOv002_AiNoAttackCardRules[5] = {
    { COMBINATION_ATTACK, Ov002_AiAlwaysAcceptCard },
    { CONSCRIPTION, Ov002_AiAlwaysAcceptCard },
    { DE_FUSION, Ov002_AiUsesDeFusion },
    { BEAST_SOUL_SWAP, Ov002_AiUsesBeastSoulSwap },
    { SPIRITUAL_EARTH_ART_KUROGANE, Ov002_AiUsesSpiritualEarthArtKurogane },
};
