#include "game/ov002_duel.h"

extern unsigned int Card_GetAttribute(int id);
extern int func_02030808(int id);
extern int func_02030b84(int a0);
extern int Ov002_CardHasAttribute(int a,int b);
extern int Ov002_CanTribute(int self,int player,int slot);
extern int func_ov002_021ca3f0(int arg0,int arg1);
extern int func_ov002_0223b430(int arg0,int arg1,int arg2);
extern int func_ov002_0223b468(int key);
extern int func_ov002_0223b4c4(int key,int idx);
extern void Ov002_AddToCardList(int player,int kind,int idx);
void func_ov002_0224eb3c(int player, int card, int unused2) {
    int slots[10];
    int req[3];
    int n=0;
    int a,b;
    int hits;
    Ov002CardWord *p;
    Ov002Player *s;
    unsigned int i;
    int id,j,k,c;
    for(a=0;a<2;a++) {
        for(b=0;b<=4;b++) {
            if(Ov002_CanTribute(player,a,b)!=0) {
                if(a==player || data_ov002_022cf16c.players[a&1].slots[b].active!=0) {
                    slots[n++]=(unsigned short)((unsigned char)a | ((unsigned char)b<<8));
                }
            }
        }
    }
    i=0;
    if (!(i<data_ov002_022cf16c.players[player&1].extraCount)) return;
    s=&data_ov002_022cf16c.players[player&1];
    p=s->extra;
    do {
        id=p->id;
        if(func_02030808(id)!=0 && func_02030b84(id)!=0 && Ov002_CardHasAttribute(id,Card_GetAttribute(card))!=0 && func_ov002_021ca3f0(player,id)!=0) {
            c=func_ov002_0223b468(id);
            hits=0;
            for(k=0;k<c;k++) req[k]=func_ov002_0223b4c4(id,k);
            for(j=0;j<n;j++) {
                for(k=0;k<c;k++) {
                    if(req[k]!=0 && func_ov002_0223b430(req[k],(unsigned char)slots[j],(unsigned char)((unsigned short)slots[j]>>8))!=0) {
                        req[k]=0;
                        hits++;
                        break;
                    }
                }
            }
            if(hits+1>=c) Ov002_AddToCardList(player,12,i);
        }
        i++;p++;
    } while(i<s->extraCount);
}
