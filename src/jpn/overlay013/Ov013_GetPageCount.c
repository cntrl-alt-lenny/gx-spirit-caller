#include "../game/ov013_core.h"

/* Takes the number of bits in its argument, which the caller does not write down here: the result
 * of the call before it is still in the register. */
extern int func_ov000_021ab0d0(void);

/* The number of pages for the places that are open. */
int Ov013_GetPageCount(void) {
    int places;

    func_0201aaec();
    places = func_ov000_021ab0d0();
    return (places + PLACES_ON_PAGE - 1) / PLACES_ON_PAGE;
}
