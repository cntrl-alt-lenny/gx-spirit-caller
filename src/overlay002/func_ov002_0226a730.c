#include "game/ov002_duel.h"

extern int data_ov002_022cd744[];
extern int Card_IsArchfiend(int x);
extern int Ov002_AskYesNo(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int func_ov002_021b4054(int a,int b,int c,int d);
extern int Ov002_MatchesArchfiendDieRoll(int a,int b);
extern int Ov002_GetSlotCardId(int a,int b);
extern void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d);
extern void Ov002_QueueShowCardEffect(int a,int b);
extern void Ov002_AddPlayerEffect(int player,int a,int b,int c);
int func_ov002_0226a730(void) {
    int player = data_ov002_022cf16c.requestPlayer;
    int count = data_ov002_022cf16c.requestValues[1] + 1;
    int id = data_ov002_022cf16c.requestValues[0];
    int i;
    int result;
    switch(data_ov002_022cf16c.requestState) {
    case 0:
        for(i=0;i<count;i++) {
            data_ov002_022cf16c.replyValues[i] = Ov002_Random(6) + 1;
            Ov002_QueueCommand((player ? 0x8000 : 0) | 0x5d,id,data_ov002_022cf16c.replyValues[i],0);
        }
        data_ov002_022cf16c.requestState++;
        return 0;
    case 1:
        if(func_ov002_021b4054(player,11,0x16a5,1) && !func_ov002_021b4054(player,11,0x16a5,2)) {
            if(data_ov002_022cd744[player] == 1) {
                result = data_ov002_022cf16c.replyValues[0] <= 3 ? 1 : 0;
                if(id <= 10) {
                    id = Ov002_GetSlotCardId(player,id);
                    if(Card_IsArchfiend(id)) {
                        result = Ov002_MatchesArchfiendDieRoll(id,data_ov002_022cf16c.replyValues[0]) == 0 ? 1 : 0;
                    }
                }
                data_ov002_022cf16c.dialogResult = result;
            } else {
                Ov002_AskYesNo(0x120);
            }
            data_ov002_022cf16c.requestState++;
            return 0;
        }
        return 1;
    case 2:
        if(!data_ov002_022cf16c.dialogResult) return 1;
        Ov002_QueueShowCardEffect(player,0x16a5);
        Ov002_AddPlayerEffect(player,0x16a5,2,0);
        data_ov002_022cf16c.requestState=0;
        return 0;
    }
    return 0;
}
