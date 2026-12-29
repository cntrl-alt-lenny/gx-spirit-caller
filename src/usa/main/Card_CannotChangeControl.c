#include "game/card_ids.h"
#include "../game/card_rules.h"

int Card_CannotChangeControl(int x) {
    switch (x) {
    case 0x1652:
    case MATAZA_THE_ZAPPER:
    case HORUS_THE_BLACK_FLAME_DRAGON_LV4:
        return 1;
    }
    return 0;
}
