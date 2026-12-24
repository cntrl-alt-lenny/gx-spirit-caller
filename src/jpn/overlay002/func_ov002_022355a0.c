typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 f0; u16 player:1; u16 rest:15; };
struct Key { u32 id:13; u32 b:1; u32 pad:8; u32 a:8; u32 top:2; };
struct State { char pad[0x5a8]; int phase; int count; };
extern struct State data_ov002_022ce1a8;
extern unsigned int Card_GetIcon(int id);
extern void func_ov002_021ae320(int a,int b);
extern void Ov002_OpenCardList(int player,int phase,int card,int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueFlipCardDisplay(int a,int b,int c);
extern void Ov002_QueueMoveCopyToSlot(int a,int b,int c,int d,int e,int f,int g);
extern int Ov002_DestroySlotByCardId(int a,int b,int c,int d);
extern void Ov002_QueueSendCardId(int a,int b);
extern void Ov002_QueueDeckShuffle(int a);
extern void Ov002_QueueWait(int a);
extern int Ov002_ListCards(int a,int b,int c);
extern void func_ov002_0226af64(int a);
int func_ov002_022355a0(struct Self *self) {
    switch(data_ov002_022ce1a8.phase) {
    case 128:
        if (!Ov002_ListCards(self->player,self->f0,0)) {
            func_ov002_021ae320(self->player,13);
            return 120;
        } else {
            func_ov002_021ae320(self->player,94);
            return 127;
        }
    case 127:
        Ov002_OpenCardList(self->player,6,self->f0,0);
        return 126;
    case 126:
        {
            struct Key *key;
            if (Card_GetIcon(((struct Key *)Ov002_GetChosenListCard())->id)==2) {
                Ov002_DestroySlotByCardId(self->player,10,0,0);
                data_ov002_022ce1a8.count=10;
            } else {
                data_ov002_022ce1a8.count=Ov002_FindFreeSpellZone(self->player);
            }
            key=(struct Key *)Ov002_GetChosenListCard();
            Ov002_QueueMoveCopyToSlot(self->player,13,((struct Key *)Ov002_GetChosenListCard())->a*2+key->b,self->player,data_ov002_022ce1a8.count,0,0);
            return 125;
        }
    case 125:
        Ov002_QueueAddSlotEffect(self->player,data_ov002_022ce1a8.count,self->f0,1,0);
        Ov002_QueueFlipCardDisplay(self->player,data_ov002_022ce1a8.count,1);
        Ov002_QueueSendCardId(self->player,((struct Key *)Ov002_GetChosenListCard())->id);
        Ov002_QueueWait(30);
        Ov002_QueueFlipCardDisplay(self->player,data_ov002_022ce1a8.count,0);
        return 100;
    case 120:
        func_ov002_0226af64(1-self->player);
        return 100;
    case 100:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}
