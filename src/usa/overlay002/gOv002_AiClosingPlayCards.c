/* gOv002_AiClosingPlayCards: the computer's tests before it uses a card in its own turn
 * (Ov002_AiRunClosingPlays). */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_AiAlwaysAcceptCard;
extern CardFunction Ov002_AiHasFittingOpposingSlot;
extern CardFunction Ov002_AiAcceptsFieldDuplicate;
extern CardFunction Ov002_AiHasListableCards;
extern CardFunction Ov002_AiUsesMesmericControl;
extern CardFunction Ov002_AiUsesTheDarkDoor;
extern CardFunction Ov002_AiUsesGroundCollapse;
extern CardFunction Ov002_AiUsesBurningLand;
extern CardFunction Ov002_AiUsesInfiniteCards;
extern CardFunction Ov002_AiUsesSpiritualEnergySettleMachine;
extern CardFunction Ov002_AiUsesMirageOfNightmare;
extern CardFunction Ov002_AiUsesMassDriver;
extern CardFunction Ov002_AiNeedsAttackProtection;
extern CardFunction Ov002_AiUsesInsectBarrier;
extern CardFunction Ov002_AiHasFaceDownFlipMonster;
extern CardFunction Ov002_AiUsesHieroglyphLithograph;
extern CardFunction Ov002_AiUsesRoyalTribute;
extern CardFunction Ov002_AiUsesWaveMotionCannon;
extern CardFunction Ov002_AiUsesLastWill;
extern CardFunction Ov002_AiAcceptsEquipOnStrongMonster;
extern CardFunction Ov002_AiShouldEquipOpposingMonster;
extern CardFunction Ov002_AiUsesLevelLimitAreaB;
extern CardFunction Ov002_AiLacksMatchingPlayerEffect;
extern CardFunction Ov002_AiUsesEarthquake;
extern CardFunction Ov002_AiShouldTributeForHalfAttack;
extern CardFunction Ov002_AiShouldTributeForFixedDamage;
extern CardFunction Ov002_AiUsesSuperConductorTyranno;
extern CardFunction Ov002_AiUsesCard5516;
extern CardFunction Ov002_AiUsesCard6113;
extern CardFunction Ov002_AiUsesChaosEmperorDragonEnvoyOfTheEnd;
extern CardFunction Ov002_AiUsesShiftingShadows;
extern CardFunction Ov002_AiUsesThunderCrash;
extern CardFunction Ov002_AiUsesMagicalBlast;

