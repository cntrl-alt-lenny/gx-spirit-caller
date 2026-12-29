#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

extern char gDArrayCallbackAssertText[];
extern char gDArrayFileName[];

/* The first item, from the end, for which `fn` returns 0, or null. */
void *DArray_FindByCallback(DArray *array, int (*fn)(void *, void *), void *arg) {
    int i;
    void *e;

    if (fn == 0) {
        Assert_Fail(gDArrayCallbackAssertText, gDArrayFileName, 0, 0x121);
    }
    for (i = array->count - 1; i >= 0; i--) {
        e = DArray_GetItem(array, i);
        if (fn(e, arg) == 0) {
            return e;
        }
    }
    return 0;
}
