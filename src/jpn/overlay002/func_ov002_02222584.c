typedef unsigned short u16;
struct Self { u16 card; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5a8]; int state; };
struct Info { char pad[0xb0]; u16 value; };
struct Flag { char pad[0xd44]; int flag; };
extern struct State data_ov002_022ce1a8;
extern struct Info data_ov002_022d0d8c;
extern int data_ov002_022cd664[];
extern struct Flag data_ov002_022d008c;
extern int func_ov002_021ae3a4(int x);
extern void func_ov002_021af8f0(int a,int b,int c,int d);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_022535a4(int ctx,int card_id,int arg2);
extern void func_ov002_0226b168(int player, int slot);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_02222584(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_021ca1d8(self->side) == 0) return 0;
        if (func_ov002_021bc538(self->side) == 0) return 0;
        func_ov002_0226b168(self->side,self->slot);
        return 0x7f;
    case 0x7f:
        if (func_ov002_022535a4(self->side,self->card,data_ov002_022d0d8c.value) == 0) return 0;
        if (data_ov002_022cd664[self->side] == 1) data_ov002_022d008c.flag = 1;
        else func_ov002_021ae3a4(0x2f);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022d008c.flag == 0) return 0;
        func_ov002_021af8f0(self->side,6,self->card,data_ov002_022d0d8c.value);
        return 0x7d;
    case 0x7d:
        func_ov002_0227acc8(self->side,func_ov002_021afa94(),1,0);
        return 0;
    }
    return 0;
}

