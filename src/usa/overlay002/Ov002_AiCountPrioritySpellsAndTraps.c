#include "../game/ov002_ai.h"

enum { SLOTS_OFFSET = 0x30, FACE_OFFSET = 0x38, FLAGS_OFFSET = 0x40 };

extern int Ov002_IsTrapMonster(int player, int);
extern int func_ov002_02281494(int id, int excludeConditional);

int Ov002_AiCountPrioritySpellsAndTraps(int player) {
    int i;
    int count = 0;
    char *cardCursor = (char *)&DUEL + (player & 1) * sizeof(Ov002Player) + SLOTS_OFFSET;
    char *row = (char *)&DUEL + (player & 1) * sizeof(Ov002Player);

    for (i = 0; i <= FIELD_SLOT; i++, cardCursor += sizeof(Ov002Slot), row += sizeof(Ov002Slot)) {
        if (((Ov002Slot *)cardCursor)->card.id != 0) {
            if (i < MONSTER_SLOTS) {
                if (Ov002_IsTrapMonster(player, i) == 0) {
                    continue;
                }
            }
            if (*(unsigned short *)(row + FACE_OFFSET) != 0 || ((*(unsigned int *)(row +
                    FLAGS_OFFSET) >> 8) & 1) != 0) {
                if (func_ov002_02281494(((Ov002Slot *)cardCursor)->card.id, 1) != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
