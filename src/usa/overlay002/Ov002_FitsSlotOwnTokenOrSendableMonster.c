#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_target_monster.h"

extern int Card_IsToken(int id);

int Ov002_FitsSlotOwnTokenOrSendableMonster(Ov002Effect *effect, int player, int slot) {
    int id;

    if (effect->player != player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    id = SLOT(player, slot).card.id;
    if (id == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 1;
    }
    return Ov002_CanSlotGoToGrave(player, slot) != 0;
}
