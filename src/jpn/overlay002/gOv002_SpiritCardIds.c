#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_card_tables.h"

/* The card of each spirit, in the order of the spirit numbers from 1. Ov002_GetSpiritCardId and
 * Ov002_IsCurrentSpiritCard read it. */
const unsigned short gOv002_SpiritCardIds[16] = {
    DRAGON_PIPER, OSCILLO_HERO_2, STAR_BOY, SKELENGEL, HANE_HANE, ACROBAT_MONKEY,
    WHITE_MAGICIAN_PIKERU, SOITSU,
    JERRY_BEANS_MAN, BATTERYMAN_C, EBON_MAGICIAN_CURRAN, ADHESIVE_EXPLOSIVE, BEELZE_FROG,
    BATTERYMAN_D, BABYCERASAURUS, BLAST_ASMODIAN,
};
