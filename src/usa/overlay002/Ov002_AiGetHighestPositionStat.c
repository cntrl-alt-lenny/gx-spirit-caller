#include "../game/ov002_ai.h"

enum { SLOTS_OFFSET = 0x30, POSITION_OFFSET = 0x36 };

extern void Ov002_AiGetMonsterStats(int player, int slot, void *stats);

int Ov002_AiGetHighestPositionStat(int player) {
    int i;
    char *cursor;
    char *row;
    int highest;
    int stats[AI_STAT_WORDS];

    row = (char *)&DUEL + (player & 1) * sizeof(Ov002Player);
    highest = 0;
    i = 0;
    cursor = row + SLOTS_OFFSET;
    for (; i < MONSTER_SLOTS; i++, cursor += sizeof(Ov002Slot), row += sizeof(Ov002Slot)) {
        int id = ((Ov002Slot *)cursor)->card.id;
        if (id != 0) {
            Ov002_AiGetMonsterStats(player, i, stats);
            if (*(unsigned short *)(row + POSITION_OFFSET) != 0) {
                int stat = stats[AI_STAT_DEFENCE];
                if (highest <= stat) {
                    highest = stat;
                }
            } else {
                int stat = stats[AI_STAT_ATTACK];
                if (highest <= stat) {
                    highest = stat;
                }
            }
        }
    }
    return highest;
}
