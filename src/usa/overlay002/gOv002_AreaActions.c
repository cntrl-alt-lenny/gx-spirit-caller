/* gOv002_AreaActions: cards that can act from the Extra Deck, the Deck or the Graveyard, by a
 * Special Summon or an effect. Ov002_ListCardsForAvailableAreaActions offers them,
 * Ov002_RunAreaAction looks one up. */
#include "game/card_ids.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_events.h"

extern CardFunction Ov002_CanActivateAreaEffectById;
extern CardFunction Ov002_CanActivateGraveEffectById;
extern CardFunction Ov002_CanSummonFromDeckById;
extern CardFunction Ov002_CanSummonFromExtraDeckById;
extern CardFunction Ov002_TriggerGraveEffectByCopy;
extern CardFunction Ov002_StartDeckSummon;
extern CardFunction Ov002_StartExtraDeckSummon;

const AreaAction gOv002_AreaActions[27] = {
    { RED_EYES_BLACK_METAL_DRAGON, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { METALZOA, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { LAST_WILL, 13, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { 0x196b, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196c, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196d, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196e, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x1449, 14, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { 0x144c, 14, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { 0x1452, 14, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { THE_FORGIVING_MAIDEN, 14, Ov002_CanActivateAreaEffectById, Ov002_TriggerAreaEffectById },
    { DIVINE_SWORD_PHOENIX_BLADE, 14, Ov002_CanActivateGraveEffectById,
      Ov002_TriggerGraveEffectByCopy },
    { 0x1aac, 14, Ov002_CanActivateGraveEffectById, Ov002_TriggerGraveEffectByCopy },
    { 0x1b25, 14, Ov002_CanActivateGraveEffectById, Ov002_TriggerGraveEffectByCopy },
    { 0x1b2c, 14, Ov002_CanActivateGraveEffectById, Ov002_TriggerGraveEffectByCopy },
    { XYZ_DRAGON_CANNON, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { XY_DRAGON_CANNON, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { XZ_TANK_CANNON, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { YZ_TANK_DRAGON, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1953, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1954, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1a6d, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { ELEMENTAL_HERO_AQUA_NEOS, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1a6f, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4c, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4d, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4e, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
};
