#include "game/ov002_duel.h"

extern int data_ov002_022cd744[];
extern int func_0202e42c(int x);
extern int func_ov002_021ae484(int x);
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern int func_ov002_021b4054(int a,int b,int c,int d);
extern int func_ov002_021b9144(int a,int b);
extern int func_ov002_021b9ecc(int a,int b);
extern void func_ov002_021d479c(u16 a,u16 b,u16 c,u16 d);
extern void func_ov002_021df6d4(int a,int b);
extern void func_ov002_021e276c(int player,int a,int b,int c);
int func_ov002_0226a730(void) {
    int player = data_ov002_022cf16c.requestPlayer;
    int count = data_ov002_022cf16c.requestValues[1] + 1;
    int id = data_ov002_022cf16c.requestValues[0];
    int i;
    int result;
    switch(data_ov002_022cf16c.requestState) {
    case 0:
        for(i=0;i<count;i++) {
            data_ov002_022cf16c.replyValues[i] = func_ov002_021b00d0(6) + 1;
            func_ov002_021d479c((player ? 0x8000 : 0) | 0x5d,id,data_ov002_022cf16c.replyValues[i],0);
        }
        data_ov002_022cf16c.requestState++;
        return 0;
    case 1:
        if(func_ov002_021b4054(player,11,0x16a5,1) && !func_ov002_021b4054(player,11,0x16a5,2)) {
            if(data_ov002_022cd744[player] == 1) {
                result = data_ov002_022cf16c.replyValues[0] <= 3 ? 1 : 0;
                if(id <= 10) {
                    id = func_ov002_021b9ecc(player,id);
                    if(func_0202e42c(id)) {
                        result = func_ov002_021b9144(id,data_ov002_022cf16c.replyValues[0]) == 0 ? 1 : 0;
                    }
                }
                data_ov002_022cf16c.dialogResult = result;
            } else {
                func_ov002_021ae484(0x120);
            }
            data_ov002_022cf16c.requestState++;
            return 0;
        }
        return 1;
    case 2:
        if(!data_ov002_022cf16c.dialogResult) return 1;
        func_ov002_021df6d4(player,0x16a5);
        func_ov002_021e276c(player,0x16a5,2,0);
        data_ov002_022cf16c.requestState=0;
        return 0;
    }
    return 0;
}
