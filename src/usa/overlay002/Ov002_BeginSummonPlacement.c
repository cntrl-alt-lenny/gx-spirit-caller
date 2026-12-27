#include "../game/ov002_summon.h"

extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov002_BeginSummonPlacement(void) {
    int i;

    SUMMON.phase = 0;
    SUMMON.part1 = 0;
    SUMMON.part2 = 0;
    SUMMON.part3 = 0;
    SUMMON.placingSummon = 1;
    SUMMON.linkedPlacement = 0;
    for (i = 0; i < SUMMON.count; i++) {
        u16 location = SUMMON.list[i];
        Ov002Slot *tribute = &SLOT((u8)location, (u8)(location >> 8));
        SUMMON.refs[i] = COPY(tribute->card);
    }
    if (SUMMON.faceUp || (SUMMON.flags & SPECIAL_SUMMON_FLAG)) {
        Ov002_QueueSetPlayerFlag(((SUMMON.flags & OPPOSING_SIDE) > 0) ^ SUMMON.player, 0x10, 1);
    }
    if (PLAYER_TYPE[SUMMON.player] == REMOTE_PLAYER) {
        SUMMON.linkedPlacement = 1;
        Ov002_SendLinkMessage(LINK_BEGIN_PLACEMENT, -1, &SUMMON, sizeof(SUMMON));
        LINK_BUFFER.placementDone = 0;
    }
}
