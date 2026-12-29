#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_records.h"
#include "../game/ov002_slot_effects.h"

extern Ov002CardWord gOv002_MovingCard;

extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);
#include "../game/ov002_screen_command.h"

void Ov002_CommandMoveSlot(void) {
    int src = COMMAND.a;
    int sourcePlayer = (u8)src;
    int sourceSlot = (u8)(src >> 8);
    int dst = COMMAND.b;
    int targetPlayer = (u8)dst;
    int targetSlot = (u8)(dst >> 8);
    Ov002CardLocation from, to;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (sourceSlot <= 10 && targetSlot <= 10) {
            COMMAND_QUEUE.step++;
            return;
        }
        COMMAND_QUEUE.active = 0;
        return;
    case 1:
        Ov002_CopyCardWord(&gOv002_MovingCard, Ov002_GetCardWord(sourcePlayer, sourceSlot, 0));
        if (targetPlayer == gOv002_DuelInfo.localPlayer && sourceSlot <= 4 && targetSlot <= 4) {
            Ov002_AddToDuelRecord(0x2d, 1);
        }
        from.player = (u16)sourcePlayer;
        from.area = (u16)sourceSlot;
        from.index = 0;
        from.battlePosition = SLOT(sourcePlayer, sourceSlot).battlePosition;
        from.faceUp = SLOT(sourcePlayer, sourceSlot).faceUp;
        to.player = (u16)targetPlayer;
        to.area = (u16)targetSlot;
        to.index = 0;
        to.battlePosition = from.battlePosition;
        to.faceUp = from.faceUp;
        if (targetSlot >= 5) {
            to.battlePosition = 0;
        }
        Ov002_CopyDuelBytes(&SLOT(targetPlayer, targetSlot), &SLOT(sourcePlayer, sourceSlot), 20);
        Ov002_CopyCardWord(&SLOT(targetPlayer, targetSlot).card, &gOv002_MovingCard);
        Ov002_ClearDuelBytes(&SLOT(sourcePlayer, sourceSlot), 20);
        DUEL.leavingSlots &= ~(1 << (sourceSlot + (sourcePlayer << 4)));
        if (sourcePlayer != targetPlayer) {
            SLOT(targetPlayer, targetSlot).flags &= ~SLOT_POSITION_CHANGE_BLOCKED;
        }
        Ov002_RetargetSlotLinks((u16)((u8)sourcePlayer | ((u8)sourceSlot << 8)),
                (u16)((u8)targetPlayer | ((u8)targetSlot << 8)));
        if (targetSlot >= 5) {
            Ov002_ClearMoveEffectsExcept164F(&SLOT(targetPlayer, targetSlot));
            SLOT(targetPlayer, targetSlot).battlePosition = 0;
            SLOT(targetPlayer, targetSlot).counter = 0;
        }
        Ov002_StartScreenCommand(0x18, (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        return;
    default:
        COMMAND_QUEUE.active = 0;
        return;
    }
}
