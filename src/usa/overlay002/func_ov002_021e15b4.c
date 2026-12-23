#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_0202df24(int a,int b);
extern int func_ov002_021ca55c(int a,int b);
extern int func_ov002_021ba5ec(int self,int arg1);
extern int func_ov002_021ba668(int side,int id);
extern void func_ov002_021e1830(int a,int b,int c,int d);
extern void func_ov002_021e1324(int a,int idx,int c);
/* Original leaves the unused argument unset. */
extern void func_ov002_021e2a4c();
/* Original leaves the unused argument unset. */
extern void func_ov002_021e2b6c();
void func_ov002_021e15b4(int player,int id,int all,int flag) {
    Ov002CardWord *q;
    int sum;
    int count=0;
    u32 i,j;
    Ov002CardWord *p;
    Ov002Player *s;
    if (!func_ov002_021ca55c(player,func_0202e1e0(id))) {
        func_ov002_021e1830(player,id,all,flag);
        return;
    }
    sum=func_ov002_021ba5ec(player,(u16)id);
    sum+=func_ov002_021ba668(player,id & 0xffff);
    if (sum==0) return;
    func_ov002_021e2a4c();
    i=count;
    if (i < data_ov002_022cf08c.players[player & 1].deckCount) {
        s=&data_ov002_022cf08c.players[player & 1]; p=s->deck;
        do {
            if (func_0202df24(p->id,id) && (player ^ p->player)==0) {
                if (all==0 && count!=0) break;
                count++;
                func_ov002_021e1324(player,p->player+(p->index<<1),flag);
            }
            i++; p++;
        } while (i<s->deckCount);
    }
    j=0;
    if (j < data_ov002_022cf08c.players[player & 1].extraCount) {
        s=&data_ov002_022cf08c.players[player & 1]; q=s->extra;
        do {
            if (func_0202df24(q->id,id)) {
                if (all==0 && count!=0) break;
                count++;
                func_ov002_021e1324(player,q->player+(q->index<<1),flag);
            }
            j++; q++;
        } while (j<s->extraCount);
    }
    func_ov002_021e2b6c();
}
