#include "../game/ov002_duel.h"

typedef struct { Ov002CardWord card; char pad[16]; } Row;

extern Row data_ov002_022cd3d8[];
extern int data_ov002_022cd314[];
static inline u32 location(u8 player, u8 zone, u16 j)
{
    u16 pos = player | (zone << 8);
    return pos | ((u32)j << 16);
}

u32 func_ov002_021b939c(u32 key) {
    Ov002CardWord *card;
    int p, j;
    u32 a,b;
    for (p=0; p<2; p++) {
        for (j=0; j<=10; j++) {
            card=&data_ov002_022cf08c.players[p&1].slots[j].card;
            if (card->id && key == card->index*2+card->player) {
                return location(p, j, 0);
            }
        }
    }
    for (p=0; p<2; p++) {
        for (j=0; j<data_ov002_022cf08c.players[p&1].graveCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].grave[j];
            if (key==card->index*2+card->player) {
                return location(p, 0xe, j);
            }
        }
        for (j=0; j<data_ov002_022cf08c.players[p&1].removedCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].removed[j];
            if (key==card->index*2+card->player) {
                return location(p, 0xf, j);
            }
        }
        for (j=0; j<data_ov002_022cf08c.players[p&1].deckCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].deck[j];
            if (key==card->index*2+card->player) {
                return location(p, 0xd, j);
            }
        }
        for (j=0; j<data_ov002_022cf08c.players[p&1].extraCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].extra[j];
            if (key==card->index*2+card->player) {
                return location(p, 0xc, j);
            }
        }
    }
    for (p=0; p<2; p++) {
        for (j=0; j<data_ov002_022cf08c.players[p&1].handCount; j++) {
            card=&data_ov002_022cf08c.players[p&1].hand[j];
            if (key==card->index*2+card->player) {
                return location(p, 0xb, j);
            }
        }
    }
    for (p=0; p<2; p++) {
        card=&data_ov002_022cd3d8[p].card;
        if (key==card->index*2+card->player) {
            a=p==0?data_ov002_022cd314[0]:data_ov002_022cd314[1];
            b=p==0?data_ov002_022cd314[7]:data_ov002_022cd314[8];
            return location(a, b, 0xffff);
        }
    }
    return 0x1000;
}
