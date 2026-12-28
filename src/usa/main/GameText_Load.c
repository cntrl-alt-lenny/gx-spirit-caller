#include "../game/card_data.h"
#include "../game/scene2d.h"

extern char gGameTextIndexPath[], gGameTextPath[];

/* File_Load selects the language from the save. */
void GameText_Load(int unusedLanguage) {
    GameText_Free();
    gCardData.cards->gameOffsets = File_Load(gGameTextIndexPath, 4, 0);
    gCardData.cards->gameText = File_Load(gGameTextPath, 4, 0);
}
