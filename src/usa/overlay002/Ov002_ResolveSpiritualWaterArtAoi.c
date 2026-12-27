typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 a;
    u16 b : 1;
} Arg;

extern struct { char pad[0x5a8]; int mode; } data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern struct { char pad[0xb0]; u16 idx; } data_ov002_022d0d8c;

extern void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);

int Ov002_ResolveSpiritualWaterArtAoi(Arg *arg)
{
    int inv;

    switch (data_ov002_022ce1a8.mode) {
    case 0x80:
        if (*(int *)(data_ov002_022cf098 + ((1 - arg->b) & 1) * 0x868) == 0) {
            return 0;
        }
        Ov002_RequestChooseOtherHandCard(arg->b, arg->a, 1);
        return 0x7f;
    case 0x7f:
        inv = 1 - arg->b;
        Ov002_SendHandCardToGrave(inv, data_ov002_022cf08c + (inv & 1) * 0x868 + 0x120 + data_ov002_022d0d8c.idx * 4, 1);
        return 0;
    }
    return 0;
}
