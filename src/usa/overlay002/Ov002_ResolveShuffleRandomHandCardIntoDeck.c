#include "../game/ov002_duel.h"

struct Self0222d230 {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short _pad : 15;
};

extern char data_ov002_022ce1a8[];

extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, int flag);
extern void Ov002_QueueDeckShuffle(int player);

int Ov002_ResolveShuffleRandomHandCardIntoDeck(struct Self0222d230 *self) {
    int v = *(int *)(data_ov002_022ce1a8 + 0x5a8);

    if (v == 0x7f) {
        goto handle_7f;
    }
    if (v == 0x80) {
        int q = 1 - self->b0;
        int p = q & 1;
        if (data_ov002_022cf08c.players[p].handCount == 0) {
            return 0;
        }
        Ov002_RequestRandomHandChoice(q, 0);
        return 0x7f;
    }
    goto out;
handle_7f:
    {
        int q = 1 - self->b0;
        int p = q & 1;
        unsigned short idx = data_ov002_022cf08c.replyValues[0];
        unsigned int w = *(u32 *)&data_ov002_022cf08c.players[p].hand[idx];
        int bit = (w << 18) >> 31;
        Ov002_QueueMoveCopyHandToDeck(q, idx, 1);
        Ov002_QueueDeckShuffle(bit);
        return 0;
    }
out:
    return 0;
}
