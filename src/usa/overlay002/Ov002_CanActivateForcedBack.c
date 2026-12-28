#include "../game/ov002_effect.h"

int Ov002_CanActivateForcedBack(Ov002Effect *p, Ov002Effect *flag) {
    if (flag != 0) {
        return 0;
    }
    switch (p->event) {
    case 0x1f:
    case 0x20:
        return 1;
    }
    return 0;
}
