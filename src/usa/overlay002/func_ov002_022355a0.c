typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 f0; u16 player:1; u16 rest:15; };
struct Key { u32 id:13; u32 b:1; u32 pad:8; u32 a:8; u32 top:2; };
struct State { char pad[0x5a8]; int phase; int count; };
extern struct State data_ov002_022ce1a8;
extern unsigned int func_0202b86c(int id);
extern void func_ov002_021ae320(int a,int b);
extern void func_ov002_021af8f0(int player,int phase,int card,int arg);
extern int *func_ov002_021afa94(void);
extern int func_ov002_021bcf50(int self);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d6624(int a,int b,int c);
extern void func_ov002_021d8324(int a,int b,int c,int d,int e,int f,int g);
extern int func_ov002_021de390(int a,int b,int c,int d);
extern void func_ov002_021df618(int a,int b);
extern int func_ov002_021e277c(int a);
extern void func_ov002_021e2a2c(int a);
extern int func_ov002_022535a4(int a,int b,int c);
extern void func_ov002_0226af64(int a);
int func_ov002_022355a0(struct Self *self) {
    switch(data_ov002_022ce1a8.phase) {
    case 128:
        if (!func_ov002_022535a4(self->player,self->f0,0)) {
            func_ov002_021ae320(self->player,13);
            return 120;
        } else {
            func_ov002_021ae320(self->player,94);
            return 127;
        }
    case 127:
        func_ov002_021af8f0(self->player,6,self->f0,0);
        return 126;
    case 126:
        {
            struct Key *key;
            if (func_0202b86c(((struct Key *)func_ov002_021afa94())->id)==2) {
                func_ov002_021de390(self->player,10,0,0);
                data_ov002_022ce1a8.count=10;
            } else {
                data_ov002_022ce1a8.count=func_ov002_021bcf50(self->player);
            }
            key=(struct Key *)func_ov002_021afa94();
            func_ov002_021d8324(self->player,13,((struct Key *)func_ov002_021afa94())->a*2+key->b,self->player,data_ov002_022ce1a8.count,0,0);
            return 125;
        }
    case 125:
        func_ov002_021d58dc(self->player,data_ov002_022ce1a8.count,self->f0,1,0);
        func_ov002_021d6624(self->player,data_ov002_022ce1a8.count,1);
        func_ov002_021df618(self->player,((struct Key *)func_ov002_021afa94())->id);
        func_ov002_021e2a2c(30);
        func_ov002_021d6624(self->player,data_ov002_022ce1a8.count,0);
        return 100;
    case 120:
        func_ov002_0226af64(1-self->player);
        return 100;
    case 100:
        func_ov002_021e277c(self->player);
        return 0;
    }
    return 0;
}
