#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_queue.h"

extern int Card_IsEffectMonster(int id);
int Ov002_ResolveRevealAndTestEffectMonster(Ov002Effect *self) {
    int pair = Ov002_GetTargetSlot(self, 0);
    int player = (u8)pair;
    int slot = (u8)((u16)pair >> 8);
    int id = gOv002_Duel.players[player & 1].slots[slot].card.id;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (Ov002_IsTargetStillThere(self, 0, 0) != 0 &&
            gOv002_Duel.players[player & 1].slots[slot].active == 0 &&
            gOv002_Duel.players[player & 1].slots[slot].value != 0) {
            Ov002_QueueFlipCardDisplay(player, slot, 1);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_QueueSendCardId(player, id);
        Ov002_QueueWait(0x1e);
        return 0x7e;
    case 0x7e:
        if (Card_IsEffectMonster(id) != 0) {
            if (Ov002_TryDestroyFirstTarget(self) != 0) {
                return 0;
            }
        }
        Ov002_QueueFlipCardDisplay(player, slot, 0);
        return 0;
    }
    return 0;
}
