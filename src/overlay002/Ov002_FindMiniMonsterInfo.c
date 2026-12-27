#include <nitro/mi.h>

extern int func_0202bcb0(int value);
extern int Ov002_CompareMiniMonsterIds(void *leftId, void *rightId);
extern int Array_FindSorted(void *key, char *base, unsigned short count, int size,
        int (*compare)(void *,
        void *));
extern int data_020c7b40[];
extern char data_020c7b44[];

typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 pad2[3];
} SearchEntry;

char *Ov002_FindMiniMonsterInfo(int cardId) {
    SearchEntry search;
    char *base = data_020c7b44;
    int index;

    Fill32(0, &search, sizeof(search));
    search.id = (u16)func_0202bcb0(cardId);
    index = Array_FindSorted(&search, base, (u16)data_020c7b40[0], sizeof(search),
            Ov002_CompareMiniMonsterIds);
    if (index >= 0 && (unsigned int)index < (unsigned int)data_020c7b40[0]) {
        return base + index * sizeof(search);
    }
    return 0;
}
