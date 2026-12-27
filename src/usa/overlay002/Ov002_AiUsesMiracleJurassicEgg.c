#include "../game/ov002_ai.h"

extern int func_ov002_021b9d68(unsigned int player, unsigned int slot);
extern int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesMiracleJurassicEgg(Ov002Effect *effect, Ov002Effect *previous) {
    if (func_ov002_021b9d68(effect->player, effect->slot) < 5) {
        return 0;
    }
    return Ov002_AiHasListableCards(effect, previous);
}
