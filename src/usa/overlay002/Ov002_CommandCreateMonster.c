/* Ov002_CommandCreateMonster: handle the command that puts a newly made card into a slot. */
#include "../game/ov002_duel.h"

struct State { u16 flags, place, id, unk6; char pad[0x804]; int active, state; };
extern struct State data_ov002_022ce870;
extern int Ov002_TakeNextCardIndex(int bit0);
extern void Ov002_InitMonsterSlot(int player, int slot, const Ov002CardWord *card, int value, int active);
extern int func_ov002_0229acd0(int cmd,int a,int b,int c);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandCreateMonster(void) {
    int side = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    int flags = (u8)(data_ov002_022ce870.place >> 8);
    int slot = (flags & 0xf0) >> 4;
    int a = flags & 1;
    int b = (flags & 2) >> 1;
    int value = data_ov002_022ce870.id;
    int owner = side;
    switch(data_ov002_022ce870.state) {
    case 0: {
        u16 packed;
        switch(value) { case 0x1670: case 0x1671: case 0x1672: owner=1-side; break; }
        Ov002CardWord bits = {0};
        bits.id = value;
        bits.player = owner;
        bits.index = Ov002_TakeNextCardIndex(owner);
        data_ov002_022cf08c.records[bits.index*2+bits.player].id = value;
        Ov002_InitMonsterSlot(side,slot,&bits,b,a);
        data_ov002_022cf08c.players[side & 1].slots[slot].flags |= 0x200000;
        data_ov002_022cf08c.players[side & 1].slots[slot].flags |= 0x10;
        packed=(side & 1) | ((slot & 31) << 1) | ((a & 1) << 14) | ((b & 1) << 15);
        Ov002CardWord *card = &data_ov002_022cf08c.players[side & 1].slots[slot].card;
        func_ov002_0229acd0(0x1b,packed,value,card->index*2+card->player);
        data_ov002_022ce870.state++;
        break;
    }
    case 1: {
        Ov002CardWord *x=&data_ov002_022cf08c.players[side & 1].slots[slot].card;
        u16 packed;
        packed=(side & 1) | ((slot & 31) << 1) | ((a & 1) << 14) | ((b & 1) << 15);
        func_ov002_0229acd0(0x34,packed,x->index*2+x->player,0);
        data_ov002_022ce870.state++;
        break;
    }
    case 2:
        if(Ov002_IsScreenCommandBusy(0x34)==0) data_ov002_022ce870.active=0;
        break;
    }
}
