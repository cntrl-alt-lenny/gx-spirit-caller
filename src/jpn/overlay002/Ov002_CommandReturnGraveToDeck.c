#include "../game/ov002_duel.h"

struct Rec { unsigned int id:13; unsigned int flag13:1; unsigned int mid:8; unsigned int hi:8; };
typedef union { struct { u16 player:1; u16 kind:5; u16 index:8; u16 flag14:1; u16 flag15:1; } b; u16 raw; } Location;
typedef struct { u16 flags; char pad[0x80a]; int f80c; int f810; int f814; struct Rec card; } State;
extern State data_ov002_022ce870;

extern struct Rec data_ov002_022cf088;
extern int Card_IsFusion(int unused0);
extern void Ov002_CopyCardWord(int *dst, const int *src);
extern void *Ov002_GetCardWord(int player, int kind, int extra);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int arg0, int kind, int v, struct Rec *p);
extern int func_ov002_0229acd0(int cmd, ...);
void Ov002_CommandReturnGraveToDeck(void) {
    Location source, dest;
    int player = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    if (data_ov002_022ce870.f810 == 0) {
        if (data_ov002_022cf08c.players[player & 1].graveCount != 0) {
            Ov002_CopyCardWord((int *)&data_ov002_022cf088, Ov002_GetCardWord(player, 14, data_ov002_022cf08c.players[player & 1].graveCount - 1));
            source.b.player = (u16)player;
            source.b.kind = 14;
            source.b.index = (u16)(data_ov002_022cf08c.players[player & 1].graveCount - 1);
            source.b.flag15 = 0;
            source.b.flag14 = 1;
            dest.b.player = (u16)player;
            dest.b.kind = (u16)(Card_IsFusion(data_ov002_022ce870.card.id) ? 12 : 13);
            dest.b.index = 0;
            dest.b.flag15 = 0;
            dest.b.flag14 = 0;
            Ov002_RemoveCardAt(player, 14, data_ov002_022cf08c.players[player & 1].graveCount - 1);
            Ov002_PlaceCardAt(dest.b.player, dest.b.kind, dest.b.index, &data_ov002_022cf088);
            func_ov002_0229acd0(24, (u16)(data_ov002_022ce870.card.hi * 2 + data_ov002_022ce870.card.flag13), source.raw, dest.raw);
        } else {
            data_ov002_022ce870.f80c = 0;
        }
    }
}
