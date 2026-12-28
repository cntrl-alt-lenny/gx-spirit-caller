#include "../game/ov002_field.h"

int Ov002_CanActivateWithBothDecksNonempty(void) {
    return DUEL.players[0].deckCount != 0 && DUEL.players[1].deckCount != 0;
}
