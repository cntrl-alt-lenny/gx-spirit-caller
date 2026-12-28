#include "../game/ov002_chain.h"

extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot);

int Ov002_CanActivateSpiritualWindArtMiyabi(Ov002Effect *effect) {
    return Ov002_CountSlotsWhere(effect, (Ov002SlotTest)Ov002_FitsSlotTributeByStats) > 0;
}
