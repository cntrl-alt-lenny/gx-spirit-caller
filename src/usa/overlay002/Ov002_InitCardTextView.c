#include "../game/ov002_view.h"

extern void CardText_Init(int background, int foreground);

void Ov002_InitCardTextView(Ov002CardText *view) {
    CardText_Init(2, 3);
    view->script = 0;
}
