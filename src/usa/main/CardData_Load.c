#include "../game/card_data.h"
#include "../game/scene2d.h"

extern char data_020c689c[];
extern char data_020c68b0[];
extern char data_020c68c4[];
extern char data_020c68e0[];
extern char data_020c68f4[];
extern char data_020c6908[];
extern char data_020c691c[];
extern char data_020c6930[];

/* A negative language loads only the tables common to all languages. */
void CardData_Load(int language) {
    CardData_Free();
    gCardData.cards->cards = File_Load(data_020c689c, 4, 0);
    gCardData.cards->indices = File_Load(data_020c68b0, 4, 0);
    gCardData.cards->textureOffsets = File_Load(data_020c68c4, 4, 0);
    if (language < 0) {
        return;
    }
    gCardData.cards->language = language;
    gCardData.cards->offsets = File_Load(data_020c68e0, 4, 0);
    gCardData.cards->names = File_Load(data_020c68f4, 4, 0);
    gCardData.cards->sortOrder = File_Load(data_020c6908, 4, 0);
    gCardData.cards->dialogOffsets = File_Load(data_020c691c, 4, 0);
    gCardData.cards->dialog = File_Load(data_020c6930, 4, 0);
}
