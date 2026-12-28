#include "../game/ov002_effect.h"

int Ov002_CanActivateTorrentialTribute(Ov002Effect *p) {
    switch (p->event) {
    case 6:
    case 7:
    case 8:
        return 1;
    }
    return 0;
}
