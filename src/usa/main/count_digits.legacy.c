/* count_digits: the length of a big number: how many of its n digits are left without the zeros
 * at the top. */
#include "../game/base_ten.h"

int count_digits(unsigned short *digits, int n) {
    while (n != 0 && digits[n - 1] == 0) {
        n--;
    }
    return n;
}
