#include "../game/ov002_card_copies.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"

typedef unsigned short u16;
typedef unsigned int u32;

int Ov002_FindCopyByCardId(int a, u32 b)
{
    int base;
    int j;
    int i;
    int idx;

    for (i = 0; i < 2; i++) {
        base = a ^ i;
        for (j = 0, idx = base; j < 0x80; j++) {
            if ((u32)(gOv002_DuelCardRecords[idx].idFlags << 19) >> 19 == b) {
                return base + j * 2;
            }
            idx += 2;
        }
    }
    return 0;
}
