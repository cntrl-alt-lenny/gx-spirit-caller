#include "game/card_data.h"
#include "game/scene2d.h"

extern char data_020c697c[];
extern char data_020c6990[];
extern char data_020c69a4[];
extern char data_020c69c0[];
extern char data_020c69d4[];
extern char data_020c69e8[];
extern char data_020c69fc[];
extern char data_020c6a10[];

/* A negative language loads only the tables common to all languages. */
void CardData_Load(int language) {
    CardData_Free();
    gCardData.cards->cards = File_Load(data_020c697c, 4, 0);
    gCardData.cards->indices = File_Load(data_020c6990, 4, 0);
    gCardData.cards->textureOffsets = File_Load(data_020c69a4, 4, 0);
    if (language < 0) {
        return;
    }
    gCardData.cards->language = language;
    gCardData.cards->offsets = File_Load(data_020c69c0, 4, 0);
    gCardData.cards->names = File_Load(data_020c69d4, 4, 0);
    gCardData.cards->sortOrder = File_Load(data_020c69e8, 4, 0);
    gCardData.cards->dialogOffsets = File_Load(data_020c69fc, 4, 0);
    gCardData.cards->dialog = File_Load(data_020c6a10, 4, 0);
}
