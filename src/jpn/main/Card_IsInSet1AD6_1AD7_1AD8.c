#include "../game/card_tests.h"

int Card_IsInSet1AD6_1AD7_1AD8(int card) {
    switch (card) {
    case 0x1AD6:
    case 0x1AD7:
    case 0x1AD8:
        return 1;
    }
    return 0;
}
