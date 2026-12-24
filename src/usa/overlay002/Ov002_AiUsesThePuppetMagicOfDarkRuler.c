#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 b0:1; u16 rest:15; };

extern int func_ov002_02280594(int a, int b, int c);
extern int *Ov002_GetChosenListCard(void);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetSlotLevel(int player, int slot);
int Ov002_AiUsesThePuppetMagicOfDarkRuler(struct Self *self) {
    int i;
    int level;
    if (func_ov002_02280594(self->b0, self->f0, 0) >= 0) {
        level = (int)Card_GetLevel(((unsigned int)*Ov002_GetChosenListCard() << 19) >> 19);
        for (i = 0; i < 5; i++) {
            if (data_ov002_022cf08c.players[self->b0 & 1].slots[i].card.id) {
                if (Ov002_GetSlotLevel(self->b0, i) >= level)
                    return 0;
            }
        }
        return 1;
    }
    return 0;
}
