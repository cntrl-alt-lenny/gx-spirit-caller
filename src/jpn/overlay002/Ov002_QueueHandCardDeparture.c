#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct {
    u32 copy : 9;
    u32 side : 1;
    u32 zero : 1;
    u32 sourcePlayer : 1;
    u32 kind : 4;
    u32 rest : 16;
} Event;
extern unsigned int Card_GetType(int id);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueCardActivation(int player,int area,int copy);
extern void Ov002_QueueShowCardEffect(int player,int cardId);
extern int Ov002_QueueLoseLifePointsByEffect(int side,int amount,int check,int card);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_QueueSetSlotFlag(int player,int slot,int bit,int enabled);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_RecordEvent(int event,u32 details);
extern void Ov002_AddCountersToActiveCardsOf(int player,int cardId,int amount);
extern void Ov002_QueueMarkPlayerActiveCardsById(int player,int cardId);
extern void Ov002_TriggerForcedRequisition(int player);
void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags, int kind, int active, int mode) {
    int opposing = (flags & 1) > 0 ? 1 : 0;
    int event = active != 0 ? 0x1d : 0x1e;
    Event e = {0};
    if (kind == GRAVE) {
        if (Ov002_GoesToGrave(card->index * 2 + card->player) == 0) kind = REMOVED;
    }
    e.copy = card->index * 2 + card->player;
    e.side = player;
    e.zero = 0;
    e.sourcePlayer = player ^ opposing;
    e.kind = kind;
    if (flags & 0x1000) {
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_TRIBUTE_CARD), HAND,
                (u16)kind, (u16)e.copy);
    } else if (kind == REMOVED) {
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY),
                HAND, (u16)flags, (u16)(card->index * 2 + card->player));
    } else {
        int side = card->player;
        int copy = side + card->index * 2;
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, (u16)(((copy & 0x3ff) << 6) | ((player & 1) |
                0x16)), (side & 1) | 0x5c, (u16)flags);
    }
    if (kind == GRAVE) {
        flags = 0;
        switch (card->id) {
        case 0x14a5:
            Ov002_QueueCardActivation(card->player,GRAVE,card->player + card->index * 2);
        case 0x16f9:
            Ov002_AddPlayerEffect(card->player,(u16)card->id,1,(u16)(card->player + card->index * 2));
            break;
        case 0x1175: case 0x11bc: case 0x1653: case 0x1655: case 0x1793: case 0x1794: case 0x1799:
            if (opposing != 0) {
                if (player == card->player) flags = 1;
            }
            break;
        case 0x1185: case 0x12a2: case 0x1309: case 0x13e3: case 0x1687: case 0x16f5: case 0x179a: case 0x17c5: case 0x1828: case 0x1946: case 0x19fe:
            flags = 1;
            break;
        case 0x1965: case 0x1966: case 0x1968: case 0x1969: case 0x1b3e: case 0x1b3f:
            if (mode == 0 && active != 0) flags = 1;
            else flags = 0;
            break;
        }
        if (flags != 0) {
            Ov002_TryTriggerEffect(((u32)card->player << 31 & 0x80000000) | ((u32)event << 25 & 0x7e000000) | 0x4e0000 | (u16)card->id, (u16)(card->player + card->index * 2), *(u32 *)&e);
        }
        if (opposing != 0 && mode == 0 && active != 0 && player == card->player) {
            Ov002_QueueMarkPlayerActiveCardsById(player, 0x17a4);
        }
        if (Card_GetType(card->id) == 9) {
            int i;
            for (i = 0; i <= 4; i++) {
                if (Ov002_IsCardActiveAt(card->player,i,0x1a8d) != 0) Ov002_QueueSetSlotFlag(card->player,i,5,1);
            }
        }
    }
    Ov002_RecordEvent((u16)event,*(u32 *)&e);
    if (active != 0) {
        if (player == card->player && kind == GRAVE) Ov002_AddCountersToActiveCardsOf(1-player,0x1306,
                1);
        Ov002_TriggerForcedRequisition(player);
        if (mode != 2) {
            if (Card_GetType(card->id) == 1) Ov002_AddPlayerEffect(player,0x14e2,2,0);
        }
    }
    if (mode == 1) {
        if (Ov002_SlotHasEffectValue(player,PLAYER_EFFECTS,0x1379,card->index * 2 + card->player) !=
                0) {
            Ov002_QueueShowCardEffect(player,0x1379);
            Ov002_QueueLoseLifePointsByEffect(player,2000,0,0x1379);
        }
    }
}







