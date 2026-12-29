#include "game/card_ids.h"
#include "../game/card_tests.h"

int Card_IsGuardian(int card) {
    switch (card) {
    case METAL_GUARDIAN:
    case GATE_GUARDIAN:
    case 0x11a7:
    case 0x1266:
    case 0x1452:
    case GUARDIAN_SPHINX:
    case 0x164a:
    case 0x164b:
    case 0x164c:
    case 0x164d:
    case 0x164e:
    case 0x164f:
    case 0x170b:
    case 0x18b0:
    case 0x18ba:
        return 1;
    }
    return 0;
}
