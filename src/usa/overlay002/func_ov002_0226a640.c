typedef unsigned short u16;
typedef struct { char pad[0xa0]; u16 id, count; char pad2[0xc]; u16 result; } Output;
typedef struct { char pad[0xd44]; int result; char pad2[0x4c]; int player; int pad3; int state; } State;
typedef struct { char pad[0x1db0]; u16 rolls[1]; } Rolls;
extern Output data_ov002_022d0d8c;
extern State data_ov002_022d008c;
extern Rolls data_ov002_022cf08c;
extern int data_ov002_022cd664[];
extern int func_0202e3d8(int x);
extern int func_ov002_021ae3a4(int x);
extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021b3f74(int a,int b,int c,int d);
extern int func_ov002_021b9064(int a,int b);
extern int func_ov002_021b9dec(int a,int b);
extern void func_ov002_021d46ac(u16 a,u16 b,u16 c,u16 d);
extern void func_ov002_021df5e4(int a,int b);
extern void func_ov002_021e267c(int player,int a,int b,int c);
int func_ov002_0226a640(void) {
    int player = data_ov002_022d008c.player;
    int count = data_ov002_022d0d8c.count + 1;
    int id = data_ov002_022d0d8c.id;
    int i;
    int result;
    switch(data_ov002_022d008c.state) {
    case 0:
        for(i=0;i<count;i++) {
            data_ov002_022cf08c.rolls[i] = func_ov002_021afff0(6) + 1;
            func_ov002_021d46ac((player ? 0x8000 : 0) | 0x5d,id,data_ov002_022cf08c.rolls[i],0);
        }
        data_ov002_022d008c.state++;
        return 0;
    case 1:
        if(func_ov002_021b3f74(player,11,0x16a5,1) && !func_ov002_021b3f74(player,11,0x16a5,2)) {
            if(data_ov002_022cd664[player] == 1) {
                result = data_ov002_022d0d8c.result <= 3 ? 1 : 0;
                if(id <= 10) {
                    id = func_ov002_021b9dec(player,id);
                    if(func_0202e3d8(id)) {
                        result = func_ov002_021b9064(id,data_ov002_022d0d8c.result) == 0 ? 1 : 0;
                    }
                }
                data_ov002_022d008c.result = result;
            } else {
                func_ov002_021ae3a4(0x120);
            }
            data_ov002_022d008c.state++;
            return 0;
        }
        return 1;
    case 2:
        if(!data_ov002_022d008c.result) return 1;
        func_ov002_021df5e4(player,0x16a5);
        func_ov002_021e267c(player,0x16a5,2,0);
        data_ov002_022d008c.state=0;
        return 0;
    }
    return 0;
}

