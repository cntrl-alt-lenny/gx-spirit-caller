#include "../game/ov002_command.h"
#include "game/card_ids.h"

extern Ov002CardWord gOv002_MovingCard;
extern int gOv002_DuelInfo[];

extern int Ov002_IsScreenCommandBusy(int screen);
extern u32 Ov002_FindCard(u32 copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern int Ov002_GetBattlePositionAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int area, int value, Ov002CardWord *card);
extern void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountSlotEffects(int player, int slot, int effectId);

/* Move the copy into play. The last argument can supply a link or a counter. */
void Ov002_CommandMoveCopyAndSetSummonFlags(void) {
    int copy = COMMAND.b;
    Ov002CardLocation input = COMMAND.placement;
    int player = input.player;
    int slot = input.area;
    int cardId = DUEL.records[copy].id;
    int faceUp = input.faceUp;
    int battlePosition = input.battlePosition;
    int hasExtra = input.index != 0;
    int linkOrCounter = COMMAND.c;
    Ov002CardLocation src, dst;

    switch (COMMAND_QUEUE.step) {
    case 0: {
        u32 location;
        int sourceArea;
        int sourceIndex, playerAndArea;
        int *word;
        if (Ov002_IsScreenCommandBusy(-1) != 0) {
            return;
        }
        location = Ov002_FindCard(copy);
        playerAndArea = (u16)location;
        sourceArea = (playerAndArea >> 8) & 0xff;
        sourceIndex = (u16)(location >> 16);
        word = Ov002_GetCardWord((unsigned char)location,
                COMMAND_QUEUE.sourceArea = (u16)sourceArea, (u16)sourceIndex);
        *word &= ~0x80000;
        *word &= ~0x20000;
        *word &= ~0x100000;
        *word &= ~0x200000;
        Ov002_CopyCardWord(&gOv002_MovingCard, (Ov002CardWord *)word);
        if (player == gOv002_DuelInfo[1] && (unsigned char)sourceArea == GRAVE) {
            Ov002_AddToDuelRecord(0x1b, 1);
        }
        src.player = (unsigned char)location;
        src.area = (unsigned char)sourceArea;
        src.index = (u16)sourceIndex;
        src.battlePosition = (u16)Ov002_GetBattlePositionAt(src.player, src.area, src.index);
        src.faceUp = (u16)Ov002_IsCardVisible(src.player, src.area, src.index);
        dst.player = (u16)player;
        dst.area = (u16)slot;
        dst.index = 0;
        dst.battlePosition = (u16)battlePosition;
        dst.faceUp = (u16)faceUp;
        if (src.area <= FIELD_SLOT) {
            DUEL.records[copy].count = (u16)(DUEL.records[copy].count + 0xffff);
        }
        Ov002_RemoveCardAt(src.player, src.area, src.index);
        Ov002_PlaceCardAt(dst.player, dst.area,
                (u16)((unsigned char)faceUp | ((unsigned char)battlePosition << 8)),
                &gOv002_MovingCard);
        Ov002_WriteSlotFlag(player, slot, 2, 1);
        Ov002_StartScreenCommand(
                0x18, (u16)COPY(COMMAND_QUEUE.card) | 0x20000, *(u16 *)&src, *(u16 *)&dst);
        Ov002_WriteSlotFlag(player, slot, 8, 1);
        COMMAND_QUEUE.step++;
        break;
    }
    case 1:
        if (hasExtra) {
            switch (cardId) {
            case TWIN_HEADED_BEHEMOTH:
                Ov002_AppendSlotEffect(player, slot, 5, cardId, 0);
                break;
            case EMBODIMENT_OF_APOPHIS:
            case METAL_REFLECT_SLIME:
            case 0x172f:
            case STRONGHOLD_THE_MOVING_FORTRESS:
            case 0x1aca:
                Ov002_AppendSlotEffect(player, slot, 5, EMBODIMENT_OF_APOPHIS, linkOrCounter);
                SLOT(player, slot).flags |= 0x400;
                break;
            case 0x18b4:
            case UFOROID_FIGHTER:
            case CHIMERATECH_OVERDRAGON:
                SLOT(player, slot).counter = linkOrCounter;
                break;
            }
        }
        if (DUEL.phase == MAIN_PHASE_1) {
            SLOT(DUEL.turnPlayer, PLAYER_EFFECTS).flags |= 0x100000;
        }
        if (COMMAND_QUEUE.sourceArea == HAND &&
                Ov002_SlotHasEffect(player, PLAYER_EFFECTS, COST_DOWN)) {
            int result = Ov002_CountSlotEffects(player, PLAYER_EFFECTS, COST_DOWN);
            Ov002_AppendSlotEffect(player, slot, 1, COST_DOWN, result);
        }
        Ov002_StartScreenCommand(0x24, 0, 0, 0);
        {
            Ov002CardWord *r = &SLOT(player, slot).card;
            u16 packed = (player & 1) | ((slot & 31) << 1) | ((faceUp & 1) << 14) |
                         ((battlePosition & 1) << 15);
            Ov002_StartScreenCommand(0x34, packed, r->index * 2 + r->player, 0);
        }
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x34) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
