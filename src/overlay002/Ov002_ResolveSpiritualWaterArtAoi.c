typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 a;
    u16 b : 1;
} Arg;

extern struct { char pad[0x5a8]; int mode; } gOv002_Chain;
extern char gOv002_Duel[];
extern char gOv002_HandCounts[];
extern struct { char pad[0xb0]; u16 idx; } gOv002_DuelRequestAndReply;

extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);

int Ov002_ResolveSpiritualWaterArtAoi(Arg *arg)
{
    int inv;

    switch (gOv002_Chain.mode) {
    case 0x80:
        if (*(int *)(gOv002_HandCounts + ((1 - arg->b) & 1) * 0x868) == 0) {
            return 0;
        }
        Ov002_RequestChooseOtherHandCard(arg->b, arg->a, 1);
        return 0x7f;
    case 0x7f:
        inv = 1 - arg->b;
        Ov002_SendHandCardToGrave(inv, gOv002_Duel + (inv & 1) * 0x868 + 0x120 + gOv002_DuelRequestAndReply.idx * 4, 1);
        return 0;
    }
    return 0;
}
