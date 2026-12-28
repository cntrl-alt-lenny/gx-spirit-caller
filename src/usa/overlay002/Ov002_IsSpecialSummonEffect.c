#include "../game/ov002_effect.h"
#include "game/card_ids.h"

typedef unsigned short u16;
extern int Card_HasGenre(int card, int genre);
int Ov002_IsSpecialSummonEffect(Ov002Effect *p) {
    if (Card_HasGenre(p->id, 3)) {
        switch (p->id) {
        case 0x1299:
        case 0x164c:
        case 0x17c7:
        case 0x17c8:
        case 0x1806:
        case 0x18f6:
        case 0x18f9:
        case 0x196b:
        case 0x196c:
        case 0x196d:
        case 0x196e:
        case 0x19aa:
        case 0x1a37:
        case 0x1a92:
        case 0x1b39:
            return 0;
        case 0x172f:
        case 0x1aca:
            return p->category == 0;
        case 0x1232:
        case 0x146f:
        case 0x1529:
        case 0x153b:
        case 0x15e0:
        case 0x15e2:
        case 0x19d8:
        case 0x1b5c:
            return p->category == 3;
        case 0x1534:
        case 0x17b2:
        case 0x187f:
        case 0x1971:
        case 0x1972:
        case 0x19a5:
            return p->category == 1;
        case 0x12a1:
        case 0x133b:
        case 0x1612:
        case 0x190a:
        case 0x197d:
        case CLOCK_TOWER_PRISON:
        case 0x1a28:
        case 0x1a61:
        case 0x1a9f:
        case 0x1b3d:
            return p->category == 2;
        case 0x13c7:
        case 0x188f:
            return p->event == 0x16;
        case 0x13ff:
        case 0x1522:
        case 0x17d5:
        case 0x185c:
        case 0x1ad6:
        case 0x1ad7:
        case 0x1adc:
        case 0x1add:
            return p->event == 2;
        case 0x17d7:
        case 0x17d8:
        case 0x17da:
        case 0x17f8:
            return p->event == 5;
        case 0x15d0:
            return p->event == 6;
        case 0x15b0:
        case 0x15b3:
        case 0x15ce:
        case 0x15d1:
        case 0x15d5:
        case 0x15d6:
        case 0x15d7:
        case 0x1620:
        case 0x1693:
        case 0x1825:
        case 0x1917:
        case 0x194b:
            if (p->slot >= 5 && p->category == 3) return 1;
            return 0;
        case 0x15cf:
        case 0x15d3:
        case 0x1916:
            if (p->slot >= 5 && p->targets[2] == 1) return 1;
            return 0;
        case 0x15f7:
            return p->targets[2] == 2;
        case 0x1a1a:
            return p->targets[2];
        case 0x1a1c:
            return p->targets[2] == 3;
        case 0x17af:
            return p->event != 5 && p->targets[2] != 0;
        default:
        case 0x199e:
            return 1;
        }
    }
    return 0;
}
