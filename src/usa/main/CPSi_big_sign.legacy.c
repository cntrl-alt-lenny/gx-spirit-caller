#include "../game/base_ten.h"
#include "../game/cps_numbers.h"

int CPSi_big_sign(unsigned short *arr, int idx) {
    unsigned short val = arr[idx - 1];

    if (val & 0x8000) {
        return -1;
    }
    return (count_digits(arr, idx) != 0);
}
