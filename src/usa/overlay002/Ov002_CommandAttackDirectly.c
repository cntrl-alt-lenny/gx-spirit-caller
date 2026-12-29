#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_screen.h"
#include "../game/ov002_slot_stats.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandAttackDirectly(void) {
    int i;
    int slot;
    u32 cursor;
    int other;
    int player;

    player = COMMAND_PLAYER;
    slot = COMMAND.a;
    if (COMMAND_QUEUE.step == 0) {
        cursor = (u32)&DUEL.players[player & 1];
        BATTLE.direct = 1;
        BATTLE.player = player;
        other = 1 - player;
        BATTLE.other = other;
        BATTLE.slot = slot;
        BATTLE.otherSlot = 5;
        BATTLE.packed = COPY(((Ov002Player *)cursor)->slots[slot].card);
        BATTLE.revealedId = 0;
        for (i = 0; i <= LAST_MONSTER_SLOT; i++, cursor += sizeof(Ov002Slot)) {
            if (i != slot) {
                if (Ov002_GetSlotCardId(player, i) == ULTIMATE_TYRANNO) {
                    ((Ov002Player *)cursor)->slots[0].counter = 0;
                }
            }
        }
        Ov002_SetPlayerFlag(player, 0x12, 1);
        Ov002_SetDuelFlag(1, 1);
        Ov002_StartScreenCommand(0xb, slot, other, 5);
        COMMAND_QUEUE.step++;
    }
    if (Ov002_IsScreenCommandBusy(0xb) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
