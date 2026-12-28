#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "game/ov002_screen.h"

extern Ov002Slot gOv002_SavedBattleSlots[];

/* The original load uses the label at gOv002_BattleSides[0].unk34.
 * Indexing from that field still advances by a whole battle card. */
typedef struct {
    int unk34;
    char pad[sizeof(Ov002BattleCard) - sizeof(int)];
} BattleSideStatus;
extern BattleSideStatus data_ov002_022cd374[];

extern void Ov002_RemoveLinksFromSlot(int sourcePlayer, int sourceSlot);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);
extern void Ov002_ClearDuelBytes(void *dst, int size);

/* Save the slot for later destruction, then clear its place on the field. */
void Ov002_CommandSaveBattleSlot(void) {
    int player = COMMAND_PLAYER;
    int slot = COMMAND.a;
    int battleIndex = COMMAND.b;
    Ov002CardLocation from, to;

    switch (COMMAND_QUEUE.step) {
    case 0:
        from.player = (u16)player;
        from.area = 0;
        from.index = (u16)slot;
        from.battlePosition = SLOT(player, slot).battlePosition;
        from.faceUp = SLOT(player, slot).faceUp;
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0xff;
        to.battlePosition = from.battlePosition;
        to.faceUp = from.faceUp;
        Ov002_StartScreenCommand(
                SCREEN_MOVE_CARD, (u16)(COPY(SLOT(player, slot).card)) | 0x60000, *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        Ov002_RemoveLinksFromSlot(player, slot);
        Ov002_CopyDuelBytes(&gOv002_SavedBattleSlots[battleIndex], &SLOT(player, slot),
                sizeof(Ov002Slot));
        gOv002_SavedBattleSlots[battleIndex].card.used =
                data_ov002_022cd374[BATTLE.player ^ battleIndex].unk34 > 0 ? 1 : 0;
        Ov002_ClearDuelBytes(&SLOT(player, slot), sizeof(Ov002Slot));
        DUEL.leavingSlots &= ~(1 << (slot + (player << 4)));
        COMMAND_QUEUE.active = 0;
        break;
    }
}
