#include "../game/deck.h"
#include "../game/save.h"
extern void Recipe_DoNothing(void);

int Recipe_IsAvailable(int group, int index) {
    Recipe_DoNothing();
    return (gSave.recipes[group][index / 32] >> (index % 32)) & 1;
}
