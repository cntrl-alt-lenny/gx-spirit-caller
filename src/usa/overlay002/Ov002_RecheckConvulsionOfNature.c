#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_recheck.h"

int Ov002_RecheckConvulsionOfNature(void) {
    int reverseDecks = Ov002_CountActiveCards(CONVULSION_OF_NATURE) > 0;

    if (reverseDecks == ((TURN.flags >> 2) & 1)) {
        return 0;
    }
    Ov002_QueueReverseDecks(reverseDecks);
    return 1;
}
