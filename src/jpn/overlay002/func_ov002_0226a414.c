#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern int data_ov002_022cd65c[];
extern int Ov002_AskYesNo(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int func_ov002_021b0a2c(int arg0);
extern void func_ov002_021b0a74(int id,int value);
extern void func_ov002_021b0afc(void *self,int arg);
extern void func_ov002_021b0b24(int self,int arg1);
extern int Ov002_SlotHasEffect(int arg0,int arg1,int arg2);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern void Ov002_QueueCommand(u16 a0,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueShowActiveCardEffects(int arg0,int arg1);
extern void Ov002_AddPlayerEffect(int self,int a,int b,int c);
int func_ov002_0226a414(void) {
    int packed = data_ov002_022cf08c.requestValues[1];
    int player = data_ov002_022cf08c.requestPlayer;
    int count = packed & 255;
    int kind = (packed >> 8) & 255;
    int id = data_ov002_022cf08c.requestValues[0];
    int i;
    switch(data_ov002_022cf08c.requestState) {
    case 0:
        data_ov002_022cf08c.replyValues[0] = 0;
        data_ov002_022cf08c.replyValues[1] = 0;
        for(i=0;i<count;i++) {
            int value = Ov002_Random(2);
            data_ov002_022cf08c.replyValues[0] = value + (data_ov002_022cf08c.replyValues[0] << 1);
            data_ov002_022cf08c.replyValues[1] += value == kind ? 1 : 0;
        }
        Ov002_QueueCommand((player ? 0x8000 : 0) | 0x5c,id,((unsigned char)count | ((unsigned char)kind << 8)),data_ov002_022cf08c.replyValues[0]);
        data_ov002_022cf08c.requestState++;
        return 0;
    case 1:
        if(Ov002_CountActiveCardsOf(player,0x150f,-1) && !Ov002_SlotHasEffect(player,11,0x150f)) {
            if(data_ov002_022cd664[player] == 1) {
                data_ov002_022cf08c.dialogResult = data_ov002_022cf08c.replyValues[1] <= count/2 ? 1 : 0;
            } else {
                Ov002_AskYesNo(0x11f);
            }
            data_ov002_022cf08c.requestState++;
            return 0;
        }
        break;
    case 2:
        if(data_ov002_022cf08c.dialogResult) {
            Ov002_QueueShowActiveCardEffects(player,0x150f);
            Ov002_AddPlayerEffect(player,0x150f,1,0);
            data_ov002_022cf08c.requestState=0;
            return 0;
        }
        break;
    }
    if(player == data_ov002_022cd65c[1]) {
        if(data_ov002_022cf08c.replyValues[1] > count/2) {
            func_ov002_021b0b24(0x33,1);
            func_ov002_021b0afc(0x34,func_ov002_021b0a2c(0x33));
        } else {
            func_ov002_021b0a74(0x33,0);
        }
    }
    return 1;
}
