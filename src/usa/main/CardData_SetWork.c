#include "../game/scene2d.h"
#include "../game/card_data.h"

#include <nitro/mi.h>

/* The result is unused. Declaring this void changes the callers in overlays 10 and 17. */
int CardData_SetWork(CardFiles *files) {
    gCardData.cards = files;
    Fill32(0, files, sizeof(*files));
}
