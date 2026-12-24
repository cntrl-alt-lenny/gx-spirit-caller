#include "ov002_core.h"

struct Rec3c50 { unsigned int id : 13; };

extern int Card_GetLevel(int id);

int Ov002_CountInHandAtOrAboveLevel(int arg0, int arg1) {
    int off = (arg0 & 1) * 0x868;
    unsigned int i;
    int n;

    n = i = 0;
    if (i < *(unsigned int *)(data_ov002_022cf098 + off)) {
        struct Rec3c50 *p;
        char *row = data_ov002_022cf08c + off;
        p = (struct Rec3c50 *)(row + 0x120);
        do {
            if (Card_GetLevel(p->id) >= arg1)
                n++;
            i++;
            p++;
        } while (i < *(unsigned int *)(row + 0xc));
    }
    return n;
}
