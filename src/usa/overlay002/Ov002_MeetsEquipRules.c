#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/card_data.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

enum { FRAME_RITUAL = 2, FRAME_FUSION = 3 };

extern int Card_HasSameName(int first, int second);
extern int Card_IsNinja(int id);
extern int Card_IsDestinyHero(int id);
extern int Card_IsAncientGear(int id);

/* 1: the card may be chosen for the equip card. -1: it may not be chosen, but an equip card that
 * is already on it stays. 0: neither. */
int Ov002_MeetsEquipRules(Ov002Effect *self, int player, int slot) {
    Ov002Slot *slots = DUEL.players[player & 1].slots;
    int printedId = slots[slot].card.id;
    unsigned int source = self->slot;
    int type;
    int cardId;
    int serial = source <= FIELD_SLOT ? DUEL.players[self->player & 1].slots[source].serial : 0;

    type = Ov002_GetSlotTypeExceptSerial(player, slot, serial);
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (slots[slot].card.id == 0) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
        return 0;
    }
    cardId = Ov002_GetSlotCardId(player, slot);
    switch (self->id) {
    case KUNAI_WITH_CHAIN:
    case BLAST_WITH_CHAIN:
        return player == self->player ? 1 : -1;
    case RING_OF_MAGNETISM:
        return player == self->player ? 1 : 0;
    case SNATCH_STEAL:
    case DARK_NECROFEAR:
    case FALLING_DOWN:
    case 0x1877:
        if (self->player != player) {
            if (Ov002_CanChangeControl(player, slot, self->id) != 0) {
                return 1;
            }
        }
        return -1;
    case NITRO_UNIT:
        return self->player != player ? 1 : 0;
    case COCOON_OF_EVOLUTION:
        if (cardId != PETIT_MOTH) {
            return 0;
        }
        if (self->player != player) {
            return -1;
        }
        return Ov002_CountSlotLinksById(player, slot, COCOON_OF_EVOLUTION) != 0 ? -1 : 1;
    case CYBER_SHIELD:
        if (Card_HasSameName(cardId, HARPIE_LADY) != 0 || cardId == HARPIE_LADY_SISTERS) {
            return 1;
        }
        return 0;
    case MAGICAL_LABYRINTH:
        return cardId == LABYRINTH_WALL;
    case AMPLIFIER:
        return cardId == JINZO;
    case DARK_MAGICIAN_S_TOME_OF_BLACK_MAGIC:
        switch (cardId) {
        case DARK_MAGICIAN:
        case DARK_MAGICIAN_GIRL:
        case DARK_MAGICIAN_142D:
            return 1;
        default:
            return 0;
        }
    case CYCLON_LASER:
        return cardId == GRADIUS;
    case HEART_OF_CLEAR_WATER:
        if (self->category == 1) {
            return Ov002_GetSlotAttack(player, slot) < 1300;
        }
        return 1;
    case BUSTER_RANCHER:
        return Ov002_GetSlotAttack(player, slot) <= 1000;
    case FUHMA_SHURIKEN:
        return Card_IsNinja(cardId);
    case OPTI_CAMOUFLAGE_ARMOR:
        return Ov002_GetSlotLevel(player, slot) == 1;
    case SWORD_OF_THE_SOUL_EATER:
        if (self->player != player) {
            return 0;
        }
        if (Ov002_IsNormalMonsterInSlot(player, slot) == 0) {
            return 0;
        }
        return Ov002_GetSlotLevel(player, slot) <= 3;
    case FUSION_WEAPON:
        if (Ov002_GetSlotLevel(player, slot) > 6) {
            return 0;
        }
        return Card_GetFrame(printedId) == FRAME_FUSION;
    case RITUAL_WEAPON:
        if (Ov002_GetSlotLevel(player, slot) > 6) {
            return 0;
        }
        return Card_GetFrame(printedId) == FRAME_RITUAL;
    case 0x18d0:
        switch (cardId) {
        case 0x185a:
        case 0x18b8:
        case 0x18b9:
            return self->player != player ? -1 : 1;
        default:
            return 0;
        }
    case SPARK_BLASTER:
        return cardId == ELEMENTAL_HERO_SPARKMAN;
    case HERO_RING:
        if (type == 15) {
            if (Ov002_GetSlotAttack(player, slot) <= 1500) {
                return 1;
            }
        }
        return 0;
    case BUBBLE_BLASTER:
        return Ov002_SlotMatchesCardName(player, slot, ELEMENTAL_HERO_BUBBLEMAN);
    case CYCLONE_BOOMERANG:
        return cardId == ELEMENTAL_HERO_WILDHEART;
    case 0x19d8:
        switch (cardId) {
        case WHITE_MAGICIAN_PIKERU:
        case EBON_MAGICIAN_CURRAN:
            return 1;
        default:
            return 0;
        }
    case D_CHAIN:
        if (Card_IsDestinyHero(cardId) == 0) {
            return 0;
        }
        return self->player != player ? -1 : 1;
    case CYCLONE_BLADE:
        return Card_IsDestinyHero(cardId);
    case ANCIENT_GEAR_TANK:
    case ANCIENT_GEAR_FIST:
        return Card_IsAncientGear(cardId);
    case LIGHT_LASER:
        if (type != 15) {
            return 0;
        }
        return Ov002_SlotHasAttribute(player, slot, ATTR_LIGHT);
    /* The union monsters. Most may not be chosen for card 0x15d8, but stay on it. */
    case Y_DRAGON_HEAD:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != X_HEAD_CANNON) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case Z_METAL_TANK:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != X_HEAD_CANNON && cardId != Y_DRAGON_HEAD) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case 0x15ce:
    case 0x15cf:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != 0x15cd) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case 0x15d1:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != 0x15d0) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case 0x15d3:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != GIANT_ORC) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case 0x15d5:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != 0x15d4) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case 0x15d6:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != 0x15d7) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case 0x15d7:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != 0x15d6) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case KOITSU:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != AITSU) {
            return -(cardId == 0x15d8);
        }
        return 1;
    case DOITSU:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != SOITSU) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case 0x1693:
        if (COPY(DUEL.players[player & 1].slots[slot].card) == self->copy) {
            return 0;
        }
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        return self->player != player ? -1 : 1;
    case HEAVY_MECH_SUPPORT_PLATFORM:
        if (COPY(DUEL.players[player & 1].slots[slot].card) == self->copy) {
            return 0;
        }
        if (type != 7) {
            return 0;
        }
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        return self->player != player ? -1 : 1;
    case 0x1916:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != 0x1915) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    case 0x194b:
        if (Ov002_CanAttachUnionToSlot(self, player, slot) == 0) {
            return 0;
        }
        if (cardId != 0x1947) {
            return -(cardId == 0x15d8);
        }
        return self->player != player ? -1 : 1;
    /* Cards for one monster type. */
    case LASER_CANNON_ARMOR:
    case INSECT_ARMOR_WITH_LASER_CANNON:
        return type == 10;
    case MACHINE_CONVERSION_FACTORY:
    case CARD_7_COMPLETED:
        return type == 7;
    case SILVER_BOW_AND_ARROW:
    case CESTUS_OF_DAGLA:
        return type == 17;
    case RAISE_BODY_HEAT:
        return type == 9;
    case POWER_OF_KAISHIN:
        return type == 14;
    case ELECTRO_WHIP:
        return type == 19;
    case LEGENDARY_SWORD:
    case SWORD_OF_DRAGONS_SOUL:
    case LIGHTNING_BLADE:
    case DRAGONIC_ATTACK:
    case FUSION_SWORD_MURASAME_BLADE:
    case DIVINE_SWORD_PHOENIX_BLADE:
        return type == 15;
    case BOOK_OF_SECRET_ARTS:
        return type == 18;
    case DRAGON_TREASURE:
        return type == 1;
    case FOLLOW_WIND:
        return type == 16;
    case VILE_GERMS:
        return type == 13;
    case MYSTICAL_MOON:
        return type == 12;
    case VIOLET_CRYSTAL:
        return type == 2;
    case BEAST_FANGS:
        return type == 11;
    case DARK_ENERGY:
        return type == 3;
    case GERM_INFECTION:
    case PARALYZING_POTION:
        return type != 7;
    /* Cards for one attribute. */
    case INVIGORATION:
        return Ov002_SlotHasAttribute(player, slot, 5);
    case STEEL_SHELL:
        return Ov002_SlotHasAttribute(player, slot, 3);
    case SALAMANDRA:
    case BURNING_SPEAR:
        return Ov002_SlotHasAttribute(player, slot, 4);
    case ELFS_LIGHT:
    case BRIGHT_CASTLE:
        return Ov002_SlotHasAttribute(player, slot, ATTR_LIGHT);
    case GUST_FAN:
        return Ov002_SlotHasAttribute(player, slot, ATTR_WIND);
    case SWORD_OF_DARK_DESTRUCTION:
        return Ov002_SlotHasAttribute(player, slot, ATTR_DARK);
    case BLAST_SPHERE:
    case PREMATURE_BURIAL:
    case 0x1370:
    case AUTONOMOUS_ACTION_UNIT:
    case FULFILLMENT_OF_THE_CONTRACT:
    case RE_FUSION:
    case ADHESIVE_EXPLOSIVE:
    case SYMBOL_OF_HERITAGE:
    case D_SHIELD:
        return -1;
    default:
        return 1;
    }
}
