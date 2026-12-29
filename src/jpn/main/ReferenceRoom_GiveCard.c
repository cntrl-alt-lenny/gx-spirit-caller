#include "game/ov002_decision_cards.h"
#include "../game/card_properties.h"
#include "../game/scene.h"
#include "../game/system_calls.h"

/* The reward for a completed part of the tutorial or difficulty of the puzzles. scriptBit is one
 * REFERENCE_..._DONE bit, not the number of a script. */
int ReferenceRoom_GiveCard(int scriptBit) {
    int card = 0;

    switch (scriptBit) {
    case REFERENCE_TUTORIAL_DONE:
        card = DES_KOALA;
        break;
    case REFERENCE_TUTORIAL_DONE << 1:
        card = EXARION_UNIVERSE;
        break;
    case REFERENCE_TUTORIAL_DONE << 2:
        card = PAINFUL_CHOICE;
        break;
    case REFERENCE_PUZZLE_DONE:
        card = MAN_EATER_BUG;
        break;
    case REFERENCE_PUZZLE_DONE << 1:
        card = DOUBLE_COSTON;
        break;
    case REFERENCE_PUZZLE_DONE << 2:
        card = CYBER_DRAGON;
        break;
    }
    SysWork_GetStoryEvent()->card = card;
    Card_GiveWithData(card, 1);
    return card;
}
