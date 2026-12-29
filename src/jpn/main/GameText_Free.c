#include "../game/scene2d.h"
#include "../game/card_data.h"
#include "../game/memory.h"

void GameText_Free(void) {
    if (gCardData.cards->gameOffsets != 0) {
        Memory_FreeBlock(gCardData.cards->gameOffsets);
        gCardData.cards->gameOffsets = 0;
    }
    if (gCardData.cards->gameText != 0) {
        Memory_FreeBlock(gCardData.cards->gameText);
        gCardData.cards->gameText = 0;
    }
}
