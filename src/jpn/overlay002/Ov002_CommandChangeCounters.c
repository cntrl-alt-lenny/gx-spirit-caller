#include "../game/ov002_command.h"

extern unsigned char gOv002_Duel_SlotCounter[];
extern int gOv002_DuelInfo[];
extern int Card_GetMaxCounters(int card);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_CountSlotEffectsByKind(int player, int slot, int effectId, int kind);
extern void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
extern int Ov002_StartScreenCommand(int command, ...);
extern int Ov002_IsScreenCommandBusy(int screen);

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
                int limit = Card_GetMaxCounters(cardId);
                int *counter =
                        (int *)(gOv002_Duel_SlotCounter + (player & 1) * (int)sizeof(Ov002Player) +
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
                if (player == gOv002_DuelInfo[1]) {
                    if (change < 0) {
                        Ov002_AddToDuelRecord(0x2f, previous - count);
                    } else {
                        Ov002_AddToDuelRecord(0x2e, count - previous);
                    }
                }
            } else if (kind == 1) {
                int *counter =
                        (int *)(gOv002_Duel_SlotCounter + (player & 1) * (int)sizeof(Ov002Player) +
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
