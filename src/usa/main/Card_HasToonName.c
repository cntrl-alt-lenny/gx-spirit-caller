#include "game/ov002_decision_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_HasToonName(int id) {
    switch (id) {
    case TOON_ALLIGATOR:
    case MANGA_RYU_RAN:
    case TOON_MERMAID:
    case TOON_SUMMONED_SKULL:
    case BLUE_EYES_TOON_DRAGON:
    case TOON_WORLD:
    case TOON_DARK_MAGICIAN_GIRL:
    case TOON_DEFENSE:
    case TOON_TABLE_OF_CONTENTS:
    case TOON_MASKED_SORCERER:
    case TOON_GEMINI_ELF:
    case TOON_CANNON_SOLDIER:
    case TOON_GOBLIN_ATTACK_FORCE:
        return 1;
    }
    return 0;
}
