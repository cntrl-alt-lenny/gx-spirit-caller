#include "../game/card_data.h"
#include "../game/scene2d.h"

extern char data_020c6a14[], data_020c6a28[];

/* File_Load selects the language from the save. */
void GameText_Load(int unusedLanguage) {
    GameText_Free();
    gCardData.cards->gameOffsets = File_Load(data_020c6a14, 4, 0);
    gCardData.cards->gameText = File_Load(data_020c6a28, 4, 0);
}