const CardFunctionEntry gOv002_AiClosingPlayCards[87] = {
    { 0x1527, Ov002_AiAlwaysAcceptCard },
    { 0x152a, Ov002_AiAlwaysAcceptCard },
    { 0x152b, Ov002_AiAlwaysAcceptCard },
    { 0x152c, Ov002_AiAlwaysAcceptCard },
    { 0x152d, Ov002_AiAlwaysAcceptCard },
    { 0x152e, Ov002_AiAlwaysAcceptCard },
    { 0x1533, Ov002_AiAlwaysAcceptCard },
    { 0x1535, Ov002_AiAlwaysAcceptCard },
    { 0x16fa, Ov002_AiAlwaysAcceptCard },
    { 0x186e, Ov002_AiAlwaysAcceptCard },
    { 0x18b3, Ov002_AiAlwaysAcceptCard },
    { 0x18ba, Ov002_AiAlwaysAcceptCard },
    { 0x18bb, Ov002_AiAlwaysAcceptCard },
    { 0x18bd, Ov002_AiAlwaysAcceptCard },
    { 0x19f1, Ov002_AiAlwaysAcceptCard },
    { 0x16e4, Ov002_AiUsesChaosEmperorDragonEnvoyOfTheEnd },
    { 0x1aa0, Ov002_AiUsesSuperConductorTyranno },
    { 0x11a6, Ov002_AiShouldTributeForFixedDamage },
    { 0x1565, Ov002_AiShouldTributeForFixedDamage },
    { 0x158c, Ov002_AiUsesCard5516 },
    { 0x0fff, Ov002_AiShouldTributeForHalfAttack },
    { 0x1855, Ov002_AiShouldTributeForHalfAttack },
    { 0x17e1, Ov002_AiUsesCard6113 },
    { 0x1627, Ov002_AiShouldTributeForFixedDamage },
    { 0x1984, Ov002_AiUsesMagicalBlast },
    { 0x16d7, Ov002_AiUsesThunderCrash },
    { 0x1710, Ov002_AiAlwaysAcceptCard },
    { 0x1a14, Ov002_AiAlwaysAcceptCard },
    { 0x175f, Ov002_AiUsesEarthquake },
    { 0x1537, Ov002_AiHasFaceDownFlipMonster },
    { 0x17b4, Ov002_AiHasFaceDownFlipMonster },
    { 0x169c, Ov002_AiLacksMatchingPlayerEffect },
    { 0x1315, Ov002_AiUsesLastWill },
    { 0x12ce, Ov002_AiUsesMesmericControl },
    { 0x159f, Ov002_AiUsesHieroglyphLithograph },
    { 0x15a4, Ov002_AiUsesRoyalTribute },
    { 0x130d, Ov002_AiShouldEquipOpposingMonster },
    { 0x130e, Ov002_AiShouldEquipOpposingMonster },
    { 0x13f3, Ov002_AiShouldEquipOpposingMonster },
    { 0x149d, Ov002_AiShouldEquipOpposingMonster },
    { 0x1318, Ov002_AiAcceptsEquipOnStrongMonster },
    { 0x15ee, Ov002_AiUsesWaveMotionCannon },
    { 0x1429, Ov002_AiAcceptsFieldDuplicate },
    { 0x12dc, Ov002_AiAcceptsFieldDuplicate },
    { 0x162e, Ov002_AiAcceptsFieldDuplicate },
    { 0x1510, Ov002_AiAcceptsFieldDuplicate },
    { 0x16d0, Ov002_AiAcceptsFieldDuplicate },
    { 0x1662, Ov002_AiAcceptsFieldDuplicate },
    { 0x16d4, Ov002_AiAcceptsFieldDuplicate },
    { 0x159c, Ov002_AiHasListableCards },
    { 0x13f5, Ov002_AiHasListableCards },
    { 0x1102, Ov002_AiNeedsAttackProtection },
    { 0x1400, Ov002_AiNeedsAttackProtection },
    { 0x187c, Ov002_AiNeedsAttackProtection },
    { 0x134a, Ov002_AiNeedsAttackProtection },
    { 0x18d2, Ov002_AiUsesShiftingShadows },
    { 0x131d, Ov002_AiAlwaysAcceptCard },
    { 0x1320, Ov002_AiAlwaysAcceptCard },
    { 0x17a5, Ov002_AiAlwaysAcceptCard },
    { 0x1432, Ov002_AiUsesGroundCollapse },
    { 0x1406, Ov002_AiUsesBurningLand },
    { 0x1469, Ov002_AiUsesTheDarkDoor },
    { 0x12e0, Ov002_AiUsesInsectBarrier },
    { 0x1401, Ov002_AiUsesInfiniteCards },
    { 0x1627, Ov002_AiUsesMassDriver },
    { 0x13ff, Ov002_AiAcceptsFieldDuplicate },
    { 0x13f0, Ov002_AiHasFittingOpposingSlot },
    { 0x1738, Ov002_AiAcceptsFieldDuplicate },
    { 0x1628, Ov002_AiAcceptsFieldDuplicate },
    { 0x17a6, Ov002_AiUsesLevelLimitAreaB },
    { 0x16cd, Ov002_AiAcceptsFieldDuplicate },
    { 0x14a1, Ov002_AiAcceptsFieldDuplicate },
    { 0x15a0, Ov002_AiAcceptsFieldDuplicate },
    { 0x17f8, Ov002_AiAcceptsFieldDuplicate },
    { 0x1539, Ov002_AiUsesMirageOfNightmare },
    { 0x150e, Ov002_AiUsesSpiritualEnergySettleMachine },
    { 0x1667, Ov002_AiAcceptsFieldDuplicate },
    { 0x1760, Ov002_AiAcceptsFieldDuplicate },
    { 0x1777, Ov002_AiAcceptsFieldDuplicate },
    { 0x17a4, Ov002_AiAcceptsFieldDuplicate },
    { 0x1843, Ov002_AiAcceptsFieldDuplicate },
    { 0x187d, Ov002_AiAcceptsFieldDuplicate },
    { 0x1971, Ov002_AiAcceptsFieldDuplicate },
    { 0x142c, Ov002_AiAcceptsFieldDuplicate },
    { 0x175d, Ov002_AiAcceptsFieldDuplicate },
    { 0x1513, Ov002_AiAlwaysAcceptCard },
    { 0x132c, Ov002_AiAlwaysAcceptCard },
};
