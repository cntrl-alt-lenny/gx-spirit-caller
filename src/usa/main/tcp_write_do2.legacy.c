#include "../game/cps.h"

extern int tcp_write_do(u8 *data, u32 remaining, CpsSocket *socket, int single);

int tcp_write_do2(u8 *first, u32 firstSize, u8 *second, int secondSize, CpsSocket *socket, int single) {
    int result = tcp_write_do(first, firstSize, socket, single);

    if (result == 0 || secondSize == 0) {
        return result;
    }
    return tcp_write_do(second, secondSize, socket, 0);
}
