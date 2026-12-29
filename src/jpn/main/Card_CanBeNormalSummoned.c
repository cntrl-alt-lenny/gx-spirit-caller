/* The switch keeps a separate branch for the excluded card. */

#include "../game/card_rules.h"
#include "../game/card_tests.h"

int Card_CanBeNormalSummoned(int arg) {
    switch (arg) {
    case 0x17c4: return 0;
    default: return (Card_IsSpecialSummonOnly(arg) == 0);
    }
}
