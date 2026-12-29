#include "../game/ov002_view.h"
#include "../game/card_text.h"

void Ov002_InitCardTextView(Ov002CardText *view) {
    CardText_Init(2, 3);
    view->script = 0;
}
