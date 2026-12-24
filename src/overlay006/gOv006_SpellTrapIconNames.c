#include "game/ov006_tables.h"

extern const char gOv006_IconCounter[], gOv006_IconField[], gOv006_IconEquip[],
    gOv006_IconPermanent[], gOv006_IconQuick[];

/* The names of the pictures /duel2d/icon16_%s from icon 1 on: the code counts from one entry before
 * the first. That word is the end of gOv006_AsciiSections, for the letters 0xfc to 0xff. Icon 6,
 * ritual, is the first entry of gOv006_AttributeIconNames. */
const char *const gOv006_SpellTrapIconNames[6] = {
    (const char *)0x19101915,
    gOv006_IconCounter,
    gOv006_IconField,
    gOv006_IconEquip,
    gOv006_IconPermanent,
    gOv006_IconQuick,
};
