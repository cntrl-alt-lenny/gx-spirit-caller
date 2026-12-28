typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
extern char gOv002_Duel[];
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummon(int a);
/* The byte offset into the grave keeps the original address calculation. */
extern void Ov002_StartSpecialSummonAskPosition(int player, void *card, int faceUp, int sourceAndFlags);

typedef struct {
    u16 f0;
    u16 bit0 : 1;
    u16 pad2 : 15;
    u16 f4;
    u16 lo6 : 8;
    u16 kind : 8;
    u16 f8;
} Card;

int Ov002_ResolveReviveStoredCopy(Card *c) {
    if (Ov002_CanSpecialSummon(c->bit0) == 0)
        return 0;
    if (Ov002_CountFreeMonsterZones(c->bit0) == 0)
        return 0;
    if (c->kind == 1) {
        u32 v = Ov002_FindCard(c->f8);
        u8 b0 = v;
        u8 b1 = (u16)v >> 8;
        u16 hi = v >> 16;
        if (b1 == 0xe) {
            if (Ov002_CanSpecialSummonFromGrave(c->bit0, b0, hi) != 0) {
                Ov002_StartSpecialSummonAskPosition(c->bit0, (b0 & 1) * 0x868 + gOv002_Duel + 0x418 + (hi << 2), 1, 0);
            }
        }
    }
    return 0;
}
