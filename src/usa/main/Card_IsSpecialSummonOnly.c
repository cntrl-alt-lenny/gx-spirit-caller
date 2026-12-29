#include "../game/card_data.h"
#include "../game/card_rules.h"
#include "../game/card_tests.h"

int Card_IsSpecialSummonOnly(int card) {
    switch (Card_GetFrame(card)) {
    case 0:
        return 0;
    case 2:
    case 3:
        return 1;
    }
    return Card_GetSpecialSummonOnlyKind(card) > 0;
}
