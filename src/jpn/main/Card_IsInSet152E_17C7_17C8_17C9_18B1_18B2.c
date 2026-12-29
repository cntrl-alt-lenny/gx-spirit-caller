#include "game/card_ids.h"
#include "../game/card_tests.h"

int Card_IsInSet152E_17C7_17C8_17C9_18B1_18B2(int card) {
    switch (card) {
    case GUARDIAN_SPHINX:
    case 0x17c7:
    case 0x17c8:
    case 0x17c9:
    case 0x18b1:
    case 0x18b2:
        return 1;
    }
    return 0;
}
