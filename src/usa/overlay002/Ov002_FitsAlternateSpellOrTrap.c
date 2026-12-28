#include "../game/ov002_chain.h"

extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_IsAlternateEffectTarget(Ov002Effect *effect, int player, int slot);

/* In a monster zone only a Trap Monster counts as a Spell or Trap. */
int Ov002_FitsAlternateSpellOrTrap(Ov002Effect *effect, int player, int slot) {
    if (slot < FIRST_BACK_ROW && Ov002_IsTrapMonster(player, slot) == 0) {
        return 0;
    }
    return Ov002_IsAlternateEffectTarget(effect, player, slot);
}
