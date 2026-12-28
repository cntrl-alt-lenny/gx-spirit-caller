#include <nitro/wm_state.h>

typedef struct {
    unsigned int unused;
    unsigned short selected;
} Selection;

int Mb_SelectAllowedChannel(Selection *p) {
    int mask = WM_GetAllowedChannel();
    unsigned short candidate;
    unsigned short i;
    unsigned short original;
    if (mask == 0) return 0;
    original = p->selected;
    i = 0;
    candidate = original;
    do {
        if ((mask & (1 << (candidate - 1))) != 0) {
            if (original != candidate) {
                p->selected = candidate;
                break;
            }
        }
        i++;
        candidate = candidate == 16 ? 1 : candidate + 1;
    } while (i < 16);
    return 1;
}

