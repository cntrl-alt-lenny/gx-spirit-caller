#include "../game/card_text.h"
#include "../game/card_data.h"

char *DialogText_Get(int index) {
    CardFiles *files = gCardData.cards;

    return files->dialog + files->dialogOffsets[index];
}
