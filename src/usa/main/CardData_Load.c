#include "../game/card_data.h"
#include "../game/scene2d.h"

extern char gCardPropertyPath[];
extern char gCardIntIdPath[];
extern char gCardTextureOffsetsPath[];
extern char gCardTextOffsetsPath[];
extern char gCardNamePath[];
extern char gCardSortPath[];
extern char gDialogIndexPath[];
extern char gDialogTextPath[];

/* A negative language loads only the tables common to all languages. */
void CardData_Load(int language) {
    CardData_Free();
    gCardData.cards->cards = File_Load(gCardPropertyPath, 4, 0);
    gCardData.cards->indices = File_Load(gCardIntIdPath, 4, 0);
    gCardData.cards->textureOffsets = File_Load(gCardTextureOffsetsPath, 4, 0);
    if (language < 0) {
        return;
    }
    gCardData.cards->language = language;
    gCardData.cards->offsets = File_Load(gCardTextOffsetsPath, 4, 0);
    gCardData.cards->names = File_Load(gCardNamePath, 4, 0);
    gCardData.cards->sortOrder = File_Load(gCardSortPath, 4, 0);
    gCardData.cards->dialogOffsets = File_Load(gDialogIndexPath, 4, 0);
    gCardData.cards->dialog = File_Load(gDialogTextPath, 4, 0);
}
