#include "../game/ov002_effects.h"

int func_ov002_02256068(Ov002Node *node) {
    switch (node->kind) {
    case 2:
        return node->effectId == 0x1598;
    case 10:
    case 11:
        return 1;
    case 6:
    case 7:
        return (node->parameter & 1) > 0;
    default:
        return 0;
    }
}
