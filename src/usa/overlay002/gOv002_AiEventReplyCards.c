/* gOv002_AiEventReplyCards: the computer's tests before it answers with a card in a chain
 * (Ov002_AiChooseEventReply). */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiIsOpponentsEndPhase;
extern CardFunction Ov002_AiRepliesWithMaskOfRestrict;
extern CardFunction Ov002_AiRepliesWithSangaKazejinSuijin;
extern CardFunction Ov002_AiRepliesWithInjectionFairyLily;
extern CardFunction Ov002_AiRepliesWithKuriboh;
extern CardFunction Ov002_AiRepliesWithCollectedPower;
extern CardFunction Ov002_AiRepliesWithTimeMachine;
extern CardFunction Ov002_AiRepliesWithRopeOfLife;
extern CardFunction Ov002_AiRepliesWithSkillDrain;
extern CardFunction Ov002_AiRepliesWithSpiritualFireArtKurenai;
extern CardFunction Ov002_AiRepliesWithEdgeHammer;
extern CardFunction Ov002_AiRepliesWithIcarusAttack;
extern CardFunction Ov002_AiRepliesWithMagicalDimension;
extern CardFunction Ov002_AiRepliesWithEarthshaker;
extern CardFunction Ov002_AiRepliesWithSebeksBlessing;
extern CardFunction Ov002_AiRepliesWithTheRegulationOfTribe;
extern CardFunction Ov002_AiRepliesWithBlindDestruction;
extern CardFunction Ov002_AiRepliesWithGraverobbersRetribution;
extern CardFunction Ov002_AiRepliesWithMysticalSpaceTyphoon;
extern CardFunction Ov002_AiHasNewOpposingSetAtEnd;
extern CardFunction Ov002_AiRepliesWithRingOfDestruction;
extern CardFunction Ov002_AiRepliesWithBattleScarred;
extern CardFunction Ov002_AiRepliesWithDestructionRing;
extern CardFunction Ov002_AiRepliesWithJustDesserts;
extern CardFunction Ov002_AiRepliesWithGiftOfTheMysticalElf;
extern CardFunction Ov002_AiRepliesWithTheEyeOfTruth;
extern CardFunction Ov002_AiShouldRevealSetMonsters;
extern CardFunction Ov002_AiRepliesWithAquaChorus;
extern CardFunction Ov002_AiRepliesWithChainDestruction;
extern CardFunction Ov002_AiHasNoOwnSummonEvent;
extern CardFunction Ov002_AiShouldClearOnSummon;
extern CardFunction Ov002_AiRepliesWithTwoProngedAttack;
extern CardFunction Ov002_AiRepliesWithUltimateOffering;
extern CardFunction Ov002_AiRepliesWithCurseOfFiend;
extern CardFunction Ov002_AiRepliesWithSolomonsLawbook;
extern CardFunction Ov002_AiRepliesWithSkullLair;
extern CardFunction Ov002_AiRepliesWithTimeSeal;
extern CardFunction Ov002_AiRepliesWithExchangeOfTheSpirit;
extern CardFunction Ov002_AiRepliesWithFiendComedian;
extern CardFunction Ov002_AiShouldResetFlipMonster;
extern CardFunction Ov002_AiRepliesWithBurstBreath;
extern CardFunction Ov002_AiShouldDiscardForRemoval;
extern CardFunction Ov002_AiRepliesWithKarmaCut;
extern CardFunction Ov002_AiRepliesWithThunderOfRuler;
extern CardFunction Ov002_AiHasEventCardAttackAtLeast1200;
extern CardFunction Ov002_AiRepliesWithNonAggressionArea;
extern CardFunction Ov002_AiRepliesWithAHeroEmerges;
extern CardFunction Ov002_AiRepliesWithTaunt;
extern CardFunction Ov002_AiDealsThousandOrLethal;
extern CardFunction Ov002_AiCanDiscardToHitMoreOpposingSlots;
extern CardFunction Ov002_AiRepliesWithGrandConvergence;
extern CardFunction Ov002_AiRepliesWithXingZhenHu;
extern CardFunction Ov002_AiRepliesWithDisturbanceStrategy;
extern CardFunction Ov002_AiRepliesWithEternalDread;
extern CardFunction Ov002_AiRepliesWithFossilExcavation;
extern CardFunction Ov002_AiRepliesWithVolcanicEruption;
extern CardFunction Ov002_AiRepliesWithOrderToSmash;
extern CardFunction Ov002_AiRepliesWithBubbleIllusion;
extern CardFunction Ov002_AiRepliesWithSuperRejuvenation;
extern CardFunction Ov002_AiHasLinkToReplyTo;
extern CardFunction Ov002_AiRepliesWithAssaultOnGHQ;
extern CardFunction Ov002_AiHasMonsterWithListChoices;
extern CardFunction Ov002_AiIsOpposingDirectAttackOrEnd;
extern CardFunction Ov002_AiRepliesWithAFeintPlan;
extern CardFunction Ov002_AiRepliesWithThreateningRoar;
extern CardFunction Ov002_AiRepliesWithChthonianBlast;
extern CardFunction Ov002_AiRepliesWithOptionHunter;
extern CardFunction Ov002_AiRepliesWithInfernoRecklessSummon;
extern CardFunction Ov002_AiRepliesWithSolemnJudgment;
extern CardFunction Ov002_AiRepliesWithArmoredGlass;
extern CardFunction Ov002_AiRepliesWithDDTrapHole;
extern CardFunction Ov002_AiRepliesWithExarionUniverse;
extern CardFunction Ov002_AiRepliesWithBottomlessShiftingSand;
extern CardFunction Ov002_AiRepliesWithZeroGravity;
extern CardFunction Ov002_AiAlwaysAcceptCard;
extern CardFunction Ov002_AiHasFittingOpposingSlot;
extern CardFunction Ov002_AiHasListableCards;
extern CardFunction Ov002_AiHasNoFittingOwnSlot;

