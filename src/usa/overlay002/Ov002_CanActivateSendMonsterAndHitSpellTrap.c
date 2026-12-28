#include "../game/ov002_chain.h"

extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_FitsSlotSendSpecifiedOwnMonster(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotDestroyOtherSpellTrap(Ov002Effect *effect, int player, int slot);

/* There must be a monster to send and a spell or trap to destroy. */
int Ov002_CanActivateSendMonsterAndHitSpellTrap(Ov002Effect *effect) {
    if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotSendSpecifiedOwnMonster) == 0) {
        return 0;
    }
    return Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyOtherSpellTrap) != 0;
}
