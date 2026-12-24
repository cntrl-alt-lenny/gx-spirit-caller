#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    u16 owner:1; u16 rest2:15;
    u16 pad4:6; u16 index:9; u16 rest4:1;
};

extern int func_ov002_0227c588(int player, int level, int id);
extern int Card_GetDeckLimit(int id);
extern int func_ov002_02281494(int id, int flag);
int Ov002_AiUsesMagicalMallet(struct Self *self) {
    unsigned int i;
    unsigned int cnt;
    unsigned int b;
    int count = 0;
    b = self->owner;
    cnt = data_ov002_022cf08c.players[b & 1].handCount;
    if (cnt <= 3) return 0;
    i = 0;
    if (i < cnt) {
        do {
            Ov002CardWord *card = &data_ov002_022cf08c.players[b & 1].hand[i];
            if (self->index != card->index * 2 + card->player) {
                int id = card->id;
                if (func_ov002_0227c588(b, 1, id & 0xffff) == 0) {
                    int level = Card_GetDeckLimit(id);
                    if (level >= 3 && func_ov002_02281494(id, 0) == 0)
                        count++;
                }
            }
            i++;
            b = self->owner;
        } while (i < data_ov002_022cf08c.players[b & 1].handCount);
    }
    return count >= 2;
}
