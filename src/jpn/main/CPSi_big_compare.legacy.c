/* CPSi_big_compare: compare two arrays of n halfwords from the last element
 * down; 1, -1 or 0. */
#include "../game/cps_numbers.h"

int CPSi_big_compare(unsigned short *left, unsigned short *right, int n) {
    int i;

    for (i = n - 1; i >= 0; i--) {
        if (left[i] > right[i]) {
            return 1;
        }
        if (left[i] < right[i]) {
            return -1;
        }
    }
    return 0;
}
