#include <nitro/mi.h>

extern int Ov002_CompareFieldSpellIds(void *leftId, void *rightId);
extern int Array_FindSorted(void *key, char *base, int count, int size, int (*compare)(void *,
        void *));
extern int gFieldSpellCount;
extern char gFieldSpellKinds[];

typedef unsigned short u16;

typedef struct {
    u16 id;
    short fieldKind;
} SearchEntry;

char *Ov002_FindFieldSpellEntry(int cardId) {
    SearchEntry search;
    char *base = gFieldSpellKinds;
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
