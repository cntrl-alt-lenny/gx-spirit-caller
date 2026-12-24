#include "../game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf09c[];

extern int Card_IsMonster(int x);
extern int func_02030584(int arg);
extern void func_ov002_021ae320(int a,int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int func_ov002_021c97ac(int player,int kind,int extra);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca360(int arg0,int arg1);
extern void Ov002_QueueShowTargetAtDeckTop(int arg0);
extern void Ov002_QueueSendCardId(int arg0,int arg1);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);
extern void Ov002_QueueFlipDeckTopDisplay(int player);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_ListCards(int ctx,int card_id,int arg2);
extern void func_ov002_0226af64(int arg0);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int Ov002_ResolveMonsterGate(struct Self *self) {
    int state = data_ov002_022ce1a8.state;
    switch (state) {
    case 0x80:
        if (*(int *)(data_ov002_022cf09c + (self->side & 1) * 0x868) == 0) return 0;
        return Ov002_ListCards(self->side, self->id, 0) ? 0x7e : 0x64;
    case 0x7e:
        func_ov002_021e2a4c();
        return 0x7d;
    case 0x7d: {
        Ov002Player *row;
        unsigned int flag;
        int side = self->side;
        unsigned int id;
        int off = (side & 1) * 0x868;
        if (*(int *)(data_ov002_022cf09c + off) != 0) {
            row = &data_ov002_022cf08c.players[side & 1];
            id = row->deck[0].id;
            flag = row->deck[0].player;
            Ov002_QueueSendCardId(side, id);
            if (func_ov002_021c97ac(side, 0xd, 0) == 0) Ov002_QueueFlipDeckTopDisplay(side);
            Ov002_QueueShowTargetAtDeckTop(side);
            if (Card_IsMonster(id) != 0 && func_02030584(id) != 0) {
                if (Ov002_CountFreeMonsterZones(self->side) != 0 && Ov002_CanSpecialSummon(self->side) != 0 && func_ov002_021ca360(self->side,id) != 0) {
                    func_ov002_0227acc8(flag, row->deck, 1, 0);
                } else {
                    Ov002_SendDeckTopToGrave(side,1,0);
                }
            } else {
                Ov002_SendDeckTopToGrave(side,1,0);
                return 0x7d;
            }
        }
        return 0x7c;
    }
    case 0x7c: func_ov002_021e2b6c(); return 0;
    case 0x64: func_ov002_021ae320(self->side,0xd); return 0x63;
    case 0x63: func_ov002_0226af64(1-self->side); return 0x62;
    case 0x62: Ov002_QueueDeckShuffle(self->side); return 0;
    default: return 0;
    }
}
