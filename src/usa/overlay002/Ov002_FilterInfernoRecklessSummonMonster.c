#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Card_IsMonster(u32 id);
extern int Card_IsToken(u32 id);
extern int func_020307b4(u32);

int Ov002_FilterInfernoRecklessSummonMonster(u32 player, int area, int index) {
    u32 id;
    int slot;
    int playerOffset;
    int slotOffset;
    char *row;
    slot = area + index;
    if (player != TURN.requestPlayer) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    playerOffset = PLAYER_OFFSET(player);
    slotOffset = SLOT_OFFSET(slot);
    row = (char *)&DUEL + playerOffset;
    id = ((Ov002Slot *)(row + 0x30 + slotOffset))->card.id;
    if (id == 0) {
        return 0;
    }
    if (*(u16 *)(data_ov002_022cf0c4 + playerOffset + slotOffset) == 0) {
        return 0;
    }
    if (Card_IsMonster(id) == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    return (func_020307b4(id) != 0) ? PICK_TARGET_MASK : 0;
}
