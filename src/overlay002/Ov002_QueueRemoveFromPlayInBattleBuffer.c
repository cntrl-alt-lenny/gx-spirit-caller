#include "game/ov002_command_ids.h"

typedef unsigned short u16;
typedef struct { unsigned int id:13; unsigned int side:1; unsigned int unused:8; unsigned int index:8; unsigned int rest:2; unsigned int tail[4]; } Obj;
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
typedef struct S { int pad0[2]; int f8; int fc; int f10; int pad14[8]; int f34; } S;
extern int Ov002_GetBattleCardIdBeforeAliases(Obj *p);
extern int Card_IsToken(int id);
extern int func_ov002_021c1e44(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021badb0(S *p);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void Ov002_QueueDependentDepartures(Obj *self, int, int, int mode);
extern int gOv002_Battle[];
extern Obj gOv002_SavedBattleSlots[];
extern S gOv002_BattleSides[];
int Ov002_QueueRemoveFromPlayInBattleBuffer(Card021c1e44 *card, int idx, int flags) {
    int side = idx == 0 ? gOv002_Battle[0] : gOv002_Battle[1];
    int pos = idx == 0 ? gOv002_Battle[7] : gOv002_Battle[8];
    int id = Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedBattleSlots[idx]);
    int packed = gOv002_SavedBattleSlots[idx].index * 2 + gOv002_SavedBattleSlots[idx].side;
    if (func_ov002_021c1e44(card, side, pos) != 0) return 0;
    if (id == 0x1a8d) {
        if (func_ov002_021badb0(&gOv002_BattleSides[gOv002_Battle[0] ^ idx]) != 0) return 0;
    }
    if (id != 0) {
        if (Card_IsToken(id) != 0) {
            Ov002_QueueCommand((u16)((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DESTROY_CARD),
                    (u16)((pos & 0xff) | 0xff00), 0x10, (u16)packed);
        } else {
            if (card->flag0 != side) flags |= 1;
            Ov002_QueueCommand((u16)((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY),
                    (u16)((pos & 0xff) | 0xff00), (u16)flags, (u16)packed);
        }
        Ov002_QueueDependentDepartures(&gOv002_SavedBattleSlots[idx], side, pos, flags);
        return 1;
    }
    return 0;
}
