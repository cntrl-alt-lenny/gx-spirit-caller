#include "../game/system_calls.h"

extern StoryRequest *SysWork_GetStoryEvent(void);
extern void Card_GiveWithData(int card, int count);

/* The reward for a completed part of the tutorial or difficulty of the puzzles. scriptBit is one
 * REFERENCE_..._DONE bit, not the number of a script. */
int ReferenceRoom_GiveCard(int scriptBit) {
    int card = 0;

    switch (scriptBit) {
    case REFERENCE_TUTORIAL_DONE:
        card = 0x161d;
        break;
    case REFERENCE_TUTORIAL_DONE << 1:
        card = 0x154c;
        break;
    case REFERENCE_TUTORIAL_DONE << 2:
        card = 0x132f;
        break;
    case REFERENCE_PUZZLE_DONE:
        card = 0x119b;
        break;
    case REFERENCE_PUZZLE_DONE << 1:
        card = 0x1798;
        break;
    case REFERENCE_PUZZLE_DONE << 2:
        card = 0x18f6;
        break;
    }
    SysWork_GetStoryEvent()->card = card;
    Card_GiveWithData(card, 1);
    return card;
}
