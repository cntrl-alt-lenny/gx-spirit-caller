#include "../game/ov002_chain.h"

extern int Ov002_GoesToGrave(int arg0);

/* The discard needs a card that goes to the graveyard and is not removed from play instead. */
int Ov002_CanActivateKingOfTheSwamp(Ov002Effect *effect) {
    return Ov002_GoesToGrave(effect->copy) != 0;
}
