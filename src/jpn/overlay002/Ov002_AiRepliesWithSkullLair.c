#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_AiRepliesWithSkullLair(Ov002Effect *effect) {
    int graveMonsters;
    int slotIndex;

    graveMonsters = Ov002_CountMonstersInGrave(effect->player);
    if (graveMonsters == 0) {
        goto ret0;
    }
    for (slotIndex = 0; slotIndex < 5; slotIndex++) {
        int opponent = 1 - effect->player;
        char *row = (char *)&DUEL + (opponent & 1) * (int)sizeof(Ov002Player) + slotIndex * 20;
        Ov002CardWord *slot = (Ov002CardWord *)(row + 0x30);
        int id = slot->id;
        unsigned short faceUp = *(unsigned short *)(row + 0x38);
        int level;
        if (faceUp == 0 || id == 0) {
            continue;
        }
        level = Ov002_GetSlotLevel(opponent, slotIndex);
        if (level == 0) {
            continue;
        }
        if (level <= graveMonsters) {
            return 1;
        }
    }
ret0:
    return 0;
}
