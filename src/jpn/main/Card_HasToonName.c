#include "game/card_ids.h"

int Card_HasToonName(int id) {
    switch (id) {
    case 4387:
    case MANGA_RYU_RAN:
    case TOON_MERMAID:
    case TOON_SUMMONED_SKULL:
    case BLUE_EYES_TOON_DRAGON:
    case 4798:
    case 5450:
    case TOON_DEFENSE:
    case 5474:
    case TOON_MASKED_SORCERER:
    case TOON_GEMINI_ELF:
    case 5477:
    case TOON_GOBLIN_ATTACK_FORCE:
        return 1;
    }
    return 0;
}
