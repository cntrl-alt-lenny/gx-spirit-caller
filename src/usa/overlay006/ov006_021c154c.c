#include "../game/ov006_core.h"

int Ov006_SetModelCard(ModelView *view, int card) {
    view->card = card;
    return 1;
}
