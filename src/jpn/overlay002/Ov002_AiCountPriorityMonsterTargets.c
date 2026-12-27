#include "../game/ov002_ai.h"

extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern int func_ov002_02281494(int id, int excludeConditional);

int Ov002_AiCountPriorityMonsterTargets(int effect, int player, int unused2) {
    int slot;
    int count = 0;
    char *row = (char *)&DUEL + (player & 1) * (int)sizeof(Ov002Player);
    char *card = row + 0x30;

    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, row += (int)sizeof(Ov002Slot),
            card += (int)sizeof(Ov002Slot)) {
        if (((*(unsigned int *)(row + 0x40) >> 8) & 1) != 0) {
            if (Ov002_EffectFitsSlot(effect, player, slot) != 0) {
                if (func_ov002_02281494(((Ov002CardWord *)card)->id, 0) != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
