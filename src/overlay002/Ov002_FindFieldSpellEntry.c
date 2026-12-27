#include <nitro/mi.h>

extern int Ov002_CompareFieldSpellIds(void *leftId, void *rightId);
extern int Array_FindSorted(void *key, char *base, unsigned short count, int size,
        int (*compare)(void *,
        void *));
extern int data_020c7ac0;
extern char data_020c7ac4[];

typedef unsigned short u16;

typedef struct {
    u16 id;
    short fieldKind;
} SearchEntry;

char *Ov002_FindFieldSpellEntry(int cardId) {
    SearchEntry search;
    char *base = data_020c7ac4;
    int index;

    Fill32(0, &search, sizeof(search));
    search.id = (u16)cardId;
    index = Array_FindSorted(&search, base, (u16)data_020c7ac0, sizeof(search),
            Ov002_CompareFieldSpellIds);
    if (index >= 0 && (unsigned int)index < (unsigned int)data_020c7ac0) {
        return base + index * sizeof(search);
    }
    return 0;
}
