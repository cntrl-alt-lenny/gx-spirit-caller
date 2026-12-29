/* Whether two numbers have the same magnitude; the signs are not compared. */
#include "../game/base_ten.h"

int __equals_dec(const BaseTen *left, const BaseTen *right) {
    int i;
    int shared;

    if (left->digitBytes[0] == 0) {
        return right->digitBytes[0] == 0;
    }
    if (right->digitBytes[0] == 0) {
        return left->digitBytes[0] == 0;
    }
    if (left->power10 == right->power10) {
        shared = left->used;
        i = 0;
        if (shared > right->used) {
            shared = right->used;
        }
        for (; i < shared; i++) {
            if (left->digitBytes[i] != right->digitBytes[i]) {
                return 0;
            }
        }
        /* The rest of the longer one must be zeros. */
        if (shared == left->used) {
            left = right;
        }
        for (; i < left->used; i++) {
            if (left->digitBytes[i] != 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
