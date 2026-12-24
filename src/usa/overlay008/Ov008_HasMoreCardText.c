#include "../game/ov008_core.h"

/* Does the text of the card have another page? */
int Ov008_HasMoreCardText(void) {
    return CardText_HasMore();
}
