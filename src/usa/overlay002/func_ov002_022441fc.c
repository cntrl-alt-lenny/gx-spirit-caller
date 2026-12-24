#include "../game/ov002_duel.h"

struct Ov0074Self2 {
    unsigned short f_0;
    unsigned short bit0 : 1;
    unsigned short _rest : 15;
};

extern char data_ov002_022ce1a8[];

extern Ov002CardWord *Ov002_GetChosenListCard(void);
extern int  func_ov002_021afac0(void);
extern int  Ov002_FindLastInGraveById(unsigned int bit, int code);
extern int  func_ov002_0220af14(void *self, int arg1);
extern void func_ov002_0223dd14(void *self, int arg1, int arg2, int arg3);
extern int  func_ov002_0223f938(void *self, int arg);

int func_ov002_022441fc(struct Ov0074Self2 *self, int arg1) {
    int state = *(int *)(data_ov002_022ce1a8 + 0x5b8);

    switch (state) {
    case 0:
        if (func_ov002_0220af14(self, arg1) == 0) {
            return 1;
        }
        /* fall through */
    case 1:
        return func_ov002_0223f938(self, arg1);
    case 2:
        {
            int bit0 = self->bit0;
            int result = Ov002_FindLastInGraveById(bit0, 0x12e5);
            if (result < 0) {
                goto done;
            }
            {
                int bit0b = self->bit0;
                Ov002CardWord *rec = &data_ov002_022cf08c.players[bit0b & 1].grave[result];
                func_ov002_0223dd14(self, bit0b, 0xe, rec->index * 2 + rec->player);
            }
            {
                Ov002CardWord *c1 = Ov002_GetChosenListCard();
                int c2 = func_ov002_021afac0();
                Ov002CardWord *c3 = Ov002_GetChosenListCard();
                Ov002CardWord *c4 = Ov002_GetChosenListCard();
                func_ov002_0223dd14(self, c1->player, c2, c4->index * 2 + c3->player);
            }
        }
        goto done;
    default:
        break;
    }
done:
    return 1;
}
