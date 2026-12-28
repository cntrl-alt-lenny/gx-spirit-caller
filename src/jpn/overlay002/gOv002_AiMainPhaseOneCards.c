/* gOv002_AiMainPhaseOneCards: the computer's tests before it uses a card in its own turn
 * (Ov002_AiUsesGraverobber, Ov002_AiTryMainPhaseOneCards). */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiAlwaysAcceptCard;
extern CardFunction Ov002_AiHasFittingOpposingSlot;
extern CardFunction Ov002_AiHasNoFittingOwnSlot;
extern CardFunction Ov002_AiUsesDestinyHeroDasher;
extern CardFunction Ov002_AiUsesBlackIllusionRitual;
extern CardFunction Ov002_AiShouldClearBothMonsterRows;
extern CardFunction Ov002_AiUsesSpecialHurricane;
extern CardFunction Ov002_AiShouldClearOpposingMonsters;
extern CardFunction Ov002_AiShouldRemoveSelectedMonster;
extern CardFunction Ov002_AiUsesFinalDestiny;
extern CardFunction Ov002_AiWantsOpponentForTribute;
extern CardFunction Ov002_AiUsesSoulExchange;
extern CardFunction Ov002_AiUsesShareThePain;
extern CardFunction Ov002_AiUsesMysticBox;
extern CardFunction Ov002_AiUsesControlEquip;
extern CardFunction Ov002_AiUsesFallingDown;
extern CardFunction Ov002_AiUsesMindControl;
extern CardFunction Ov002_AiUsesMonsterReborn;
extern CardFunction Ov002_AiUsesSilentFiend;
extern CardFunction Ov002_AiChooseWorthwhileRevival;
extern CardFunction Ov002_AiUsesTheShallowGrave;
extern CardFunction Ov002_AiUsesTributeDoll;
extern CardFunction Ov002_AiUsesDarkMagicCurtain;
extern CardFunction Ov002_AiUsesGraverobber;
extern CardFunction Ov002_AiUsesAncientGearFactory;
extern CardFunction Ov002_AiUsesStopDefense;
extern CardFunction Ov002_AiUsesCurseOfAnubis;
extern CardFunction Ov002_AiCanBeatAttackerInDefense;
extern CardFunction Ov002_AiCanBeatMonsterAfterPositionChange;
extern CardFunction Ov002_AiUsesReverseTrap;
extern CardFunction Ov002_AiUsesShieldSword;
extern CardFunction Ov002_AiUsesCardDestruction;
extern CardFunction Ov002_AiUsesExchange;
extern CardFunction Ov002_AiUsesMegamorph;
extern CardFunction Ov002_AiShouldRecoverPriorityCard;
extern CardFunction Ov002_AiUsesBlastWithChain;
extern CardFunction Ov002_AiHasEquipTargetWith1300Attack;
extern CardFunction Ov002_AiAcceptsEquipOnStrongMonster;
extern CardFunction Ov002_AiUsesBusterRancher;
extern CardFunction Ov002_AiUsesHeartOfClearWater;
extern CardFunction Ov002_AiUsesBigEvolutionPill;
extern CardFunction Ov002_AiUsesRiryoku;
extern CardFunction Ov002_AiShouldReplaceHand;
extern CardFunction Ov002_AiUsesMagicalMallet;
extern CardFunction Ov002_AiUsesMassSummonFromRemoved;
extern CardFunction Ov002_AiUsesReturnFromTheDifferentDimension;
extern CardFunction Ov002_AiUsesBigWaveSmallWave;
extern CardFunction Ov002_AiUsesBeckoningLight;
extern CardFunction Ov002_AiChooseListCardAtLeastLevelFive;
extern CardFunction Ov002_AiUsesCard5181;
extern CardFunction Ov002_AiUsesThePuppetMagicOfDarkRuler;
extern CardFunction Ov002_AiIsBehindOrHasPriorityTarget;
extern CardFunction Ov002_AiUsesBatteryCharger;

