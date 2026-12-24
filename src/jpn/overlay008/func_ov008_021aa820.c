#include "ov008_core.h"
extern int Ov008_GetOrderedCount(int);
void Ov008_RemoveBoughtCopies(void) {
    char *row = data_ov008_021b2670;
    int i;
    for (i = 0; i < 26; i++) {
        *(unsigned short *)(row + 12) -= Ov008_GetOrderedCount(i);
        *(int *)(row + 16) = 0;
        *(int *)(row + 20) = 0;
        *(int *)(row + 44) = 0;
        *(int *)(row + 48) = 0;
        row += 52;
    }
}
