#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetLevel(int id);
int Ov002_GetCardListArgument(Ov002Effect *self) {
    switch (self->id) {
    case INSECT_IMITATION: case METAMORPHOSIS: case NINJITSU_ART_OF_TRANSFORMATION:
    case MIRACLE_JURASSIC_EGG:
        return self->targets[0];
    case 0x164a: case 0x16bc: case 0x1745: case DESTINY_HERO_CAPTAIN_TENACIOUS:
        return self->slot;
    case PANDEMONIUM:
        return Card_GetLevel(gOv002_Duel.records[self->eventCopy].id);
    case LEVEL_UP: case INFERNO_RECKLESS_SUMMON: case NEXT_TO_BE_LOST: case GENERATION_SHIFT:
        return self->targets[1];
    case NIGHT_ASSAILANT: case KING_OF_THE_SKULL_SERVANTS:
        return self->copy;
    case CENTRIFUGAL_FIELD:
        return gOv002_Duel.records[self->eventCopy].id;
    case SPIRITUAL_EARTH_ART_KUROGANE:
        return self->targets[1];
    case 0x1971:
        return self->eventCopy;
    case ARMED_CHANGER: {
        int v = Ov002_GetEquippedSlot(self->player, self->slot);
        return Ov002_GetSlotAttack((unsigned char)v, (unsigned char)((u16)v >> 8)) | 0x10000000;
    }
    case DAMAGE_CONDENSER:
        if (self->event == 15) {
            return (u16)self->value;
        }
        break;
    case 0x19d8: {
        int v;
        if (self->targets[0] != 0) {
            return self->targets[0];
        }
        v = Ov002_GetEquippedSlot(self->player, self->slot);
        return Ov002_GetSlotCardId((unsigned char)v, (unsigned char)((u16)v >> 8));
    }
    case D_TIME:
        return Card_GetLevel(gOv002_Duel.records[self->eventCopy].id);
    case 0x1a98:
        return self->targets[2];
    case OVER_DESTINY:
        if (!self->choiceOK) {
            return 0;
        }
        return Card_GetLevel(gOv002_Duel.records[Ov002_GetTargetCopy(self, 0)].id);
    }
    return 0;
}
