#include "../game/ov002_chain.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

/* There must be a monster to send and a spell or trap to destroy. */
int Ov002_CanActivateSendMonsterAndHitSpellTrap(Ov002Effect *effect) {
    if (Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotSendSpecifiedOwnMonster) == 0) {
        return 0;
    }
    return Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotDestroyOtherSpellTrap) != 0;
}