const CardFunctionEntry gOv002_AiMainPhaseOneCards[185] = {
    { 0x12cc, Ov002_AiAlwaysAcceptCard },
    { 0x1308, Ov002_AiAlwaysAcceptCard },
    { 0x1739, Ov002_AiAlwaysAcceptCard },
    { 0x1548, Ov002_AiAlwaysAcceptCard },
    { 0x1104, Ov002_AiAlwaysAcceptCard },
    { 0x1233, Ov002_AiHasNoFittingOwnSlot },
    { 0x1236, Ov002_AiHasNoFittingOwnSlot },
    { 0x123a, Ov002_AiHasNoFittingOwnSlot },
    { 0x123c, Ov002_AiHasNoFittingOwnSlot },
    { 0x123d, Ov002_AiHasNoFittingOwnSlot },
    { 0x123e, Ov002_AiHasNoFittingOwnSlot },
    { 0x1304, Ov002_AiHasNoFittingOwnSlot },
    { 0x1305, Ov002_AiHasNoFittingOwnSlot },
    { 0x179e, Ov002_AiUsesSpecialHurricane },
    { 0x10f7, Ov002_AiShouldClearOpposingMonsters },
    { 0x16d1, Ov002_AiShouldClearBothMonsterRows },
    { 0x10f6, Ov002_AiShouldClearBothMonsterRows },
    { 0x14aa, Ov002_AiAlwaysAcceptCard },
    { 0x1440, Ov002_AiAlwaysAcceptCard },
    { 0x12fc, Ov002_AiWantsOpponentForTribute },
    { 0x12c3, Ov002_AiWantsOpponentForTribute },
    { 0x18c6, Ov002_AiWantsOpponentForTribute },
    { 0x13eb, Ov002_AiUsesSoulExchange },
    { 0x1322, Ov002_AiUsesControlEquip },
    { 0x169a, Ov002_AiUsesFallingDown },
    { 0x12d1, Ov002_AiUsesMindControl },
    { 0x14e0, Ov002_AiAlwaysAcceptCard },
    { 0x17f2, Ov002_AiShouldRemoveSelectedMonster },
    { 0x12f8, Ov002_AiHasFittingOpposingSlot },
    { 0x145e, Ov002_AiHasFittingOpposingSlot },
    { 0x1773, Ov002_AiHasFittingOpposingSlot },
    { 0x1970, Ov002_AiHasFittingOpposingSlot },
    { 0x166f, Ov002_AiHasFittingOpposingSlot },
    { 0x1319, Ov002_AiUsesShareThePain },
    { 0x1711, Ov002_AiShouldRemoveSelectedMonster },
    { 0x12e3, Ov002_AiShouldRemoveSelectedMonster },
    { 0x1430, Ov002_AiUsesMysticBox },
    { 0x15e9, Ov002_AiIsBehindOrHasPriorityTarget },
    { 0x1844, Ov002_AiIsBehindOrHasPriorityTarget },
    { 0x15df, Ov002_AiAlwaysAcceptCard },
    { 0x1668, Ov002_AiAlwaysAcceptCard },
    { 0x179f, Ov002_AiAlwaysAcceptCard },
    { 0x1461, Ov002_AiShouldClearOpposingMonsters },
    { 0x18cc, Ov002_AiUsesBatteryCharger },
    { 0x12ea, Ov002_AiUsesMonsterReborn },
    { 0x14f7, Ov002_AiUsesSilentFiend },
    { 0x1366, Ov002_AiChooseWorthwhileRevival },
    { 0x137d, Ov002_AiChooseWorthwhileRevival },
    { 0x1536, Ov002_AiChooseWorthwhileRevival },
    { 0x15e6, Ov002_AiChooseWorthwhileRevival },
    { 0x14f7, Ov002_AiChooseWorthwhileRevival },
    { 0x1880, Ov002_AiChooseWorthwhileRevival },
    { 0x1881, Ov002_AiChooseWorthwhileRevival },
    { 0x19d7, Ov002_AiChooseWorthwhileRevival },
    { 0x1a36, Ov002_AiChooseWorthwhileRevival },
    { 0x1a12, Ov002_AiChooseWorthwhileRevival },
    { 0x1365, Ov002_AiUsesTheShallowGrave },
    { 0x15ed, Ov002_AiUsesTributeDoll },
    { 0x12de, Ov002_AiUsesDarkMagicCurtain },
    { 0x1712, Ov002_AiUsesMassSummonFromRemoved },
    { 0x17be, Ov002_AiUsesReturnFromTheDifferentDimension },
    { 0x1944, Ov002_AiChooseListCardAtLeastLevelFive },
    { 0x1446, Ov002_AiChooseListCardAtLeastLevelFive },
    { 0x143d, Ov002_AiUsesCard5181 },
    { 0x14c1, Ov002_AiUsesThePuppetMagicOfDarkRuler },
    { 0x1379, Ov002_AiUsesGraverobber },
    { 0x19b1, Ov002_AiAlwaysAcceptCard },
    { 0x1a02, Ov002_AiAlwaysAcceptCard },
    { 0x1a61, Ov002_AiUsesDestinyHeroDasher },
    { 0x1af6, Ov002_AiHasFittingOpposingSlot },
    { 0x19ad, Ov002_AiUsesAncientGearFactory },
    { 0x1247, Ov002_AiAlwaysAcceptCard },
    { 0x1245, Ov002_AiAlwaysAcceptCard },
    { 0x1244, Ov002_AiAlwaysAcceptCard },
    { 0x1248, Ov002_AiAlwaysAcceptCard },
    { 0x124a, Ov002_AiAlwaysAcceptCard },
    { 0x124b, Ov002_AiAlwaysAcceptCard },
    { 0x124d, Ov002_AiAlwaysAcceptCard },
    { 0x125c, Ov002_AiAlwaysAcceptCard },
    { 0x125a, Ov002_AiAlwaysAcceptCard },
    { 0x125f, Ov002_AiAlwaysAcceptCard },
    { 0x125e, Ov002_AiAlwaysAcceptCard },
    { 0x1262, Ov002_AiAlwaysAcceptCard },
    { 0x1261, Ov002_AiAlwaysAcceptCard },
    { 0x1277, Ov002_AiAlwaysAcceptCard },
    { 0x12c2, Ov002_AiUsesBlackIllusionRitual },
    { 0x13ef, Ov002_AiAlwaysAcceptCard },
    { 0x1438, Ov002_AiAlwaysAcceptCard },
    { 0x1442, Ov002_AiAlwaysAcceptCard },
    { 0x15e1, Ov002_AiAlwaysAcceptCard },
    { 0x1659, Ov002_AiAlwaysAcceptCard },
    { 0x1697, Ov002_AiAlwaysAcceptCard },
    { 0x1699, Ov002_AiAlwaysAcceptCard },
    { 0x18ce, Ov002_AiAlwaysAcceptCard },
    { 0x18cf, Ov002_AiAlwaysAcceptCard },
    { 0x1698, Ov002_AiAlwaysAcceptCard },
    { 0x1716, Ov002_AiAlwaysAcceptCard },
    { 0x19d9, Ov002_AiAlwaysAcceptCard },
    { 0x1237, Ov002_AiUsesMegamorph },
    { 0x10d3, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10d4, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10d5, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10d6, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10d7, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10d8, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10d9, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10da, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10db, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10dc, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10dd, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10de, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10df, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10e0, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10e1, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10e2, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10e3, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10e5, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10e7, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10e8, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10e9, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10ea, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10eb, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10ec, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10ed, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x10ee, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1234, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1238, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1242, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x12c6, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x12ee, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x12ef, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1309, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x131a, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1392, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x13f4, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x13f6, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x145c, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x145d, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1467, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1496, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x149f, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1625, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x165c, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x165d, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x165e, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x165f, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x17fa, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x17fb, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x145b, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x14ed, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x150c, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x193a, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1992, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x197c, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x150a, Ov002_AiUsesHeartOfClearWater },
    { 0x1514, Ov002_AiUsesBlastWithChain },
    { 0x1759, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x1660, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x1aba, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x159e, Ov002_AiUsesBusterRancher },
    { 0x1aa3, Ov002_AiUsesBigEvolutionPill },
    { 0x1391, Ov002_AiUsesRiryoku },
    { 0x1257, Ov002_AiUsesReverseTrap },
    { 0x17b3, Ov002_AiUsesCurseOfAnubis },
    { 0x130a, Ov002_AiCanBeatAttackerInDefense },
    { 0x1913, Ov002_AiCanBeatAttackerInDefense },
    { 0x10e6, Ov002_AiUsesStopDefense },
    { 0x1581, Ov002_AiCanBeatMonsterAfterPositionChange },
    { 0x1909, Ov002_AiCanBeatMonsterAfterPositionChange },
    { 0x12cb, Ov002_AiUsesShieldSword },
    { 0x12d5, Ov002_AiUsesCardDestruction },
    { 0x1462, Ov002_AiUsesExchange },
    { 0x147e, Ov002_AiAlwaysAcceptCard },
    { 0x1321, Ov002_AiUsesFinalDestiny },
    { 0x17f9, Ov002_AiUsesBigWaveSmallWave },
    { 0x1769, Ov002_AiUsesBeckoningLight },
    { 0x198d, Ov002_AiUsesMagicalMallet },
    { 0x16d9, Ov002_AiShouldReplaceHand },
    { 0x14e8, Ov002_AiShouldReplaceHand },
    { 0x187a, Ov002_AiShouldRecoverPriorityCard },
    { 0x14ea, Ov002_AiShouldRecoverPriorityCard },
    { 0x1436, Ov002_AiAlwaysAcceptCard },
    { 0x1567, Ov002_AiAlwaysAcceptCard },
    { 0x1924, Ov002_AiAlwaysAcceptCard },
    { 0x1888, Ov002_AiAlwaysAcceptCard },
};
