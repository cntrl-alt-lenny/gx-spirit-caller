#include "../game/card_data.h"

char *PackText_GetText(int index) {
    PackFiles *files = gCardData.packs;

    return files->text + files->offsets[index].text;
}
