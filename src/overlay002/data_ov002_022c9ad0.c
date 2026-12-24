/* data_ov002_022c9ad0: the computer's tests before it uses a card in its own turn
 * (func_ov002_02297d08, func_ov002_02297d68). */
#include "game/ov002_card_tables.h"

extern CardFunction func_ov002_0229110c;
extern CardFunction func_ov002_02291114;
extern CardFunction func_ov002_0229113c;
extern CardFunction func_ov002_02291160;
extern CardFunction func_ov002_02291214;
extern CardFunction func_ov002_02291248;
extern CardFunction func_ov002_0229126c;
extern CardFunction func_ov002_022912a4;
extern CardFunction func_ov002_022912c8;
extern CardFunction Ov002_AiUsesGravediggerGhoul;
extern CardFunction Ov002_AiUsesMultiplicationOfAnts;
extern CardFunction Ov002_AiUsesInsectImitation;
extern CardFunction Ov002_AiUsesCreatureSwap;
extern CardFunction Ov002_AiUsesCathedralOfNobles;
extern CardFunction Ov002_AiUsesMusteringOfTheDarkScorpions;
extern CardFunction Ov002_AiUsesMonsterGate;
extern CardFunction Ov002_AiUsesDustBarrier;
extern CardFunction func_ov002_02292754;
extern CardFunction func_ov002_022927d0;
extern CardFunction func_ov002_0229282c;
extern CardFunction func_ov002_0229288c;
extern CardFunction Ov002_AiUsesHarpiesHuntingGround;
extern CardFunction Ov002_AiUsesTribeInfectingVirus;
extern CardFunction func_ov002_02294370;
extern CardFunction func_ov002_022943c4;
extern CardFunction func_ov002_022943f0;
extern CardFunction func_ov002_02294478;
extern CardFunction Ov002_AiUsesChthonianAlliance;
extern CardFunction func_ov002_022945c4;
extern CardFunction Ov002_AiUsesArchfiendsOath;
extern CardFunction func_ov002_02294d24;
extern CardFunction Ov002_AiUsesMakiu;
extern CardFunction func_ov002_02294e04;
extern CardFunction Ov002_AiUsesInfernoFireBlast;
extern CardFunction Ov002_AiUsesAnte;
extern CardFunction Ov002_AiUsesFiendsSanctuary;
extern CardFunction Ov002_AiUsesMisfortune;
extern CardFunction func_ov002_0229502c;
extern CardFunction func_ov002_022950b0;
extern CardFunction func_ov002_022950e8;
extern CardFunction func_ov002_02295144;
extern CardFunction func_ov002_02295178;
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
extern CardFunction func_ov002_022955f0;
extern CardFunction Ov002_AiUsesTimeWizard;
extern CardFunction Ov002_AiUsesJowgenTheSpiritualist;
extern CardFunction Ov002_AiUsesAmazonArcher;
extern CardFunction func_ov002_02295990;
extern CardFunction func_ov002_02295a0c;
extern CardFunction Ov002_AiUsesValkyrionTheMagnaWarrior;
extern CardFunction Ov002_AiUsesCyberStein;
extern CardFunction Ov002_AiUsesGoddessOfWhim;
extern CardFunction Ov002_AiUsesChironTheMage;
extern CardFunction func_ov002_02295c3c;
extern CardFunction func_ov002_02295ccc;
extern CardFunction Ov002_AiUsesXYZDragonCannon;
extern CardFunction func_ov002_02295d88;
extern CardFunction func_ov002_02295de0;
extern CardFunction func_ov002_02295ec4;
extern CardFunction func_ov002_02295efc;
extern CardFunction func_ov002_02295fb8;
extern CardFunction func_ov002_02296048;
extern CardFunction Ov002_AiUsesBreakerTheMagicalWarrior;
extern CardFunction func_ov002_02296134;
extern CardFunction Ov002_AiUsesGearGolemTheMovingFortress;
extern CardFunction func_ov002_02296300;
extern CardFunction Ov002_AiUsesDiffusionWaveMotion;
extern CardFunction func_ov002_02296428;
extern CardFunction Ov002_AiUsesDarkScorpionCombination;
extern CardFunction func_ov002_022964e8;
extern CardFunction Ov002_AiUsesArmedDragonLV5;
extern CardFunction Ov002_AiUsesArmedDragonLV7;
extern CardFunction Ov002_AiUsesArmedDragonLV10;
extern CardFunction func_ov002_02296690;
extern CardFunction func_ov002_02296728;
extern CardFunction func_ov002_02296750;
extern CardFunction func_ov002_02296778;
extern CardFunction Ov002_AiUsesHandOfNephthys;
extern CardFunction Ov002_AiUsesElementalHeroTempest;
extern CardFunction Ov002_AiUsesRavielLordOfPhantasms;
extern CardFunction func_ov002_022968bc;
extern CardFunction func_ov002_02296900;
extern CardFunction func_ov002_02296a0c;
extern CardFunction Ov002_AiUsesNeoSpacianAquaDolphin;
extern CardFunction Ov002_AiUsesFeatherShot;
extern CardFunction Ov002_AiUsesHHeatedHeart;
extern CardFunction Ov002_AiUsesFakeHero;
extern CardFunction Ov002_AiUsesHystericParty;
extern CardFunction Ov002_AiUsesMiracleJurassicEgg;
extern CardFunction Ov002_AiUsesCelestialTransformation;
extern CardFunction Ov002_AiUsesAncientGearDrill;
extern CardFunction Ov002_AiUsesTimidity;
extern CardFunction func_ov002_02296ce8;
extern CardFunction func_ov002_02296d14;
extern CardFunction Ov002_AiUsesObeliskTheTormentor;

