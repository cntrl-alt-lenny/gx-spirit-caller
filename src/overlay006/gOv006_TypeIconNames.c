#include "game/ov006_tables.h"

extern const char gOv006_IconDragon[], gOv006_IconUndead[], gOv006_IconDevil[],
    gOv006_IconFrame[], gOv006_IconKairyu[], gOv006_IconRock[], gOv006_IconMachine[],
    gOv006_IconFish[], gOv006_IconDino[], gOv006_IconInsect[], gOv006_IconBeast[],
    gOv006_IconBeastw[], gOv006_IconPlant[], gOv006_IconAqua[], gOv006_IconWarrior[],
    gOv006_IconBird[], gOv006_IconAngel[], gOv006_IconWizard[], gOv006_IconThunder[],
    gOv006_IconReptile[];

/* The names of the pictures /duel2d/type16_%s from type 1 on: the code counts from one entry before
 * the first. That word is the end of gOv006_RelatedScrollBarAreas, 252 and 146. */
const char *const gOv006_TypeIconNames[22] = {
    (const char *)(146 << 16 | 252),
    gOv006_IconDragon,
    gOv006_IconUndead,
    gOv006_IconDevil,
    gOv006_IconFrame,
    gOv006_IconKairyu,
    gOv006_IconRock,
    gOv006_IconMachine,
    gOv006_IconFish,
    gOv006_IconDino,
    gOv006_IconInsect,
    gOv006_IconBeast,
    gOv006_IconBeastw,
    gOv006_IconPlant,
    gOv006_IconAqua,
    gOv006_IconWarrior,
    gOv006_IconBird,
    gOv006_IconAngel,
    gOv006_IconWizard,
    gOv006_IconThunder,
    gOv006_IconReptile,
    gOv006_IconGod,
};
