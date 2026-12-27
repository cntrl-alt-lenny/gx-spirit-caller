#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct node { u16 id; u16 side:1, rest:15; u16 a:2, skip:1, b:13; u16 f6; u16 arr8[5]; u16 f18; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Card_HasSameName(int first, int second);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern void *Ov002_GetCardWord(int player, int area, int index);
/* The original passes a player index, rather than a self pointer. */
extern void Ov002_DestroyHandCard(int self, int a, int b, int c);
extern void Ov002_DestroyDeckCard(int a, int b, int c);
extern void Ov002_DestroyExtraDeckCard(int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);
int Ov002_ResolveChainDestruction(struct node *p) {
    int side = (unsigned char)Ov002_GetTargetSlot(p,0);
    int card = p->arr8[2];
    if (p->skip) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (Card_IsToken(card)) return 0;
    case 0x7f: {
        int i;
        for (i=data_ov002_022cf08c.players[side&1].handCount-1; (int)i>=0; i--) {
            if (Card_HasSameName(data_ov002_022cf08c.players[side&1].hand[i].id,card)) {
                void *v = Ov002_GetCardWord(side,HAND,i);
                Ov002_DestroyHandCard(side,i,(int)v,side != p->side);
            }
        }
        return 0x7e;
    }
    case 0x7e: {
        Ov002CardWord *entry;
        unsigned int i;
        i=data_ov002_022cf08c.players[side&1].deckCount-1;
        if ((int)i>=0) {
        entry=&data_ov002_022cf08c.players[side&1].deck[i];
        do {
            if (Card_HasSameName(entry->id,card))
                Ov002_DestroyDeckCard(side,i,side != p->side);
            entry--;
        } while ((int)--i>=0);
        }
        for (i=data_ov002_022cf08c.players[side&1].extraCount-1; (int)i>=0; i--) {
            if (Card_HasSameName(data_ov002_022cf08c.players[side&1].extra[i].id,card))
                Ov002_DestroyExtraDeckCard(side,i,side != p->side);
        }
        return 0x7d;
    }
    case 0x7d:
        if (!Card_IsFusion(card)) {
            Ov002_QueueWait(15);
            Ov002_QueueDeckShuffle(side);
        }
        return 0x78;
    }
    return 0;
}
