#include "../game/ov013_core.h"

extern u32 Ov000_CountBits(u32 bits);

/* The number of pages for the places that are open. */
int Ov013_GetPageCount(void) {
    int places = (int)Ov000_CountBits(Academy_GetOpenPlaces());

    return (places + PLACES_ON_PAGE - 1) / PLACES_ON_PAGE;
}
