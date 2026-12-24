#include "ov002_core.h"

struct CdBit13 {
    unsigned id : 13;
};

extern int Ov002_CountMonsters(int arg0);

int Ov002_CountMonstersIncludingBattle(int arg0) {
    int result;

    result = Ov002_CountMonsters(arg0);
    if (!(D016C->f_d0 & 1))
        return result;
    if (arg0 == *(int *)(gOv002_Battle + 0) &&
        ((struct CdBit13 *)(gOv002_Battle + 0xc4))->id != 0)
        result += 1;
    if (arg0 != *(int *)(gOv002_Battle + 4))
        return result;
    if (((struct CdBit13 *)(gOv002_Battle + 0xd8))->id != 0)
        result += 1;
    return result;
}
