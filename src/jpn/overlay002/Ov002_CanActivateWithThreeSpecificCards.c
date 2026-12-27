#include "ov002_core.h"

struct Ov002_02206050Self {
    u16 b0 : 1;
    u16 _pad0 : 15;
};

extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern char data_ov002_022cf098[];

int Ov002_CanActivateWithThreeSpecificCards(void *arg0)
{
    struct Ov002_02206050Self *s = (struct Ov002_02206050Self *)((char *)arg0 + 2);

    if (Ov002_CountFaceUpCardsOf(s->b0, 0x15ca) == 0)
        return 0;
    if (Ov002_CountFaceUpCardsOf(s->b0, 0x15cb) == 0)
        return 0;
    if (Ov002_CountFaceUpCardsOf(s->b0, 0x15cc) == 0)
        return 0;
    if (*(int *)(data_ov002_022cf098 + ((1 - s->b0) & 1) * 0x868) != 0)
        return 2;
    return 1;
}
