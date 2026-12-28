/* gOv002_AiNoAttackCardRules: the computer's tests before it uses a card in its own turn
 * (Ov002_AiTryBattleCards, the second of two tables). */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiAlwaysAcceptCard;
extern CardFunction Ov002_AiUsesBeastSoulSwap;
extern CardFunction Ov002_AiUsesSpiritualEarthArtKurogane;
extern CardFunction Ov002_AiUsesDeFusion;

const CardFunctionEntry gOv002_AiNoAttackCardRules[5] = {
    { 0x15e4, Ov002_AiAlwaysAcceptCard },
    { 0x192f, Ov002_AiAlwaysAcceptCard },
    { 0x13fe, Ov002_AiUsesDeFusion },
    { 0x1889, Ov002_AiUsesBeastSoulSwap },
    { 0x1927, Ov002_AiUsesSpiritualEarthArtKurogane },
};
