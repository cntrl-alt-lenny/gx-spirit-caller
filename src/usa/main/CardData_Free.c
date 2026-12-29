#include "../game/scene2d.h"
#include "../game/card_data.h"
#include "../game/memory.h"

void CardData_Free(void) {
    if (gCardData.cards->cards != 0) {
        Memory_FreeBlock(gCardData.cards->cards);
        gCardData.cards->cards = 0;
    }
    if (gCardData.cards->indices != 0) {
        Memory_FreeBlock(gCardData.cards->indices);
        gCardData.cards->indices = 0;
    }
    if (gCardData.cards->textureOffsets != 0) {
        Memory_FreeBlock(gCardData.cards->textureOffsets);
        gCardData.cards->textureOffsets = 0;
    }
    if (gCardData.cards->links != 0) {
        Memory_FreeBlock(gCardData.cards->links);
        gCardData.cards->links = 0;
    }
    if (gCardData.cards->offsets != 0) {
        Memory_FreeBlock(gCardData.cards->offsets);
        gCardData.cards->offsets = 0;
    }
    if (gCardData.cards->names != 0) {
        Memory_FreeBlock(gCardData.cards->names);
        gCardData.cards->names = 0;
    }
    if (gCardData.cards->sortOrder != 0) {
        Memory_FreeBlock(gCardData.cards->sortOrder);
        gCardData.cards->sortOrder = 0;
    }
    if (gCardData.cards->dialogOffsets != 0) {
        Memory_FreeBlock(gCardData.cards->dialogOffsets);
        gCardData.cards->dialogOffsets = 0;
    }
    if (gCardData.cards->dialog != 0) {
        Memory_FreeBlock(gCardData.cards->dialog);
        gCardData.cards->dialog = 0;
    }
}
