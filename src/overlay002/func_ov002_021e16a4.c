#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202df78(int a,int b);
extern int func_ov002_021ca63c(int a,int b);
extern int func_ov002_021ba6cc(int self,int arg1);
extern int func_ov002_021ba748(int side,int id);
extern void func_ov002_021e1920(int a,int b,int c,int d);
extern void func_ov002_021e1414(int a,int idx,int c);
/* Original leaves the unused argument unset. */
extern void func_ov002_021e2b3c();
/* Original leaves the unused argument unset. */
extern void func_ov002_021e2c5c();
void func_ov002_021e16a4(int player,int id,int all,int flag) {
    Ov002CardWord *q;
    int sum;
    int count=0;
    u32 i,j;
    Ov002CardWord *p;
    Ov002Player *s;
    if (!func_ov002_021ca63c(player,func_0202e234(id))) {
        func_ov002_021e1920(player,id,all,flag);
        return;
    }
    sum=func_ov002_021ba6cc(player,(u16)id);
    sum+=func_ov002_021ba748(player,id & 0xffff);
    if (sum==0) return;
    func_ov002_021e2b3c();
    i=count;
    if (i < data_ov002_022cf16c.players[player & 1].deckCount) {
        s=&data_ov002_022cf16c.players[player & 1]; p=s->deck;
        do {
            if (func_0202df78(p->id,id) && (player ^ p->player)==0) {
                if (all==0 && count!=0) break;
                count++;
                func_ov002_021e1414(player,p->player+(p->index<<1),flag);
            }
            i++; p++;
        } while (i<s->deckCount);
    }
    j=0;
    if (j < data_ov002_022cf16c.players[player & 1].extraCount) {
        s=&data_ov002_022cf16c.players[player & 1]; q=s->extra;
        do {
            if (func_0202df78(q->id,id)) {
                if (all==0 && count!=0) break;
                count++;
                func_ov002_021e1414(player,q->player+(q->index<<1),flag);
            }
            j++; q++;
        } while (j<s->extraCount);
    }
    func_ov002_021e2c5c();
}
