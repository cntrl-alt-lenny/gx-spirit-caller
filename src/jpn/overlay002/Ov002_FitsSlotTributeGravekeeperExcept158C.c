#include "../game/ov002_battle.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsGravekeeper(int id);

int Ov002_FitsSlotTributeGravekeeperExcept158C(Ov002Effect *effect, int side, int slot) {
    int cardId;
    int owner;

    cardId = Ov002_GetSlotCardId(side, slot);
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Card_IsGravekeeper(cardId) == 0) {
        return 0;
    }
    if (cardId == 0x158c) {
        return 0;
    }

    owner = effect->player;
    if (Ov002_CanTribute(owner, side, slot) != 0) {
        owner = effect->player;
        if (owner == side || ACTIVE(PLAYER_OFFSET(side), slot)) {
            return 1;
        }
    }
    return 0;
}
