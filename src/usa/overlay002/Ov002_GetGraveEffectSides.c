#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/card_text.h"
#include "../game/ov002_piles.h"

/* The result is a set of these: whose graveyard the effect touches, seen from its player. */
enum { OWN_GRAVE = 1, OTHER_GRAVE = 2 };

int Ov002_GetGraveEffectSides(Ov002Effect *effect)
{
    int sides = 0;
    int i;
    for (i = 0; i < effect->targetCount; i++) {
        int pair = Ov002_GetTargetSlot(effect, i);
        u8 area = (u8)((u16)pair >> 8);
        u8 player = (u8)pair;
        if (area == GRAVE) {
            sides |= (effect->player != player) + 1;
        }
    }
    switch (effect->id) {
    case MONSTER_REBORN:
    case MIRACULOUS_REBIRTH:
        break;
    case MASK_OF_DARKNESS:
    case PENGUIN_KNIGHT:
    case 0x1138:
    case MAGICIAN_OF_FAITH:
    case CHIMERA_THE_FLYING_MYTHICAL_BEAST:
    case BACKUP_SOLDIER:
    case PREMATURE_BURIAL:
    case CALL_OF_THE_HAUNTED:
    case VALKYRION_THE_MAGNA_WARRIOR:
    case RETURN_OF_THE_DOOMED:
    case 0x1446:
    case 0x148b:
    case ROPE_OF_LIFE:
    case THE_PUPPET_MAGIC_OF_DARK_RULER:
    case THE_WARRIOR_RETURNING_ALIVE:
    case SPELL_REPRODUCTION:
    case 0x14ef:
    case AGIDO:
    case SILENT_FIEND:
    case 0x156a:
    case 0x156d:
    case 0x1576:
    case 0x158b:
    case 0x1616:
    case HIDDEN_BOOK_OF_SPELL:
    case MIRACLE_RESTORING:
    case EXCAVATION_OF_MAGE_STONES:
    case 0x164a:
    case 0x164f:
    case FAIRY_OF_THE_SPRING:
    case 0x168f:
    case ARCHFIEND_S_ROAR:
    case RAY_OF_HOPE:
    case 0x16bc:
    case RECYCLE:
    case DARK_MAGICIAN_OF_CHAOS:
    case SALVAGE:
    case 0x1745:
    case BECKONING_LIGHT:
    case SPIRIT_OF_THE_PHARAOH:
    case 0x178a:
    case 0x178c:
    case 0x1795:
    case SOUL_REVERSAL:
    case SOUL_RESURRECTION:
    case DARK_FACTORY_OF_MASS_PRODUCTION:
    case THE_GRAVEYARD_IN_THE_FOURTH_DIMENSION:
    case 0x1820:
    case MOKEY_MOKEY_KING:
    case MONSTER_REINCARNATION:
    case 0x1864:
    case A_FEATHER_OF_THE_PHOENIX:
    case FULFILLMENT_OF_THE_CONTRACT:
    case RE_FUSION:
    case VAMPIRE_GENESIS:
    case 0x18a4:
    case BATTERY_CHARGER:
    case FUSION_RECOVERY:
    case SPIRITUAL_EARTH_ART_KUROGANE:
    case 0x1938:
    case LEVEL_MODULATION:
    case WATER_DRAGON:
    case POT_OF_AVARICE:
    case 0x1971:
    case 0x1973:
    case 0x1974:
    case ROLL_OUT:
    case SYMBOL_OF_HERITAGE:
    case DESTINY_HERO_CAPTAIN_TENACIOUS:
    case O_OVERSOUL:
    case HYSTERIC_PARTY:
    case 0x1a58:
    case 0x1a59:
    case DESTINY_HERO_FEAR_MONGER:
    case DESTINY_MIRAGE:
    case FOSSIL_EXCAVATION:
    case 0x1b65:
        return OWN_GRAVE;
    case GRAVEROBBER:
    case 0x143d:
    case GILASAURUS:
    case 0x14e7:
    case AUTONOMOUS_ACTION_UNIT:
    case 0x15fd:
    case 0x19f4:
        return OTHER_GRAVE;
    case THE_SHALLOW_GRAVE:
    case EXCHANGE_OF_THE_SPIRIT:
    case FIBER_JAR:
    case BOOK_OF_LIFE:
    case THE_GRAVE_OF_ENKINDLING:
        return OWN_GRAVE | OTHER_GRAVE;
    case DE_FUSION:
    case 0x1445:
    case 0x1610:
    case SKILLED_DARK_MAGICIAN:
    case EMBLEM_OF_DRAGON_DESTROYER:
    case 0x167d:
    case DEDICATION_THROUGH_LIGHT_AND_DARKNESS:
    case BONDING_H2O:
    case INFERNO_RECKLESS_SUMMON:
    case PHOTON_GENERATOR_UNIT:
    case DESTINY_HERO_DREADMASTER:
        return 0;
    case 0x12a6:
    case 0x1415:
    case 0x158f:
    case 0x1592:
    case 0x1791:
    case 0x1a95:
        return 0;
    case TIME_MACHINE:
        /* value: bits 0 to 8 are the copy of a card, bit 9 the player who gets it on the field */
        sides |= (effect->eventPlayer != effect->player) + 1;
        break;
    case 0x133b:
    case 0x1449:
    case 0x144c:
    case 0x1452:
    case THE_FORGIVING_MAIDEN:
    case 0x1549:
    case NIGHT_ASSAILANT:
    case SEISMIC_SHOCKWAVE:
        sides |= effect->category == 2;
        break;
    case 0x1534:
    case CENTRIFUGAL_FIELD:
    case ARMED_CHANGER:
        sides |= effect->category == 1;
        break;
    case DARK_SCORPION_MEANAE_THE_THORN:
        sides |= effect->targets[2] == 2;
        break;
    case 0x190a:
        if (effect->category != 2 && Card_IsMonster(effect->value)) {
            return OWN_GRAVE;
        }
        break;
    }
    return sides;
}
