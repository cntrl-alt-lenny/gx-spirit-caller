#include "game/ov006_tables.h"

extern const char gOv006_IconRitual[], gOv006_IconLight[], gOv006_IconDark[], gOv006_IconWater[],
    gOv006_IconFire[], gOv006_IconEarth[], gOv006_IconWind[], gOv006_IconMagic[],
    gOv006_IconTrap[];

/* The names of the pictures /duel2d/attr16_%s from attribute 1 on. Entry 0 belongs to the table for
 * spells and traps: it is icon 6 there, ritual. */
const char *const gOv006_AttributeIconNames[10] = {
    gOv006_IconRitual,
    gOv006_IconLight,
    gOv006_IconDark,
    gOv006_IconWater,
    gOv006_IconFire,
    gOv006_IconEarth,
    gOv006_IconWind,
    gOv006_IconGod,
    gOv006_IconMagic,
    gOv006_IconTrap,
};
