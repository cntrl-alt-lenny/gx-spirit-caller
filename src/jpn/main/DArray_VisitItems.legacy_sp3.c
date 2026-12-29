#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

extern char gDArrayCallbackAssertText[];
extern char gDArrayFileName[];

/* Calls `fn` with every item, the last one first. */
void DArray_VisitItems(DArray *array, void (*fn)(void *, void *), void *arg) {
    int i;

    if (fn == 0) {
        Assert_Fail(gDArrayCallbackAssertText, gDArrayFileName, 0, 0x104);
    }
    for (i = array->count - 1; i >= 0; i--) {
        fn(DArray_GetItem(array, i), arg);
    }
}
