/* From the fourth link onwards, accept slots below 5, require category 0 for slots
 * 5 to 10, and check for a monster elsewhere. */
#include "../game/ov002_chain.h"
#include "../game/card_text.h"

int Ov002_CanActivateVanitysCall(int unused, Ov002Effect *ptr) {
    (void)unused;

    if (gOv002_Chain.current + 1 < 4) {
        return 0;
    }

    if (ptr->slot >= 5 && ptr->slot <= 10) {
        return ptr->category == 0;
    }

    if (ptr->slot < 5 || Card_IsMonster(ptr->id) != 0) {
        return 1;
    }

    return 0;
}
