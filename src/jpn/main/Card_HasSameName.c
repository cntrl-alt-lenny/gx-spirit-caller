#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/card_properties.h"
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
    case DARK_MAGICIAN:
    case DARK_MAGICIAN_142D:
        if (second == DARK_MAGICIAN || second == DARK_MAGICIAN_142D) {
            return 1;
        }
        break;
    case HARPIE_LADY:
    case CYBER_HARPIE_LADY:
    case HARPIE_LADY_1:
    case HARPIE_LADY_2:
    case HARPIE_LADY_3:
        if (second == HARPIE_LADY ||
            second == CYBER_HARPIE_LADY ||
            second == HARPIE_LADY_1 ||
            second == HARPIE_LADY_2 ||
            second == HARPIE_LADY_3) {
            return 1;
        }
        break;
    case UMI:
    case A_LEGENDARY_OCEAN:
        if (second == UMI || second == A_LEGENDARY_OCEAN) {
            return 1;
        }
        break;
    case SHEEP_TOKEN:
    case SHEEP_TOKEN_154F:
    case SHEEP_TOKEN_1550:
    case SHEEP_TOKEN_1551:
        if (second == SHEEP_TOKEN || second == SHEEP_TOKEN_154F || second == SHEEP_TOKEN_1550 ||
                second == SHEEP_TOKEN_1551) {
            return 1;
        }
        break;
    case LAMB_TOKEN:
    case LAMB_TOKEN_1731:
        if (second == LAMB_TOKEN || second == LAMB_TOKEN_1731) {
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
