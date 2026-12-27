#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

extern int Ov002_GetStandbyLifePointCost(int cardId);

int Ov002_AiRepliesWithSolomonsLawbook(Ov002Effect *effect) {
    if (TURN.turnPlayer == effect->player) {
        return 0;
    }
    {
        int i = 0;
        int offset = 0;
        do {
            char *base = (char *)&DUEL + (effect->player & 1) * (int)sizeof(Ov002Player) + offset;
            Ov002CardWord *s = (Ov002CardWord *)(base + 0x30);
            int id = s->id;
            if (id != 0) {
                unsigned int flags = *(unsigned int *)(base + 0x40);
                if (((flags >> 6) & 1) == 0) {
                    if (Ov002_GetStandbyLifePointCost(id) > 0) {
                        return 1;
                    }
                }
            }
            i++;
            offset += sizeof(Ov002Slot);
        } while (i <= 10);
    }
    return 0;
}
