#include "../game/ov002_ai.h"

enum { FACE_OFFSET = 0x38, FLAGS_OFFSET = 0x40 };

extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_AiCountEnabledMonstersByTest(int player, int(*test)(int)) {
    int i;
    int count;
    char *row = (char *)&DUEL + (player & 1) * sizeof(Ov002Player);

    for (i = count = 0; i < MONSTER_SLOTS; i++, row += sizeof(Ov002Slot)) {
        u32 flags = *(u32 *)(row + FLAGS_OFFSET);
        u16 faceUp = *(u16 *)(row + FACE_OFFSET);
        if (faceUp & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) {
            if (test(Ov002_GetSlotCardId(player, i)) != 0) {
                count++;
            }
        }
    }
    return count;
}
