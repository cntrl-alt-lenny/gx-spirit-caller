#include "game/card_ids.h"

/* Deck limits count each group together, even when the card IDs differ. */
int Card_HasSameName(int first, int second) {
    if (first == second) {
        return 1;
    }
    switch (first) {
    case BLUE_EYES_WHITE_DRAGON_0FA6:
    case BLUE_EYES_WHITE_DRAGON_0FA7:
        if (second == BLUE_EYES_WHITE_DRAGON_0FA6 || second == BLUE_EYES_WHITE_DRAGON_0FA7) {
            return 1;
        }
        break;
    case POLYMERIZATION:
    case 4867:
        if (second == POLYMERIZATION || second == 4867) {
            return 1;
        }
        break;
    case 4041:
    case 5165:
        if (second == 4041 || second == 5165) {
            return 1;
        }
        break;
    case HARPIE_LADY:
    case 5239:
    case 6186:
    case 6187:
    case HARPIE_LADY_3:
        if (second == HARPIE_LADY ||
            second == 5239 ||
            second == 6186 ||
            second == 6187 ||
            second == HARPIE_LADY_3) {
            return 1;
        }
        break;
    case UMI:
    case 5387:
        if (second == UMI || second == 5387) {
            return 1;
        }
        break;
    case 5369:
    case 5455:
    case 5456:
    case 5457:
        if (second == 5369 || second == 5455 || second == 5456 || second == 5457) {
            return 1;
        }
        break;
    case 5936:
    case 5937:
        if (second == 5936 || second == 5937) {
            return 1;
        }
        break;
    case OJAMA_TOKEN_1670:
    case OJAMA_TOKEN_1671:
    case OJAMA_TOKEN_1672:
        if (second == OJAMA_TOKEN_1670 ||
            second == OJAMA_TOKEN_1671 ||
            second == OJAMA_TOKEN_1672) {
            return 1;
        }
        break;
    }
    return 0;
}
