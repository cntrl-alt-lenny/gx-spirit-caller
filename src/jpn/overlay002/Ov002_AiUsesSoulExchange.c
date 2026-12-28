#include "../game/ov002_ai.h"

extern int Ov002_CanTributeForSummon(int player, int slotPlayer, int slot);
extern int Ov002_AiWantsOpponentForTribute(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesSoulExchange(Ov002Effect *effect, Ov002Effect *previous) {
    int i;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        int other = 1 - effect->player;
        char *row = (char *)&DUEL + (other & 1) * (int)sizeof(Ov002Player) + 0x30;
        Ov002CardWord *slot = (Ov002CardWord *)(row + i * (int)sizeof(Ov002Slot));
        if (slot->id != 0) {
            if (Ov002_CanTributeForSummon(effect->player, other, i) != 0) {
                return 0;
            }
        }
    }
    return Ov002_AiWantsOpponentForTribute(effect, previous);
}
