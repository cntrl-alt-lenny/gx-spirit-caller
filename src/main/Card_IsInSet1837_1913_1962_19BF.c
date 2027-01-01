#include "game/card_tests.h"

int Card_IsInSet1837_1913_1962_19BF(int card) {
    switch (card) {
    case 0x1837:
    case 0x1913:
    case 0x1962:
    case 0x19bf:
        return 1;
    }
    return 0;
}
