#include "ov008_core.h"
extern int Ov008_CountBits(unsigned x);
int Ov008_GetOrderedCount(int idx) {
    int a = Ov008_CountBits(*(unsigned *)(data_ov008_021b2680 + idx * 52));
    int b = Ov008_CountBits(*(unsigned *)(data_ov008_021b2684 + idx * 52));
    return a + b;
}
