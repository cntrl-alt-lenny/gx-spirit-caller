#include "../game/ov002_effects.h"

/* A test for Ov002_FindSlotNodeWhere. */
int Ov002_IsReaperTargetingNode(Ov002Node *node, void *unusedContext) {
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
