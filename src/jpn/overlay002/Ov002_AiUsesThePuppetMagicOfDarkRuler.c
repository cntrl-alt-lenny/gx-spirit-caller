#include "../game/ov002_ai.h"

extern int Ov002_AiChooseOneListCard(int player, int effectId, int filter);
extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_AiUsesThePuppetMagicOfDarkRuler(Ov002Effect *effect) {
    int i;
    int level;

    if (Ov002_AiChooseOneListCard(effect->player, effect->id, 0) >= 0) {
        level = (int)Card_GetLevel(Ov002_GetChosenListCard()->id);
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (DUEL.players[effect->player & 1].slots[i].card.id) {
                if (Ov002_GetSlotLevel(effect->player, i) >= level) {
                    return 0;
                }
            }
        }
        return 1;
    }
    return 0;
}
