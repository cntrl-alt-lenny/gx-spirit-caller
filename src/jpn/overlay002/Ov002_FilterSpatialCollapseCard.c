#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

/* Interior label for the request and reply arrays. */
extern struct {
    char pad0[0xa0];
    u16 values[8];
    u16 reply[8];
} gOv002_DuelRequestAndReply;
#define REQUEST gOv002_DuelRequestAndReply

extern int Ov002_IsUnaffectedByTrap(int a, int b, int c);

int Ov002_FilterSpatialCollapseCard(int player, int area, int index) {
    u16 excluded, location;
    int opposingEffect;

    if (player != TURN.requestPlayer) {
        goto fail;
    }
    area = area + index;
    if (area > FIELD_SLOT) {
        goto fail;
    }
    if (SLOT(player, area).card.id == 0) {
        return 0;
    }
    excluded = REQUEST.values[1];
    location = (u8)player | ((u8)area << 8);
    if (excluded == location) {
        return 0;
    }
    opposingEffect = (player != (excluded & 0xff));
    return Ov002_IsUnaffectedByTrap(player, area, opposingEffect) ? 0 : PICK_TARGET_MASK;
fail:
    return 0;
}
