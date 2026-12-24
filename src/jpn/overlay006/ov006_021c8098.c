#include "../game/ov006_core.h"

int Ov006_SetPopupCard(Popup *popup, int card, int withMark, int hasRelated, int mark) {
    popup->card = card;
    popup->withMark = withMark;
    popup->hasRelated = hasRelated;
    popup->mark = mark;
    return 1;
}
