/* gOv002_AiCardRules: the computer's tests before it uses a card in its own turn
 * (Ov002_AiTryMonsterReply, Ov002_AiTryEffectsAndFlips). */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiAlwaysAcceptCard;
extern CardFunction Ov002_AiHasFittingOpposingSlot;
extern CardFunction Ov002_AiHasFittingOwnSlot;
extern CardFunction Ov002_AiAcceptsFieldDuplicate;
extern CardFunction Ov002_AiHasListableCards;
extern CardFunction Ov002_AiCanPayDiscard;
extern CardFunction Ov002_AiUsesCard6643;
extern CardFunction Ov002_AiHasNoFittingOwnSlot;
extern CardFunction Ov002_AiShouldGainLife;
extern CardFunction Ov002_AiUsesGravediggerGhoul;
extern CardFunction Ov002_AiUsesMultiplicationOfAnts;
extern CardFunction Ov002_AiUsesInsectImitation;
extern CardFunction Ov002_AiUsesCreatureSwap;
extern CardFunction Ov002_AiUsesCathedralOfNobles;
extern CardFunction Ov002_AiUsesMusteringOfTheDarkScorpions;
extern CardFunction Ov002_AiUsesMonsterGate;
extern CardFunction Ov002_AiUsesDustBarrier;
extern CardFunction Ov002_AiCanReplaceDifferentFieldSpell;
extern CardFunction Ov002_AiHasNoOwnFaceUpFieldSpell;
extern CardFunction Ov002_AiShouldActivateFieldEffect;
extern CardFunction Ov002_AiUsesALegendaryOcean;
extern CardFunction Ov002_AiUsesHarpiesHuntingGround;
extern CardFunction Ov002_AiUsesTribeInfectingVirus;
extern CardFunction Ov002_AiHasEquipTargetWith1300Attack;
extern CardFunction Ov002_AiHasOwnEquipTarget;
extern CardFunction Ov002_AiAcceptsEquipOnStrongMonster;
extern CardFunction Ov002_AiCanEquipOrListCards;
extern CardFunction Ov002_AiUsesChthonianAlliance;
extern CardFunction Ov002_AiShouldEquipOpposingMonster;
extern CardFunction Ov002_AiUsesArchfiendsOath;
extern CardFunction Ov002_AiHasAtMostSixHandCards;
extern CardFunction Ov002_AiUsesMakiu;
extern CardFunction Ov002_AiUsesCard5757;
extern CardFunction Ov002_AiUsesInfernoFireBlast;
extern CardFunction Ov002_AiUsesAnte;
extern CardFunction Ov002_AiUsesFiendsSanctuary;
extern CardFunction Ov002_AiUsesMisfortune;
extern CardFunction Ov002_AiCanWinWithHalfBaseAttack;
extern CardFunction Ov002_AiUsesCard5178;
extern CardFunction Ov002_AiUsesCard5189;
extern CardFunction Ov002_AiUsesCard6262;
extern CardFunction Ov002_AiLacksMatchingPlayerEffect;
extern CardFunction Ov002_AiUsesCallOfTheMummy;
extern CardFunction Ov002_AiUsesToonTableOfContents;
extern CardFunction Ov002_AiUsesExcavationOfMageStones;
extern CardFunction Ov002_AiUsesLevelUp;
extern CardFunction Ov002_AiUsesMachineDuplication;
extern CardFunction Ov002_AiUsesJadeInsectWhistle;
extern CardFunction Ov002_AiUsesMetalReflectSlime;
extern CardFunction Ov002_AiUsesMetamorphosis;
extern CardFunction Ov002_AiUsesMonsterReincarnation;
extern CardFunction Ov002_AiUsesOverpoweringEye;
extern CardFunction Ov002_AiHasFittingBorrowedMonster;
extern CardFunction Ov002_AiUsesTimeWizard;
extern CardFunction Ov002_AiUsesJowgenTheSpiritualist;
extern CardFunction Ov002_AiUsesAmazonArcher;
extern CardFunction Ov002_AiChooseDifferentEffectMonster;
extern CardFunction Ov002_AiUsesCard4919;
extern CardFunction Ov002_AiUsesValkyrionTheMagnaWarrior;
extern CardFunction Ov002_AiUsesCyberStein;
extern CardFunction Ov002_AiUsesGoddessOfWhim;
extern CardFunction Ov002_AiUsesChironTheMage;
extern CardFunction Ov002_AiUsesCard6414;
extern CardFunction Ov002_AiUsesCard5972;
extern CardFunction Ov002_AiUsesXYZDragonCannon;
extern CardFunction Ov002_AiUsesCard6483;
extern CardFunction Ov002_AiUsesDestroyFittingSlots;
extern CardFunction Ov002_AiUsesCard6250;
extern CardFunction Ov002_AiUsesCard6376;
extern CardFunction Ov002_AiHasFlipTargetAfterPlacement;
extern CardFunction Ov002_AiShouldChangeEquipState;
extern CardFunction Ov002_AiUsesBreakerTheMagicalWarrior;
extern CardFunction Ov002_AiUsesCard5951;
extern CardFunction Ov002_AiUsesGearGolemTheMovingFortress;
extern CardFunction Ov002_AiShouldRemoveInsteadOfAttacking;
extern CardFunction Ov002_AiUsesDiffusionWaveMotion;
extern CardFunction Ov002_AiUsesCard5787;
extern CardFunction Ov002_AiUsesDarkScorpionCombination;
extern CardFunction Ov002_AiIsBehindOrHasPriorityTarget;
extern CardFunction Ov002_AiUsesArmedDragonLV5;
extern CardFunction Ov002_AiUsesArmedDragonLV7;
extern CardFunction Ov002_AiUsesArmedDragonLV10;
extern CardFunction Ov002_AiUsesCard6197;
extern CardFunction Ov002_AiOpponentHasMonsters;
extern CardFunction Ov002_AiUsesCard5384;
extern CardFunction Ov002_AiUsesCard6264;
extern CardFunction Ov002_AiUsesHandOfNephthys;
extern CardFunction Ov002_AiUsesElementalHeroTempest;
extern CardFunction Ov002_AiUsesRavielLordOfPhantasms;
extern CardFunction Ov002_AiUsesCard5976;
extern CardFunction Ov002_AiUsesCard5564;
extern CardFunction Ov002_AiUsesCard6772;
extern CardFunction Ov002_AiUsesNeoSpacianAquaDolphin;
extern CardFunction Ov002_AiUsesFeatherShot;
extern CardFunction Ov002_AiUsesHHeatedHeart;
extern CardFunction Ov002_AiUsesFakeHero;
extern CardFunction Ov002_AiUsesHystericParty;
extern CardFunction Ov002_AiUsesMiracleJurassicEgg;
extern CardFunction Ov002_AiUsesCelestialTransformation;
extern CardFunction Ov002_AiUsesAncientGearDrill;
extern CardFunction Ov002_AiUsesTimidity;
extern CardFunction Ov002_AiUsesCard6160;
extern CardFunction Ov002_AiUsesCard6392;
extern CardFunction Ov002_AiUsesObeliskTheTormentor;

