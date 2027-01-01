#include "game/card_ids.h"
#include "../game/card_tests.h"

int Card_IsUsableByEitherPlayer(int x) {
    switch (x) {
    case MAGICAL_LABYRINTH:
    case FUSION_GATE:
    case ROYAL_OPPRESSION:
    case MAUSOLEUM_OF_THE_EMPEROR:
        return 1;
    }
    return 0;
}
