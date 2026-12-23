#include "game/ov002_duel.h"

typedef struct Handler {
    int f0;
    int f4;
    int (*fn)(int, int, int);
} Handler;

extern char data_ov002_022ce288[];

extern Handler *func_ov002_02257464(void);

int func_ov002_02257ab8(int a, int b)
{
    int count = 0;
    Handler *h;
    int i;
    h = func_ov002_02257464();
    *(int *)(data_ov002_022ce288 + 0x5c0) = 0;
    i = 0;
    if (h != 0 && h->fn != 0) {
        for (; i <= 10; i++) {
            if (((data_ov002_022cf16c.players[b & 1].slots[i].flags >> 2) & 1) == 0) {
                if (h->fn(a, b, i) != 0) count++;
            }
        }
    }
    return count;
}
