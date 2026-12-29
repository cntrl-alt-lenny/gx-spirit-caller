#include "../game/secure_session.h"

int has_method(unsigned char *p, int count, int stride, int target) {
    int i;

    for (i = 0; i < count; i++) {
        int val = (p[0] << 8) + p[1];

        if (stride == 3) {
            val = (val << 8) + p[2];
        }
        if (val == target) {
            return 1;
        }
        p += stride;
    }
    return 0;
}
