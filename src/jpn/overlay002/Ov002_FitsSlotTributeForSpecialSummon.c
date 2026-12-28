#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern int Ov002_SlotHasAttribute(int player, int slot, int bit);
extern unsigned int Card_GetAttribute(int id);

int Ov002_FitsSlotTributeForSpecialSummon(Ov002Effect *effect, int player, int slot) {
    unsigned int id;
    unsigned int event;
    int level;

    event = effect->event;
    id = SLOT(player, slot).card.id;
    if (event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    if (id == 0) {
        return 0;
    }
    if (Ov002_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    if (effect->player != player) {
        if (SLOT(player, slot).faceUp == 0) {
            return 0;
        }
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (effect->id) {
    case MULTIPLICATION_OF_ANTS:
        return Ov002_GetSlotType(player, slot) == 10;
    case INSECT_IMITATION:
    case METAMORPHOSIS:
        level = Ov002_GetSlotLevel(player, slot);
        if (level == 0) {
            return 0;
        }
        return Ov002_CountListableCards(effect->player, effect->id, level) != 0;
    case DEDICATION_THROUGH_LIGHT_AND_DARKNESS:
        return Ov002_SlotMatchesCardId(player, slot, DARK_MAGICIAN);
    case ULTRA_EVOLUTION_PILL:
        return Ov002_GetSlotType(player, slot) == 20;
    case 0x187e:
        return Ov002_SlotMatchesCardId(player, slot, GEARFRIED_THE_IRON_KNIGHT);
    case SPIRITUAL_EARTH_ART_KUROGANE:
        return Ov002_SlotHasAttribute(player, slot, 5);
    case PHOTON_GENERATOR_UNIT:
    case 0x19b5:
        return Ov002_SlotMatchesCardId(player, slot, CYBER_DRAGON);
    case 0x1a2b:
    case 0x1a2c:
    case 0x1a2d:
    case 0x1a2e:
        if (COPY(SLOT(player, slot).card) == effect->copy) {
            return 0;
        }
        return Ov002_SlotHasAttribute(player, slot, Card_GetAttribute(effect->id));
    }
    return 1;
}
