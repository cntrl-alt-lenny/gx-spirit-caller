#include "../game/card_text.h"
#include "../game/wifi_link.h"

int Link_GetKind(void) {
    switch (Link_ReadKind()) {
        case 1: return 1;
        case 2: return 2;
        default: return 0;
    }
}
