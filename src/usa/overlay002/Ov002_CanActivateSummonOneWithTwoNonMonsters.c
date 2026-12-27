#include "../game/ov002_duel.h"

typedef struct {
    unsigned short w0;
    unsigned short bit0:1;
    unsigned short pad1:13;
    unsigned short bit14:1;
    unsigned short pad15:1;
    unsigned short pad4:6;
    unsigned short index:9;
    unsigned short pad5:1;
} S021ff3bc;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *effect, int unused1);
extern int Card_IsMonster(int id);
extern int func_ov002_021ca360(int arg0, int arg1);

int Ov002_CanActivateSummonOneWithTwoNonMonsters(S021ff3bc *p, int unused1) {
    unsigned int i;
    int missing = 0;
    int found = 0;
    unsigned int count;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(p, unused1) == 0) return 0;
    count = data_ov002_022cf08c.players[p->bit0 & 1].handCount;
    for (i = 0; i < count; i++) {
        Ov002CardWord *entry = &data_ov002_022cf08c.players[p->bit0 & 1].hand[i];
        if (p->index != entry->index * 2 + entry->player) {
            int id = entry->id;
            if (Card_IsMonster(id) != 0) {
                if (func_ov002_021ca360(p->bit0, id) != 0) found++;
            } else {
                missing++;
            }
        }
        count = data_ov002_022cf08c.players[p->bit0 & 1].handCount;
    }
    if (found == 0) return 0;
    return missing >= 2;
}
