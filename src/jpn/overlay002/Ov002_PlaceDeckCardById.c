#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern char data_ov002_022cf09c[];

extern int Card_HasSameName(int first, int second);
extern void Ov002_QueueMoveCopyToSlot(int sourcePlayer,int area,int copy,int targetPlayer,int slot,
        int faceUp,int battlePosition);
int Ov002_PlaceDeckCardById(int arg0,int arg1,int arg2) {
    int i;
    Ov002CardWord *p;
    Ov002Player *s;
    int player = arg0 & 1;
    i = 0;
    if (i < *(u32 *)(data_ov002_022cf09c + player * 0x868)) {
        s = &data_ov002_022cf08c.players[player];
        p = s->deck;
        do {
            if (Card_HasSameName(p->id,arg1)) {
                Ov002_QueueMoveCopyToSlot(arg0,DECK,s->deck[i].player + (s->deck[i].index << 1),
                        arg0,arg2,1,0);
                return 1;
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
    return 0;
}
