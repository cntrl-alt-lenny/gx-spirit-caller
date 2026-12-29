#include "../game/ov002_player_fields.h"
#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_records.h"
#include "../game/ov002_screen.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern int Card_GetSpellCounterLimit(int card);
#include "../game/ov002_screen_command.h"

void Ov002_CommandChangeCounters(void) {
    int player = COMMAND_PLAYER;
    int slot = COMMAND.a;
    int change = COMMAND.delta;
    int kind = COMMAND.c;
    int i;
    int cardId = Ov002_GetSlotCardId(player, slot);

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (cardId) {
            if (kind == 0) {
                int limit = Card_GetSpellCounterLimit(cardId);
                int *counter =
                        (int *)((unsigned char *)gOv002_Duel_SlotCounter + (player & 1) * (int)sizeof(Ov002Player) +
                                slot * (int)sizeof(Ov002Slot));
                int previous = *counter;
                int count = previous + change;
                if (count >= limit) {
                    count = limit;
                }
                if (count <= 0) {
                    count = 0;
                }
                *counter = count;
                if (player == gOv002_DuelInfo.localPlayer) {
                    if (change < 0) {
                        Ov002_AddToDuelRecord(0x2f, previous - count);
                    } else {
                        Ov002_AddToDuelRecord(0x2e, count - previous);
                    }
                }
            } else if (kind == 1) {
                int *counter =
                        (int *)((unsigned char *)gOv002_Duel_SlotCounter + (player & 1) * (int)sizeof(Ov002Player) +
                                slot * (int)sizeof(Ov002Slot));
                int count = *counter + change;
                if (count <= 0) {
                    count = 0;
                }
                *counter = count;
            } else if (change > 0) {

                for (i = 0; i < change; i++) {
                    Ov002_AppendSlotEffect(player, slot, 3, kind, 0);
                }
            } else {
                int count = Ov002_CountSlotEffectsByKind(player, slot, kind, 3);

                count = count < -change ? count : -change;
                for (i = 0; i < count; i++) {
                    Ov002_RemoveEffectsById(SLOT(player, slot).chain, (u16)kind, 0);
                }
            }
            Ov002_StartScreenCommand(
                    0x25, (u16)((unsigned char)player | ((unsigned char)slot << 8)), change, kind);
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x25)) {
            return;
        }
        Ov002_StartScreenCommand(0x24, 0, 0, 0);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
