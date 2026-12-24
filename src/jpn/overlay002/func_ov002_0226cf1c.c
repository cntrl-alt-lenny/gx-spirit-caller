#include "../game/ov002_duel.h"

struct Record { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 top:2; };
extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern u32 *func_ov002_021aff6c(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
int func_ov002_0226cf1c(int self, int id) {
    int amount = data_ov002_022cf08c.requestValues[1];
    int value;
    int i;
    u32 *p;
    int *q;
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        switch (id) {
        case 0x132f: case 0x13ed: case 0x1717: case 0x17f4:
            func_ov002_021ae320(self, 0xf6); break;
        case 0x14ee: case 0x1522: case 0x1531: case 0x166b: case 0x1746:
            if (Ov002_CountListableCards(self,id,amount) == 0) {
                func_ov002_021ae320(self,0xd);
                data_ov002_022cf08c.replyValues[0] = 0;
                data_ov002_022cf08c.replyValues[1] = 0;
                return 1;
            }
            func_ov002_021ae320(self,0x121); break;
        case 0x1616: func_ov002_021ae320(self,0x5e); break;
        case 0x1712: case 0x1818: case 0x198e:
            func_ov002_021ae320(self,0x11d); break;
        case 0x1796: func_ov002_021ae320(self,0x16); break;
        case 0x14c2: case 0x19c0: func_ov002_021ae320(self,0x56); break;
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    case 1:
        switch (id) {
        case 0x132f: case 0x14c2: case 0x1717: case 0x1796: case 0x1818: case 0x19c0:
            Ov002_OpenCardList(self,6,id,1); break;
        case 0x13ed: Ov002_OpenCardList(self,0x4a,id,0); break;
        case 0x14ee: case 0x1712:
            if (amount >= 0x20) amount = 0x20;
            Ov002_OpenCardList(self,amount+6,id,0); break;
        case 0x15dd:
            if (amount >= 0x20) amount = 0x20;
            Ov002_OpenCardList(self,amount+0x27,id,0); break;
        case 0x1522: case 0x1531: case 0x1616: case 0x166b: case 0x1746: case 0x17f4:
            Ov002_OpenCardList(self,6,id,amount); break;
        case 0x198e:
            value = Ov002_CountListableCards(self,id,amount);
            if (value >= Ov002_CountFreeMonsterZones(self)) value = Ov002_CountFreeMonsterZones(self);
            if (value >= 0x20) value = 0x20;
            Ov002_OpenCardList(self,value+6,id,amount); break;
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    case 2:
        switch (id) {
        case 0x14ee: case 0x15dd: case 0x1712: case 0x198e:
            value = data_ov002_022cf08c.dialogResult;
            if ((u32)value > 7) value = 7;
            data_ov002_022cf08c.replyValues[0] = value;
            for (i=0; i<data_ov002_022cf08c.replyValues[0]; i++) {
                p = func_ov002_021aff6c(i+1);
                data_ov002_022cf08c.replyValues[i + 1] = (((struct Record *)func_ov002_021aff6c(i+1))->value << 1) + ((struct Record *)p)->flag;
            }
            return 1;
        default:
            data_ov002_022cf08c.replyValues[0] = ((struct Record *)Ov002_GetChosenListCard())->id;
            q = Ov002_GetChosenListCard();
            data_ov002_022cf08c.replyValues[1] = (((struct Record *)Ov002_GetChosenListCard())->value << 1) + ((struct Record *)q)->flag;
            return 1;
        }
    }
    return 0;
}
