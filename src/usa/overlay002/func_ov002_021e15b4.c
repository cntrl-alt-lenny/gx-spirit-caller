#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_HasSameName(int first,int second);
extern int Ov002_GoesToGraveByOwnerAndKind(int a,int b);
extern int Ov002_CountInDeck(int player, int cardId);
extern int Ov002_CountInExtraDeck(int side,int id);
extern void Ov002_QueueRemoveFromPlayByDeckId(int player, int cardId, int all, int opposing);
extern void Ov002_QueueMoveCopyDeckToGrave(int player, int copy, int opposingEffect);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
void Ov002_SendDeckCardsToGraveOrRemoveById(int player,int id,int all,int flag) {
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
    sum+=Ov002_CountInExtraDeck(player,id & 0xffff);
    if (sum==0) return;
    Ov002_BeginEventGroup();
    i=count;
    if (i < gOv002_Duel.players[player & 1].deckCount) {
        s=&gOv002_Duel.players[player & 1]; p=s->deck;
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
    if (j < gOv002_Duel.players[player & 1].extraCount) {
        s=&gOv002_Duel.players[player & 1]; q=s->extra;
        do {
            if (Card_HasSameName(q->id,id)) {
                if (all==0 && count!=0) break;
                count++;
                Ov002_QueueMoveCopyDeckToGrave(player,q->player+(q->index<<1),flag);
            }
            j++; q++;
        } while (j<s->extraCount);
    }
    Ov002_EndEventGroup();
}
