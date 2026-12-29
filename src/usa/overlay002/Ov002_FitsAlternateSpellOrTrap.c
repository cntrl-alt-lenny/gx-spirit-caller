#include "../game/ov002_chain.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_slot_stats.h"

/* In a monster zone only a Trap Monster counts as a Spell or Trap. */
int Ov002_FitsAlternateSpellOrTrap(Ov002Effect *effect, int player, int slot) {
    if (slot < FIRST_BACK_ROW && Ov002_IsTrapMonster(player, slot) == 0) {
        return 0;
    }
    return Ov002_IsAlternateEffectTarget(effect, player, slot);
}
