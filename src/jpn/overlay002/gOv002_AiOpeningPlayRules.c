/* gOv002_AiOpeningPlayRules: the computer's tests before it uses a card in its own turn
 * (Ov002_AiRunOpeningPlays). */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiAlwaysAcceptCard;
extern CardFunction Ov002_AiHasFittingOpposingSlot;
extern CardFunction Ov002_AiAcceptsFieldDuplicate;
extern CardFunction Ov002_AiHasListableCards;
extern CardFunction Ov002_AiShouldGainLife;
extern CardFunction Ov002_AiShouldUseBurnCard;
extern CardFunction Ov002_AiUsesColdWave;
extern CardFunction Ov002_AiUsesTremendousFire;
extern CardFunction Ov002_AiUsesHarpiesFeatherDuster;
extern CardFunction Ov002_AiHasPriorityOpposingBackRow;
extern CardFunction Ov002_AiUsesGiantTrunade;
extern CardFunction Ov002_AiShouldClearBackRows;
extern CardFunction Ov002_AiUsesSoulRelease;
extern CardFunction Ov002_AiUsesWindstormOfEtaqua;
extern CardFunction Ov002_AiUsesToonWorld;
extern CardFunction Ov002_AiUsesCathedralOfNobles;
extern CardFunction Ov002_AiShouldActivateFieldEffect;
extern CardFunction Ov002_AiShouldClearBothMonsterRows;
extern CardFunction Ov002_AiUsesCostDown;
extern CardFunction Ov002_AiUsesLevelConversionLab;
extern CardFunction Ov002_AiUsesMetalmorph;
extern CardFunction Ov002_AiUsesThunderDragon;
extern CardFunction Ov002_AiUsesKingOfTheSwamp;

const CardFunctionEntry gOv002_AiOpeningPlayRules[67] = {
    { 0x1407, Ov002_AiUsesColdWave },
    { 0x1246, Ov002_AiUsesHarpiesFeatherDuster },
    { 0x131b, Ov002_AiShouldClearBackRows },
    { 0x14df, Ov002_AiShouldClearBackRows },
    { 0x15fe, Ov002_AiAcceptsFieldDuplicate },
    { 0x17a3, Ov002_AiAcceptsFieldDuplicate },
    { 0x16d1, Ov002_AiShouldClearBothMonsterRows },
    { 0x10f6, Ov002_AiShouldClearBothMonsterRows },
    { 0x12eb, Ov002_AiHasFittingOpposingSlot },
    { 0x12e6, Ov002_AiHasFittingOpposingSlot },
    { 0x149b, Ov002_AiHasFittingOpposingSlot },
    { 0x132d, Ov002_AiHasPriorityOpposingBackRow },
    { 0x137c, Ov002_AiHasPriorityOpposingBackRow },
    { 0x132e, Ov002_AiUsesGiantTrunade },
    { 0x1363, Ov002_AiHasFittingOpposingSlot },
    { 0x1364, Ov002_AiHasFittingOpposingSlot },
    { 0x10f8, Ov002_AiShouldGainLife },
    { 0x10f9, Ov002_AiShouldGainLife },
    { 0x10fa, Ov002_AiShouldGainLife },
    { 0x10fb, Ov002_AiShouldGainLife },
    { 0x10fc, Ov002_AiShouldGainLife },
    { 0x12e8, Ov002_AiShouldGainLife },
    { 0x1761, Ov002_AiShouldGainLife },
    { 0x141f, Ov002_AiShouldGainLife },
    { 0x15e7, Ov002_AiShouldGainLife },
    { 0x159b, Ov002_AiAcceptsFieldDuplicate },
    { 0x1460, Ov002_AiAlwaysAcceptCard },
    { 0x1101, Ov002_AiUsesTremendousFire },
    { 0x1100, Ov002_AiShouldUseBurnCard },
    { 0x10ff, Ov002_AiShouldUseBurnCard },
    { 0x10fd, Ov002_AiShouldUseBurnCard },
    { 0x10fe, Ov002_AiShouldUseBurnCard },
    { 0x12e9, Ov002_AiShouldUseBurnCard },
    { 0x1307, Ov002_AiShouldUseBurnCard },
    { 0x1460, Ov002_AiShouldUseBurnCard },
    { 0x188b, Ov002_AiShouldUseBurnCard },
    { 0x1324, Ov002_AiAlwaysAcceptCard },
    { 0x1325, Ov002_AiAlwaysAcceptCard },
    { 0x132b, Ov002_AiAlwaysAcceptCard },
    { 0x12c8, Ov002_AiAlwaysAcceptCard },
    { 0x159a, Ov002_AiAlwaysAcceptCard },
    { 0x149e, Ov002_AiAlwaysAcceptCard },
    { 0x17a7, Ov002_AiAlwaysAcceptCard },
    { 0x17dd, Ov002_AiAlwaysAcceptCard },
    { 0x114f, Ov002_AiUsesThunderDragon },
    { 0x179c, Ov002_AiUsesKingOfTheSwamp },
    { 0x132f, Ov002_AiAlwaysAcceptCard },
    { 0x12f9, Ov002_AiUsesSoulRelease },
    { 0x1389, Ov002_AiUsesWindstormOfEtaqua },
    { 0x15c7, Ov002_AiUsesCostDown },
    { 0x18d9, Ov002_AiUsesLevelConversionLab },
    { 0x12be, Ov002_AiUsesToonWorld },
    { 0x15a1, Ov002_AiHasListableCards },
    { 0x1534, Ov002_AiHasListableCards },
    { 0x1a67, Ov002_AiShouldActivateFieldEffect },
    { 0x1238, Ov002_AiUsesMetalmorph },
    { 0x15a2, Ov002_AiAcceptsFieldDuplicate },
    { 0x15ec, Ov002_AiAcceptsFieldDuplicate },
    { 0x187b, Ov002_AiAcceptsFieldDuplicate },
    { 0x150f, Ov002_AiAcceptsFieldDuplicate },
    { 0x1403, Ov002_AiAcceptsFieldDuplicate },
    { 0x146f, Ov002_AiUsesCathedralOfNobles },
    { 0x14cf, Ov002_AiAcceptsFieldDuplicate },
    { 0x16da, Ov002_AiAcceptsFieldDuplicate },
    { 0x1a33, Ov002_AiAcceptsFieldDuplicate },
    { 0x1444, Ov002_AiAcceptsFieldDuplicate },
    { 0x19da, Ov002_AiAcceptsFieldDuplicate },
};
