#include "../game/ov002_ai.h"

extern int Ov002_AiCountMachineDuplicationChoices(int player, int slotIndex);

int Ov002_AiUsesMachineDuplication(Ov002Effect *effect) {
    int i;

    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        char *row = (char *)&DUEL + (effect->player & 1) * (int)sizeof(Ov002Player);
        Ov002CardWord *slot = (Ov002CardWord *)(row + 0x30 + i * (int)sizeof(Ov002Slot));
        if (slot->id != 0) {
            if (Ov002_AiCountMachineDuplicationChoices(effect->player, i) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
