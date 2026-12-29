/* version_ok: `r0 == 3`. */
#include "../game/secure_session.h"

int version_ok(int x, int unused1) {
    return x == 3;
}
