#include "../game/ov002_summon.h"

enum {
    X_HEAD_CANNON = 0x1580,
    Y_DRAGON_HEAD = 0x15b0,
    ELEMENTAL_HERO_NEOS = 0x19fd,
    NEO_SPACIAN_AQUA_DOLPHIN = 0x1a70
};

extern int Ov002_CountUnprohibitedSlotMatches(int player, int cardId);

/* Ov002_CountUnprohibitedSlotMatches counts matching slots that are not prohibited. */
int Ov002_HasExtraDeckSummonMaterials(int player, int cardId) {
    switch (cardId) {
    case XY_DRAGON_CANNON:
        if (Ov002_CountUnprohibitedSlotMatches(player, X_HEAD_CANNON) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, Y_DRAGON_HEAD) == 0) {
            return 0;
        }
        break;
    case XYZ_DRAGON_CANNON:
        if (Ov002_CountUnprohibitedSlotMatches(player, X_HEAD_CANNON) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, Y_DRAGON_HEAD) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, Z_METAL_TANK) == 0) {
            return 0;
        }
        break;
    case XZ_TANK_CANNON:
        if (Ov002_CountUnprohibitedSlotMatches(player, X_HEAD_CANNON) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, Z_METAL_TANK) == 0) {
            return 0;
        }
        break;
    case YZ_TANK_DRAGON:
        if (Ov002_CountUnprohibitedSlotMatches(player, Y_DRAGON_HEAD) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, Z_METAL_TANK) == 0) {
            return 0;
        }
        break;
    case 0x1953:
        if (Ov002_CountUnprohibitedSlotMatches(player, 0x1947) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, 0x194b) == 0) {
            return 0;
        }
        break;
    case 0x1954:
        if (Ov002_CountUnprohibitedSlotMatches(player, 0x1953) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, XYZ_DRAGON_CANNON) == 0) {
            return 0;
        }
        break;
    case 0x1a6d:
        if (Ov002_CountUnprohibitedSlotMatches(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, 0x1a74) == 0) {
            return 0;
        }
        break;
    case ELEMENTAL_HERO_AQUA_NEOS:
        if (Ov002_CountUnprohibitedSlotMatches(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, NEO_SPACIAN_AQUA_DOLPHIN) == 0) {
            return 0;
        }
        break;
    case 0x1a6f:
        if (Ov002_CountUnprohibitedSlotMatches(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, 0x1a75) == 0) {
            return 0;
        }
        break;
    case 0x1b4c:
        if (Ov002_CountUnprohibitedSlotMatches(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, 0x1a73) == 0) {
            return 0;
        }
        break;
    case 0x1b4d:
        if (Ov002_CountUnprohibitedSlotMatches(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, 0x1a71) == 0) {
            return 0;
        }
        break;
    case 0x1b4e:
        if (Ov002_CountUnprohibitedSlotMatches(player, ELEMENTAL_HERO_NEOS) == 0) {
            return 0;
        }
        if (Ov002_CountUnprohibitedSlotMatches(player, 0x1a72) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}
