/* 1 for the one monster that can be set among the spells and traps. */

#include "game/card_tests.h"

int Card_IsBackRowSettableMonster(int card) {
    switch (card) {
    case 0x1a9f:
        return 1;
    }
    return 0;
}
