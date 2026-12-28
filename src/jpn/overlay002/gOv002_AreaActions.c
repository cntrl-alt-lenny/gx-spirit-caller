/* gOv002_AreaActions: cards that can act from the Extra Deck, the Deck or the Graveyard, by a
 * Special Summon or an effect. Ov002_ListCardsForAvailableAreaActions offers them,
 * Ov002_RunAreaAction looks one up. */
#include "../game/ov002_card_tables.h"

extern CardFunction Ov002_CanActivateAreaEffectById;
extern CardFunction Ov002_CanActivateGraveEffectById;
extern CardFunction Ov002_CanSummonFromDeckById;
extern CardFunction Ov002_CanSummonFromExtraDeckById;
extern CardFunction Ov002_TriggerAreaEffectById;
extern CardFunction Ov002_TriggerGraveEffectByCopy;
extern CardFunction Ov002_StartDeckSummon;
extern CardFunction Ov002_StartExtraDeckSummon;

const AreaAction gOv002_AreaActions[27] = {
    { 0x128c, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x112e, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x1315, 13, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { 0x196b, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196c, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196d, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196e, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x1449, 14, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { 0x144c, 14, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { 0x1452, 14, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { 0x1457, 14, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { 0x193a, 14, Ov002_CanActivateGraveEffectById, Ov002_TriggerGraveEffectByCopy },
    { 0x1aac, 14, Ov002_CanActivateGraveEffectById, Ov002_TriggerGraveEffectByCopy },
    { 0x1b25, 14, Ov002_CanActivateGraveEffectById, Ov002_TriggerGraveEffectByCopy },
    { 0x1b2c, 14, Ov002_CanActivateGraveEffectById, Ov002_TriggerGraveEffectByCopy },
    { 0x15b4, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x15b1, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x15f9, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x15fa, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1953, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1954, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1a6d, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1a6e, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1a6f, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4c, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4d, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4e, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
};
