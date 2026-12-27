#include "../game/card_data.h"
#include "../game/memory.h"

void CardData_Free(void) {
    if (gCardData.cards->cards != 0) {
        Task_InvokeLocked(gCardData.cards->cards);
        gCardData.cards->cards = 0;
    }
    if (gCardData.cards->indices != 0) {
        Task_InvokeLocked(gCardData.cards->indices);
        gCardData.cards->indices = 0;
    }
    if (gCardData.cards->textureOffsets != 0) {
        Task_InvokeLocked(gCardData.cards->textureOffsets);
        gCardData.cards->textureOffsets = 0;
    }
    if (gCardData.cards->links != 0) {
        Task_InvokeLocked(gCardData.cards->links);
        gCardData.cards->links = 0;
    }
    if (gCardData.cards->offsets != 0) {
        Task_InvokeLocked(gCardData.cards->offsets);
        gCardData.cards->offsets = 0;
    }
    if (gCardData.cards->names != 0) {
        Task_InvokeLocked(gCardData.cards->names);
        gCardData.cards->names = 0;
    }
    if (gCardData.cards->sortOrder != 0) {
        Task_InvokeLocked(gCardData.cards->sortOrder);
        gCardData.cards->sortOrder = 0;
    }
    if (gCardData.cards->dialogOffsets != 0) {
        Task_InvokeLocked(gCardData.cards->dialogOffsets);
        gCardData.cards->dialogOffsets = 0;
    }
    if (gCardData.cards->dialog != 0) {
        Task_InvokeLocked(gCardData.cards->dialog);
        gCardData.cards->dialog = 0;
    }
}
