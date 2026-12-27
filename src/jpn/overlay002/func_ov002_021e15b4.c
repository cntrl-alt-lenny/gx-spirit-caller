#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_HasSameName(int first,int second);
extern int Ov002_GoesToGraveByOwnerAndKind(int a,int b);
extern int Ov002_CountInDeck(int self,int arg1);
extern int func_ov002_021ba668(int side,int id);
extern void Ov002_QueueRemoveFromPlayByDeckId(int a,int b,int c,int d);
extern void Ov002_QueueMoveCopyDeckToGrave(int a,int copy,int c);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
void func_ov002_021e15b4(int player,int id,int all,int flag) {
    Ov002CardWord *q;
    int sum;
    int count=0;
    u32 i,j;
    Ov002CardWord *p;
    Ov002Player *s;
    if (!Ov002_GoesToGraveByOwnerAndKind(player,Card_IsMonster(id))) {
        Ov002_QueueRemoveFromPlayByDeckId(player,id,all,flag);
        return;
    }
    sum=Ov002_CountInDeck(player,(u16)id);
    sum+=func_ov002_021ba668(player,id & 0xffff);
    if (sum==0) return;
    func_ov002_021e2a4c();
    i=count;
    if (i < data_ov002_022cf08c.players[player & 1].deckCount) {
        s=&data_ov002_022cf08c.players[player & 1]; p=s->deck;
        do {
            if (Card_HasSameName(p->id,id) && (player ^ p->player)==0) {
                if (all==0 && count!=0) break;
                count++;
                Ov002_QueueMoveCopyDeckToGrave(player,p->player+(p->index<<1),flag);
            }
            i++; p++;
        } while (i<s->deckCount);
    }
    j=0;
    if (j < data_ov002_022cf08c.players[player & 1].extraCount) {
        s=&data_ov002_022cf08c.players[player & 1]; q=s->extra;
        do {
            if (Card_HasSameName(q->id,id)) {
                if (all==0 && count!=0) break;
                count++;
                Ov002_QueueMoveCopyDeckToGrave(player,q->player+(q->index<<1),flag);
            }
            j++; q++;
        } while (j<s->extraCount);
    }
    func_ov002_021e2b6c();
}
