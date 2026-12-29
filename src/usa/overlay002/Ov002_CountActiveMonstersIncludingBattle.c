#include "../game/ov002_field_counts.h"

int Ov002_CountActiveMonstersIncludingBattle(int cardId) {
    return Ov002_CountActiveMonstersOfIncludingBattle(0, cardId) +
            Ov002_CountActiveMonstersOfIncludingBattle(1, cardId);
}
