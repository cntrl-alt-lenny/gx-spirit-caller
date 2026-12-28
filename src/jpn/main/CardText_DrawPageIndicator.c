#include "../game/card_text.h"

typedef struct { int values[20]; } Table;
extern Table gCardTextPageFramesAndTypes;

void CardText_DrawPageIndicator(int enabled) {
    Table table = gCardTextPageFramesAndTypes;
    int entry = table.values[(u32)(gCardText.frame / 4) % 20];
    u16 *dst = Layer_GetMap(gCardText.background) + 19 * 32 + 27;
    int y, x;

    if (enabled == 0 || entry < 0) {
        for (y = 0; y < 3; y++) {
            for (x = 0; x < 5; x++) {
                *dst++ = 0;
            }
            dst += 27;
        }
    } else {
        enabled = entry * 15 + 0x290;
        for (y = 0; y < 3; y++) {
            for (x = 0; x < 5; x++) {
                *dst++ = enabled++ | 0x4000;
            }
            dst += 27;
        }
    }
}
