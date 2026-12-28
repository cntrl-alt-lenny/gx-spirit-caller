#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

typedef union {
    u32 bits;
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 index : 4;
        u32 battlePosition : 1;
        u32 wasFaceDown : 1;
        u32 extra : 1;
        u32 zero : 1;
        u32 pad : 14;
    } b;
} PositionEvent;

extern unsigned int Card_GetType(int id);
extern int Card_GetFlipKind(int id);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsUnaffectedBySpell(int player, int slot, int opposingEffect);
extern int Ov002_IsUnaffectedByTrap(int player, int slot, int opposingEffect);
extern void Ov002_QueueCommand(u16 command,u16 b,u16 c,u16 d);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
extern void Ov002_RecordEvent(int event,u32 details);
void Ov002_QueueFlipCard(int player,int index,int checkFlip,int card,int extra) {
    int id = gOv002_Duel.players[player & 1].slots[index].card.id;
    int noCard = card == 0;
    int wasFaceDown;
    PositionEvent event;
    int send;
    if (Card_GetType(card) == 0x17) {
        if (Ov002_IsUnaffectedByTrap(player,index,extra)) return;
    } else if (Card_GetType(card) == 0x16) {
        if (Ov002_IsUnaffectedBySpell(player,index,extra)) return;
    }
    if (id == 0) return;
    wasFaceDown = gOv002_Duel.players[player & 1].slots[index].faceUp == 0;
    event.b.player = player;
    event.b.index = index;
    event.b.battlePosition = gOv002_Duel.players[player & 1].slots[index].battlePosition;
    event.b.wasFaceDown = wasFaceDown;
    event.b.copy = gOv002_Duel.players[player & 1].slots[index].card.player +
            (gOv002_Duel.players[player & 1].slots[index].card.index << 1);
    event.b.extra = extra;
    event.b.zero = 0;
    if (checkFlip) checkFlip = checkFlip <= Card_GetFlipKind(id);
    send = 0;
    if (noCard && index < 5 && wasFaceDown) send = 1;
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_FLIP_CARD), (u16)index,
            (u16)(gOv002_Duel.players[player & 1].slots[index].faceUp == 0), (u16)send);
    if (index >= 5) return;
    if (wasFaceDown) {
        if ((id == 0x1174 || id == 0x133b) && (noCard || checkFlip) &&
                !Ov002_CountActiveCards(0x148e)) {
            Ov002_QueueAddSlotEffect(player,index,0x1174,2,0);
        }
        if (checkFlip) {
            gOv002_Duel.players[player & 1].slots[index].faceUp = 1;
            Ov002_TryTriggerEffect((((((u32)player << 31) & 0x80000000) | 0x8200000) | 0x10000000) |
                    ((index << 16) & 0x1f0000) | (u16)id,(u16)event.b.copy,event.bits);
            gOv002_Duel.players[player & 1].slots[index].faceUp = 0;
        }
        Ov002_RecordEvent(0xc,event.bits);
    } else {
        Ov002_RecordEvent(9,event.bits);
    }
}
