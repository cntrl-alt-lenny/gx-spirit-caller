#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_CountActiveCards(int id);
extern void Ov002_QueueReverseDecks(int reversed);

int Ov002_RecheckConvulsionOfNature(void) {
    int reverseDecks = Ov002_CountActiveCards(CONVULSION_OF_NATURE) > 0;

    if (reverseDecks == ((TURN.flags >> 2) & 1)) {
        return 0;
    }
    Ov002_QueueReverseDecks(reverseDecks);
    return 1;
}
