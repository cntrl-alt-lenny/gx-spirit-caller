#include "../game/ov002_summon.h"

enum {
    X_HEAD_CANNON = 0x1580,
    Y_DRAGON_HEAD = 0x15b0,
    ELEMENTAL_HERO_NEOS = 0x19fd,
    NEO_SPACIAN_AQUA_DOLPHIN = 0x1a70
};

extern int func_ov002_021bbc74(int, int);

/* func_ov002_021bbc74 counts matching slots that are not prohibited. */
int Ov002_HasExtraDeckSummonMaterials(int player, int cardId) {
    switch (cardId) {
    case XY_DRAGON_CANNON:
        if (func_ov002_021bbc74(player, X_HEAD_CANNON) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, Y_DRAGON_HEAD) == 0) {
            return 0;
        }
        break;
    case XYZ_DRAGON_CANNON:
        if (func_ov002_021bbc74(player, X_HEAD_CANNON) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, Y_DRAGON_HEAD) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, Z_METAL_TANK) == 0) {
            return 0;
        }
        break;
    case XZ_TANK_CANNON:
        if (func_ov002_021bbc74(player, X_HEAD_CANNON) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, Z_METAL_TANK) == 0) {
            return 0;
        }
        break;
    case YZ_TANK_DRAGON:
        if (func_ov002_021bbc74(player, Y_DRAGON_HEAD) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, Z_METAL_TANK) == 0) {
            return 0;
        }
        break;
    case 0x1953:
        if (func_ov002_021bbc74(player, 0x1947) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, 0x194b) == 0) {
            return 0;
        }
        break;
    case 0x1954:
        if (func_ov002_021bbc74(player, 0x1953) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, XYZ_DRAGON_CANNON) == 0) {
            return 0;
        }
        break;
    case 0x1a6d:
        if (func_ov002_021bbc74(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, 0x1a74) == 0) {
            return 0;
        }
        break;
    case ELEMENTAL_HERO_AQUA_NEOS:
        if (func_ov002_021bbc74(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, NEO_SPACIAN_AQUA_DOLPHIN) == 0) {
            return 0;
        }
        break;
    case 0x1a6f:
        if (func_ov002_021bbc74(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, 0x1a75) == 0) {
            return 0;
        }
        break;
    case 0x1b4c:
        if (func_ov002_021bbc74(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, 0x1a73) == 0) {
            return 0;
        }
        break;
    case 0x1b4d:
        if (func_ov002_021bbc74(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, 0x1a71) == 0) {
            return 0;
        }
        break;
    case 0x1b4e:
        if (func_ov002_021bbc74(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (func_ov002_021bbc74(player, 0x1a72) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}
