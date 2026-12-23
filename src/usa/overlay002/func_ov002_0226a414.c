typedef unsigned short u16;
typedef struct { char pad[0xa0]; u16 a0,a2; char pad2[0xc]; u16 b0,b2; } Output;
typedef struct { char pad[0xd44]; int result; char pad2[0x4c]; int player; int pad3; int state; } State;
extern Output data_ov002_022d0d8c;
extern State data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern int data_ov002_022cd65c[];
extern int func_ov002_021ae3a4(int x);
extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021b0a2c(int arg0);
extern void func_ov002_021b0a74(int id,int value);
extern int func_ov002_021b0afc(void *self,int arg);
extern int func_ov002_021b0b24(int self,int arg1);
extern int func_ov002_021b3dec(int arg0,int arg1,int arg2);
extern int func_ov002_021bad9c(int player,int id,int except);
extern void func_ov002_021d46ac(u16 a0,u16 a1,u16 a2,u16 a3);
extern void func_ov002_021df590(int arg0,int arg1);
extern void func_ov002_021e267c(int self,int a,int b,int c);
int func_ov002_0226a414(void) {
    int packed = data_ov002_022d0d8c.a2;
    int player = data_ov002_022d008c.player;
    int count = packed & 255;
    int kind = (packed >> 8) & 255;
    int id = data_ov002_022d0d8c.a0;
    int i;
    switch(data_ov002_022d008c.state) {
    case 0:
        data_ov002_022d0d8c.b0 = 0;
        data_ov002_022d0d8c.b2 = 0;
        for(i=0;i<count;i++) {
            int value = func_ov002_021afff0(2);
            data_ov002_022d0d8c.b0 = value + (data_ov002_022d0d8c.b0 << 1);
            data_ov002_022d0d8c.b2 += value == kind ? 1 : 0;
        }
        func_ov002_021d46ac((player ? 0x8000 : 0) | 0x5c,id,((unsigned char)count | ((unsigned char)kind << 8)),data_ov002_022d0d8c.b0);
        data_ov002_022d008c.state++;
        return 0;
    case 1:
        if(func_ov002_021bad9c(player,0x150f,-1) && !func_ov002_021b3dec(player,11,0x150f)) {
            if(data_ov002_022cd664[player] == 1) {
                data_ov002_022d008c.result = data_ov002_022d0d8c.b2 <= count/2 ? 1 : 0;
            } else {
                func_ov002_021ae3a4(0x11f);
            }
            data_ov002_022d008c.state++;
            return 0;
        }
        break;
    case 2:
        if(data_ov002_022d008c.result) {
            func_ov002_021df590(player,0x150f);
            func_ov002_021e267c(player,0x150f,1,0);
            data_ov002_022d008c.state=0;
            return 0;
        }
        break;
    }
    if(player == data_ov002_022cd65c[1]) {
        if(data_ov002_022d0d8c.b2 > count/2) {
            func_ov002_021b0b24(0x33,1);
            func_ov002_021b0afc(0x34,func_ov002_021b0a2c(0x33));
        } else {
            func_ov002_021b0a74(0x33,0);
        }
    }
    return 1;
}



