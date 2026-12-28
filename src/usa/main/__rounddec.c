/* Rounds a number to its first `count` digits. */
#include "game/base_ten.h"

extern int __must_round(const BaseTen *number, int count);
extern void __dorounddecup(BaseTen *number, int count);

void __rounddec(BaseTen *number, int count) {
    int direction;

    if (count <= 0) {
        return;
    }
    if (count >= number->used) {
        return;
    }
    direction = __must_round(number, count);
    number->used = count;
    if (direction < 0) {
        return;
    }
    __dorounddecup(number, count);
}
