#include "../game/ov002_duel.h"

typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Input { u16 id; u16 side:1; u16 rest:15; u16 pad; u16 count:8; u16 rest2:8; };
struct State { char pad[0x494]; u32 index; u16 list[128]; char tail[0x10]; int state; };
extern struct State data_ov002_022ce1a8;

extern u16 data_ov002_022ce640[];
extern int data_ov002_022cd664[];

extern int Card_IsAmazoness(int);
extern void func_ov002_021ae320(int,int);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_ReturnSlotsToHand(int,int);
extern void Ov002_QueueSetHandOpen(int,int);
extern int func_ov002_021ff2cc(S021ff3bc *,int);
extern int func_ov002_022106c4(int,int,int);
extern u16 Ov002_GetTargetSlot(struct node *,int);
extern int Ov002_CountListableCards(int,int,int);
extern void func_ov002_02259204(int);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0226afa4(int,int);
extern void func_ov002_0227acc8(int,void *,int,int);
extern void Ov002_AiPickTarget(int,int,int);
int Ov002_ResolveDramaticRescue(struct Input *self, struct node *node) {
    int i, mask, side, slot, v;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        mask=0;
        for(i=0;i<((struct Input *)node)->count;i++) {
            v=Ov002_GetTargetSlot(node,i);
            slot=(u8)((u16)v>>8);
            if((u32)slot<=4) {
                side=(u8)v;
                if(data_ov002_022cf08c.players[side&1].slots[slot].active!=0) {
                    if(Card_IsAmazoness(Ov002_GetSlotCardId(side,slot))!=0)
                        mask|=1<<(slot+(side<<4));
                }
            }
        }
        mask=Ov002_ReturnSlotsToHand((int)self,mask);
        if(mask==0) return 0;
        data_ov002_022ce640[(data_ov002_022ce1a8.index&127)]=0;
        for(side=0;side<2;side++) {
            int slot;
            for(slot=0;slot<=4;slot++) {
                if(mask & (1<<(slot+(side<<4)))) {
                    Ov002CardWord *s = &data_ov002_022cf08c.players[side&1].slots[slot].card;
                    data_ov002_022ce1a8.list[(data_ov002_022ce1a8.index&127)]++;
                    data_ov002_022ce1a8.list[(data_ov002_022ce1a8.index+data_ov002_022ce1a8.list[(data_ov002_022ce1a8.index&127)])&127]=s->player + (s->index << 1);
                }
            }
        }
        return 0x7f;
    case 0x7f:
        if(func_ov002_021ff2cc((S021ff3bc *)self,(int)node)==0) return 0;
        side=self->side;
        i=0;
        if((u32)i<data_ov002_022cf08c.players[side&1].handCount) do {
            if(Ov002_CountListableCards(side,self->id,i)!=0) {
                func_ov002_021ae320(self->side,0x11e);
                return 0x7e;
            }
            side=self->side;
            i++;
        } while((u32)i<data_ov002_022cf08c.players[side&1].handCount);
        func_ov002_021ae320(side,0x122);
        return 0x78;
    case 0x7e:
        side=self->side;
        if(data_ov002_022cd664[side]==1) Ov002_AiPickTarget(side,self->id,(int)func_ov002_022106c4);
        else func_ov002_02259204((int)func_ov002_022106c4);
        return 0x7d;
    case 0x7d:
        if(Ov002_IsTargetPicked()==0) return 0x7f;
        side=self->side;
        func_ov002_0227acc8(side,(&data_ov002_022cf08c.players[side&1].hand[data_ov002_022cf08c.selectedIndex]),1,self->id<<16);
        return 0;
    case 0x78:
        Ov002_QueueSetHandOpen(self->side,1);
        func_ov002_0226afa4(1-self->side,self->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(self->side,0);
        return 0;
    default:return 0;
    }
}
