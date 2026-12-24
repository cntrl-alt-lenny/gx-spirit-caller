#include "ov002_core.h"

struct Rec3a6c { unsigned int id : 13; };

extern int Card_GetType(int id);

int Ov002_CountInHandByType(int arg0, int arg1) {
    int off = (arg0 & 1) * 0x868;
    unsigned int i;
    int n;

    i = n = 0;
    if (i < *(unsigned int *)(data_ov002_022cf098 + off)) {
        struct Rec3a6c *p;
        char *row = data_ov002_022cf08c + off;
        p = (struct Rec3a6c *)(row + 0x120);
        do {
            if (arg1 == Card_GetType(p->id))
                n++;
            i++;
            p++;
        } while (i < *(unsigned int *)(row + 0xc));
    }
    return n;
}
