#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Card_GetFlipKind(int id);

int Ov002_AiPrefersDefenceWhenFaceDown(int id) {
    if (Card_GetFlipKind(id) != 0) {
        return 1;
    }
    switch (id) {
    case BLAST_SPHERE:
    case 0x133d:
    case 0x1370:
    case NUVIA_THE_WICKED:
    case ANCIENT_LAMP:
    case GUARDIAN_SPHINX:
    case ADHESIVE_EXPLOSIVE:
        return 1;
    default:
        return 0;
    }
}
