#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

/* The result is a set of these: whose graveyard the effect touches, seen from its player. */
enum { OWN_GRAVE = 1, OTHER_GRAVE = 2 };

extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Card_IsMonster(int id);

int Ov002_GetGraveEffectSides(Ov002Effect *effect)
{
    int sides = 0;
    int i;
    for (i = 0; i < effect->targetCount; i++) {
        int pair = Ov002_GetTargetSlot(effect, i);
        u8 area = (u8)((u16)pair >> 8);
        u8 player = (u8)pair;
        if (area == GRAVE) sides |= (effect->player != player) + 1;
    }
    switch (effect->id) {
    case MONSTER_REBORN:
    case MIRACULOUS_REBIRTH:
        break;
    case 0x100c:
    case 0x106d:
    case 0x1138:
    case 0x1152:
    case 0x1294:
    case 0x1359:
    case 0x1366:
    case CALL_OF_THE_HAUNTED:
    case VALKYRION_THE_MAGNA_WARRIOR:
    case RETURN_OF_THE_DOOMED:
    case 0x1446:
    case 0x148b:
    case ROPE_OF_LIFE:
    case 0x14c1:
    case 0x14d2:
    case 0x14ea:
    case 0x14ef:
    case 0x14f6:
    case SILENT_FIEND:
    case 0x156a:
    case 0x156d:
    case 0x1576:
    case 0x158b:
    case 0x1616:
    case 0x1630:
    case 0x1631:
    case 0x1638:
    case 0x164a:
    case 0x164f:
    case 0x1664:
    case 0x168f:
    case ARCHFIEND_S_ROAR:
    case 0x16a8:
    case 0x16bc:
    case 0x16d5:
    case DARK_MAGICIAN_OF_CHAOS:
    case 0x1714:
    case 0x1745:
    case 0x1769:
    case SPIRIT_OF_THE_PHARAOH:
    case 0x178a:
    case 0x178c:
    case 0x1795:
    case 0x17a2:
    case SOUL_RESURRECTION:
    case 0x17f1:
    case 0x17f7:
    case 0x1820:
    case 0x183d:
    case 0x1845:
    case 0x1864:
    case 0x187a:
    case 0x1880:
    case 0x1881:
    case VAMPIRE_GENESIS:
    case 0x18a4:
    case 0x18cc:
    case 0x191f:
    case 0x1927:
    case 0x1938:
    case LEVEL_MODULATION:
    case 0x1951:
    case 0x196f:
    case 0x1971:
    case 0x1973:
    case 0x1974:
    case 0x1979:
    case 0x19d7:
    case 0x1a03:
    case 0x1a12:
    case 0x1a42:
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
    case 0x15e6:
    case 0x15fd:
    case 0x19f4:
        return OTHER_GRAVE;
    case 0x1365:
    case 0x14f0:
    case 0x14fb:
    case 0x1536:
    case THE_GRAVE_OF_ENKINDLING:
        return OWN_GRAVE | OTHER_GRAVE;
    case DE_FUSION:
    case 0x1445:
    case 0x1610:
    case 0x1611:
    case 0x1629:
    case 0x167d:
    case 0x1713:
    case 0x195c:
    case INFERNO_RECKLESS_SUMMON:
    case 0x19b1:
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
        sides |= (((FlipEvent *)&effect->value)->bits.player != effect->player) + 1;
        break;
    case 0x133b:
    case 0x1449:
    case 0x144c:
    case 0x1452:
    case THE_FORGIVING_MAIDEN:
    case 0x1549:
    case 0x179a:
    case SEISMIC_SHOCKWAVE:
        sides |= effect->category == 2;
        break;
    case 0x1534:
    case 0x187f:
    case ARMED_CHANGER:
        sides |= effect->category == 1;
        break;
    case DARK_SCORPION_MEANAE_THE_THORN:
        sides |= effect->targets[2] == 2;
        break;
    case 0x190a:
        if (effect->category != 2 && Card_IsMonster(effect->value)) return OWN_GRAVE;
        break;
    }
    return sides;
}
