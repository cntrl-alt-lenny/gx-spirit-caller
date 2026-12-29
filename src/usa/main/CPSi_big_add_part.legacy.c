#include "../game/cps_numbers.h"

void CPSi_big_add_part(unsigned short *arr, unsigned int carry, int i, int count) {
    while (carry != 0 && i < count) {
        carry += arr[i];
        arr[i] = (unsigned short)carry;
        i++;
        carry = carry >> 16;
    }
}
