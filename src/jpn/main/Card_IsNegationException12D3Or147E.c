#include "game/ov002_ai_cards.h"
#include "../game/card_tests.h"

int Card_IsNegationException12D3Or147E(int card) {
    switch (card) {
    case AMPLIFIER:
    case SPIRITUALISM:
        return 1;
    }
    return 0;
}
