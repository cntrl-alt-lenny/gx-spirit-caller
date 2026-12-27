#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Card_GetAttribute(int id);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_AiFindStrongestMonster(int viewer, int player, int exclude, int useAttack,
        int useDefence);

int Ov002_AiChooseAttributes(int player, int effectId, int options) {
    int count = (unsigned char)options;
    int available = (unsigned char)((unsigned short)options >> 8);
    int i, scan;
    int previousSlot = -1;
    int result = 0;
    int j, attr, start;
    Ov002CardRecord *entry;

    if (effectId == DNA_TRANSPLANT) {
        entry = &DUEL.records[1];
        for (scan = 1; scan < 256; entry++, scan++) {
            if ((scan & 1) == player) {
                switch (entry->id) {
                case ELFS_LIGHT:
                case BRIGHT_CASTLE:
                case THUNDER_NYAN_NYAN:
                case RAY_OF_HOPE:
                case SOLAR_RAY:
                case 0x17ed:
                    return 0x2;
                case SWORD_OF_DARK_DESTRUCTION:
                case 0x1140:
                case CRUSH_CARD_VIRUS:
                case LUMINOUS_SOLDIER:
                case DECK_DEVASTATION_VIRUS:
                    return 0x4;
                case STEEL_SHELL:
                case 0x16ab:
                case 0x18c0:
                case SPIRITUAL_WATER_ART_AOI:
                case 0x196c:
                case 0x1a2c:
                    return 0x8;
                case SALAMANDRA:
                case BURNING_SPEAR:
                case 0x17e1:
                case ELEMENT_DRAGON:
                case 0x1827:
                case 0x1860:
                case 0x18c1:
                case SPIRITUAL_FIRE_ART_KURENAI:
                case 0x196d:
                case 0x1a2d:
                    return 0x10;
                case INVIGORATION:
                case ALLIGATORS_SWORD_DRAGON:
                case 0x17e4:
                case 0x1861:
                case 0x18bf:
                case SPIRITUAL_EARTH_ART_KUROGANE:
                case 0x196b:
                case 0x19f0:
                case 0x19f1:
                case 0x1a2b:
                    return 0x20;
                case 0x1184:
                case GUST_FAN:
                case 0x1826:
                case HARPIE_LADY_1:
                case 0x18c2:
                case SPIRITUAL_WIND_ART_MIYABI:
                case 0x196e:
                case 0x1a2e:
                case 0x1a30:
                case 0x1a40:
                    return 0x40;
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        previousSlot = Ov002_AiFindStrongestMonster(player, 1 - player, previousSlot, 1, 0);
        if (previousSlot >= 0) {
            attr = Card_GetAttribute(DUEL.players[(1 - player) &
                    1].slots[previousSlot].card.id);
            if (attr > 0 && attr <= 6 && (available & (1 << attr)) && count != 0) {
                result |= 1 << attr;
                available ^= 1 << attr;
                count--;
            }
        }
    }
    for (i = 0; i < count; i++) {
        start = Ov002_Random(6);
        for (j = 0; j < 6; j++) {
            attr = (j + start) % 6 + 1;
            if (available & (1 << attr)) {
                result |= 1 << attr;
                available ^= 1 << attr;
                break;
            }
        }
    }
    return result;
}
