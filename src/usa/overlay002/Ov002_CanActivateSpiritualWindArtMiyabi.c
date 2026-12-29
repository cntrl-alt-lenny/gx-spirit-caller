#include "../game/ov002_chain.h"
#include "../game/ov002_target_monster.h"

int Ov002_CanActivateSpiritualWindArtMiyabi(Ov002Effect *effect) {
    return Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotTributeByStats) > 0;
}
