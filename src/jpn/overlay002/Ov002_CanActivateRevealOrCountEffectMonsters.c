#include "../game/ov002_effect_steps.h"

extern int Ov002_IsFaceUpEffectMonster(void *self, int player, int idx);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());

int Ov002_CanActivateRevealOrCountEffectMonsters(Ov002Effect *effect) {
    int player;
    int i;
    char *id;
    char *row;

    player = 0;
    do {
        i = 0;
        row = ((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player);
        id = row + 0x30;
        do {
            if (((Ov002CardWord *)id)->id != 0 && *(unsigned short *)(row + 0x38) == 0 &&
                    *(unsigned short *)(row + 0x36) != 0) {
                return 1;
            }
            id += 0x14;
            row += 0x14;
        } while (++i < 5);
    } while (++player < 2);
    return Ov002_CountSlotsWhere(effect, Ov002_IsFaceUpEffectMonster) > 0;
}
