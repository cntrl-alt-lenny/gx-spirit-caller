#include "../game/card_tables.h"

/* Array_FindSorted requires a generic comparison callback. */
#include <nitro/mi.h>

extern int Ov002_CompareFieldSpellIds(const void *left, const void *right);
extern int Array_FindSorted(const void *key, const void *array, unsigned short count, int size,
    int (*compare)(const void *, const void *));

typedef unsigned short u16;

char *Ov002_FindFieldSpellEntry(int cardId) {
    FieldSpellKind search;
    char *base = (char *)gFieldSpellKinds;
    int index;

    Fill32(0, &search, sizeof(search));
    search.id = (u16)cardId;
    index = Array_FindSorted(&search, base, (u16)gFieldSpellCount, sizeof(search),
            Ov002_CompareFieldSpellIds);
    if (index >= 0 && (unsigned int)index < (unsigned int)gFieldSpellCount) {
        return base + index * sizeof(search);
    }
    return 0;
}