const CardFunctionEntry gOv002_AiEventReplyCards[202] = {
    { 0x1119, Ov002_AiRepliesWithSangaKazejinSuijin },
    { 0x111a, Ov002_AiRepliesWithSangaKazejinSuijin },
    { 0x111b, Ov002_AiRepliesWithSangaKazejinSuijin },
    { 0x13a7, Ov002_AiRepliesWithInjectionFairyLily },
    { 0x0fe0, Ov002_AiRepliesWithKuriboh },
    { 0x1a5b, Ov002_AiAlwaysAcceptCard },
    { 0x1906, Ov002_AiAlwaysAcceptCard },
    { 0x15f3, Ov002_AiAlwaysAcceptCard },
    { 0x124f, Ov002_AiAlwaysAcceptCard },
    { 0x1250, Ov002_AiAlwaysAcceptCard },
    { 0x12e4, Ov002_AiAlwaysAcceptCard },
    { 0x12d7, Ov002_AiAlwaysAcceptCard },
    { 0x168f, Ov002_AiAlwaysAcceptCard },
    { 0x15f8, Ov002_AiHasEventCardAttackAtLeast1200 },
    { 0x15c6, Ov002_AiHasEventCardAttackAtLeast1200 },
    { 0x1352, Ov002_AiAlwaysAcceptCard },
    { 0x135a, Ov002_AiAlwaysAcceptCard },
    { 0x1353, Ov002_AiAlwaysAcceptCard },
    { 0x1354, Ov002_AiAlwaysAcceptCard },
    { 0x140f, Ov002_AiAlwaysAcceptCard },
    { 0x15b5, Ov002_AiAlwaysAcceptCard },
    { 0x14d7, Ov002_AiAlwaysAcceptCard },
    { 0x195d, Ov002_AiAlwaysAcceptCard },
    { 0x1572, Ov002_AiAlwaysAcceptCard },
    { 0x1493, Ov002_AiAlwaysAcceptCard },
    { 0x1883, Ov002_AiAlwaysAcceptCard },
    { 0x198b, Ov002_AiAlwaysAcceptCard },
    { 0x151b, Ov002_AiAlwaysAcceptCard },
    { 0x151c, Ov002_AiAlwaysAcceptCard },
    { 0x1aa9, Ov002_AiAlwaysAcceptCard },
    { 0x184c, Ov002_AiAlwaysAcceptCard },
    { 0x184c, Ov002_AiAlwaysAcceptCard },
    { 0x1a38, Ov002_AiHasNoOwnSummonEvent },
    { 0x1517, Ov002_AiHasNoOwnSummonEvent },
    { 0x1932, Ov002_AiHasNoOwnSummonEvent },
    { 0x1300, Ov002_AiHasNoOwnSummonEvent },
    { 0x12fd, Ov002_AiRepliesWithSolemnJudgment },
    { 0x134c, Ov002_AiHasFittingOpposingSlot },
    { 0x134d, Ov002_AiHasFittingOpposingSlot },
    { 0x134e, Ov002_AiRepliesWithArmoredGlass },
    { 0x134b, Ov002_AiHasFittingOpposingSlot },
    { 0x18d8, Ov002_AiHasNoFittingOwnSlot },
    { 0x14a7, Ov002_AiRepliesWithRopeOfLife },
    { 0x12ba, Ov002_AiRepliesWithTimeMachine },
    { 0x138f, Ov002_AiRepliesWithSebeksBlessing },
    { 0x12cd, Ov002_AiRepliesWithChainDestruction },
    { 0x16e0, Ov002_AiHasNoOwnSummonEvent },
    { 0x1518, Ov002_AiHasNoOwnSummonEvent },
    { 0x192e, Ov002_AiRepliesWithDDTrapHole },
    { 0x13fa, Ov002_AiShouldClearOnSummon },
    { 0x1542, Ov002_AiShouldClearOnSummon },
    { 0x15ad, Ov002_AiRepliesWithNonAggressionArea },
    { 0x132d, Ov002_AiRepliesWithMysticalSpaceTyphoon },
    { 0x137c, Ov002_AiHasNewOpposingSetAtEnd },
    { 0x18dc, Ov002_AiHasFittingOpposingSlot },
    { 0x1665, Ov002_AiHasFittingOpposingSlot },
    { 0x15f0, Ov002_AiRepliesWithThunderOfRuler },
    { 0x12f3, Ov002_AiRepliesWithUltimateOffering },
    { 0x131e, Ov002_AiRepliesWithCurseOfFiend },
    { 0x137e, Ov002_AiRepliesWithSolomonsLawbook },
    { 0x17fc, Ov002_AiRepliesWithTaunt },
    { 0x1973, Ov002_AiIsOpposingDirectAttackOrEnd },
    { 0x172f, Ov002_AiIsOpposingDirectAttackOrEnd },
    { 0x171b, Ov002_AiRepliesWithAHeroEmerges },
    { 0x18d4, Ov002_AiHasListableCards },
    { 0x1a17, Ov002_AiHasListableCards },
    { 0x19b6, Ov002_AiHasListableCards },
    { 0x1990, Ov002_AiHasListableCards },
    { 0x1a6b, Ov002_AiHasListableCards },
    { 0x198e, Ov002_AiRepliesWithInfernoRecklessSummon },
    { 0x14d4, Ov002_AiRepliesWithAFeintPlan },
    { 0x1886, Ov002_AiRepliesWithThreateningRoar },
    { 0x19e0, Ov002_AiRepliesWithOptionHunter },
    { 0x195e, Ov002_AiRepliesWithChthonianBlast },
    { 0x1468, Ov002_AiIsOpponentsEndPhase },
    { 0x17af, Ov002_AiIsOpponentsEndPhase },
    { 0x1540, Ov002_AiRepliesWithBottomlessShiftingSand },
    { 0x184f, Ov002_AiIsOpponentsEndPhase },
    { 0x154c, Ov002_AiRepliesWithExarionUniverse },
    { 0x14d3, Ov002_AiShouldResetFlipMonster },
    { 0x1538, Ov002_AiShouldResetFlipMonster },
    { 0x14f0, Ov002_AiRepliesWithExchangeOfTheSpirit },
    { 0x1885, Ov002_AiAlwaysAcceptCard },
    { 0x1472, Ov002_AiAlwaysAcceptCard },
    { 0x1809, Ov002_AiAlwaysAcceptCard },
    { 0x130c, Ov002_AiAlwaysAcceptCard },
    { 0x1720, Ov002_AiAlwaysAcceptCard },
    { 0x1359, Ov002_AiAlwaysAcceptCard },
    { 0x135d, Ov002_AiAlwaysAcceptCard },
    { 0x1356, Ov002_AiAlwaysAcceptCard },
    { 0x13f7, Ov002_AiAlwaysAcceptCard },
    { 0x1405, Ov002_AiAlwaysAcceptCard },
    { 0x135e, Ov002_AiAlwaysAcceptCard },
    { 0x1361, Ov002_AiAlwaysAcceptCard },
    { 0x123b, Ov002_AiAlwaysAcceptCard },
    { 0x188c, Ov002_AiAlwaysAcceptCard },
    { 0x1306, Ov002_AiAlwaysAcceptCard },
    { 0x1355, Ov002_AiAlwaysAcceptCard },
    { 0x12c8, Ov002_AiAlwaysAcceptCard },
    { 0x1357, Ov002_AiAlwaysAcceptCard },
    { 0x171f, Ov002_AiAlwaysAcceptCard },
    { 0x1545, Ov002_AiAlwaysAcceptCard },
    { 0x14a1, Ov002_AiAlwaysAcceptCard },
    { 0x17b2, Ov002_AiAlwaysAcceptCard },
    { 0x17b6, Ov002_AiAlwaysAcceptCard },
    { 0x1256, Ov002_AiAlwaysAcceptCard },
    { 0x171c, Ov002_AiAlwaysAcceptCard },
    { 0x1630, Ov002_AiAlwaysAcceptCard },
    { 0x17f3, Ov002_AiAlwaysAcceptCard },
    { 0x16a1, Ov002_AiAlwaysAcceptCard },
    { 0x1762, Ov002_AiAlwaysAcceptCard },
    { 0x17bf, Ov002_AiAlwaysAcceptCard },
    { 0x1974, Ov002_AiAlwaysAcceptCard },
    { 0x14c0, Ov002_AiAlwaysAcceptCard },
    { 0x17ca, Ov002_AiAlwaysAcceptCard },
    { 0x192b, Ov002_AiAlwaysAcceptCard },
    { 0x16df, Ov002_AiAlwaysAcceptCard },
    { 0x16a8, Ov002_AiAlwaysAcceptCard },
    { 0x16de, Ov002_AiAlwaysAcceptCard },
    { 0x1390, Ov002_AiAlwaysAcceptCard },
    { 0x14bf, Ov002_AiAlwaysAcceptCard },
    { 0x1631, Ov002_AiAlwaysAcceptCard },
    { 0x166b, Ov002_AiAlwaysAcceptCard },
    { 0x16dc, Ov002_AiAlwaysAcceptCard },
    { 0x1801, Ov002_AiAlwaysAcceptCard },
    { 0x1976, Ov002_AiAlwaysAcceptCard },
    { 0x1926, Ov002_AiAlwaysAcceptCard },
    { 0x192c, Ov002_AiAlwaysAcceptCard },
    { 0x18d5, Ov002_AiAlwaysAcceptCard },
    { 0x1800, Ov002_AiAlwaysAcceptCard },
    { 0x15fb, Ov002_AiAlwaysAcceptCard },
    { 0x15ac, Ov002_AiAlwaysAcceptCard },
    { 0x1546, Ov002_AiAlwaysAcceptCard },
    { 0x184e, Ov002_AiAlwaysAcceptCard },
    { 0x1a37, Ov002_AiAlwaysAcceptCard },
    { 0x1a51, Ov002_AiAlwaysAcceptCard },
    { 0x1765, Ov002_AiAlwaysAcceptCard },
    { 0x1a1a, Ov002_AiAlwaysAcceptCard },
    { 0x1a9c, Ov002_AiAlwaysAcceptCard },
    { 0x1a99, Ov002_AiAlwaysAcceptCard },
    { 0x19df, Ov002_AiAlwaysAcceptCard },
    { 0x1aa1, Ov002_AiAlwaysAcceptCard },
    { 0x171d, Ov002_AiAlwaysAcceptCard },
    { 0x1519, Ov002_AiIsOpponentsEndPhase },
    { 0x16e1, Ov002_AiRepliesWithZeroGravity },
    { 0x18da, Ov002_AiHasListableCards },
    { 0x165a, Ov002_AiHasListableCards },
    { 0x1818, Ov002_AiHasListableCards },
    { 0x1979, Ov002_AiHasListableCards },
    { 0x1253, Ov002_AiHasFittingOpposingSlot },
    { 0x166d, Ov002_AiHasNoFittingOwnSlot },
    { 0x1633, Ov002_AiHasNoFittingOwnSlot },
    { 0x1977, Ov002_AiHasNoFittingOwnSlot },
    { 0x1a35, Ov002_AiRepliesWithIcarusAttack },
    { 0x1678, Ov002_AiRepliesWithMagicalDimension },
    { 0x151d, Ov002_AiRepliesWithFiendComedian },
    { 0x166c, Ov002_AiRepliesWithSkillDrain },
    { 0x1929, Ov002_AiRepliesWithSpiritualFireArtKurenai },
    { 0x1b1e, Ov002_AiRepliesWithEdgeHammer },
    { 0x1378, Ov002_AiRepliesWithTimeSeal },
    { 0x16a2, Ov002_AiRepliesWithBattleScarred },
    { 0x13f2, Ov002_AiRepliesWithMaskOfRestrict },
    { 0x148d, Ov002_AiRepliesWithCollectedPower },
    { 0x137f, Ov002_AiRepliesWithEarthshaker },
    { 0x1358, Ov002_AiRepliesWithTheRegulationOfTribe },
    { 0x1494, Ov002_AiRepliesWithBlindDestruction },
    { 0x1491, Ov002_AiRepliesWithGraverobbersRetribution },
    { 0x138d, Ov002_AiRepliesWithRingOfDestruction },
    { 0x1718, Ov002_AiRepliesWithDestructionRing },
    { 0x1301, Ov002_AiRepliesWithJustDesserts },
    { 0x137a, Ov002_AiRepliesWithGiftOfTheMysticalElf },
    { 0x1804, Ov002_AiDealsThousandOrLethal },
    { 0x15f4, Ov002_AiDealsThousandOrLethal },
    { 0x1767, Ov002_AiDealsThousandOrLethal },
    { 0x135c, Ov002_AiShouldRevealSetMonsters },
    { 0x1635, Ov002_AiShouldRevealSetMonsters },
    { 0x138e, Ov002_AiRepliesWithAquaChorus },
    { 0x12e7, Ov002_AiRepliesWithTwoProngedAttack },
    { 0x1490, Ov002_AiRepliesWithSkullLair },
    { 0x137b, Ov002_AiRepliesWithTheEyeOfTruth },
    { 0x15a8, Ov002_AiShouldDiscardForRemoval },
    { 0x14e4, Ov002_AiRepliesWithBurstBreath },
    { 0x1887, Ov002_AiShouldDiscardForRemoval },
    { 0x19db, Ov002_AiRepliesWithKarmaCut },
    { 0x188a, Ov002_AiRepliesWithAssaultOnGHQ },
    { 0x1978, Ov002_AiHasMonsterWithListChoices },
    { 0x19dc, Ov002_AiHasMonsterWithListChoices },
    { 0x184d, Ov002_AiHasNewOpposingSetAtEnd },
    { 0x1a0e, Ov002_AiRepliesWithGrandConvergence },
    { 0x1848, Ov002_AiCanDiscardToHitMoreOpposingSlots },
    { 0x1851, Ov002_AiCanDiscardToHitMoreOpposingSlots },
    { 0x184a, Ov002_AiRepliesWithXingZhenHu },
    { 0x15aa, Ov002_AiRepliesWithDisturbanceStrategy },
    { 0x14e2, Ov002_AiRepliesWithSuperRejuvenation },
    { 0x1b29, Ov002_AiRepliesWithEternalDread },
    { 0x1a9b, Ov002_AiRepliesWithFossilExcavation },
    { 0x1aa8, Ov002_AiRepliesWithVolcanicEruption },
    { 0x198a, Ov002_AiRepliesWithBubbleIllusion },
    { 0x17b8, Ov002_AiRepliesWithOrderToSmash },
    { 0x1b02, Ov002_AiHasLinkToReplyTo },
    { 0x1b03, Ov002_AiHasLinkToReplyTo },
    { 0x1af8, Ov002_AiHasLinkToReplyTo },
};
