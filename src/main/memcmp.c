#include <runtime/string.h>

int memcmp(const void *left, const void *right, unsigned int count) {
    const unsigned char *leftBytes = left;
    const unsigned char *rightBytes = right;

    while (count != 0) {
        if (*leftBytes++ != *rightBytes++) {
            return (leftBytes[-1] < rightBytes[-1]) ? -1 : 1;
        }
        count--;
    }
    return 0;
}