const CardFunctionEntry data_ov002_022c9ad0[276] = {
    { 0x10f8, func_ov002_022912c8 },
    { 0x10f9, func_ov002_022912c8 },
    { 0x10fa, func_ov002_022912c8 },
    { 0x10fb, func_ov002_022912c8 },
    { 0x10fc, func_ov002_022912c8 },
    { 0x12e8, func_ov002_022912c8 },
    { 0x141f, func_ov002_022912c8 },
    { 0x15e7, func_ov002_022912c8 },
    { 0x1af3, func_ov002_0229110c },
    { 0x16d2, func_ov002_0229110c },
    { 0x12ec, func_ov002_02294d24 },
    { 0x196f, func_ov002_02294d24 },
    { 0x131f, func_ov002_0229110c },
    { 0x145a, func_ov002_0229110c },
    { 0x1776, func_ov002_0229110c },
    { 0x1811, func_ov002_0229110c },
    { 0x12ca, func_ov002_0229110c },
    { 0x17a8, func_ov002_0229110c },
    { 0x175b, func_ov002_0229110c },
    { 0x142e, func_ov002_0229110c },
    { 0x17a9, func_ov002_0229110c },
    { 0x16cf, func_ov002_0229110c },
    { 0x1923, func_ov002_0229110c },
    { 0x10e4, func_ov002_0229110c },
    { 0x165b, func_ov002_0229110c },
    { 0x1714, func_ov002_0229110c },
    { 0x17f1, func_ov002_0229110c },
    { 0x17a2, func_ov002_0229110c },
    { 0x1664, func_ov002_0229110c },
    { 0x162d, func_ov002_0229110c },
    { 0x1509, func_ov002_0229110c },
    { 0x15ef, func_ov002_0229110c },
    { 0x1629, func_ov002_0229110c },
    { 0x1a76, func_ov002_0229110c },
    { 0x19ac, func_ov002_0229110c },
    { 0x1aa6, func_ov002_0229110c },
    { 0x1b17, func_ov002_0229110c },
    { 0x1a6a, func_ov002_0229110c },
    { 0x1a10, func_ov002_02291214 },
    { 0x14d0, func_ov002_02291214 },
    { 0x14d2, func_ov002_02291214 },
    { 0x1713, func_ov002_02291214 },
    { 0x187e, func_ov002_02291214 },
    { 0x167e, func_ov002_02291214 },
    { 0x195c, func_ov002_02291214 },
    { 0x1626, func_ov002_02291214 },
    { 0x1a13, func_ov002_02291214 },
    { 0x12c5, func_ov002_0229110c },
    { 0x17f7, func_ov002_0229110c },
    { 0x14e1, func_ov002_02291114 },
    { 0x1a11, func_ov002_02291114 },
    { 0x14c3, func_ov002_02291114 },
    { 0x1600, Ov002_AiUsesFiendsSanctuary },
    { 0x1a0d, Ov002_AiUsesMisfortune },
    { 0x1abb, func_ov002_0229502c },
    { 0x1af7, func_ov002_0229502c },
    { 0x143a, func_ov002_022950b0 },
    { 0x1445, func_ov002_022950e8 },
    { 0x167d, func_ov002_02294e04 },
    { 0x1475, Ov002_AiUsesMakiu },
    { 0x17f6, Ov002_AiUsesInfernoFireBlast },
    { 0x15e8, Ov002_AiUsesAnte },
    { 0x17ab, func_ov002_02295178 },
    { 0x17ac, func_ov002_02295178 },
    { 0x1840, func_ov002_02295178 },
    { 0x15e2, func_ov002_02291160 },
    { 0x153b, Ov002_AiUsesCallOfTheMummy },
    { 0x146f, Ov002_AiUsesCathedralOfNobles },
    { 0x1562, Ov002_AiUsesToonTableOfContents },
    { 0x1474, func_ov002_0229110c },
    { 0x1624, func_ov002_0229113c },
    { 0x1a7c, func_ov002_0229113c },
    { 0x1636, Ov002_AiUsesMetalReflectSlime },
    { 0x15a3, Ov002_AiUsesMetamorphosis },
    { 0x1717, Ov002_AiUsesJadeInsectWhistle },
    { 0x142a, Ov002_AiUsesCreatureSwap },
    { 0x18ca, func_ov002_022955f0 },
    { 0x16a0, func_ov002_022955f0 },
    { 0x1893, Ov002_AiUsesOverpoweringEye },
    { 0x1845, Ov002_AiUsesMonsterReincarnation },
    { 0x13fc, Ov002_AiUsesMultiplicationOfAnts },
    { 0x1638, Ov002_AiUsesExcavationOfMageStones },
    { 0x17f5, Ov002_AiUsesLevelUp },
    { 0x157a, Ov002_AiUsesMachineDuplication },
    { 0x15ff, Ov002_AiUsesDiffusionWaveMotion },
    { 0x169b, func_ov002_02296428 },
    { 0x16a3, Ov002_AiUsesDarkScorpionCombination },
    { 0x12ed, Ov002_AiUsesGravediggerGhoul },
    { 0x175c, Ov002_AiUsesMonsterGate },
    { 0x169e, Ov002_AiUsesMusteringOfTheDarkScorpions },
    { 0x140b, Ov002_AiUsesInsectImitation },
    { 0x17a1, Ov002_AiUsesDustBarrier },
    { 0x14c2, func_ov002_0229110c },
    { 0x1945, func_ov002_0229113c },
    { 0x1857, func_ov002_02291114 },
    { 0x19b2, func_ov002_0229110c },
    { 0x19ae, Ov002_AiUsesAncientGearDrill },
    { 0x153c, Ov002_AiUsesTimidity },
    { 0x1a42, Ov002_AiUsesHystericParty },
    { 0x1a31, Ov002_AiUsesCelestialTransformation },
    { 0x1988, func_ov002_022912a4 },
    { 0x1a7b, Ov002_AiUsesFakeHero },
    { 0x169d, Ov002_AiUsesArchfiendsOath },
    { 0x195b, Ov002_AiUsesFeatherShot },
    { 0x1a0f, Ov002_AiUsesHHeatedHeart },
    { 0x1a6c, func_ov002_0229110c },
    { 0x19bb, func_ov002_0229110c },
    { 0x15e0, func_ov002_02291214 },
    { 0x1529, func_ov002_02291214 },
    { 0x1a6c, func_ov002_02291214 },
    { 0x1820, func_ov002_02291248 },
    { 0x1876, func_ov002_02295144 },
    { 0x14b9, func_ov002_0229113c },
    { 0x1954, func_ov002_0229110c },
    { 0x1281, func_ov002_0229110c },
    { 0x1284, func_ov002_0229110c },
    { 0x128d, func_ov002_0229110c },
    { 0x174c, func_ov002_0229110c },
    { 0x161a, func_ov002_0229110c },
    { 0x19c8, func_ov002_0229110c },
    { 0x19a3, func_ov002_0229110c },
    { 0x1895, func_ov002_0229110c },
    { 0x17dd, func_ov002_0229110c },
    { 0x18f0, func_ov002_0229110c },
    { 0x1748, func_ov002_0229110c },
    { 0x1879, func_ov002_0229110c },
    { 0x189a, func_ov002_0229110c },
    { 0x186f, func_ov002_0229110c },
    { 0x1482, func_ov002_0229110c },
    { 0x16c4, func_ov002_0229110c },
    { 0x1870, func_ov002_0229110c },
    { 0x1871, func_ov002_0229110c },
    { 0x1872, func_ov002_0229110c },
    { 0x1821, func_ov002_0229110c },
    { 0x1708, func_ov002_0229110c },
    { 0x191e, func_ov002_0229110c },
    { 0x18a3, func_ov002_0229110c },
    { 0x1a96, func_ov002_0229110c },
    { 0x1a1e, func_ov002_0229110c },
    { 0x1790, func_ov002_0229110c },
    { 0x1a04, func_ov002_0229110c },
    { 0x19a9, func_ov002_02291114 },
    { 0x18c9, func_ov002_02291114 },
    { 0x1962, func_ov002_02291114 },
    { 0x14b8, func_ov002_02291114 },
    { 0x178f, func_ov002_02291114 },
    { 0x1a6d, func_ov002_02291114 },
    { 0x1a09, func_ov002_02291248 },
    { 0x15b1, func_ov002_02291248 },
    { 0x15f9, func_ov002_02291248 },
    { 0x15fa, func_ov002_02291248 },
    { 0x1a6e, func_ov002_02291248 },
    { 0x16b2, Ov002_AiUsesChironTheMage },
    { 0x190e, func_ov002_02295c3c },
    { 0x1754, func_ov002_02295ccc },
    { 0x15b4, Ov002_AiUsesXYZDragonCannon },
    { 0x19f3, func_ov002_0229126c },
    { 0x1953, func_ov002_02295d88 },
    { 0x186a, func_ov002_02295ec4 },
    { 0x18e8, func_ov002_02295efc },
    { 0x1707, func_ov002_02295de0 },
    { 0x1695, func_ov002_02295de0 },
    { 0x19d5, func_ov002_02295de0 },
    { 0x1153, Ov002_AiUsesGoddessOfWhim },
    { 0x152a, func_ov002_02295fb8 },
    { 0x152b, func_ov002_02295fb8 },
    { 0x16cb, func_ov002_02296300 },
    { 0x16c9, func_ov002_02296300 },
    { 0x1727, func_ov002_022964e8 },
    { 0x1611, func_ov002_02291214 },
    { 0x1610, func_ov002_02291214 },
    { 0x1900, func_ov002_02291214 },
    { 0x0fb6, Ov002_AiUsesTimeWizard },
    { 0x147f, Ov002_AiUsesJowgenTheSpiritualist },
    { 0x144b, Ov002_AiUsesAmazonArcher },
    { 0x144c, func_ov002_02295990 },
    { 0x1457, func_ov002_02295990 },
    { 0x1337, func_ov002_02295a0c },
    { 0x138a, Ov002_AiUsesValkyrionTheMagnaWarrior },
    { 0x114a, Ov002_AiUsesCyberStein },
    { 0x161c, Ov002_AiUsesTribeInfectingVirus },
    { 0x14cb, func_ov002_02291114 },
    { 0x164b, func_ov002_02296728 },
    { 0x1386, Ov002_AiUsesObeliskTheTormentor },
    { 0x1617, Ov002_AiUsesBreakerTheMagicalWarrior },
    { 0x128e, func_ov002_02291114 },
    { 0x1295, Ov002_AiUsesGearGolemTheMovingFortress },
    { 0x1741, func_ov002_02291214 },
    { 0x173f, func_ov002_02296134 },
    { 0x198c, Ov002_AiUsesArmedDragonLV10 },
    { 0x17db, Ov002_AiUsesArmedDragonLV7 },
    { 0x17da, Ov002_AiUsesArmedDragonLV5 },
    { 0x1835, func_ov002_02296690 },
    { 0x1696, func_ov002_02296728 },
    { 0x1878, func_ov002_02296778 },
    { 0x1507, func_ov002_02296728 },
    { 0x1508, func_ov002_02296750 },
    { 0x185d, Ov002_AiUsesHandOfNephthys },
    { 0x1957, Ov002_AiUsesElementalHeroTempest },
    { 0x19a5, Ov002_AiUsesRavielLordOfPhantasms },
    { 0x1758, func_ov002_022968bc },
    { 0x1810, func_ov002_02296ce8 },
    { 0x18f8, func_ov002_02296d14 },
    { 0x15bc, func_ov002_02296900 },
    { 0x1a74, func_ov002_02296a0c },
    { 0x1a70, Ov002_AiUsesNeoSpacianAquaDolphin },
    { 0x1a8d, Ov002_AiUsesMiracleJurassicEgg },
    { 0x15b0, func_ov002_02296048 },
    { 0x15b3, func_ov002_02296048 },
    { 0x15ce, func_ov002_02296048 },
    { 0x15cf, func_ov002_02296048 },
    { 0x15d1, func_ov002_02296048 },
    { 0x15d3, func_ov002_02296048 },
    { 0x15d5, func_ov002_02296048 },
    { 0x15d6, func_ov002_02296048 },
    { 0x15d7, func_ov002_02296048 },
    { 0x1620, func_ov002_02296048 },
    { 0x1693, func_ov002_02296048 },
    { 0x1825, func_ov002_02296048 },
    { 0x1916, func_ov002_02296048 },
    { 0x1917, func_ov002_02296048 },
    { 0x194b, func_ov002_02296048 },
    { 0x1842, func_ov002_022945c4 },
    { 0x18d1, func_ov002_022945c4 },
    { 0x1232, func_ov002_02294478 },
    { 0x143c, func_ov002_02294370 },
    { 0x12d3, func_ov002_02294370 },
    { 0x1408, func_ov002_022943f0 },
    { 0x15ea, func_ov002_022943f0 },
    { 0x1661, func_ov002_02294370 },
    { 0x16cc, func_ov002_022943c4 },
    { 0x1989, func_ov002_022943c4 },
    { 0x19b0, func_ov002_022943c4 },
    { 0x1841, func_ov002_022943c4 },
    { 0x1abc, func_ov002_022943f0 },
    { 0x19d8, func_ov002_02294478 },
    { 0x1959, Ov002_AiUsesChthonianAlliance },
    { 0x0fee, func_ov002_0229113c },
    { 0x150b, func_ov002_0229288c },
    { 0x183f, Ov002_AiUsesHarpiesHuntingGround },
    { 0x10f0, func_ov002_02292754 },
    { 0x10f1, func_ov002_02292754 },
    { 0x10f2, func_ov002_02292754 },
    { 0x10f3, func_ov002_02292754 },
    { 0x10f4, func_ov002_022927d0 },
    { 0x10f5, func_ov002_02292754 },
    { 0x1323, func_ov002_02292754 },
    { 0x1344, func_ov002_02292754 },
    { 0x1345, func_ov002_02292754 },
    { 0x1346, func_ov002_02292754 },
    { 0x1347, func_ov002_02292754 },
    { 0x1348, func_ov002_02292754 },
    { 0x1349, func_ov002_02292754 },
    { 0x143e, func_ov002_02292754 },
    { 0x1443, func_ov002_02292754 },
    { 0x14d1, func_ov002_022927d0 },
    { 0x159d, func_ov002_022927d0 },
    { 0x169f, func_ov002_022927d0 },
    { 0x175e, func_ov002_022927d0 },
    { 0x187f, func_ov002_02292754 },
    { 0x18ff, func_ov002_02292754 },
    { 0x19f2, func_ov002_02292754 },
    { 0x1a0c, func_ov002_022927d0 },
    { 0x1a66, func_ov002_02292754 },
    { 0x1a77, func_ov002_02292754 },
    { 0x1aa7, func_ov002_022927d0 },
    { 0x1a5c, func_ov002_0229110c },
    { 0x12e5, func_ov002_0229110c },
    { 0x1303, func_ov002_0229110c },
    { 0x18fe, func_ov002_0229110c },
    { 0x149c, func_ov002_0229282c },
    { 0x1920, func_ov002_0229110c },
    { 0x1921, func_ov002_0229110c },
    { 0x191f, func_ov002_0229110c },
    { 0x1a7e, func_ov002_0229110c },
    { 0x1a7f, func_ov002_0229110c },
};