const CardFunctionEntry gOv002_AiCardRules[276] = {
    { 0x10f8, Ov002_AiShouldGainLife },
    { 0x10f9, Ov002_AiShouldGainLife },
    { 0x10fa, Ov002_AiShouldGainLife },
    { 0x10fb, Ov002_AiShouldGainLife },
    { 0x10fc, Ov002_AiShouldGainLife },
    { 0x12e8, Ov002_AiShouldGainLife },
    { 0x141f, Ov002_AiShouldGainLife },
    { 0x15e7, Ov002_AiShouldGainLife },
    { 0x1af3, Ov002_AiAlwaysAcceptCard },
    { 0x16d2, Ov002_AiAlwaysAcceptCard },
    { 0x12ec, Ov002_AiHasAtMostSixHandCards },
    { 0x196f, Ov002_AiHasAtMostSixHandCards },
    { 0x131f, Ov002_AiAlwaysAcceptCard },
    { 0x145a, Ov002_AiAlwaysAcceptCard },
    { 0x1776, Ov002_AiAlwaysAcceptCard },
    { 0x1811, Ov002_AiAlwaysAcceptCard },
    { 0x12ca, Ov002_AiAlwaysAcceptCard },
    { 0x17a8, Ov002_AiAlwaysAcceptCard },
    { 0x175b, Ov002_AiAlwaysAcceptCard },
    { 0x142e, Ov002_AiAlwaysAcceptCard },
    { 0x17a9, Ov002_AiAlwaysAcceptCard },
    { 0x16cf, Ov002_AiAlwaysAcceptCard },
    { 0x1923, Ov002_AiAlwaysAcceptCard },
    { 0x10e4, Ov002_AiAlwaysAcceptCard },
    { 0x165b, Ov002_AiAlwaysAcceptCard },
    { 0x1714, Ov002_AiAlwaysAcceptCard },
    { 0x17f1, Ov002_AiAlwaysAcceptCard },
    { 0x17a2, Ov002_AiAlwaysAcceptCard },
    { 0x1664, Ov002_AiAlwaysAcceptCard },
    { 0x162d, Ov002_AiAlwaysAcceptCard },
    { 0x1509, Ov002_AiAlwaysAcceptCard },
    { 0x15ef, Ov002_AiAlwaysAcceptCard },
    { 0x1629, Ov002_AiAlwaysAcceptCard },
    { 0x1a76, Ov002_AiAlwaysAcceptCard },
    { 0x19ac, Ov002_AiAlwaysAcceptCard },
    { 0x1aa6, Ov002_AiAlwaysAcceptCard },
    { 0x1b17, Ov002_AiAlwaysAcceptCard },
    { 0x1a6a, Ov002_AiAlwaysAcceptCard },
    { 0x1a10, Ov002_AiHasListableCards },
    { 0x14d0, Ov002_AiHasListableCards },
    { 0x14d2, Ov002_AiHasListableCards },
    { 0x1713, Ov002_AiHasListableCards },
    { 0x187e, Ov002_AiHasListableCards },
    { 0x167e, Ov002_AiHasListableCards },
    { 0x195c, Ov002_AiHasListableCards },
    { 0x1626, Ov002_AiHasListableCards },
    { 0x1a13, Ov002_AiHasListableCards },
    { 0x12c5, Ov002_AiAlwaysAcceptCard },
    { 0x17f7, Ov002_AiAlwaysAcceptCard },
    { 0x14e1, Ov002_AiHasFittingOpposingSlot },
    { 0x1a11, Ov002_AiHasFittingOpposingSlot },
    { 0x14c3, Ov002_AiHasFittingOpposingSlot },
    { 0x1600, Ov002_AiUsesFiendsSanctuary },
    { 0x1a0d, Ov002_AiUsesMisfortune },
    { 0x1abb, Ov002_AiCanWinWithHalfBaseAttack },
    { 0x1af7, Ov002_AiCanWinWithHalfBaseAttack },
    { 0x143a, Ov002_AiUsesCard5178 },
    { 0x1445, Ov002_AiUsesCard5189 },
    { 0x167d, Ov002_AiUsesCard5757 },
    { 0x1475, Ov002_AiUsesMakiu },
    { 0x17f6, Ov002_AiUsesInfernoFireBlast },
    { 0x15e8, Ov002_AiUsesAnte },
    { 0x17ab, Ov002_AiLacksMatchingPlayerEffect },
    { 0x17ac, Ov002_AiLacksMatchingPlayerEffect },
    { 0x1840, Ov002_AiLacksMatchingPlayerEffect },
    { 0x15e2, Ov002_AiAcceptsFieldDuplicate },
    { 0x153b, Ov002_AiUsesCallOfTheMummy },
    { 0x146f, Ov002_AiUsesCathedralOfNobles },
    { 0x1562, Ov002_AiUsesToonTableOfContents },
    { 0x1474, Ov002_AiAlwaysAcceptCard },
    { 0x1624, Ov002_AiHasFittingOwnSlot },
    { 0x1a7c, Ov002_AiHasFittingOwnSlot },
    { 0x1636, Ov002_AiUsesMetalReflectSlime },
    { 0x15a3, Ov002_AiUsesMetamorphosis },
    { 0x1717, Ov002_AiUsesJadeInsectWhistle },
    { 0x142a, Ov002_AiUsesCreatureSwap },
    { 0x18ca, Ov002_AiHasFittingBorrowedMonster },
    { 0x16a0, Ov002_AiHasFittingBorrowedMonster },
    { 0x1893, Ov002_AiUsesOverpoweringEye },
    { 0x1845, Ov002_AiUsesMonsterReincarnation },
    { 0x13fc, Ov002_AiUsesMultiplicationOfAnts },
    { 0x1638, Ov002_AiUsesExcavationOfMageStones },
    { 0x17f5, Ov002_AiUsesLevelUp },
    { 0x157a, Ov002_AiUsesMachineDuplication },
    { 0x15ff, Ov002_AiUsesDiffusionWaveMotion },
    { 0x169b, Ov002_AiUsesCard5787 },
    { 0x16a3, Ov002_AiUsesDarkScorpionCombination },
    { 0x12ed, Ov002_AiUsesGravediggerGhoul },
    { 0x175c, Ov002_AiUsesMonsterGate },
    { 0x169e, Ov002_AiUsesMusteringOfTheDarkScorpions },
    { 0x140b, Ov002_AiUsesInsectImitation },
    { 0x17a1, Ov002_AiUsesDustBarrier },
    { 0x14c2, Ov002_AiAlwaysAcceptCard },
    { 0x1945, Ov002_AiHasFittingOwnSlot },
    { 0x1857, Ov002_AiHasFittingOpposingSlot },
    { 0x19b2, Ov002_AiAlwaysAcceptCard },
    { 0x19ae, Ov002_AiUsesAncientGearDrill },
    { 0x153c, Ov002_AiUsesTimidity },
    { 0x1a42, Ov002_AiUsesHystericParty },
    { 0x1a31, Ov002_AiUsesCelestialTransformation },
    { 0x1988, Ov002_AiHasNoFittingOwnSlot },
    { 0x1a7b, Ov002_AiUsesFakeHero },
    { 0x169d, Ov002_AiUsesArchfiendsOath },
    { 0x195b, Ov002_AiUsesFeatherShot },
    { 0x1a0f, Ov002_AiUsesHHeatedHeart },
    { 0x1a6c, Ov002_AiAlwaysAcceptCard },
    { 0x19bb, Ov002_AiAlwaysAcceptCard },
    { 0x15e0, Ov002_AiHasListableCards },
    { 0x1529, Ov002_AiHasListableCards },
    { 0x1a6c, Ov002_AiHasListableCards },
    { 0x1820, Ov002_AiCanPayDiscard },
    { 0x1876, Ov002_AiUsesCard6262 },
    { 0x14b9, Ov002_AiHasFittingOwnSlot },
    { 0x1954, Ov002_AiAlwaysAcceptCard },
    { 0x1281, Ov002_AiAlwaysAcceptCard },
    { 0x1284, Ov002_AiAlwaysAcceptCard },
    { 0x128d, Ov002_AiAlwaysAcceptCard },
    { 0x174c, Ov002_AiAlwaysAcceptCard },
    { 0x161a, Ov002_AiAlwaysAcceptCard },
    { 0x19c8, Ov002_AiAlwaysAcceptCard },
    { 0x19a3, Ov002_AiAlwaysAcceptCard },
    { 0x1895, Ov002_AiAlwaysAcceptCard },
    { 0x17dd, Ov002_AiAlwaysAcceptCard },
    { 0x18f0, Ov002_AiAlwaysAcceptCard },
    { 0x1748, Ov002_AiAlwaysAcceptCard },
    { 0x1879, Ov002_AiAlwaysAcceptCard },
    { 0x189a, Ov002_AiAlwaysAcceptCard },
    { 0x186f, Ov002_AiAlwaysAcceptCard },
    { 0x1482, Ov002_AiAlwaysAcceptCard },
    { 0x16c4, Ov002_AiAlwaysAcceptCard },
    { 0x1870, Ov002_AiAlwaysAcceptCard },
    { 0x1871, Ov002_AiAlwaysAcceptCard },
    { 0x1872, Ov002_AiAlwaysAcceptCard },
    { 0x1821, Ov002_AiAlwaysAcceptCard },
    { 0x1708, Ov002_AiAlwaysAcceptCard },
    { 0x191e, Ov002_AiAlwaysAcceptCard },
    { 0x18a3, Ov002_AiAlwaysAcceptCard },
    { 0x1a96, Ov002_AiAlwaysAcceptCard },
    { 0x1a1e, Ov002_AiAlwaysAcceptCard },
    { 0x1790, Ov002_AiAlwaysAcceptCard },
    { 0x1a04, Ov002_AiAlwaysAcceptCard },
    { 0x19a9, Ov002_AiHasFittingOpposingSlot },
    { 0x18c9, Ov002_AiHasFittingOpposingSlot },
    { 0x1962, Ov002_AiHasFittingOpposingSlot },
    { 0x14b8, Ov002_AiHasFittingOpposingSlot },
    { 0x178f, Ov002_AiHasFittingOpposingSlot },
    { 0x1a6d, Ov002_AiHasFittingOpposingSlot },
    { 0x1a09, Ov002_AiCanPayDiscard },
    { 0x15b1, Ov002_AiCanPayDiscard },
    { 0x15f9, Ov002_AiCanPayDiscard },
    { 0x15fa, Ov002_AiCanPayDiscard },
    { 0x1a6e, Ov002_AiCanPayDiscard },
    { 0x16b2, Ov002_AiUsesChironTheMage },
    { 0x190e, Ov002_AiUsesCard6414 },
    { 0x1754, Ov002_AiUsesCard5972 },
    { 0x15b4, Ov002_AiUsesXYZDragonCannon },
    { 0x19f3, Ov002_AiUsesCard6643 },
    { 0x1953, Ov002_AiUsesCard6483 },
    { 0x186a, Ov002_AiUsesCard6250 },
    { 0x18e8, Ov002_AiUsesCard6376 },
    { 0x1707, Ov002_AiUsesDestroyFittingSlots },
    { 0x1695, Ov002_AiUsesDestroyFittingSlots },
    { 0x19d5, Ov002_AiUsesDestroyFittingSlots },
    { 0x1153, Ov002_AiUsesGoddessOfWhim },
    { 0x152a, Ov002_AiHasFlipTargetAfterPlacement },
    { 0x152b, Ov002_AiHasFlipTargetAfterPlacement },
    { 0x16cb, Ov002_AiShouldRemoveInsteadOfAttacking },
    { 0x16c9, Ov002_AiShouldRemoveInsteadOfAttacking },
    { 0x1727, Ov002_AiIsBehindOrHasPriorityTarget },
    { 0x1611, Ov002_AiHasListableCards },
    { 0x1610, Ov002_AiHasListableCards },
    { 0x1900, Ov002_AiHasListableCards },
    { 0x0fb6, Ov002_AiUsesTimeWizard },
    { 0x147f, Ov002_AiUsesJowgenTheSpiritualist },
    { 0x144b, Ov002_AiUsesAmazonArcher },
    { 0x144c, Ov002_AiChooseDifferentEffectMonster },
    { 0x1457, Ov002_AiChooseDifferentEffectMonster },
    { 0x1337, Ov002_AiUsesCard4919 },
    { 0x138a, Ov002_AiUsesValkyrionTheMagnaWarrior },
    { 0x114a, Ov002_AiUsesCyberStein },
    { 0x161c, Ov002_AiUsesTribeInfectingVirus },
    { 0x14cb, Ov002_AiHasFittingOpposingSlot },
    { 0x164b, Ov002_AiOpponentHasMonsters },
    { 0x1386, Ov002_AiUsesObeliskTheTormentor },
    { 0x1617, Ov002_AiUsesBreakerTheMagicalWarrior },
    { 0x128e, Ov002_AiHasFittingOpposingSlot },
    { 0x1295, Ov002_AiUsesGearGolemTheMovingFortress },
    { 0x1741, Ov002_AiHasListableCards },
    { 0x173f, Ov002_AiUsesCard5951 },
    { 0x198c, Ov002_AiUsesArmedDragonLV10 },
    { 0x17db, Ov002_AiUsesArmedDragonLV7 },
    { 0x17da, Ov002_AiUsesArmedDragonLV5 },
    { 0x1835, Ov002_AiUsesCard6197 },
    { 0x1696, Ov002_AiOpponentHasMonsters },
    { 0x1878, Ov002_AiUsesCard6264 },
    { 0x1507, Ov002_AiOpponentHasMonsters },
    { 0x1508, Ov002_AiUsesCard5384 },
    { 0x185d, Ov002_AiUsesHandOfNephthys },
    { 0x1957, Ov002_AiUsesElementalHeroTempest },
    { 0x19a5, Ov002_AiUsesRavielLordOfPhantasms },
    { 0x1758, Ov002_AiUsesCard5976 },
    { 0x1810, Ov002_AiUsesCard6160 },
    { 0x18f8, Ov002_AiUsesCard6392 },
    { 0x15bc, Ov002_AiUsesCard5564 },
    { 0x1a74, Ov002_AiUsesCard6772 },
    { 0x1a70, Ov002_AiUsesNeoSpacianAquaDolphin },
    { 0x1a8d, Ov002_AiUsesMiracleJurassicEgg },
    { 0x15b0, Ov002_AiShouldChangeEquipState },
    { 0x15b3, Ov002_AiShouldChangeEquipState },
    { 0x15ce, Ov002_AiShouldChangeEquipState },
    { 0x15cf, Ov002_AiShouldChangeEquipState },
    { 0x15d1, Ov002_AiShouldChangeEquipState },
    { 0x15d3, Ov002_AiShouldChangeEquipState },
    { 0x15d5, Ov002_AiShouldChangeEquipState },
    { 0x15d6, Ov002_AiShouldChangeEquipState },
    { 0x15d7, Ov002_AiShouldChangeEquipState },
    { 0x1620, Ov002_AiShouldChangeEquipState },
    { 0x1693, Ov002_AiShouldChangeEquipState },
    { 0x1825, Ov002_AiShouldChangeEquipState },
    { 0x1916, Ov002_AiShouldChangeEquipState },
    { 0x1917, Ov002_AiShouldChangeEquipState },
    { 0x194b, Ov002_AiShouldChangeEquipState },
    { 0x1842, Ov002_AiShouldEquipOpposingMonster },
    { 0x18d1, Ov002_AiShouldEquipOpposingMonster },
    { 0x1232, Ov002_AiCanEquipOrListCards },
    { 0x143c, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x12d3, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x1408, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x15ea, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x1661, Ov002_AiHasEquipTargetWith1300Attack },
    { 0x16cc, Ov002_AiHasOwnEquipTarget },
    { 0x1989, Ov002_AiHasOwnEquipTarget },
    { 0x19b0, Ov002_AiHasOwnEquipTarget },
    { 0x1841, Ov002_AiHasOwnEquipTarget },
    { 0x1abc, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x19d8, Ov002_AiCanEquipOrListCards },
    { 0x1959, Ov002_AiUsesChthonianAlliance },
    { 0x0fee, Ov002_AiHasFittingOwnSlot },
    { 0x150b, Ov002_AiUsesALegendaryOcean },
    { 0x183f, Ov002_AiUsesHarpiesHuntingGround },
    { 0x10f0, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x10f1, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x10f2, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x10f3, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x10f4, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { 0x10f5, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1323, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1344, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1345, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1346, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1347, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1348, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1349, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x143e, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1443, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x14d1, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { 0x159d, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { 0x169f, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { 0x175e, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { 0x187f, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x18ff, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x19f2, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1a0c, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { 0x1a66, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1a77, Ov002_AiCanReplaceDifferentFieldSpell },
    { 0x1aa7, Ov002_AiHasNoOwnFaceUpFieldSpell },
    { 0x1a5c, Ov002_AiAlwaysAcceptCard },
    { 0x12e5, Ov002_AiAlwaysAcceptCard },
    { 0x1303, Ov002_AiAlwaysAcceptCard },
    { 0x18fe, Ov002_AiAlwaysAcceptCard },
    { 0x149c, Ov002_AiShouldActivateFieldEffect },
    { 0x1920, Ov002_AiAlwaysAcceptCard },
    { 0x1921, Ov002_AiAlwaysAcceptCard },
    { 0x191f, Ov002_AiAlwaysAcceptCard },
    { 0x1a7e, Ov002_AiAlwaysAcceptCard },
    { 0x1a7f, Ov002_AiAlwaysAcceptCard },
};
